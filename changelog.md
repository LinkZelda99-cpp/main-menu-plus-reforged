# 1.12.0-beta.3

- Fixed the original Main Menu Plus incompatibility version requirement so it parses as valid SemVer.

# 1.12.0-beta.2

- Resized the mod logo to meet the Geode Index image dimension limit.

# 1.12.0-beta.1

- Public beta milestone for the restored main-menu layout.
- Verified in-game on Windows: vertical side-menu layout, aligned positioning, and persistence when leaving and returning to the main menu.
- Hide/show behavior works; a minor vertical-position adjustment to the hide-menu button remains.
- Configuration settings and third-party mod compatibility are still undergoing testing.
- Other platforms have not yet been runtime-verified.

# 1.11.1
- Fixed main-menu initialization and layout timing so menu changes are applied after the game and other mods finish loading their menu nodes.
- Fixed settings and animation behavior, including handling of optional menu elements and the mod's enabled state.
- Updated compatibility notes for the restored PageMenu layout and its tested Pages API dependency.

# 1.11.0
- Restored the original PageMenu-based side-menu layout for Geometry Dash 2.2091 and restored the Pages API Continued dependency.
- Restored the original menu animation flow and legacy features, including the More Games animation.
- Made the vertical side-menu layout the consistent default and removed the obsolete horizontal-layout setting.
- Restored controller-hint placement and removed obsolete ScrollLayer keybind listeners.

# 1.10.1
- Gave the Reforged community port its own Geode ID and marked the original mod ID as incompatible to prevent both implementations loading together. Existing settings are not automatically migrated.
- Fixed side-panel and arrow positioning by converting MenuLayer-local positions through world space into side-menu coordinates.
- Registered scrolling keybind listeners once instead of adding permanent global listeners every time MenuLayer is created.
- Reset cached menu pointers and the active scroll target on each MenuLayer initialization.

# 1.10.0
- Hosted a scrollable side panel inside Geode's side-menu and moved the original bottom-menu object into its content, retaining the menu object and button-child relationships.
- Added mouse-wheel scrolling, clickable up/down arrows, configurable Up/Down keybinds, arrow scroll distance, and drag scrolling.
- Added customization for panel width/height/position, button scale/spacing, and optional background opacity.
- Runs the menu transformation after other MenuLayer init hooks to collect their buttons first.
- Kept the horizontal bottom-menu layout as an optional fallback.

# 1.9.1
- Ported metadata to Geode 6.1.0 and Geometry Dash 2.2091.
- Removed the Pages API dependency and stopped treating Geode's shared side-menu as a PageMenu.
- Applies the vertical layout to the existing bottom-menu without reparenting its children.
- Retains the original bottom-menu CCMenu and its child relationships; its parent path changes when moved into the scroll content, so direct MenuLayer child lookups require compatibility testing.
- Re-runs layout after other MenuLayer hooks have had a chance to add buttons.
- Replaces only MMP-owned animation actions and realigns Geode's controller hint.
- Removed the obsolete More Games animation and setting, since GD 2.209 removed that menu.
- Updated CI to build against the SDK version declared in mod.json.

# 1.8.0 (beta 2)
- Added a hide button and support for Geode 5.0.0-beta.3.

# 1.6.0
- Added code to move the bottom menu to the left menu if button repositioning is off and repositioned the profile menu.

# 1.5.0
- Added mod preview and cleaned up the code.

# 1.4.4
- Improved the logo.

# 1.4.3
- Fixed the More Games target position on unusual aspect ratios.

# 1.4.2
- Fixed Links and Profile menu overlap when the mod is disabled.

# 1.4.0
- Re-added iOS support and added the social media menu toggle.

# 1.3.0
- Removed iOS support.

# 1.2.0
- Added slide type changing.

# 1.1.0
- Added 4:3 support and more buttons.

# 1.0.0
- Initial mod release.
