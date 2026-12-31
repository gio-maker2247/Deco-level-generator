#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>
#include <vector>
#include <string>

using namespace geode::prelude;

namespace {
    struct Target { int kind; CCPoint pos; float rotation; };

    // Vanilla object IDs checked against the Geometry Dash object catalogue.
    // These are decoration sprites / visual block families, not custom IDs.
    bool isSpike(int id) {
        switch (id) {
            case 8: case 39: case 144: case 145: case 177: case 178: case 179:
            case 191: case 198: case 199: case 392: case 393: case 458: case 459:
                return true;
            default: return false;
        }
    }

    bool isRamp(int id) {
        switch (id) {
            case 289: case 291: case 294: case 295: case 296: case 297:
            case 305: case 307: case 324: case 325: case 326: case 327:
            case 328: case 329: case 349: case 351: case 358:
            case 371: case 372: case 373: case 374:
                return true;
            default: return false;
        }
    }

    bool isBlock(int id) {
        // Explicit common solid block families. Excludes portals, hazards,
        // triggers, clouds, gears and decorative-only object families.
        static const std::vector<int> ids = {
            1,2,3,4,5,6,7,40,62,63,64,65,66,68,69,70,71,72,73,74,75,
            76,77,78,80,81,82,83,90,91,92,93,94,95,96,
            116,117,118,119,120,121,122,143,
            160,161,162,163,164,165,166,167,168,169,
            170,171,172,173,174,175,176,192,193,194,195,196,197,
            207,208,209,210,211,212,213,215,219,220,
            247,248,249,250,251,252,253,
            255,256,257,258,259,260,261,263,264,265,266,267,268,
            269,270,271,272,273,274,275,277,278,279,280,281,282
        };
        return std::find(ids.begin(), ids.end(), id) != ids.end();
    }

    ccColor3B primary(std::string const& s) {
        if (s == "Cyberpunk") return {255, 55, 210};
        if (s == "Fantasy") return {255, 185, 65};
        if (s == "Anime") return {80, 175, 255};
        if (s == "Glow") return {65, 245, 225};
        return {90, 225, 175};
    }
    ccColor3B secondary(std::string const& s) {
        if (s == "Cyberpunk") return {65, 235, 255};
        if (s == "Fantasy") return {255, 235, 155};
        if (s == "Anime") return {255, 115, 190};
        if (s == "Glow") return {235, 255, 255};
        return {220, 255, 240};
    }

    GameObject* put(LevelEditorLayer* editor, int id, CCPoint p, float scale,
                    float rotation, ccColor3B color, GLubyte alpha = 230) {
        auto obj = editor->createObject(id, p, true);
        if (!obj) return nullptr;
        obj->m_isPassable = true;
        obj->m_isDecoration = true;
        obj->m_isDecoration2 = true;
        obj->setScale(scale);
        obj->setRotation(rotation);
        obj->setObjectColor(color);
        obj->setGlowColor(color);
        obj->setOpacity(alpha);
        return obj;
    }

