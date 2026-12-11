#pragma once
#include <Geode/Geode.hpp>
#include "AnimationUtils.hpp"

using namespace geode::prelude;

class HideMenu : public CCMenu {
protected:
    bool init(const CCSize& winSize, bool reDashSupport) {
        if (!CCMenu::init()) return false;
        if (reDashSupport) return false;

        this->setZOrder(99);
        this->setContentSize({44.f, 44.f});
        this->setID("hide-menu"_spr);
        this->setPosition({
            winSize.width / 2.f,
            winSize.height - mmpScaleY(winSize, 55.f)
        });

        return true;
    }

public:
    static HideMenu* create(const CCSize& winSize, bool reDashSupport) {
        auto ret = new HideMenu();
        if (ret->init(winSize, reDashSupport)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};
