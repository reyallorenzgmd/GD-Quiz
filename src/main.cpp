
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
            winSize.width / 2 + 195.f,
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


#include <Geode/Geode.hpp>

using namespace geode::prelude;

class GDQuizLayer : public CCLayer {
protected:
    bool init() {
        if (!CCLayer::init())
            return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Blue background
        auto background = CCSprite::create("GJ_gradientBG.png");
        if (background) {
            background->setPosition(
                {winSize.width / 2, winSize.height / 2}
            );
            background->setScaleX(
                winSize.width / background->getContentSize().width
            );
            background->setScaleY(
                winSize.height / background->getContentSize().height
            );
            this->addChild(background);
        }

        // Question panel
        auto panel = CCScale9Sprite::create(
            "square02_001.png"
        );

        panel->setContentSize({300.f, 150.f});
        panel->setPosition({
            winSize.width / 2,
            winSize.height / 2 + 35.f
        });
        this->addChild(panel);

        // Question text
        auto question = CCLabelBMFont::create(
            "Welcome to GD Quiz!",
            "bigFont.fnt"
        );

        question->setPosition({
            winSize.width / 2,
            winSize.height / 2 + 35.f
        });

        question->setScale(0.7f);
        this->addChild(question);

        // Answer buttons
        const char* answers[] = {
            "Answer A",
            "Answer B",
            "Answer C",
            "Answer D"
        };

        for (int i = 0; i < 4; i++) {
            auto sprite = ButtonSprite::create(
                answers[i],
                "bigFont.fnt",
                "GJ_button_04.png",
                0.7f
            );

            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(GDQuizLayer::onAnswer)
            );

            auto menu = CCMenu::create();
            menu->addChild(button);

            float x = (i % 2 == 0) ? -85.f : 85.f;
            float y = (i < 2) ? 0.f : -55.f;

            menu->setPosition({
                winSize.width / 2 + x,
                winSize.height / 2 - 75.f + y
            });

            this->addChild(menu);
        }

        return true;
    }

    void onAnswer(CCObject*) {
        FLAlertLayer::create(
            "GD-Quiz",
            "Answer button clicked!",
            "OK"
        )->show();
    }

public:
    static GDQuizLayer* create() {
        auto ret = new GDQuizLayer();

        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }

        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};