    void blockArtwork(LevelEditorLayer* e, Target const& t, ccColor3B a,
                      ccColor3B b, std::string const& style, int tier, int& made) {
        auto add = [&](int id, float x, float y, float sc, float r,
                       ccColor3B color, GLubyte alpha = 235) {
            if (put(e, id, {t.pos.x+x, t.pos.y+y}, sc, t.rotation+r, color, alpha)) ++made;
        };

        // Build the face from actual decorated, coloured GD block families.
        // Do not use the pale/white generic filler sprites from the previous
        // pass: every large surface piece below is a real themed block tile.
        int base = 247, panel = 251, trim = 269;
        if (style == "Cyberpunk") {
            base = 269; panel = 270; trim = 271;
        } else if (style == "Fantasy") {
            base = 255; panel = 256; trim = 257;
        } else if (style == "Anime") {
            base = 277; panel = 278; trim = 279;
        } else if (style == "Glow") {
            base = 263; panel = 264; trim = 265;
        }

        // Coloured block tile as the main face, then a smaller, different
        // decorated block as an inset. This makes the inserted pieces read
        // as decorated blocks, not white squares or empty placeholder panels.
        add(base, 0, 0, 1.00f, 0, a, 255);
        add(panel, 0, 0, .72f, 0, b, 250);
        add(trim, 0, 0, .46f, 0, a, 245);

        // Dark/bright frame details are also coloured game decorations.
        add(240, 0, 0, .92f, 0, b, 245);
        add(237, 0, 0, .66f, 0, a, 230);
        add(241, -10, 0, .42f, 90, b);
        add(241, 10, 0, .42f, 90, b);
        add(241, 0, 10, .42f, 0, b);
        add(241, 0, -10, .42f, 0, b);

        // Coloured corner plates and rivets.
        add(227, -10, 10, .30f, 0, a);
        add(227, 10, 10, .30f, 90, a);
        add(227, 10, -10, .30f, 180, a);
        add(227, -10, -10, .30f, 270, a);
        add(236, -9, 9, .11f, 0, b, 245);
        add(236, 9, 9, .11f, 0, b, 245);
        add(236, 9, -9, .11f, 0, b, 245);
        add(236, -9, -9, .11f, 0, b, 245);

        // Distinct centre motif for each theme, using coloured original
        // block/deco families rather than plain white filler objects.
        if (style == "Modern") {
            add(248, 0, 0, .38f, 0, b, 235);
            add(249, 0, 0, .22f, 0, a, 235);
        } else if (style == "Cyberpunk") {
            add(272, 0, 0, .42f, 0, b, 245);
            add(273, -9, 0, .30f, 90, a, 235);
            add(273, 9, 0, .30f, 90, a, 235);
        } else if (style == "Fantasy") {
            add(258, 0, 0, .42f, 0, b, 245);
            add(259, 0, 0, .25f, 0, a, 235);
        } else if (style == "Anime") {
            add(280, 0, 0, .42f, 0, b, 245);
            add(281, 0, 0, .24f, 0, a, 235);
        } else {
            add(266, 0, 0, .42f, 0, b, 245);
            add(267, 0, 0, .24f, 0, a, 235);
        }

        if (tier >= 2) {
            // Featured: layered coloured tile strips and a second emblem.
            add(panel, -6, 0, .30f, 0, b, 235);
            add(panel, 6, 0, .30f, 0, a, 235);
            add(229, 0, 0, .26f, 0, a, 240);
            add(236, 0, 0, .20f, 0, b, 245);
        }
        if (tier >= 3) {
            // Epic: extra side plates and detailed corners.
            add(248, -10, 0, .24f, 0, b, 245);
            add(248, 10, 0, .24f, 0, b, 245);
            add(85, -10, -10, .16f, 0, a, 235);
            add(87, 10, 10, .16f, 0, b, 235);
        }
        if (tier >= 4) {
            // Legendary: a second coloured perimeter and four luminous caps.
            add(240, 0, 0, 1.08f, 0, a, 210);
            add(227, -12, 12, .38f, 0, b, 245);
            add(227, 12, 12, .38f, 90, b, 245);
            add(227, 12, -12, .38f, 180, b, 245);
            add(227, -12, -12, .38f, 270, b, 245);
            add(236, 0, 0, .15f, 0, b, 245);
        }
    }

    void spikeArtwork(LevelEditorLayer* e, Target const& t, ccColor3B a,
                      ccColor3B b, int tier, int& made) {
        auto add = [&](int id, float x, float y, float sc, float rot, ccColor3B c) {
            if (put(e, id, {t.pos.x+x, t.pos.y+y}, sc, t.rotation+rot, c, 235)) ++made;
        };
        add(216, 0, 0, .86f, 0, a);             // vanilla colored spike overlay
        add(227, -5, 5, .42f, 0, b);
        add(227, 5, 5, .42f, 90, b);
        if (tier >= 2) {
            add(18, 0, -4, .45f, 0, b);         // decorative spike cluster
            add(51, 0, 8, .20f, 0, b);
        }
        if (tier >= 3) {
            add(151, -7, -3, .25f, -12, a);
            add(153, 7, -3, .25f, 12, b);
        }
        if (tier >= 4) add(236, 0, 3, .28f, 0, b);
    }

    void rampArtwork(LevelEditorLayer* e, Target const& t, ccColor3B a,
                     ccColor3B b, int tier, int& made) {
        auto add = [&](int id, float x, float y, float sc, float rot, ccColor3B c) {
            if (put(e, id, {t.pos.x+x, t.pos.y+y}, sc, t.rotation+rot, c, 230)) ++made;
        };
        // Follow the diagonal slope with a row of original highlight sprites.
        int pieces = tier >= 3 ? 5 : 3;
        for (int i=0; i<pieces; ++i) {
            float d = -13.f + i * (26.f / (pieces-1));
            add(227, d, d*.72f, .52f, 0, (i%2) ? b : a);
        }
        add(229, 0, 0, .42f, 0, b);
        if (tier >= 2) {
            add(157, 0, 0, .38f, 0, a);
            add(228, -8, 6, .38f, 0, b);
        }
        if (tier >= 4) add(87, 8, -5, .25f, 0, b);
    }

