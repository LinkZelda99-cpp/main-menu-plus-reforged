#pragma once
#include <Geode/Geode.hpp>
#include <Geode/utils/cocos.hpp>
#include "AnimationUtils.hpp"

using namespace geode::prelude;

static float profileIconCenterX(CCNode* profile, float targetX) {
    float iconCenterX = profile->getContentSize().width * profile->getAnchorPoint().x;
    float largestChildArea = 0.f;

    if (auto children = profile->getChildren()) {
        for (auto child : CCArrayExt<CCNode*>(children)) {
            if (!child->isVisible()) continue;

            const auto size = child->getContentSize();
            const float scaleX = child->getScaleX();
            const float scaleY = child->getScaleY();
            const float area = size.width * scaleX * size.height * scaleY;
            if (area <= largestChildArea) continue;

            iconCenterX = child->getPositionX() +
                size.width * scaleX * (0.5f - child->getAnchorPoint().x);
            largestChildArea = area;
        }
    }

    return targetX +
        (iconCenterX - profile->getContentSize().width * profile->getAnchorPoint().x) *
        profile->getScaleX();
}

class AnimateProfile : public CCNode {
protected:
    bool init(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool reDashSupport, bool linksMenu, bool btnRepos, bool bMenuBtnRepos, bool isFromHide) {
        if (!CCNode::init()) return false;

        float profSpeedDiff = 0.f;
        float userNSpeedDiff = 0.f;

        auto profile = parent->getChildByID("profile-menu");
        auto userName = parent->getChildByID("player-username");
        if (!profile || !userName) return false;

        if (!isFromHide) {
            userNSpeedDiff = 1.f;
            profSpeedDiff = 1.5f;
        }

        auto profileY = mmpScaleY(winSize, 45.f);
        float startX = 0.0f;
        float userNameStartX = 0.f;
        float targetX = mmpScaleX(winSize, 90.f);
        float targetUNX = mmpScaleX(winSize, 45.f);
        float yDeviation = mmpScaleY(winSize, 40.f);

        if (btnRepos) {
            profileY = winSize.height - mmpScaleY(winSize, 74.f);
            startX = winSize.width + profile->getScaledContentSize().width;
            userNameStartX = winSize.width + userName->getScaledContentSize().width;
            targetX = winSize.width - mmpScaleX(winSize, 76.f);
            targetUNX = winSize.width - mmpScaleX(winSize, 121.f);
            yDeviation = mmpScaleY(winSize, 40.f);
        } 
        if (!btnRepos) {
            if (linksMenu) {
                profileY = mmpScaleY(winSize, 95.f);
                yDeviation = mmpScaleY(winSize, 35.f);
            }
        }

        if (!bMenuBtnRepos) {
            targetX = targetX + mmpScaleX(winSize, 28.f);
            targetUNX = targetUNX + mmpScaleX(winSize, 28.f);
        }

        if (reDashSupport) {
            startX = 0.0f;
            userNameStartX = 0.f;
            profileY = mmpScaleY(winSize, 30.f);
            targetX = mmpScaleX(winSize, 95.f);
            targetUNX = mmpScaleX(winSize, 55.f);
            yDeviation = mmpScaleY(winSize, 25.f);
        }

        if (!btnRepos && !reDashSupport) {
            targetX += mmpScaleX(winSize, 25.f);
        }

        const float profileCenterX = profileIconCenterX(profile, targetX);
        const float usernameCenterOffset =
            userName->getContentSize().width * userName->getScaleX() *
            (0.5f - userName->getAnchorPoint().x);
        targetUNX = profileCenterX - usernameCenterOffset;

        profile->setPositionX(startX);
        userName->setPositionX(userNameStartX);

        auto move = CCMoveTo::create(speed + profSpeedDiff, CCPoint{targetX, profileY});

        CCMoveTo* uNMove = nullptr;
        if (btnRepos) {
            uNMove = CCMoveTo::create(speed + userNSpeedDiff, CCPoint{targetUNX, profileY - yDeviation});
        } else {  
            uNMove = CCMoveTo::create(speed + userNSpeedDiff, CCPoint{targetUNX, profileY + yDeviation});
        }

        CCActionInterval* action = nullptr;
        CCActionInterval* uNAction = nullptr;

        action = mmpEaseOut(move, slideType);
        uNAction = mmpEaseOut(uNMove, slideType);

        runMMPAnimation(profile, action);
        runMMPAnimation(userName, uNAction);

        return true;
    }

    bool moveAway(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool reDashSupport, bool linksMenu, bool btnRepos, bool bMenuBtnRepos) {
        if (!CCNode::init()) return false;

        auto profile = parent->getChildByID("profile-menu");
        auto userName = parent->getChildByID("player-username");
        if (!profile || !userName) return false;

        auto profileY = mmpScaleY(winSize, 45.f);
        float targetX = 0.0f;
        float userNameTargetX = -mmpScaleX(winSize, 36.f);

        if (btnRepos) {
            profileY = winSize.height - mmpScaleY(winSize, 74.f);
            targetX = winSize.width + profile->getScaledContentSize().width;
            userNameTargetX = winSize.width + userName->getScaledContentSize().width;
        }
        if (!btnRepos) {
            if (linksMenu) {
                profileY = mmpScaleY(winSize, 95.f);
            }
        }

        if (reDashSupport) {
            profileY = mmpScaleY(winSize, 30.f);
            targetX = 0.f;
            userNameTargetX = -mmpScaleX(winSize, 36.f);
        }


        CCMoveTo* move = CCMoveTo::create(speed, CCPoint{targetX, profileY});

        CCMoveTo* uNMove = CCMoveTo::create(speed, CCPoint{userNameTargetX, profileY});

        CCActionInterval* action = mmpEaseIn(move, slideType);

        CCActionInterval* uNAction = mmpEaseIn(uNMove, slideType);

        runMMPAnimation(profile, action);
        runMMPAnimation(userName, uNAction);

        return true;
    }

public:
    static AnimateProfile *animate(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool reDashSupport, bool linksMenu, bool btnRepos, bool bMenuBtnRepos, bool isFromHide) {
        auto ret = new AnimateProfile();
        if (ret->init(parent, winSize, speed, slideType, reDashSupport, linksMenu, btnRepos, bMenuBtnRepos, isFromHide)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }

    static AnimateProfile *hide(CCNode* parent, const CCSize& winSize, int64_t speed, const std::string& slideType, bool reDashSupport, bool linksMenu, bool btnRepos, bool bMenuBtnRepos) {
        auto ret = new AnimateProfile();
        if (ret->moveAway(parent, winSize, speed, slideType, reDashSupport, linksMenu, btnRepos, bMenuBtnRepos)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};