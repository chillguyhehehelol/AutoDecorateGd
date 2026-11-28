
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoDecoratorEditorUI, EditorUI) {

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        if (m_deselectBtn) {
            auto label = CCLabelBMFont::create("AUTO", "bigFont.fnt");
            label->setScale(0.45f);

            auto sprite = CCSprite::createWithSpriteFrameName(
                "GJ_button_01.png"
            );

            if (sprite) {
                label->setPosition(sprite->getContentSize() / 2);
                sprite->addChild(label);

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

    void saveStyle(std::string style) {
        Mod::get()->setSavedValue<std::string>(
            "selected-style",
            style
        );

        FLAlertLayer::create(
            "AutoDecorator",
            ("Selected style: <cy>" + style + "</c>").c_str(),
            "OK"
        )->show();
    }

    void chooseLastStyles() {
        geode::createQuickPopup(
            "AutoDecorator",
            "Choose a style:",
            "Cyber",
            "Minimal",
            [this](FLAlertLayer*, bool btn2) {
                if (btn2) {
                    saveStyle("Minimal");
                } else {
                    saveStyle("Cyber");
                }
            }
        );
    }

    void chooseMoreStyles() {
        geode::createQuickPopup(
            "AutoDecorator",
            "Choose another style:",
            "Modern",
            "More",
            [this](FLAlertLayer*, bool btn2) {
                if (btn2) {
                    chooseLastStyles();
                } else {
                    saveStyle("Modern");
                }
            }
        );
    }

    void onAutoDecorator(CCObject*) {
        geode::createQuickPopup(
            "AUTO DECORATOR",
            "Choose your decoration style:",
            "Glow",
            "More",
            [this](FLAlertLayer*, bool btn2) {
                if (btn2) {
                    chooseMoreStyles();
                } else {
                    saveStyle("Glow");
                }
            }
        );
    }
};
