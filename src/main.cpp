
#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(MiniArcadePauseLayer, PauseLayer) {
    bool init(bool p0) {
        if (!PauseLayer::init(p0)) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Create the Mini Arcade button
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
            menu_selector(MiniArcadePauseLayer::onMiniArcade)
        );

        // Create a menu to hold the button
        auto menu = CCMenu::create();
        menu->addChild(button);
        menu->setPosition({0, 0});

        // Temporary position beside the pause-menu title area
        button->setPosition({
            winSize.width / 2 + 90,
            winSize.height - 35
        });

        this->addChild(menu, 100);

        return true;
    }

    void onMiniArcade(CCObject*) {
        FLAlertLayer::create(
            "Geometry Dash Quiz!",
            "Welcome to the GD Quiz area! The quiz will start soon.",
            "GOOD LUCK"
        )->show();
    }
};

