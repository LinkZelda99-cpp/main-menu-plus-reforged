# Compatibility

Main Menu Plus Reforged targets Geometry Dash 2.2091 and Geode 6.1.0.

The goal is to coexist with mods that add buttons or UI to the main menu, not just avoid crashes.

## Compatibility safeguards

- The existing `bottom-menu` node remains the parent of all its original and third-party children. MMP changes its layout in place instead of moving individual buttons to a different parent.
- Geode's shared `side-menu` extension point is not repositioned or repurposed by the normal layout.
- When the social-menu option is off, MMP hides only the six known vanilla social buttons. Other mods' children in `social-media-menu` remain visible.
- MMP-owned nodes use namespaced IDs.
- MMP performs a deferred layout pass so buttons added by later `MenuLayer` hooks are included.
- MMP replaces only its own tagged animation actions, rather than calling `stopAllActions` on shared game nodes.
- ReDash is detected separately because it also changes the main menu; MMP avoids applying its normal bottom-menu layout in that case.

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
3. Confirm the vanilla achievements, settings, stats, and Newgrounds buttons still work in the vertical layout.
4. Install each priority target individually, then test common combinations.
5. Confirm buttons added by other mods remain children of their original menu and remain clickable.
6. Test the horizontal-layout option and the hide/show toggle.
7. Test the Geode button, settings-gamepad hint, social-menu option, and ReDash path.
8. Repeat on Windows, macOS, Android 32-bit, Android 64-bit, and iOS where supported.

Do not mark a combination as supported until it has been built and tested on the relevant platform and game version.
