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

        // These are actual full-face block texture families from GD 2.2,
        // not tiny centre ornaments.  The first sprite covers the block face;
        // the next layers create a readable inset/material pattern.
        int face = 847, inset = 848, detail = 823, outline = 1197;
        if (style == "Cyberpunk") {
            face = 1170; inset = 1166; detail = 1196; outline = 1197;
        } else if (style == "Fantasy") {
            face = 870; inset = 873; detail = 277; outline = 255;
        } else if (style == "Anime") {
            face = 247; inset = 251; detail = 269; outline = 255;
        } else if (style == "Glow") {
            face = 1170; inset = 1166; detail = 281; outline = 1196;
        }

        // Full block-face material layer and inset texture are the main art,
        // deliberately scaled to the complete 30-unit block footprint.
        add(face, 0, 0, 1.00f, 0, a, 255);
        add(inset, 0, 0, .76f, 0, b, 238);
        add(detail, 0, 0, .54f, 0, a, 225);

        // A proper double frame, four corner caps and edge seams make the
        // material read as a designed tile rather than a single white icon.
        add(outline, 0, 0, .94f, 0, b, 245);
        add(1246, 0, 0, .78f, 0, a, 230); // four-sided small outline pipe
        add(1241, -9, 0, .48f, 90, b);
        add(1241, 9, 0, .48f, 90, b);
        add(1241, 0, 9, .48f, 0, b);
        add(1241, 0, -9, .48f, 0, b);

        // Four independent corner highlights and inset rivets.
        add(227, -10, 10, .34f, 0, a);
        add(227, 10, 10, .34f, 90, a);
        add(227, 10, -10, .34f, 180, a);
        add(227, -10, -10, .34f, 270, a);
        add(236, -9, 9, .12f, 0, b, 245);
        add(236, 9, 9, .12f, 0, b, 245);
        add(236, 9, -9, .12f, 0, b, 245);
        add(236, -9, -9, .12f, 0, b, 245);

        // Style-specific finishing material: glass/metal, brick, graphic
        // grid, or neon. These remain passable visual overlays.
        if (style == "Modern") {
            add(817, 0, 0, .40f, 0, b, 210);
            add(848, 0, 0, .34f, 0, a, 180);
        } else if (style == "Cyberpunk") {
            add(1162, 0, 0, .62f, 0, b, 245);
            add(1292, -10, 0, .42f, 90, a, 225);
            add(1292, 10, 0, .42f, 90, a, 225);
        } else if (style == "Fantasy") {
            add(867, 0, 0, .58f, 0, b, 235);
            add(873, 0, 0, .32f, 0, a, 210);
        } else if (style == "Anime") {
            add(254, 0, 0, .68f, 0, b, 215);
            add(148, 0, 0, .22f, 0, a, 230);
        } else {
            add(1196, 0, 0, .76f, 0, b, 235);
            add(1293, 0, 0, .38f, 0, a, 210);
        }

        if (tier >= 2) {
            // Featured: second material pass and visible panel seams.
            add(823, -5, 0, .34f, 0, b, 220);
            add(823, 5, 0, .34f, 0, a, 220);
            add(237, 0, 0, .42f, 0, b, 220);
            add(236, 0, 0, .25f, 0, a, 235);
        }
        if (tier >= 3) {
            // Epic: mechanical side caps and a central medallion.
            add(817, -9, 0, .28f, 0, b, 235);
            add(817, 9, 0, .28f, 0, b, 235);
            add(229, 0, 0, .30f, 0, a, 240);
            add(87, -10, -10, .18f, 0, b, 225);
            add(87, 10, 10, .18f, 0, b, 225);
        }
        if (tier >= 4) {
            // Legendary: luminous perimeter, extra corner plates and depth.
            add(1197, 0, 0, 1.08f, 0, a, 190);
            add(1291, -12, 0, .32f, 90, b, 235);
            add(1291, 12, 0, .32f, 90, b, 235);
            add(1291, 0, 12, .32f, 0, b, 235);
            add(1291, 0, -12, .32f, 0, b, 235);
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
