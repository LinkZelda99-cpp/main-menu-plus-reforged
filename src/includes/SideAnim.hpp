#pragma once
#include <Geode/Geode.hpp>
#include <algorithm>
#include <utility>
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
        bool showArrows = true;
    };

    static CCPoint toSideMenuSpace(CCNode* parent, CCMenu* sideMenu, const CCPoint& point) {
        return sideMenu->convertToNodeSpace(parent->convertToWorldSpace(point));
    }

    static CCMenu* getSideMenu(CCNode* parent) {
        if (!parent) return nullptr;
        return typeinfo_cast<CCMenu*>(parent->getChildByID("side-menu"));
    }

    static geode::ScrollLayer* getScrollLayer(CCNode* parent) {
        if (!parent) return nullptr;
        return typeinfo_cast<geode::ScrollLayer*>(parent->getChildByID("main-menu-plus-scroll-layer"));
    }

    static CCMenu* getContentMenu(CCNode* parent) {
        auto scroll = getScrollLayer(parent);
        if (!scroll || !scroll->m_contentLayer) return nullptr;
        return typeinfo_cast<CCMenu*>(scroll->m_contentLayer->getChildByID("main-menu-plus-content-menu"));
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
        CCMenu* contentMenu,
        geode::ScrollLayer* scroll,
        const Config& config
    ) {
        if (!contentMenu || !scroll || !scroll->m_contentLayer) return;

        applyIconScale(contentMenu, config.iconScale);
        contentMenu->setLayout(ColumnLayout::create()->setGap(config.spacing));
        contentMenu->setContentSize({
            config.viewportWidth,
            getContentHeight(contentMenu, config.spacing)
        });
        contentMenu->updateLayout();

        float contentHeight = std::max(config.viewportHeight, contentMenu->getContentSize().height);
        scroll->m_contentLayer->setContentSize({config.viewportWidth, contentHeight});
        contentMenu->setPosition({config.viewportWidth / 2.f, contentHeight / 2.f});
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
        if (!parent || !bottomMenu) {
            geode::log::warn(
                "MMP side layout skipped: parent={}, bottom-menu={}",
                parent != nullptr,
                bottomMenu != nullptr
            );
            return nullptr;
        }

        // The side layout is the primary layout. Older versions skipped it when
        // the legacy horizontal-layout setting or ReDash was enabled, leaving
        // the vanilla bottom row untouched. The custom scroll panel is separate
        // from Geode's side-menu extension point, so neither flag should disable it.
        (void)horizontalLayout;
        (void)reDashSupport;

        float width = std::clamp(config.viewportWidth, 56.f, 130.f);
        float height = std::clamp(config.viewportHeight, 140.f, std::max(140.f, winSize.height - 80.f));
        float x = std::clamp(config.leftOffset, 0.f, std::max(0.f, winSize.width - width));
        float y = (winSize.height - height) / 2.f;

        auto scroll = getScrollLayer(parent);
        if (!scroll) {
            // Keep the scroll panel on MenuLayer itself. The shared side-menu
            // node has its own ColumnLayout and must not manage this panel.
            scroll = geode::ScrollLayer::create({width, height}, config.mouseWheel, true);
            if (!scroll) return nullptr;

            scroll->setID("main-menu-plus-scroll-layer"_spr);
            scroll->setPosition({x, y});
            scroll->setZOrder(1);
            scroll->enableTouchClipping(true);
            scroll->enableScrollClipping(true);
            scroll->setCancelTouchLimit(10.f);
            scroll->setStealingTouches(true);
            // Keep the scroll view on MenuLayer itself. The shared side-menu is
            // an extension point and must not reposition this panel through its layout.
            parent->addChild(scroll, 1);

        }

        if (!scroll || !scroll->m_contentLayer) {
            geode::log::warn("MMP side layout failed: ScrollLayer has no content layer");
            return nullptr;
        }
        scroll->setVisible(true);

        // Preserve Geode's original bottom-menu node on MenuLayer so other mods
        // can still find it. Move its button nodes into our scroll content menu.
        auto contentMenu = getContentMenu(parent);
        if (!contentMenu) {
            contentMenu = CCMenu::create();
            if (!contentMenu) return nullptr;
            contentMenu->setID("main-menu-plus-content-menu"_spr);
            contentMenu->setAnchorPoint({0.5f, 0.5f});
            scroll->m_contentLayer->addChild(contentMenu);
        }

        // Also pick up buttons added by other mods after the first layout pass.
        auto originalChildren = bottomMenu->getChildrenExt();
        for (auto child : originalChildren) {
            child->retain();
            child->removeFromParentAndCleanup(false);
            contentMenu->addChild(child);
            child->release();
        }
        bottomMenu->setVisible(false);

        auto panelPosition = CCPoint{x, y};
        scroll->setContentSize({width, height});
        scroll->enableScrollWheel(config.mouseWheel);
        scroll->setPosition(panelPosition);

        auto background = parent->getChildByID("main-menu-plus-side-background");
        if (config.background) {
            if (!background) {
                auto panel = CCLayerColor::create({0, 0, 0, 180}, width, height);
                if (panel) {
                    panel->setID("main-menu-plus-side-background"_spr);
                    panel->setOpacity(static_cast<GLubyte>(
                        std::clamp(config.backgroundOpacity, 0.f, 255.f)
                    ));
                    panel->setPosition(panelPosition);
                    parent->addChild(panel, 0);
                    background = panel;
                }
            } else {
                background->setContentSize({width, height});
                background->setPosition(panelPosition);

                if (auto panel = typeinfo_cast<CCLayerColor*>(background)) {
                    panel->setOpacity(static_cast<GLubyte>(
                        std::clamp(config.backgroundOpacity, 0.f, 255.f)
                    ));
                }
            }
        } else if (background) {
            background->removeFromParentAndCleanup(true);
            background = nullptr;
        }

        updateLayout(contentMenu, scroll, config);

        float speedDiff = isFromHide ? 0.f : 0.5f;
        if (!isFromHide) {
            scroll->setPosition({panelPosition.x - width - 20.f, panelPosition.y});
            if (background) background->setPosition({panelPosition.x - width - 20.f, panelPosition.y});
        }

        auto move = CCMoveTo::create(speed + speedDiff, panelPosition);
        CCActionInterval* action = nullptr;
        if (slideType == "Exponential Out") action = CCEaseExponentialOut::create(move);
        else if (slideType == "Bounce Out") action = CCEaseBounceOut::create(move);
        else action = CCEaseBackOut::create(move);

        runMMPAnimation(scroll, action);
        if (config.background && background) {
            auto bgMove = CCMoveTo::create(speed + speedDiff, panelPosition);
            runMMPAnimation(background, bgMove);
        }
        return contentMenu;
    }

    static void updateArrowButtons(
        CCNode* parent,
        CCObject* target,
        SEL_MenuHandler upSelector,
        SEL_MenuHandler downSelector,
        const Config& config,
        const CCSize& winSize,
        int64_t speed,
        const std::string& slideType,
        bool isFromHide
    ) {
        if (!parent) return;

        auto controls = typeinfo_cast<CCMenu*>(parent->getChildByID("main-menu-plus-scroll-controls"));
        if (!controls) {
            controls = CCMenu::create();
            if (!controls) return;
            controls->setID("main-menu-plus-scroll-controls"_spr);
            controls->setAnchorPoint({0.f, 0.f});
            controls->setPosition({0.f, 0.f});
            controls->setContentSize(winSize);
            parent->addChild(controls, 5);
        }

        auto up = typeinfo_cast<CCMenuItemSpriteExtra*>(controls->getChildByID("main-menu-plus-scroll-up"));
        auto down = typeinfo_cast<CCMenuItemSpriteExtra*>(controls->getChildByID("main-menu-plus-scroll-down"));

        if (!config.showArrows) {
            if (up) up->removeFromParentAndCleanup(true);
            if (down) down->removeFromParentAndCleanup(true);
            return;
        }

        if (!up) {
            auto sprite = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
            if (sprite) {
                sprite->setRotation(90.f);
                sprite->setScale(0.55f);
                up = CCMenuItemSpriteExtra::create(sprite, target, upSelector);
                if (up) {
                    up->setID("main-menu-plus-scroll-up"_spr);
                    controls->addChild(up);
                }
            }
        }

        if (!down) {
            auto sprite = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
            if (sprite) {
                sprite->setRotation(270.f);
                sprite->setScale(0.55f);
                down = CCMenuItemSpriteExtra::create(sprite, target, downSelector);
                if (down) {
                    down->setID("main-menu-plus-scroll-down"_spr);
                    controls->addChild(down);
                }
            }
        }

        float width = std::clamp(config.viewportWidth, 56.f, 130.f);
        float height = std::clamp(config.viewportHeight, 140.f, std::max(140.f, winSize.height - 80.f));
        float x = std::clamp(config.leftOffset, 0.f, std::max(0.f, winSize.width - width));
        float y = (winSize.height - height) / 2.f;
        auto panelPosition = CCPoint{x, y};
        auto topPosition = CCPoint{x + width / 2.f, y + height + 12.f};
        auto bottomPosition = CCPoint{x + width / 2.f, y - 12.f};

        float speedDiff = isFromHide ? 0.f : 0.5f;
        for (auto [button, destination] : {
            std::pair{up, topPosition},
            std::pair{down, bottomPosition}
        }) {
            if (!button) continue;
            if (!isFromHide) {
                button->setPosition({panelPosition.x - width - 20.f, destination.y});
            }
            auto move = CCMoveTo::create(speed + speedDiff, destination);
            CCActionInterval* action = nullptr;
            if (slideType == "Exponential Out") action = CCEaseExponentialOut::create(move);
            else if (slideType == "Bounce Out") action = CCEaseBounceOut::create(move);
            else action = CCEaseBackOut::create(move);
            runMMPAnimation(button, action);
        }
    }

    static void scrollBy(CCNode* parent, float amount) {
        auto scroll = getScrollLayer(parent);
        if (!scroll) return;
        scroll->scrollToFromTop(std::max(0.f, scroll->getScrollFromTop() + amount));
    }

    static void hide(CCNode* parent, int64_t speed) {
        auto scroll = getScrollLayer(parent);
        if (!scroll) return;

        auto hiddenPosition = CCPoint{
            scroll->getPositionX() - scroll->getContentSize().width - 20.f,
            scroll->getPositionY()
        };
        auto move = CCMoveTo::create(speed, hiddenPosition);
        runMMPAnimation(scroll, CCEaseBackIn::create(move));

        if (auto background = parent->getChildByID("main-menu-plus-side-background")) {
            auto bgMove = CCMoveTo::create(speed, hiddenPosition);
            runMMPAnimation(background, CCEaseBackIn::create(bgMove));
        }

        // The main hide/show handler manages the control menu's visibility.
    }
};
