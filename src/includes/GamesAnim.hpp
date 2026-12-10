#pragma once
#include <Geode/Geode.hpp>
#include "AnimationUtils.hpp"

using namespace geode::prelude;

class AnimateGames : public CCNode {
protected:
    bool init(CCNode* parent, const CCSize& size, int64_t speed, const std::string& slideType, bool reDashSupport, bool enabled, bool isFromHide, float originalX) {
        if (!CCNode::init() || !parent || reDashSupport || !enabled) return false;
        auto menu = parent->getChildByID("more-games-menu");
        if (!menu) return false;

        float speedDiff = isFromHide ? 0.f : 1.f;
        auto y = menu->getPositionY();
        menu->setPositionX(size.width + menu->getScaledContentSize().width);
        auto move = CCMoveTo::create(speed + speedDiff, {originalX, y});
        CCActionInterval* action = nullptr;
        if (slideType == "Exponential Out") action = CCEaseExponentialOut::create(move);
        else if (slideType == "Bounce Out") action = CCEaseBounceOut::create(move);
        else action = CCEaseBackOut::create(move);
        runMMPAnimation(menu, action);

        if (auto button = typeinfo_cast<CCMenuItemSpriteExtra*>(menu->getChildByID("more-games-button"))) {
            button->setScale(0.7f);
            button->m_baseScale = 0.7f;
        }
        return true;
    }

    bool moveAway(CCNode* parent, const CCSize& size, int64_t speed, bool reDashSupport, bool enabled) {
        if (!CCNode::init() || !parent || reDashSupport || !enabled) return false;
        auto menu = parent->getChildByID("more-games-menu");
        if (!menu) return false;
        auto move = CCMoveTo::create(
            speed,
            {size.width + menu->getScaledContentSize().width, menu->getPositionY()}
        );
        runMMPAnimation(menu, CCEaseBackIn::create(move));
        if (auto button = typeinfo_cast<CCMenuItemSpriteExtra*>(menu->getChildByID("more-games-button"))) {
            button->setScale(0.7f);
            button->m_baseScale = 0.7f;
        }
        return true;
    }

public:
    static AnimateGames* animate(CCNode* parent, const CCSize& size, int64_t speed, const std::string& slideType, bool reDashSupport, bool enabled, bool isFromHide, float originalX) {
        auto ret = new AnimateGames();
        if (ret->init(parent, size, speed, slideType, reDashSupport, enabled, isFromHide, originalX)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    static AnimateGames* hide(CCNode* parent, const CCSize& size, int64_t speed, const std::string&, bool reDashSupport, bool enabled) {
        auto ret = new AnimateGames();
        if (ret->moveAway(parent, size, speed, reDashSupport, enabled)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};
