#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/loader/GameEvent.hpp>
#include <Geode/loader/SettingV3.hpp>
#include "../includes/SideAnim.hpp"

using namespace geode::prelude;

static WeakRef<CCNode> activeMenuLayer;

void setActiveMenuLayer(CCNode* layer) {
    activeMenuLayer = WeakRef<CCNode>(layer);
}

$on_game(Loaded) {
	listenForKeybindSettingPresses("settings-keybind", [](Keybind const&, bool down, bool repeat, double) {
		if (down && !repeat) {
			openSettingsPopup(Mod::get(), false);
		}
	});

    // Register scrolling listeners once. Registering these from MenuLayer::init
    // leaks another global listener every time the main menu is recreated.
    listenForKeybindSettingPresses("scroll-up-keybind", [](Keybind const&, bool down, bool repeat, double) {
        if (!down || repeat || !Mod::get()->getSettingValue<bool>("scroll-with-arrow-keys")) return;
        if (auto layer = activeMenuLayer.lock()) {
            AnimateSide::scrollBy(layer, -static_cast<float>(Mod::get()->getSettingValue<int64_t>("scroll-step")));
        }
    });

    listenForKeybindSettingPresses("scroll-down-keybind", [](Keybind const&, bool down, bool repeat, double) {
        if (!down || repeat || !Mod::get()->getSettingValue<bool>("scroll-with-arrow-keys")) return;
        if (auto layer = activeMenuLayer.lock()) {
            AnimateSide::scrollBy(layer, static_cast<float>(Mod::get()->getSettingValue<int64_t>("scroll-step")));
        }
    });
}