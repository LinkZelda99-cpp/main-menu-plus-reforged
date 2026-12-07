#pragma once
#include <Geode/Geode.hpp>
#include "AnimationUtils.hpp"

using namespace geode::prelude;

class AnimateSide {
    static float getMenuHeight(CCMenu* menu) {
        if (!menu) return 50.f;

        float height = 0.f;
        size_t visibleChildren = 0;

        for (auto child : menu->getChildrenExt()) {
            if (!child->isVisible()) continue;

            height += child->getContentSize().height * child->getScaleY();
            ++visibleChildren;
        }

        if (visibleChildren > 1) {
            height += 10.f * static_cast<float>(visibleChildren - 1);
        }

        return height < 50.f ? 50.f : height;
    }

public:
    // Re-layout the existing bottom menu in place. Keeping every child under its
    // original parent preserves other mods' getChildByID lookups and callbacks.
    static void updateLayout(CCMenu* menu) {
        if (!menu) return;

        menu->setContentSize({50.f, getMenuHeight(menu)});
        menu->updateLayout();
    }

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

        auto bottomMenu = typeinfo_cast<CCMenu*>(parent->getChildByID("bottom-menu"));
        if (!bottomMenu) return nullptr;

        bottomMenu->setLayout(ColumnLayout::create()->setGap(10.f));
        updateLayout(bottomMenu);

        float targetY = winSize.height / 3.f;
        if (!isFromHide) {
            bottomMenu->setPosition({-100.f, targetY});
        }

        float speedDiff = isFromHide ? 0.f : 0.5f;
        auto move = CCMoveTo::create(
            speed + speedDiff,
            CCPoint{25.f, targetY}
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

        runMMPAnimation(bottomMenu, action);
        return bottomMenu;
    }

    static void hide(
        CCNode* parent,
        int64_t speed,
        bool btnRepos,
        bool reDashSupport
    ) {
        if (!parent || btnRepos || reDashSupport) return;

        auto bottomMenu = parent->getChildByID("bottom-menu");
        if (!bottomMenu) return;

        auto move = CCMoveTo::create(
            speed,
            CCPoint{-100.f, bottomMenu->getPositionY()}
        );
        auto action = CCEaseBackIn::create(move);
        runMMPAnimation(bottomMenu, action);
    }
};
