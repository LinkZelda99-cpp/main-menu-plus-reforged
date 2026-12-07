#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class HideMenu : public CCMenu {
protected:
    bool init(const CCSize& winSize, bool reDashSupport) {
        if (!CCMenu::init()) return false;
        if (reDashSupport) return false;

        this->setLayout(RowLayout::create());
        this->setZOrder(99);
        this->setContentSize({33.0f, 18.5f});
        this->setID("hide-menu"_spr);
        this->setPosition({winSize.width / 2, winSize.height - 15.f});
        this->updateLayout();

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
