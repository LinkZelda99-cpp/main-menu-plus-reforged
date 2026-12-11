#pragma once
#include <Geode/Geode.hpp>
#include <Geode/utils/cocos.hpp>
#include "AnimationUtils.hpp"

using namespace geode::prelude;

static float centeredMenuX(CCNode* menu, float screenWidth) {
    if (!menu) return screenWidth / 2.f;

    bool hasBounds = false;
    float left = 0.f;
    float right = 0.f;
    for (auto child : menu->getChildrenExt()) {
        const auto size = child->getScaledContentSize();
        const auto anchor = child->getAnchorPoint();
        const float childLeft = child->getPositionX() - size.width * anchor.x;
        const float childRight = child->getPositionX() + size.width * (1.f - anchor.x);
        if (!hasBounds) {
            left = childLeft;
            right = childRight;
            hasBounds = true;
        } else {
            if (childLeft < left) left = childLeft;
            if (childRight > right) right = childRight;
        }
    }

    if (!hasBounds) return screenWidth / 2.f;
    const float localCenter = (left + right) / 2.f;
    const float anchorOffset = menu->getContentSize().width * menu->getAnchorPoint().x;
    return screenWidth / 2.f - (localCenter - anchorOffset) * menu->getScaleX();
}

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
        auto xPos = centeredMenuX(links, winSize.width);
        if (btnRepos) {
            xPos = links->getPositionX();
        }

        links->setPositionY(startY);

        auto move = CCMoveTo::create(speed + speedDiff, CCPoint{xPos, targetY});

        runMMPAnimation(links, mmpEaseOut(move, slideType));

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

        runMMPAnimation(links, mmpEaseIn(move, slideType));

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
