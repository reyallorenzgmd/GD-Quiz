
#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(GDQuizPauseLayer, PauseLayer) {

    void customSetup() {
        // Create the original pause menu first
        PauseLayer::customSetup();

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Create the Quiz button
        auto sprite = ButtonSprite::create(
            "Quiz",
            "bigFont.fnt",
            "GJ_button_01.png",
            0.6f
        );

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(GDQuizPauseLayer::onGDQuiz)
        );

        // Create a separate menu for our button
        auto menu = CCMenu::create();
        menu->addChild(button);

        menu->setPosition({
            winSize.width / 2 + 115.f,
            winSize.height - 35.f
        });

        this->addChild(menu, 100);
    }

    void onGDQuiz(CCObject*) {
        FLAlertLayer::create(
            "GD-Quiz",
            "Welcome to GD Quiz! The quiz will start soon.",
            "LET'S GO!"
        )->show();
    }
};
