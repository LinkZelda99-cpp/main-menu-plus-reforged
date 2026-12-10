#pragma once
#include <Geode/Geode.hpp>
#include "AnimationUtils.hpp"

using namespace geode::prelude;

class AnimateCenter : public CCNode {
protected:
    bool init(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool reDashSupport) {
        if (!CCNode::init()) return false;

        if (reDashSupport) return false;

        auto mainMenu = parent->getChildByID("main-menu");
        if (!mainMenu) return false;
        auto targetY = mmpScaleY(winSize, 160.f);

        mainMenu->setPositionY(-mainMenu->getScaledContentSize().height - mmpScaleY(winSize, 20.f));

        auto move = CCMoveTo::create(speed, CCPoint{mainMenu->getPositionX(), targetY});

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

        runMMPAnimation(mainMenu, action);

        return true;
    }

    bool moveAway(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool reDashSupport) {
        if (!CCNode::init()) return false;

        if (reDashSupport) return false;

        auto mainMenu = parent->getChildByID("main-menu");
        if (!mainMenu) return false;
        auto targetY = -mainMenu->getScaledContentSize().height - mmpScaleY(winSize, 20.f);

        auto move = CCMoveTo::create(speed, CCPoint{mainMenu->getPositionX(), targetY});

        CCActionInterval* action = CCEaseBackIn::create(move);

        runMMPAnimation(mainMenu, action);

        return true;
    }

public:
    static AnimateCenter *animate(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool reDashSupport) {
        auto ret = new AnimateCenter();
        if (ret->init(parent, winSize, speed, slideType, reDashSupport)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }

    static AnimateCenter *hide(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool reDashSupport) {
        auto ret = new AnimateCenter();
        if (ret->moveAway(parent, winSize, speed, slideType, reDashSupport)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};