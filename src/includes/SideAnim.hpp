#pragma once
#include <Geode/Geode.hpp>
#include <Geode/utils/cocos.hpp>
#include <raydeeux.pages_api/PageMenu.h>
#include "AnimationUtils.hpp"

using namespace geode::prelude;

class AnimateSide : public CCNode {
protected:
    bool init(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool btnRepos, bool reDashSupport, bool isFromHide) {
        if (!CCNode::init()) return false;
        if (!parent || reDashSupport || btnRepos) return false;

        auto bottomMenu = parent->getChildByID("bottom-menu");
        auto sideNode = parent->getChildByID("side-menu");
        if (!bottomMenu || !sideNode) {
            log::warn("MMP side layout unavailable: bottom-menu={}, side-menu={}", bottomMenu != nullptr, sideNode != nullptr);
            return false;
        }

        auto sideMenuNode = typeinfo_cast<CCMenu*>(sideNode);
        if (!sideMenuNode) {
            log::warn("MMP side layout unavailable: side-menu is not a CCMenu");
            return false;
        }
        auto sideMenu = static_cast<PageMenu*>(sideMenuNode);

        // Move every direct child, including buttons contributed by other mods.
        // Keep bottom-menu itself in MenuLayer so other mods can still resolve its ID.
        auto children = bottomMenu->getChildrenExt();
        for (auto child : children) {
            child->retain();
            child->removeFromParentAndCleanup(false);
            sideMenu->addChild(child);
            child->release();
        }

        sideMenu->setContentSize({
            mmpScaleX(winSize, 39.124f),
            mmpScaleY(winSize, 212.f)
        });

        const float startX = -sideMenu->getScaledContentSize().width;
        const float targetX = mmpScaleX(winSize, 25.f);
        const float targetY = winSize.height / 2.f;
        const float speedDiff = isFromHide ? 0.f : 0.5f;

        sideMenu->setVisible(true);
        sideMenu->setPosition({startX, targetY});

        auto move = CCMoveTo::create(speed + speedDiff, {targetX, targetY});
        CCActionInterval* action = nullptr;
        if (slideType == "Exponential Out") action = CCEaseExponentialOut::create(move);
        else if (slideType == "Bounce Out") action = CCEaseBounceOut::create(move);
        else action = CCEaseBackOut::create(move);

        runMMPAnimation(sideMenu, action);
        return true;
    }

    bool moveAway(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool reDashSupport, bool btnRepos) {
        if (!CCNode::init() || !parent || reDashSupport || btnRepos) return false;

        auto sideNode = parent->getChildByID("side-menu");
        if (!sideNode) return false;

        auto sideMenuNode = typeinfo_cast<CCMenu*>(sideNode);
        if (!sideMenuNode) return false;
        auto sideMenu = static_cast<PageMenu*>(sideMenuNode);
        auto move = CCMoveTo::create(
            speed,
            {-sideMenu->getScaledContentSize().width, winSize.height / 2.f}
        );
        runMMPAnimation(sideMenu, CCEaseBackIn::create(move));
        return true;
    }

public:
    static void configurePaging(PageMenu* sideMenu) {
        if (!sideMenu) return;
        const auto winSize = CCDirector::sharedDirector()->getWinSize();
        sideMenu->setPaged(4, VERTICAL, mmpScaleY(winSize, 250.f));
    }

    static AnimateSide* animate(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool btnRepos, bool reDashSupport, bool isFromHide) {
        auto ret = new AnimateSide();
        if (ret->init(parent, winSize, speed, slideType, btnRepos, reDashSupport, isFromHide)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    static void doMisc(CCNode* parent, bool reDashSupport) {
        if (!parent || reDashSupport) return;
        auto sideNode = parent->getChildByID("side-menu");
        if (!sideNode) return;
        if (auto sideMenuNode = typeinfo_cast<CCMenu*>(sideNode)) {
            configurePaging(static_cast<PageMenu*>(sideMenuNode));
        } else {
            log::warn("MMP side layout unavailable: side-menu is not a CCMenu");
        }
    }

    static AnimateSide* hide(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool btnRepos, bool reDashSupport) {
        auto ret = new AnimateSide();
        if (ret->moveAway(parent, winSize, speed, slideType, reDashSupport, btnRepos)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};
