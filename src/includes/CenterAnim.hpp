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

        runMMPAnimation(mainMenu, mmpEaseOut(move, slideType));

        return true;
    }

    bool moveAway(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool reDashSupport) {
        if (!CCNode::init()) return false;

        if (reDashSupport) return false;

        auto mainMenu = parent->getChildByID("main-menu");
        if (!mainMenu) return false;
        auto targetY = -mainMenu->getScaledContentSize().height - mmpScaleY(winSize, 20.f);

        auto move = CCMoveTo::create(speed, CCPoint{mainMenu->getPositionX(), targetY});

        runMMPAnimation(mainMenu, mmpEaseIn(move, slideType));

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