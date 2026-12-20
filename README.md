# Demian UI

Glassmorphism interface redesign for Demian GDPS, built as a Geode mod.

## Current target

- Geode 6.1.0
- Geometry Dash 2.2091
- Android, Windows and iOS builds (each platform requires its own build artifact)

## Initial project structure

- `mod.json`: Geode metadata and user settings.
- `CMakeLists.txt`: Geode SDK build configuration.
- `src/main.cpp`: mod entry point.

## Design goals

- Dark glass panels with restrained violet accents.
- Readable text and touch-friendly controls.
- Optional/reduced visual effects for low-end devices.
- Preserve the original game's navigation and functionality.
- Replace visible game branding with “Demian GDPS” where technically safe.

## Development roadmap

1. Verify build against the exact Geode SDK and GDPS Geometry Dash version.
2. Add a reusable glass panel/theme layer.
3. Apply styling incrementally to menus and dialogs.
4. Replace the main menu title/logo with Demian GDPS branding.
5. Test Android, Windows and iOS separately.

## Build

Configure with the Geode SDK installed and `GEODE_SDK` pointing to its directory, then build using CMake. A separate build is required for each target platform.

The initial scaffold does not yet claim a completed menu redesign; in-game UI hooks will be added and tested incrementally.
