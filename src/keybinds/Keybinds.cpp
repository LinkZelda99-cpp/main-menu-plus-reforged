#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/loader/GameEvent.hpp>
#include <Geode/loader/SettingV3.hpp>

using namespace geode::prelude;

$on_game(Loaded) {
    listenForKeybindSettingPresses("settings-keybind", [](Keybind const&, bool down, bool repeat, double) {
        if (down && !repeat) {
            openSettingsPopup(Mod::get(), false);
        }
    });
}
