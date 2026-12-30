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

        auto objects = m_editorLayer->m_objects;
        auto count = objects ? objects->count() : 0;
        auto mod = Mod::get();

        auto style = mod->getSettingValue<std::string>("style");
        auto quality = mod->getSettingValue<std::string>("quality");
        auto blocks = mod->getSettingValue<bool>("blocks") ? "ON" : "OFF";
        auto spikes = mod->getSettingValue<bool>("spikes") ? "ON" : "OFF";
        auto ramps = mod->getSettingValue<bool>("ramps") ? "ON" : "OFF";
        auto background = mod->getSettingValue<bool>("background") ? "ON" : "OFF";
        auto backup = mod->getSettingValue<bool>("backup") ? "ON" : "OFF";

        auto message = fmt::format(
            "LEVEL ANALYSIS\n\nObjects detected: {}\n\nSTYLE: {}\nDETAIL: {}\n\nBlocks: {}   Spikes: {}\nRamps: {}   Background: {}\nOriginal backup: {}\n\nNo gameplay objects have been changed. The decoration engine is still under development.",
            count, style, quality, blocks, spikes, ramps, background, backup
        );
        FLAlertLayer::create("DECO LEVEL GENERATOR", message, "OK")->show();
    }
};