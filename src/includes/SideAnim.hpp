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
        float iconScale = 1.f;
        float spacing = 8.f;
        float leftOffset = 10.f;
        float backgroundOpacity = 100.f;
        bool mouseWheel = true;
        bool background = false;
    };

    static CCMenu* getSideMenu(CCNode* parent) {
        if (!parent) return nullptr;
        return typeinfo_cast<CCMenu*>(parent->getChildByID("side-menu"));
    }

    static geode::ScrollLayer* getScrollLayer(CCNode* parent) {
        auto sideMenu = getSideMenu(parent);
        if (!sideMenu) return nullptr;
        return typeinfo_cast<geode::ScrollLayer*>(sideMenu->getChildByID("main-menu-plus-scroll-layer"));
    }

    static float getContentHeight(CCMenu* menu, float spacing) {
        if (!menu) return 50.f;

        float height = 0.f;
        size_t count = 0;
        for (auto child : menu->getChildrenExt()) {
            if (!child->isVisible()) continue;
            height += child->getScaledContentSize().height;
            ++count;
        }

        if (count > 1) height += spacing * static_cast<float>(count - 1);
        return std::max(height, 50.f);
    }

    static void applyIconScale(CCMenu* menu, float scale) {
        if (!menu) return;

        for (auto child : menu->getChildrenExt()) {
            auto original = typeinfo_cast<CCFloat*>(child->getUserObject("main-menu-plus-original-scale"));
            if (!original) {
                original = CCFloat::create(child->getScale());
                child->setUserObject("main-menu-plus-original-scale", original);
            }
            child->setScale(original->getValue() * scale);
        }
    }

    static void updateLayout(
        CCMenu* bottomMenu,
        geode::ScrollLayer* scroll,
        const Config& config
    ) {
        if (!bottomMenu || !scroll) return;

        applyIconScale(bottomMenu, config.iconScale);
        bottomMenu->setLayout(ColumnLayout::create()->setGap(config.spacing));
        bottomMenu->setContentSize({
            config.viewportWidth,
            getContentHeight(bottomMenu, config.spacing)
        });
        bottomMenu->updateLayout();

        float contentHeight = std::max(config.viewportHeight, bottomMenu->getContentSize().height);
        scroll->m_contentLayer->setContentSize({config.viewportWidth, contentHeight});
        bottomMenu->setPosition({config.viewportWidth / 2.f, contentHeight / 2.f});
        scroll->m_contentLayer->updateLayout();
    }

    static CCMenu* animate(
        CCNode* parent,
        CCMenu* bottomMenu,
        const CCSize& winSize,
        int64_t speed,
        const std::string& slideType,
        bool horizontalLayout,
        bool reDashSupport,
        const Config& config,
        bool isFromHide
    ) {
        if (!parent || !bottomMenu || horizontalLayout || reDashSupport) return nullptr;

        float width = std::clamp(config.viewportWidth, 56.f, 130.f);
        float height = std::clamp(config.viewportHeight, 140.f, std::max(140.f, winSize.height - 80.f));
        float x = std::clamp(config.leftOffset, 0.f, std::max(0.f, winSize.width - width));
        float y = (winSize.height - height) / 2.f;

        auto sideMenu = getSideMenu(parent);
        if (!sideMenu) return nullptr;

        auto scroll = getScrollLayer(parent);
        if (!scroll) {
            // Use Geode's actual side-menu node as the host, retaining its ID so
            // other mods can still find the extension point.
            sideMenu->setLayout(nullptr);
            sideMenu->setContentSize({width, height});
            sideMenu->setPosition({x + width / 2.f, y + height / 2.f});

            scroll = geode::ScrollLayer::create({width, height}, config.mouseWheel, true);
            if (!scroll) return nullptr;

            scroll->setID("main-menu-plus-scroll-layer"_spr);
            scroll->setPosition({0.f, 0.f});
            scroll->setZOrder(-1);
            scroll->enableTouchClipping(true);
            scroll->enableScrollClipping(true);
            scroll->setCancelTouchLimit(10.f);
            scroll->setStealingTouches(true);
            sideMenu->addChild(scroll);

            // Keep the original bottom-menu object and all of its children intact.
            bottomMenu->retain();
            bottomMenu->removeFromParentAndCleanup(false);
            scroll->m_contentLayer->addChild(bottomMenu);
            bottomMenu->release();
            bottomMenu->setAnchorPoint({0.5f, 0.5f});
            bottomMenu->setID("bottom-menu");
        }

        sideMenu->setContentSize({width, height});
        sideMenu->setPosition({x + width / 2.f, y + height / 2.f});
        scroll->setContentSize({width, height});
        scroll->enableScrollWheel(config.mouseWheel);
        scroll->setPosition({0.f, 0.f});

        auto background = sideMenu->getChildByID("main-menu-plus-side-background");
        if (config.background) {
            if (!background) {
                auto panel = CCLayerColor::create({0, 0, 0, 180}, width, height);
                if (panel) {
                    panel->setID("main-menu-plus-side-background"_spr);
                    panel->setOpacity(static_cast<GLubyte>(std::clamp(config.backgroundOpacity, 0.f, 255.f)));
                    panel->setPosition({0.f, 0.f});
                    sideMenu->addChild(panel, -2);
                }
            } else {
                background->setContentSize({width, height});
                background->setPosition({0.f, 0.f});
                background->setOpacity(static_cast<GLubyte>(std::clamp(config.backgroundOpacity, 0.f, 255.f)));
            }
        } else if (background) {
            background->removeFromParentAndCleanup(true);
        }

        updateLayout(bottomMenu, scroll, config);

        float speedDiff = isFromHide ? 0.f : 0.5f;
        if (!isFromHide) {
            sideMenu->setPosition({-width / 2.f - 20.f, y + height / 2.f});
        }

        auto move = CCMoveTo::create(speed + speedDiff, CCPoint{x + width / 2.f, y + height / 2.f});
        CCActionInterval* action = nullptr;
        if (slideType == "Exponential Out") action = CCEaseExponentialOut::create(move);
        else if (slideType == "Bounce Out") action = CCEaseBounceOut::create(move);
        else action = CCEaseBackOut::create(move);

        runMMPAnimation(sideMenu, action);
        return bottomMenu;
    }

    static void scrollBy(CCNode* parent, float amount) {
        auto scroll = getScrollLayer(parent);
        if (!scroll) return;
        scroll->scrollToFromTop(std::max(0.f, scroll->getScrollFromTop() + amount));
    }

    static void hide(CCNode* parent, int64_t speed) {
        auto sideMenu = getSideMenu(parent);
        auto scroll = getScrollLayer(parent);
        if (!sideMenu || !scroll) return;

        auto move = CCMoveTo::create(
            speed,
            CCPoint{-scroll->getContentSize().width / 2.f - 20.f, sideMenu->getPositionY()}
        );
        runMMPAnimation(sideMenu, CCEaseBackIn::create(move));
    }
};
