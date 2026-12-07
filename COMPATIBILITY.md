# Compatibility

Main Menu Plus Reforged targets Geometry Dash 2.2091 and Geode 6.1.0.

This fork uses the distinct ID `linkzelda99-cpp.main-menu-plus-reforged` and marks the original `bluescratch.main_menu_plus` mod as a breaking incompatibility. Do not enable both. Existing settings from the original ID are not automatically migrated.

## Restored menu architecture

The side-menu implementation has been returned to the original Main Menu Plus design:

- The existing Geometry Dash `bottom-menu` and `side-menu` nodes are reused.
- Direct children of `bottom-menu` are moved into the existing `PageMenu` in `side-menu`.
- The original `PageMenu` paging setup is restored through the `raydeeux.pages_api` dependency.
- The `bottom-menu` node itself remains attached to MenuLayer with its original ID. Buttons contributed by other mods before MMP's last-priority `MenuLayer::init` hook are included in the transfer.
- Existing children already in `side-menu` are preserved; MMP adds the bottom-menu buttons rather than clearing the shared menu.
- ReDash and the legacy bottom-button reposition option retain their original fallback behavior instead of forcing two competing menu-overhaul layouts together.
- MMP-owned buttons and labels use namespaced IDs.
- MMP replaces only its own tagged animation actions instead of stopping all actions on shared game nodes.
- Optional menu nodes are checked before use.
- The social-menu option hides only known vanilla social controls, leaving unknown third-party children alone.

The original PageMenu API is an explicit required dependency. Its availability and compatibility with the Geode 6.1 / GD 2.2091 build must be confirmed by CI and in-game testing before release.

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
| Node IDs | Required for stable menu-node lookup | Build/runtime verification pending |
| Pages API | Required for the restored PageMenu implementation | Build/runtime verification pending |

## Manual regression checklist

1. Build against the Geode version declared in `mod.json`.
2. Launch GD 2.2091 with Node IDs and Pages API enabled.
3. Confirm achievements, settings, stats, Newgrounds, and other original bottom-menu buttons appear in the vertical side menu and remain clickable.
4. Confirm the bottom-menu node remains present for other mods.
5. Test a mod that adds a button to `bottom-menu` before MMP's MenuLayer hook completes.
6. Test both ReDash and the bottom-button reposition fallback separately.
7. Test hide/show, the News menu, More Games, profile, social buttons, and returning to the main menu.
8. Test the priority compatibility targets individually before testing combinations.

Do not mark a combination as supported until it has been built and tested on the relevant platform and game version.
