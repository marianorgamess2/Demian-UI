# Demian UI

Glassmorphism-inspired interface redesign for Demian GDPS, built as a Geode mod.

## Separate Geometry Dash builds

This repository produces **three independent .geode packages**. They are not merged into one cross-version file.

| Geometry Dash | Geode SDK | Workflow artifact |
| --- | --- | --- |
| 2.208 | 5.0.0-alpha.1 (2.208x SDK line) | Demian-UI-2.208 |
| 2.2081 | 5.11.2 | Demian-UI-2.2081 |
| 2.2091 | 6.1.0 | Demian-UI-2.2091 |

Each version has its own GitHub Actions workflow and builds Windows, iOS, Android 32-bit and Android 64-bit platform binaries, then combines only those platform builds for that same Geometry Dash version.

## Current implementation

- Main-menu branding overlay: “DEMIAN GDPS — GLASS EDITION”.
- Translucent violet title panel; original menu controls and navigation remain untouched.
- Multi-platform build configuration for each of the three Geometry Dash versions.

## Planned work

1. Verify each version-specific package on its matching game and Geode loader.
2. Build a reusable glass panel and button style.
3. Apply the visual system incrementally to settings, profile, level browser, dialogs and other menus.
4. Replace the original logo artwork safely where supported.
5. Add configurable visual intensity and reduced-effects mode.
6. Test on real Android, Windows and iOS devices.

## Important

This is an early development build, not a completed redesign. The first implementation adds only the main-menu branding plate. The remaining screens and true blur/material effects still need implementation and testing. A successful compile does not replace in-game compatibility testing.
