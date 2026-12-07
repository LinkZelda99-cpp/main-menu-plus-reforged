#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include "AnimationUtils.hpp"

using namespace geode::prelude;

class AnimateSide {
public:
    struct Config {
        float viewportWidth = 76.f;
        float viewportHeight = 300.f;
        float iconScale = 0.9f;
        float spacing = 8.f;
        bool mouseWheel = true;
        bool showArrows = true;
    };

    static float getContentHeight(CCMenu* menu, float spacing) {
        if (!menu) return 50.f;

        float height = 0.f;
        size_t count = 0;
        for (auto child : menu->getChildrenExt()) {
            if (!child->isVisible()) continue;
            height += child->getContentSize().height * child->getScaleY();
            ++count;
        }

        if (count > 1) height += spacing * static_cast<float>(count - 1);
        return std::max(height, 50.f);
    }

    static void applyIconScale(CCMenu* menu, float scale) {
        if (!menu) return;
        for (auto child : menu->getChildrenExt()) {
            if (child->getUserObject("main-menu-plus-original-scale")) {
                auto original = typeinfo_cast<CCFloat*>(child->getUserObject("main-menu-plus-original-scale"));
                if (original) child->setScale(original->getValue() * scale);
            } else {
                child->setUserObject("main-menu-plus-original-scale", CCFloat::create(child->getScale()));
                child->setScale(child->getScale() * scale);
            }
        }
    }

    static CCScrollLayerExt* getScrollLayer(CCNode* parent) {
        if (!parent) return nullptr;
        return typeinfo_cast<CCScrollLayerExt*>(parent->getChildByID("main-menu-plus-scroll-layer"));
    }

    static CCMenu* animate(
        CCNode* parent,
        const CCSize& winSize,
        int64_t speed,
        const std::string& slideType,
        bool horizontalLayout,
        bool reDashSupport,
        const Config& config,
        bool isFromHide
    ) {
        if (!parent || horizontalLayout || reDashSupport) return nullptr;

        auto bottomMenu = typeinfo_cast<CCMenu*>(parent->getChildByID("bottom-menu"));
        if (!bottomMenu) return nullptr;

        auto scroll = getScrollLayer(parent);
        if (!scroll) {
            float width = std::clamp(config.viewportWidth, 60.f, 120.f);
            float height = std::clamp(config.viewportHeight, 140.f, std::max(140.f, winSize.height - 100.f));
            float x = 8.f;
            float y = (winSize.height - height) / 2.f;

            scroll = geode::ScrollLayer::create(CCSize{width, height}, config.mouseWheel, true);
            if (!scroll) return nullptr;

            scroll->setID("main-menu-plus-scroll-layer"_spr);
            scroll->setPosition({x, y});
            scroll->enableTouchClipping(true);
            scroll->enableScrollClipping(true);
            scroll->setCancelTouchLimit(10.f);
            scroll->setStealingTouches(true);
            parent->addChild(scroll, 20);

            // Keep the original bottom-menu object and its children intact.
            // Only its parent changes; mods can continue adding children to it.
            auto oldWorldPosition = bottomMenu->getParent()->convertToWorldSpace(bottomMenu->getPosition());
            bottomMenu->retain();
            bottomMenu->removeFromParentAndCleanup(false);
            scroll->m_contentLayer->addChild(bottomMenu);
            bottomMenu->release();

            bottomMenu->setPosition({width / 2.f, 0.f});
            bottomMenu->setAnchorPoint({0.5f, 0.f});
            bottomMenu->setID("bottom-menu");
            bottomMenu->setZOrder(0);
        }

        scroll->enableScrollWheel(config.mouseWheel);

        applyIconScale(bottomMenu, config.iconScale);
        bottomMenu->setLayout(ColumnLayout::create()->setGap(config.spacing));
        bottomMenu->setContentSize({config.viewportWidth, getContentHeight(bottomMenu, config.spacing)});
        bottomMenu->updateLayout();

        auto contentHeight = std::max(config.viewportHeight, bottomMenu->getContentSize().height);
        scroll->m_contentLayer->setContentSize({config.viewportWidth, contentHeight});
        bottomMenu->setPosition({config.viewportWidth / 2.f, 0.f});
        scroll->m_contentLayer->updateLayout();

        float speedDiff = isFromHide ? 0.f : 0.5f;
        if (!isFromHide) {
            scroll->setPosition({-config.viewportWidth - 20.f, (winSize.height - config.viewportHeight) / 2.f});
        }

        auto move = CCMoveTo::create(
            speed + speedDiff,
            CCPoint{8.f, (winSize.height - config.viewportHeight) / 2.f}
        );
        CCActionInterval* action = nullptr;
        if (slideType == "Exponential Out") action = CCEaseExponentialOut::create(move);
        else if (slideType == "Bounce Out") action = CCEaseBounceOut::create(move);
        else action = CCEaseBackOut::create(move);

        runMMPAnimation(scroll, action);
        return bottomMenu;
    }

    static void updateLayout(CCNode* parent, const Config& config) {
        if (!parent) return;
        auto bottomMenu = typeinfo_cast<CCMenu*>(parent->getChildByID("bottom-menu"));
        auto scroll = getScrollLayer(parent);
        if (!bottomMenu || !scroll) return;

        applyIconScale(bottomMenu, config.iconScale);
        bottomMenu->setLayout(ColumnLayout::create()->setGap(config.spacing));
        bottomMenu->setContentSize({config.viewportWidth, getContentHeight(bottomMenu, config.spacing)});
        bottomMenu->updateLayout();

        auto contentHeight = std::max(config.viewportHeight, bottomMenu->getContentSize().height);
        scroll->m_contentLayer->setContentSize({config.viewportWidth, contentHeight});
        scroll->updateLayout();
    }

    static void hide(CCNode* parent, int64_t speed) {
        auto scroll = getScrollLayer(parent);
        if (!scroll) return;
        auto move = CCMoveTo::create(speed, CCPoint{-scroll->getContentSize().width - 20.f, scroll->getPositionY()});
        runMMPAnimation(scroll, CCEaseBackIn::create(move));
    }
};
