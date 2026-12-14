# Compatibility

Main Menu Plus Reforged targets Geometry Dash 2.2091 and Geode 6.1.0.

This fork uses the distinct ID `linkzelda99-cpp.main-menu-plus-reforged` and marks the original `bluescratch.main_menu_plus` mod as a breaking incompatibility. Do not enable both. Existing settings from the original ID are not automatically migrated.

## Restored menu architecture

The side-menu implementation has been returned to the original Main Menu Plus design:

- The existing Geometry Dash `bottom-menu` and `side-menu` nodes are reused.
- Direct children of `bottom-menu` are moved into the existing `PageMenu` in `side-menu`.
- The side-menu node is checked as a `CCMenu` before MMP uses the Pages API extension; if it is not, MMP leaves the bottom row in place.
- Paging is configured after MMP controls are added, with the menu size set before Pages API creates its navigation controls.
- The `bottom-menu` node itself remains attached to MenuLayer with its original ID. Buttons contributed by other mods before MMP's deferred layout pass are included in the transfer.
- Existing children already in `side-menu` are preserved; MMP adds the bottom-menu buttons rather than clearing the shared menu.
- Layout is retried when `MenuLayer` enters a scene, with one application per entry to avoid repeatedly transferring buttons or duplicating controls.
- ReDash and the legacy bottom-button reposition option retain their original fallback behavior instead of forcing two competing menu-overhaul layouts together.
- MMP-owned buttons and labels use namespaced IDs.
- MMP replaces only its own tagged animation actions instead of stopping all actions on shared game nodes.
- Animation offsets scale from the original 640x360 layout; menus that slide off-screen use their content dimensions rather than fixed screen coordinates.
- Optional menu nodes are checked before use.
- The social-menu option hides only known vanilla social controls, leaving unknown third-party children alone.

## Current beta verification

The maintainer has confirmed the following in-game on Windows with Geometry Dash 2.2091 and Geode 6.1.0:

- Vertical side-menu layout appears correctly.
- Main menu button positioning is aligned.
- The layout persists when leaving and returning to the main menu.
- Hide/show functionality works; the hide-menu button still needs a minor downward position adjustment.

These checks establish the core Windows menu behavior, not full compatibility with every mod or setting.

The required Pages API Continued v1.4.17 dependency declares support for Geometry Dash 2.2091 and Geode 6.0.0-beta.1. The Windows x64 build and package were previously reported as verified. Other platforms have not yet been runtime-verified.

## Compatibility test targets

These are regression targets, not a claim that every combination has passed:

| Mod | Why it matters | Status |
|---|---|---|
| QOLMod | May add main-menu controls | Pending runtime test |
| Eclipse Menu | Competing menu/UI changes | Pending runtime test |
| Prism Menu | Competing menu/UI changes | Pending runtime test |
| ReDash | Competing main-menu overhaul; special fallback retained | Pending runtime test |
| Globed | Check general menu integration | Pending runtime test |
| Jukebox | Check any main-menu controls | Pending runtime test |
| BetterInfo | Check additional UI | Pending runtime test |
| More Icons | Check customization UI | Pending runtime test |
| Node IDs | Required for stable menu-node lookup | Build verified; runtime test pending |
| Pages API | Required for the restored PageMenu implementation | Build verified; runtime test pending |

## Manual regression checklist

1. Build against the Geode version declared in `mod.json`.
2. Launch GD 2.2091 with Node IDs and Pages API enabled.
3. Confirm achievements, settings, stats, Newgrounds, and other original bottom-menu buttons appear in the vertical side menu and remain clickable.
4. Confirm the bottom-menu node remains present for other mods.
5. Test a mod that adds a button to `bottom-menu` before MMP's MenuLayer hook completes.
6. Test both ReDash and the bottom-button reposition fallback separately.
7. Test hide/show, the News menu, More Games, profile, social buttons, and returning to the main menu repeatedly.
8. Test the priority compatibility targets individually before testing combinations.

Do not mark a combination as supported until it has been built and tested on the relevant platform and game version.
