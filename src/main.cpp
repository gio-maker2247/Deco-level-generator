#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

namespace {
    constexpr char const* kButtonID = "deco-level-generator-button";

    class DecoGeneratorPopup final : public FLAlertLayer {
    protected:
        bool init(LevelEditorLayer* editor) {
            if (!FLAlertLayer::init(360.f)) return false;

            auto winSize = CCDirector::sharedDirector()->getWinSize();
            auto title = CCLabelBMFont::create("DECO LEVEL GENERATOR", "bigFont.fnt");
            title->setPosition({winSize.width / 2.f, winSize.height / 2.f + 62.f});
            title->setScale(0.55f);
            this->addChild(title);

            auto info = CCLabelBMFont::create(
                "Layout analyzer ready. Your gameplay is not modified.",
                "goldFont.fnt"
            );
            info->setPosition({winSize.width / 2.f, winSize.height / 2.f + 22.f});
            info->setScale(0.36f);
            info->setAlignment(kCCTextAlignmentCenter);
            this->addChild(info);

            auto status = CCLabelBMFont::create(
                "DECORATION ENGINE: IN DEVELOPMENT",
                "bigFont.fnt"
            );
            status->setPosition({winSize.width / 2.f, winSize.height / 2.f - 18.f});
            status->setScale(0.34f);
            status->setColor({255, 190, 80});
            this->addChild(status);

            auto close = CCMenuItemSpriteExtra::create(
                ButtonSprite::create("CLOSE"),
                this,
                menu_selector(DecoGeneratorPopup::onClose)
            );
            auto menu = CCMenu::create();
            menu->addChild(close);
            menu->setPosition({winSize.width / 2.f, winSize.height / 2.f - 72.f});
            this->addChild(menu);
            return true;
        }

        void onClose(CCObject*) {
            this->keyBackClicked();
        }

    public:
        static DecoGeneratorPopup* create(LevelEditorLayer* editor) {
            auto ret = new DecoGeneratorPopup();
            if (ret && ret->init(editor)) {
                ret->autorelease();
                return ret;
            }
            CC_SAFE_DELETE(ret);
            return nullptr;
        }
    };
}

class $modify(DecoGeneratorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;

        auto menu = this->getChildByID("top-left-menu");
        if (!menu) menu = this->getChildByID("left-side-menu");
        if (!menu) {
            log::warn("Deco Level Generator: editor menu anchor not found; no button added.");
            return true;
        }

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("DECO", 48, true, "goldFont.fnt", "GJ_button_01.png", 30.f, 0.6f),
            this,
            menu_selector(DecoGeneratorEditorUI::onOpenGenerator)
        );
        button->setID(kButtonID);
        menu->addChild(button);
        menu->updateLayout();
        return true;
    }

    void onOpenGenerator(CCObject*) {
        auto popup = DecoGeneratorPopup::create(m_editorLayer);
        if (popup) popup->show();
    }
};