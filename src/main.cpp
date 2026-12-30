#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <vector>

using namespace geode::prelude;

namespace {
    struct DecoTarget {
        int kind;
        CCPoint position;
        float rotation;
    };

    bool isSpikeObject(int id) {
        switch (id) {
            case 8: case 39: case 144: case 145:
            case 151: case 152: case 153:
            case 177: case 178: case 179:
            case 191: case 198: case 199:
            case 392: case 393: case 458: case 459:
                return true;
            default:
                return false;
        }
    }

    bool isRampObject(int id) {
        switch (id) {
            case 289: case 291: case 294: case 295:
            case 296: case 297: case 305: case 307:
            case 324: case 325: case 326: case 327:
            case 328: case 329: case 349: case 351:
            case 358: case 371: case 372: case 373:
            case 374: case 730: case 731: case 732:
            case 733: case 762: case 763: case 771:
            case 772: case 877: case 878: case 888:
            case 889: case 895: case 896:
                return true;
            default:
                return false;
        }
    }

    ccColor3B styleColor(std::string const& style) {
        if (style == "Cyberpunk") return {255, 55, 210};
        if (style == "Fantasy") return {255, 190, 75};
        if (style == "Anime") return {90, 180, 255};
        if (style == "Glow") return {80, 255, 245};
        return {90, 220, 190};
    }

    GameObject* addSafeDecoration(LevelEditorLayer* editor, int objectID, CCPoint pos,
                                  float scale, float rotation, ccColor3B color,
                                  GLubyte opacity = 210) {
        auto deco = editor->createObject(objectID, pos, true);
        if (!deco) return nullptr;

        // Generated objects are explicitly marked as decoration and passable.
        deco->m_isPassable = true;
        deco->m_isDecoration = true;
        deco->m_isDecoration2 = true;
        deco->setScale(scale);
        deco->setRotation(rotation);
        deco->setObjectColor(color);
        deco->setGlowColor(color);
        deco->setOpacity(opacity);
        return deco;
    }