    void generate(LevelEditorLayer* editor) {
        if (!editor || !editor->m_objects || !editor->m_level) {
            FLAlertLayer::create("DECO LEVEL GENERATOR", "No editable level found.", "OK")->show();
            return;
        }
        auto mod = Mod::get();
        auto style = mod->getSettingValue<std::string>("style");
        auto quality = mod->getSettingValue<std::string>("quality");
        auto a = primary(style), b = secondary(style);
        auto original = std::string(editor->m_level->m_levelString.c_str());

        if (mod->getSavedValue<std::string>("last-source", "") == original) {
            FLAlertLayer::create("DECO LEVEL GENERATOR",
                "This unchanged layout was already decorated. Avoid generating it twice.", "OK")->show();
            return;
        }
        if (mod->getSettingValue<bool>("backup")) {
            mod->setSavedValue<std::string>("original-backup", original);
            mod->setSavedValue<std::string>("original-name",
                std::string(editor->m_level->m_levelName.c_str()));
        }

        int tier = quality == "Normal" ? 1 : quality == "Epic" ? 3 :
                   quality == "Legendary" ? 4 : 2;
        std::vector<Target> targets;
        float maxX = 0.f, minY = 0.f, maxY = 0.f;
        auto objects = editor->m_objects->asExt<GameObject>();
        for (auto obj : objects) {
            if (!obj) continue;
            int id = obj->m_objectID;
            auto p = obj->getPosition();
            maxX = std::max(maxX, p.x);
            minY = std::min(minY, p.y);
            maxY = std::max(maxY, p.y);
            if (mod->getSettingValue<bool>("blocks") && isBlock(id))
                targets.push_back({1,p,obj->getRotation()});
            else if (mod->getSettingValue<bool>("spikes") && isSpike(id))
                targets.push_back({2,p,obj->getRotation()});
            else if (mod->getSettingValue<bool>("ramps") && isRamp(id))
                targets.push_back({3,p,obj->getRotation()});
        }

        int made=0, nb=0, ns=0, nr=0;
        for (auto const& t : targets) {
            if (t.kind==1) { blockArtwork(editor,t,a,b,style,tier,made); ++nb; }
            if (t.kind==2) { spikeArtwork(editor,t,a,b,tier,made); ++ns; }
            if (t.kind==3) { rampArtwork(editor,t,a,b,tier,made); ++nr; }
        }

        int sections=0;
        if (mod->getSettingValue<bool>("background") && maxX>0.f) {
            float bottom=std::min(minY-150.f, 30.f);
            float top=std::max(maxY+190.f, 390.f);
            float height=top-bottom;
            for (float x=100.f; x<maxX+250.f; x+=190.f,++sections) {
                float y=bottom+height*(.25f+.13f*(sections%4));
                auto add=[&](int id,float dx,float dy,float sc,float rot,ccColor3B c,GLubyte op) {
                    if (put(editor,id,{x+dx,y+dy},sc,rot,c,op)) ++made;
                };
                add(129,0,0,1.35f,0,a,105);
                add(130,92,95,.95f,0,b,90);
                add(131,-55,-80,.88f,0,a,95);
                add(85,55,35,.72f,0,b,175);
                add(86,-65,65,.48f,0,a,160);
                add(41,20,115,.78f,0,b,170);
                add(229,0,-115,.60f,0,a,125);
                if (tier>=2) {
                    add(48,110,-35,.82f,0,b,100);
                    add(87,-95,120,.38f,0,b,190);
                    add(54,35,155,.32f,0,a,200);
                }
                if (tier>=3) {
                    add(222,125,70,.70f,0,a,100);
                    add(236,-115,-15,.38f,0,b,150);
                    add(157,0,45,.60f,0,b,110);
                }
                if (tier>=4) {
                    add(394,70,-75,.42f,0,b,180);
                    add(405,-35,175,.35f,0,a,190);
                }
            }
        }

        mod->setSavedValue<std::string>("last-source", original);
        auto report=fmt::format(
            "Style: {}\nDetail: {}\nBlocks: {}\nSpikes: {}\nRamps: {}\nBackground sections: {}\nOriginal GD visual objects added: {}\n\nAll generated objects are passable. Test on a duplicate level first.",
            style,quality,nb,ns,nr,sections,made);
        FLAlertLayer::create("DECO LEVEL GENERATOR",report,"OK")->show();
    }
}

class $modify(DecoGeneratorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;
        auto size=CCDirector::sharedDirector()->getWinSize();
        auto button=CCMenuItemSpriteExtra::create(
            ButtonSprite::create("DECO LEVEL",100,true,"goldFont.fnt","GJ_button_01.png",30.f,.6f),
            this,menu_selector(DecoGeneratorEditorUI::onGenerate));
        auto menu=CCMenu::create();
        menu->setPosition(CCPointZero);
        button->setPosition({size.width-66.f,size.height-48.f});
        menu->addChild(button);
        this->addChild(menu,100);
        return true;
    }
    void onGenerate(CCObject*) { generate(m_editorLayer); }
};
