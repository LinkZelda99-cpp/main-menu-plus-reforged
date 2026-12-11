<p align="center">
  <img src="name.png" alt="Main Menu Plus Reforged" width="350">
</p>

<h3 align="center">Animated main-menu customization for Geometry Dash 2.2091</h3>

<p align="center">
  <a href="https://github.com/LinkZelda99-cpp/main-menu-plus-reforged/pulls">Pull requests</a> ·
  <a href="https://github.com/LinkZelda99-cpp/main-menu-plus-reforged/issues">Bug reports</a>
</p>

## What this fork is

Main Menu Plus Reforged is a community-maintained fork of [Main Menu Plus by Bluescratch7545](https://github.com/bluescratch7545/Main-Menu-Plus), updated for Geode 6 and Geometry Dash 2.2091.

It keeps the original menu-animation idea and focuses on making the implementation safer around missing game nodes and other mods that extend the main menu.

> **Known issue:** Most settings have not been verified and may break the game or its main menu. Use them with caution until they are tested and fixed.

## Compatibility approach

- Targets Geode v6.1.0 and Geometry Dash 2.2091.
- Restores the original PageMenu-based side-menu architecture rather than replacing it with a separate ScrollLayer.
- Moves all direct bottom-menu children—including buttons contributed by other mods before MMP's last-priority initialization hook—into the existing Geometry Dash side menu.
- Keeps the original bottom-menu node and ID attached to MenuLayer.
- Uses Pages API Continued v1.4.17, whose metadata targets Geometry Dash 2.2091, for the original paging behavior.
- Retains the original ReDash and bottom-button reposition fallback behavior.
- Uses namespaced IDs and MMP-only animation tags.
- Treats optional game menus and buttons as optional instead of assuming they exist.

### Compatibility testing

The main-menu/UI combinations that deserve first-priority testing are QOLMod, Eclipse Menu, Prism Menu, and ReDash. General-purpose mods such as Globed, Jukebox, BetterInfo, More Icons, and Custom Keybinds should not need special handling from this mod, but still belong in regression testing.

**Important:** this is a compatibility target list, not a claim that every combination has been runtime-tested. Builds and in-game tests are still required before calling the port stable.

See [COMPATIBILITY.md](COMPATIBILITY.md) for the priority mod list and runtime regression checklist. The restored Pages API dependency and the 2.2091 layout still require a successful build and in-game validation.

## Build

The GitHub Actions workflow builds Windows, macOS, iOS, Android 32-bit, and Android 64-bit packages using the Geode SDK version declared in `mod.json`.

## Credits

- [Bluescratch7545](https://github.com/Bluescratch7545) — original Main Menu Plus author
- [arthursimao](https://github.com/arthursimao) — original icon / thumbnail work
- [LinkZelda99-cpp](https://github.com/LinkZelda99-cpp) — Reforged port and maintenance

See [about.md](about.md) for in-game credits and preview images.


## Mod identity and migration

This fork uses the Geode ID `linkzelda99-cpp.main-menu-plus-reforged` and declares the original `bluescratch.main_menu_plus` mod incompatible. Do not enable both implementations together. Because Geode stores settings by mod ID, settings from the original mod are not automatically transferred to this fork.
