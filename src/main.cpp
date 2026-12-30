#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(DecoGeneratorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("DECO LEVEL", 100, true, "goldFont.fnt", "GJ_button_01.png", 30.f, 0.6f),
            this,
            menu_selector(DecoGeneratorEditorUI::onAnalyzeLevel)
        );

        auto menu = CCMenu::create();
        menu->setPosition(CCPointZero);
        button->setPosition({winSize.width - 66.f, winSize.height - 48.f});
        menu->addChild(button);
        this->addChild(menu, 100);
        return true;
    }

    void onAnalyzeLevel(CCObject*) {
        if (!m_editorLayer) {
            FLAlertLayer::create("Deco Level Generator", "No editor level is available.", "OK")->show();
            return;
        }

        auto objects = m_editorLayer->getAllObjects();
        auto count = objects ? objects->count() : 0;
        auto message = fmt::format(
            "Level inspection completed.\n\nObjects detected: {}\n\nYour original gameplay has not been changed.\n\nDecoration generation is being developed.",
            count
        );
        FLAlertLayer::create("DECO LEVEL GENERATOR", message, "OK")->show();
    }
};