#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class AnimateSide {
    static CCMenu* getOrCreateMenu(CCNode* parent, CCNode* bottomMenu) {
        if (!parent || !bottomMenu) return nullptr;

        // Keep Geode's own side-menu untouched: it is an extension point for other mods.
        if (auto existing = parent->getChildByID("animated-side-menu"_spr)) {
            return static_cast<CCMenu*>(existing);
        }

        auto sideMenu = CCMenu::create();
        if (!sideMenu) return nullptr;

        sideMenu->setID("animated-side-menu"_spr);
        sideMenu->setContentSize({39.124f, 212.f});
        sideMenu->setLayout(ColumnLayout::create()->setGap(10.f));

        // Move only known vanilla buttons. Anything another mod added to bottom-menu
        // stays there, and buttons added to Geode's side-menu are never touched.
        constexpr const char* vanillaButtonIDs[] = {
            "achievements-button",
            "settings-button",
            "stats-button",
            "newgrounds-button"
        };

        for (auto id : vanillaButtonIDs) {
            if (auto button = bottomMenu->getChildByID(id)) {
                Ref<CCNode> retainedButton = button;
                button->removeFromParent();
                sideMenu->addChild(button);
            }
        }

        if (sideMenu->getChildrenCount() == 0) {
            return nullptr;
        }

        sideMenu->setPosition({-99.f, 0.f});
        parent->addChild(sideMenu, bottomMenu->getZOrder() + 1);

        // Re-layout the remaining children without changing their parent or identity.
        bottomMenu->updateLayout();
        sideMenu->updateLayout();
        return sideMenu;
    }

public:
    static CCMenu* animate(
        CCNode* parent,
        const CCSize& winSize,
        int64_t speed,
        const std::string& slideType,
        bool btnRepos,
        bool reDashSupport,
        bool isFromHide
    ) {
        if (!parent || btnRepos || reDashSupport) return nullptr;

        auto bottomMenu = parent->getChildByID("bottom-menu");
        if (!bottomMenu) return nullptr;

        auto sideMenu = getOrCreateMenu(parent, bottomMenu);
        if (!sideMenu) return nullptr;

        float sideY = winSize.height / 3.f;
        if (sideMenu->getPositionY() == 0.f) sideMenu->setPositionY(sideY);

        float speedDiff = isFromHide ? 0.f : 0.5f;
        auto move = CCMoveTo::create(
            speed + speedDiff,
            CCPoint{25.f, sideY}
        );

        CCActionInterval* action = nullptr;
        if (slideType == "Exponential Out") {
            action = CCEaseExponentialOut::create(move);
        }
        else if (slideType == "Bounce Out") {
            action = CCEaseBounceOut::create(move);
        }
        else {
            action = CCEaseBackOut::create(move);
        }

        sideMenu->stopActionByTag(0x4D4D50);
        action->setTag(0x4D4D50);
        sideMenu->runAction(action);
        return sideMenu;
    }

    static void hide(
        CCNode* parent,
        int64_t speed,
        bool btnRepos,
        bool reDashSupport
    ) {
        if (!parent || btnRepos || reDashSupport) return;

        auto sideMenu = parent->getChildByID("animated-side-menu"_spr);
        if (!sideMenu) return;

        auto move = CCMoveTo::create(
            speed,
            CCPoint{-100.f, sideMenu->getPositionY()}
        );
        auto action = CCEaseBackIn::create(move);

        sideMenu->stopActionByTag(0x4D4D50);
        action->setTag(0x4D4D50);
        sideMenu->runAction(action);
    }
};