    void runDecoration(LevelEditorLayer* editor) {
        if (!editor || !editor->m_objects || !editor->m_level) {
            FLAlertLayer::create("DECO LEVEL GENERATOR", "No editable level was found.", "OK")->show();
            return;
        }

        auto mod = Mod::get();
        auto style = mod->getSettingValue<std::string>("style");
        auto quality = mod->getSettingValue<std::string>("quality");
        auto color = styleColor(style);

        // Preserve the original serialized level before adding anything.
        auto original = std::string(editor->m_level->m_levelString.c_str());
        auto lastSource = mod->getSavedValue<std::string>("last-generated-source", "");
        if (!lastSource.empty() && lastSource == original) {
            FLAlertLayer::create(
                "DECO LEVEL GENERATOR",
                "This exact layout has already been decorated in this editor session. Avoid generating twice.",
                "OK"
            )->show();
            return;
        }
        if (mod->getSettingValue<bool>("backup")) {
            mod->setSavedValue<std::string>("original-level-backup", original);
            mod->setSavedValue<std::string>("original-level-name",
                std::string(editor->m_level->m_levelName.c_str()));
        }

        std::vector<DecoTarget> targets;
        float maxX = 0.f;
        auto existing = editor->m_objects->asExt<GameObject>();
        for (auto object : existing) {
            if (!object) continue;
            const int id = object->m_objectID;
            auto pos = object->getPosition();
            maxX = std::max(maxX, pos.x);

            if (id == 1 && mod->getSettingValue<bool>("blocks")) {
                targets.push_back({1, pos, object->getRotation()});
            } else if (isSpikeObject(id) && mod->getSettingValue<bool>("spikes")) {
                targets.push_back({2, pos, object->getRotation()});
            } else if (isRampObject(id) && mod->getSettingValue<bool>("ramps")) {
                targets.push_back({3, pos, object->getRotation()});
            }
        }

        const int detail = quality == "Normal" ? 1 :
                           quality == "Epic" ? 3 :
                           quality == "Legendary" ? 4 : 2;
        int generated = 0;
        for (auto const& target : targets) {
            if (target.kind == 1) {
                // Small colored center panel plus corner highlights.
                if (addSafeDecoration(editor, 207, target.position, 0.48f, 0.f, color, 185))
                    generated++;
                if (detail >= 2) {
                    if (addSafeDecoration(editor, 227,
                        {target.position.x - 9.f, target.position.y + 9.f},
                        0.55f, 0.f, color, 220)) generated++;
                }
                if (detail >= 3) {
                    if (addSafeDecoration(editor, 207,
                        {target.position.x + 8.f, target.position.y - 8.f},
                        0.22f, 0.f, {255, 255, 255}, 230)) generated++;
                }
                if (detail >= 4) {
                    if (addSafeDecoration(editor, 227,
                        {target.position.x + 10.f, target.position.y + 10.f},
                        0.35f, 90.f, {255, 255, 255}, 230)) generated++;
                }
            } else if (target.kind == 2) {
                // Decorative spike overlay; it is forced passable above.
                if (addSafeDecoration(editor, 20, target.position, 0.78f,
                    target.rotation, color, 210)) generated++;
                if (detail >= 3) {
                    if (addSafeDecoration(editor, 227,
                        {target.position.x, target.position.y - 9.f},
                        0.45f, target.rotation, {255, 255, 255}, 220)) generated++;
                }
            } else if (target.kind == 3) {
                // Shape-following highlight for slopes and ramps.
                if (addSafeDecoration(editor, 227, target.position,
                    1.0f, target.rotation, color, 210)) generated++;
                if (detail >= 3) {
                    if (addSafeDecoration(editor, 227,
                        {target.position.x + 8.f, target.position.y + 7.f},
                        0.55f, target.rotation, {255, 255, 255}, 220)) generated++;
                }
            }
        }

        // Atmospheric clouds are passable decoration and are spaced across the level.
        if (mod->getSettingValue<bool>("background") && maxX > 0.f) {
            int cloudIndex = 0;
            for (float x = 180.f; x < maxX; x += 260.f) {
                const int cloudID = cloudIndex % 3 == 0 ? 129 :
                                    cloudIndex % 3 == 1 ? 130 : 131;
                if (addSafeDecoration(editor, cloudID,
                    {x, 430.f + (cloudIndex % 2) * 90.f},
                    1.15f, 0.f, color, 90)) generated++;
                if (detail >= 3) {
                    if (addSafeDecoration(editor, 1887,
                        {x + 75.f, 330.f + (cloudIndex % 2) * 55.f},
                        0.7f, 0.f, color, 110)) generated++;
                }
                ++cloudIndex;
            }
        }

        mod->setSavedValue<std::string>("last-generated-source", original);

        auto message = fmt::format(
            "Decoration pass completed.\n\nStyle: {}\nDetail: {}\nObjects analyzed: {}\nDecorative objects added: {}\n\nGameplay objects were not moved or replaced. Check the level before saving.",
            style, quality, editor->m_objects->count(), generated
        );
        FLAlertLayer::create("DECO LEVEL GENERATOR", message, "OK")->show();
    }
}

class $modify(DecoGeneratorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("DECO LEVEL", 100, true, "goldFont.fnt", "GJ_button_01.png", 30.f, 0.6f),
            this,
            menu_selector(DecoGeneratorEditorUI::onGenerateDecoration)
        );

        auto menu = CCMenu::create();
        menu->setPosition(CCPointZero);
        button->setPosition({winSize.width - 66.f, winSize.height - 48.f});
        menu->addChild(button);
        this->addChild(menu, 100);
        return true;
    }

    void onGenerateDecoration(CCObject*) {
        runDecoration(m_editorLayer);
    }
};