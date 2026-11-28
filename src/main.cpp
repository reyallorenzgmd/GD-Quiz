
#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(GDQuizPauseLayer, PauseLayer) {
    bool init(bool p0) {
        if (!PauseLayer::init(p0)) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto buttonSprite = ButtonSprite::create(
            "QUIZ",
            45,
            true,
            "goldFont.fnt",
            "GJ_button_01.png",
            20.0f,
            0.7f
        );

        auto button = CCMenuItemSpriteExtra::create(
            buttonSprite,
            this,
            menu_selector(GDQuizPauseLayer::onGDQuiz)
        );

        auto menu = CCMenu::create();
        menu->addChild(button);
        menu->setPosition({0, 0});

        button->setPosition({
            winSize.width / 2 + 90,
            winSize.height - 35
        });

        this->addChild(menu, 100);

        return true;
    }

    void onGDQuiz(CCObject*) {
        FLAlertLayer::create(
            "GD Quiz",
            "Welcome to GD Quiz! The quiz will start soon.",
            "LET'S GO"
        )->show();
    }
};
