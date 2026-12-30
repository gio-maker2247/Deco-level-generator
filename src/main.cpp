#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>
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

    // The basic solid block families used by the editor. Keep hazards and
    // decoration IDs out of this list so they are not treated as block faces.
    bool isBlockObject(int id) {
        static const std::vector<int> ids = {
            1,2,3,4,5,6,7,
            9,10,11,12,13,14,15,16,17,18,19,
            21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,
            40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,
            58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,
            76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,
            94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,
            109,110,111,112,113,114,115,116,117,118,119,120
        };
        return std::find(ids.begin(), ids.end(), id) != ids.end();
    }

    ccColor3B styleColor(std::string const& style) {
        if (style == "Cyberpunk") return {255, 55, 210};
        if (style == "Fantasy") return {255, 190, 75};
        if (style == "Anime") return {90, 180, 255};
        if (style == "Glow") return {80, 255, 245};
        return {90, 220, 190};
    }

    ccColor3B accentColor(std::string const& style) {
        if (style == "Cyberpunk") return {80, 245, 255};
        if (style == "Fantasy") return {255, 235, 160};
        if (style == "Anime") return {255, 120, 190};
        if (style == "Glow") return {235, 255, 255};
        return {235, 255, 245};
    }

    GameObject* addSafeDecoration(LevelEditorLayer* editor, int objectID, CCPoint pos,
                                  float scale, float rotation, ccColor3B color,
                                  GLubyte opacity = 210) {
        auto deco = editor->createObject(objectID, pos, true);
        if (!deco) return nullptr;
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

    void decorateBlock(LevelEditorLayer* editor, DecoTarget const& t,
                       ccColor3B main, ccColor3B accent, int detail, int& count) {
        // A visible layered face: inset plate, four corner marks and a bright
        // diagonal highlight. Every generated part is passable.
        auto add = [&](int id, float dx, float dy, float scale, float rot,
                       ccColor3B color, GLubyte alpha) {
            if (addSafeDecoration(editor, id,
                {t.position.x + dx, t.position.y + dy}, scale, rot, color, alpha)) ++count;
        };

        add(207, 0.f, 0.f, 0.62f, t.rotation, main, 220);
        add(227, -10.f, 10.f, 0.42f, t.rotation, accent, 245);
        add(227, 10.f, 10.f, 0.42f, t.rotation + 90.f, accent, 245);
        add(227, -10.f, -10.f, 0.42f, t.rotation + 270.f, accent, 245);
        add(227, 10.f, -10.f, 0.42f, t.rotation + 180.f, accent, 245);

        if (detail >= 2) {
            add(207, 0.f, 0.f, 0.22f, t.rotation, accent, 255);
            add(227, 0.f, 12.f, 0.30f, t.rotation, accent, 235);
            add(227, 0.f, -12.f, 0.30f, t.rotation + 180.f, accent, 235);
        }
        if (detail >= 3) {
            add(207, -7.f, 0.f, 0.18f, t.rotation, accent, 245);
            add(207, 7.f, 0.f, 0.18f, t.rotation, accent, 245);
            add(227, -12.f, 0.f, 0.24f, t.rotation + 270.f, accent, 245);
            add(227, 12.f, 0.f, 0.24f, t.rotation + 90.f, accent, 245);
        }
        if (detail >= 4) {
            add(1887, 0.f, 0.f, 0.32f, 0.f, accent, 180);
            add(227, -8.f, 8.f, 0.22f, t.rotation + 45.f, {255,255,255}, 255);
            add(227, 8.f, -8.f, 0.22f, t.rotation + 225.f, {255,255,255}, 255);
        }
    }

    void decorateSpike(LevelEditorLayer* editor, DecoTarget const& t,
                       ccColor3B main, ccColor3B accent, int detail, int& count) {
        if (addSafeDecoration(editor, 20, t.position, 0.88f, t.rotation, main, 235)) ++count;
        if (addSafeDecoration(editor, 227,
            {t.position.x, t.position.y + 7.f}, 0.48f, t.rotation, accent, 245)) ++count;
        if (detail >= 3) {
            if (addSafeDecoration(editor, 227,
                {t.position.x - 6.f, t.position.y - 5.f}, 0.30f, t.rotation - 18.f,
                accent, 230)) ++count;
            if (addSafeDecoration(editor, 227,
                {t.position.x + 6.f, t.position.y - 5.f}, 0.30f, t.rotation + 18.f,
                accent, 230)) ++count;
        }
    }

    void decorateRamp(LevelEditorLayer* editor, DecoTarget const& t,
                      ccColor3B main, ccColor3B accent, int detail, int& count) {
        for (int i = 0; i < (detail >= 3 ? 4 : 2); ++i) {
            float offset = -10.f + static_cast<float>(i) * 7.f;
            if (addSafeDecoration(editor, 227,
                {t.position.x + offset, t.position.y + offset * 0.45f},
                0.62f, t.rotation, i % 2 ? accent : main, 235)) ++count;
        }
        if (detail >= 2) {
            if (addSafeDecoration(editor, 207, t.position, 0.28f,
                t.rotation, accent, 210)) ++count;
        }
    }

    void runDecoration(LevelEditorLayer* editor) {
        if (!editor || !editor->m_objects || !editor->m_level) {
            FLAlertLayer::create("DECO LEVEL GENERATOR", "No editable level was found.", "OK")->show();
            return;
        }

        auto mod = Mod::get();
        auto style = mod->getSettingValue<std::string>("style");
        auto quality = mod->getSettingValue<std::string>("quality");
        auto main = styleColor(style);
        auto accent = accentColor(style);

        auto original = std::string(editor->m_level->m_levelString.c_str());
        auto lastSource = mod->getSavedValue<std::string>("last-generated-source", "");
        if (!lastSource.empty() && lastSource == original) {
            FLAlertLayer::create("DECO LEVEL GENERATOR",
                "This exact layout has already been decorated. Do not generate it twice.",
                "OK")->show();
            return;
        }
        if (mod->getSettingValue<bool>("backup")) {
            mod->setSavedValue<std::string>("original-level-backup", original);
            mod->setSavedValue<std::string>("original-level-name",
                std::string(editor->m_level->m_levelName.c_str()));
        }

        std::vector<DecoTarget> targets;
        float maxX = 0.f;
        float minY = 0.f;
        float maxY = 0.f;
        auto existing = editor->m_objects->asExt<GameObject>();
        for (auto object : existing) {
            if (!object) continue;
            const int id = object->m_objectID;
            auto pos = object->getPosition();
            maxX = std::max(maxX, pos.x);
            minY = std::min(minY, pos.y);
            maxY = std::max(maxY, pos.y);

            if (isBlockObject(id) && mod->getSettingValue<bool>("blocks")) {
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
        int blocksDone = 0, spikesDone = 0, rampsDone = 0;
        for (auto const& target : targets) {
            if (target.kind == 1) {
                decorateBlock(editor, target, main, accent, detail, generated);
                ++blocksDone;
            } else if (target.kind == 2) {
                decorateSpike(editor, target, main, accent, detail, generated);
                ++spikesDone;
            } else if (target.kind == 3) {
                decorateRamp(editor, target, main, accent, detail, generated);
                ++rampsDone;
            }
        }

        // Fill the level's actual vertical space with a repeating layered
        // backdrop, rather than placing a couple of clouds at a fixed height.
        int backdrop = 0;
        if (mod->getSettingValue<bool>("background") && maxX > 0.f) {
            float low = std::min(minY - 120.f, 80.f);
            float high = std::max(maxY + 180.f, 420.f);
            float span = std::max(240.f, high - low);
            for (float x = 120.f; x < maxX + 240.f; x += 150.f) {
                int column = backdrop++;
                float y = low + span * (0.25f + 0.12f * (column % 4));
                if (addSafeDecoration(editor, 129 + (column % 3),
                    {x, y}, 1.25f, 0.f, main, 95)) ++generated;
                if (addSafeDecoration(editor, 227,
                    {x + 42.f, y - 58.f}, 0.75f, -25.f, accent, 90)) ++generated;
                if (detail >= 2) {
                    if (addSafeDecoration(editor, 130 + (column % 2),
                        {x + 65.f, y + 105.f}, 0.92f, 0.f, accent, 75)) ++generated;
                    if (addSafeDecoration(editor, 1887,
                        {x + 95.f, y - 100.f}, 0.48f, 0.f, accent, 115)) ++generated;
                }
                if (detail >= 3) {
                    if (addSafeDecoration(editor, 227,
                        {x + 95.f, y + 35.f}, 0.58f, 45.f, main, 105)) ++generated;
                    if (addSafeDecoration(editor, 1887,
                        {x + 18.f, y + 150.f}, 0.35f, 0.f, accent, 95)) ++generated;
                }
            }
        }

        mod->setSavedValue<std::string>("last-generated-source", original);
        auto message = fmt::format(
            "Decoration pass completed.\n\nStyle: {}\nDetail: {}\nBlocks decorated: {}\nSpikes decorated: {}\nRamps decorated: {}\nBackground sections: {}\nDecorative objects added: {}\n\nGameplay objects were not moved or replaced. Test on a copy before saving.",
            style, quality, blocksDone, spikesDone, rampsDone, backdrop, generated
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
