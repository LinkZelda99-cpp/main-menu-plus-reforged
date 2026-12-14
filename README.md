<p align="center">
  <img src="name.png" alt="Main Menu Plus Reforged" width="350">
</p>

<h3 align="center">Animated main-menu customization for Geometry Dash 2.2091</h3>

<p align="center">
  <a href="https://github.com/LinkZelda99-cpp/main-menu-plus-reforged/pulls">Pull requests</a> ·
  <a href="https://github.com/LinkZelda99-cpp/main-menu-plus-reforged/issues">Bug reports</a>
</p>

> **PUBLIC BETA — v1.12.0-beta.1 is planned, not yet published.** The core side-menu layout, positioning, and persistence have been tested in-game on Windows. Some configuration settings and third-party mod combinations still need testing. Expect bugs and please report them through GitHub Issues.

## What this fork is

Main Menu Plus Reforged is a community-maintained fork of [Main Menu Plus by Bluescratch7545](https://github.com/bluescratch7545/Main-Menu-Plus), updated for Geode 6 and Geometry Dash 2.2091.

It keeps the original menu-animation idea and focuses on making the implementation safer around missing game nodes and other mods that extend the main menu.

## Beta status

**Verified in the maintainer's Windows in-game testing:**
- Vertical side-menu layout appears correctly.
- Menu positioning is aligned.
- Layout persists when leaving and returning to the main menu.
- Hide/show functionality works, with a minor hide-button vertical-position adjustment still outstanding.

**Still being tested:**
- Some user-facing configuration settings.
- Compatibility with third-party menu modifications.
- Other operating systems and platforms.

Please do not assume every setting or platform is verified just because the core Windows menu works.

## Compatibility approach

- Targets Geode v6.1.0 and Geometry Dash 2.2091.
- Restores the original PageMenu-based side-menu architecture rather than replacing it with a separate ScrollLayer.
- Moves all direct bottom-menu children—including buttons contributed by other mods before MMP's last-priority initialization hook—into the existing Geometry Dash side menu.
- Keeps the original bottom-menu node and ID attached to MenuLayer.
- Uses Pages API Continued v1.4.17, whose metadata targets Geometry Dash 2.2091, for the original paging behavior.
- Retains the original ReDash and bottom-button reposition fallback behavior.
- Uses namespaced IDs and MMP-only animation tags.
- Treats optional game menus and buttons as optional instead of assuming they exist.

See [COMPATIBILITY.md](COMPATIBILITY.md) for the priority mod list and runtime regression checklist. Compatibility targets are not claims that every combination has passed testing.

## Build

The GitHub Actions workflow is configured for Windows, macOS, iOS, Android 32-bit, and Android 64-bit. A configured build target does not mean that platform has been runtime-tested.

## Bug reports and feedback

Please include:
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

This fork uses the Geode ID `linkzelda99-cpp.main-menu-plus-reforged` and declares the original `bluescratch.main_menu_plus` mod incompatible. Do not enable both implementations together. Because Geode stores settings by mod ID, settings from the original mod are not automatically transferred.
