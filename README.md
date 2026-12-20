# Demian UI

Glassmorphism-inspired interface redesign for Demian GDPS, built as a Geode mod.

## Current implementation

- Geode SDK 6.1.0 / Geometry Dash 2.2091 metadata.
- Main-menu branding overlay: “DEMIAN GDPS — GLASS EDITION”.
- A translucent violet title panel; the original menu controls and navigation remain untouched.
- Multi-platform GitHub Actions build workflow for Windows, iOS, Android 32-bit and Android 64-bit.

## Planned work

1. Verify the first build on all configured targets.
2. Build a reusable glass panel and button style.
3. Apply the visual system incrementally to settings, profile, level browser, dialogs and other menus.
4. Replace the original logo artwork safely where supported.
5. Add configurable visual intensity and reduced-effects mode.
6. Test on real Android, Windows and iOS devices.

## Build

The GitHub Actions workflow uses the Geode SDK build action. Each target is compiled separately and the resulting platform binaries are combined into a single `.geode` package when all jobs succeed.

## Important

This is an early development build, not a completed redesign. The first implementation adds only the main-menu branding plate. The remaining screens and true blur/material effects still need implementation and testing.
