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

It brings animated customization to the Geometry Dash main menu, with a vertical, scrollable side menu and the original menu-animation experience. The Reforged port also improves handling of optional game nodes and other mods that extend the main menu.

## Features

- Vertical side-menu layout with paging.
- Animated menu elements and transitions.
- Hide and show the side menu.
- Original menu animation features, including the More Games animation.
- Support for buttons added to the main menu by other mods.
- Compatibility handling for optional game elements and menu modifications.
- ReDash and bottom-button reposition fallback behavior.

## Compatibility

- Geometry Dash 2.2091.
- Geode v6.1.0.
- Pages API Continued v1.4.17.

The mod restores the original PageMenu-based side-menu architecture. It moves direct bottom-menu children into the existing Geometry Dash side menu while keeping the original bottom-menu node and ID attached to MenuLayer.

See [COMPATIBILITY.md](COMPATIBILITY.md) for compatibility notes and the regression checklist.

## Build

The main GitHub Actions workflow builds Windows and Android 32-bit/64-bit packages. macOS and iOS builds are available separately through the manually dispatched **Build Apple Geode Mod** workflow, so Apple runner availability does not block the main build.

## Bug reports and feedback

If you run into an issue, please include:
- Geometry Dash version and platform.
- Geode version.
- The mod versions involved.
- Steps to reproduce the issue.
- A Geode log when possible.

Report issues at https://github.com/LinkZelda99-cpp/main-menu-plus-reforged/issues.

## Credits

- [Bluescratch7545](https://github.com/bluescratch7545) — original Main Menu Plus author
- [arthursimao](https://github.com/arthursimao) — original icon / thumbnail work
- [LinkZelda99-cpp](https://github.com/LinkZelda99-cpp) — Reforged port and maintenance

See [about.md](about.md) for in-game credits and preview images.

## Mod identity and migration

This fork uses the Geode ID `linkzelda99-cpp.main-menu-plus-reforged` and declares the original `bluescratch.main_menu_plus` mod incompatible. Do not enable both implementations together. Because Geode stores settings by mod ID, settings saved under the original mod ID are not automatically transferred.
