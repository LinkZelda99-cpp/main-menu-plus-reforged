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
- Preserves other mods' menu-child lookups and leaves Geode's side-menu extension point untouched.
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
