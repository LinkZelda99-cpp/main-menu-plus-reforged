#pragma once
#include <Geode/Geode.hpp>
#include "AnimationUtils.hpp"

using namespace geode::prelude;

class AnimateLinks : public CCNode {
protected:
    bool init(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool linksMenu, bool reDashSupport, bool btnRepos, bool isFromHide) {
        if (!CCNode::init()) return false;
        if (!linksMenu) return false;

        float speedDiff = 0.f;
        if (!isFromHide) {
            speedDiff = 1.f;
        }

        auto links = parent->getChildByID("social-media-menu");
        if (!links) return false;

        float startY = -links->getScaledContentSize().height - mmpScaleY(winSize, 20.f);
        float targetY = mmpScaleY(winSize, 12.f);
        if (reDashSupport) {
            targetY = mmpScaleY(winSize, 120.f);
        }
        auto xPos = links->getPositionX() + mmpScaleX(winSize, 28.f);
        if (btnRepos) {
            xPos = links->getPositionX();
        }

        links->setPositionY(startY);

        auto move = CCMoveTo::create(speed + speedDiff, CCPoint{xPos, targetY});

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

        runMMPAnimation(links, action);

        return true;
    }
    bool moveAway(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool linksMenu, bool btnRepos) {
        if (!CCNode::init()) return false;
        if (!linksMenu) return false;

        auto links = parent->getChildByID("social-media-menu");
        if (!links) return false;

        float targetY = -links->getScaledContentSize().height - mmpScaleY(winSize, 20.f);
        auto xPos = links->getPositionX();

        auto move = CCMoveTo::create(speed, CCPoint{xPos, targetY});

        CCActionInterval* action = CCEaseBackIn::create(move);

        runMMPAnimation(links, action);

        return true;
    }

public:
    static AnimateLinks *animate(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool linksMenu, bool reDashSupport, bool btnRepos, bool isFromHide) {
        auto ret = new AnimateLinks();
        if (ret->init(parent, winSize, speed, slideType, linksMenu, reDashSupport, btnRepos, isFromHide)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
    static AnimateLinks *hide(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool linksMenu, bool btnRepos) {
        auto ret = new AnimateLinks();
        if (ret->moveAway(parent, winSize, speed, slideType, linksMenu, btnRepos)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};
