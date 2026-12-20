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

- Responsive main-menu branding plate: “DEMIAN GDPS — GLASS EDITION”.
- Layered translucent violet surface with a soft shadow, fine luminous edge, top reflection and accent strip.
- Panel width adapts to smaller screens; original menu controls and navigation remain untouched.
- Multi-platform build configuration for each of the three Geometry Dash versions.

## Planned work

1. Verify each version-specific package on its matching game and Geode loader.
2. Extract the glass surface into reusable components and build matching button styles.
3. Apply the visual system incrementally to settings, profile, level browser, dialogs and other menus.
4. Replace the original logo artwork safely where supported.
5. Add configurable visual intensity and reduced-effects mode.
6. Test on real Android, Windows and iOS devices.

## Important

This is an early development build, not a completed redesign. The current pass styles only the main-menu branding plate. It approximates Liquid Glass with static translucent layers; true background refraction/blur is intentionally not enabled because it would add rendering cost and needs device-specific profiling. Remaining screens, reusable buttons and on-device performance testing are still pending. not a completed redesign. The current implementation improves only the main-menu branding plate; it uses layered transparency rather than true background blur. The remaining screens, reusable controls and real-device testing still need implementation. A successful compile does not replace in-game compatibility testing.
