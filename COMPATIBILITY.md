# Compatibility

Main Menu Plus Reforged targets Geometry Dash 2.2091 and Geode 6.1.0.

This fork uses the distinct ID `linkzelda99-cpp.main-menu-plus-reforged` and marks the original `bluescratch.main_menu_plus` mod as a breaking incompatibility. Do not enable both. Existing settings from the original ID are not automatically migrated.

The goal is to coexist with mods that add buttons or UI to the main menu, not just avoid crashes.

## Compatibility safeguards

- MMP hosts a Geode `ScrollLayer` under the existing `side-menu` node and moves the original `bottom-menu` object into the scroll content; its vanilla and mod-added buttons remain children of that same `CCMenu`.
- The scroll area clips its own content and can use touch/drag, mouse-wheel, clickable arrow-button, and configurable Up/Down keybind scrolling.
- The original `bottom-menu` object, ID, and its direct child-button relationships are retained, rather than rebuilding or replacing its buttons. Its parent path changes because it becomes scroll content; mods that require `bottom-menu` to be a direct child of `MenuLayer` still need explicit testing.
- MMP retains the original `side-menu` node and ID, adding its scroll panel as a child. Third-party children of `side-menu` are not reparented.
- When the social-menu option is off, MMP hides only the six known vanilla social buttons. Other mods' children in `social-media-menu` remain visible.
- MMP-owned nodes use namespaced IDs.
- MMP requests last priority for `MenuLayer::init`, so other mods can add their buttons before the menu is moved; it also performs a deferred layout pass for late additions.
- MMP replaces only its own tagged animation actions, rather than calling `stopAllActions` on shared game nodes.
- ReDash is detected separately because it also modifies the main menu; MMP avoids applying its normal side-panel layout in that case.

## Priority regression targets

These are targets to test, not a claim that the combinations have already passed runtime testing.

| Mod | Why it matters | Current status |
|---|---|---|
| QOLMod | Popular all-in-one QoL menu; may add UI/buttons | Pending runtime test |
| Eclipse Menu | Popular mod menu | Pending runtime test |
| Prism Menu | Popular mod menu | Pending runtime test |
| ReDash | Competing main-menu overhaul; has a special compatibility path | Pending runtime test |
| Globed | Popular multiplayer mod; test menu integration | Pending runtime test |
| Jukebox | Popular music mod; test any main-menu controls | Pending runtime test |
| BetterInfo | Popular information/UI mod | Pending runtime test |
| More Icons | Popular customization mod | Pending runtime test |
| Custom Keybinds | Tests that MMP's keybind handling coexists with Geode's keybind system | Pending runtime test |
| Node IDs | Required dependency for stable menu-node lookup | Build/runtime verification pending |

## Manual test checklist

1. Build the mod against the Geode version declared in `mod.json`.
2. Launch GD 2.2091 with Node IDs enabled.
3. Confirm the vanilla achievements, settings, stats, and Newgrounds buttons still work in the scrollable side panel.
4. Install each priority target individually, then test common combinations.
5. Confirm buttons added by other mods to `bottom-menu` appear in the scroll area and remain clickable.
6. Test mouse-wheel scrolling on/off, clickable arrows, Up/Down keybinds, drag scrolling, icon scale, spacing, panel dimensions, background opacity, horizontal fallback, and hide/show.
7. Test the Geode button, settings-gamepad hint, social-menu option, and ReDash path.
8. Repeat on Windows, macOS, Android 32-bit, Android 64-bit, and iOS where supported.

Do not mark a combination as supported until it has been built and tested on the relevant platform and game version.
