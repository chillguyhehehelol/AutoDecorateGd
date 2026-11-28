
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoDecoratorEditorUI, EditorUI) {

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        if (m_deselectBtn) {
            auto sprite = CCSprite::createWithSpriteFrameName(
                "GJ_button_01.png"
            );

            if (sprite) {
                auto label = CCLabelBMFont::create(
                    "AUTO",
                    "bigFont.fnt"
                );

                label->setScale(0.45f);
                sprite->addChild(label);
                label->setPosition(
                    sprite->getContentSize() / 2
                );

                auto button = CCMenuItemSpriteExtra::create(
                    sprite,
                    this,
                    menu_selector(AutoDecoratorEditorUI::onAutoDecorator)
                );

                auto menu = m_deselectBtn->getParent();

                menu->addChild(button);
                button->setPosition(
                    m_deselectBtn->getPosition() + ccp(0, -45)
                );
                button->setID("auto-decorator-button"_spr);
            }
        }

        return true;
    }

    void onAutoDecorator(CCObject*) {
        FLAlertLayer::create(
            "AutoDecorator",
            "Welcome! Decoration styles are coming soon.",
            "OK"
        )->show();
    }
};
