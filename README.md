# Deco Level Generator

A Geode mod for Geometry Dash, targeting Android first.

## Goal

Turn an existing, playable level layout into a fully decorated level while preserving its original gameplay.

## Planned full feature set

- Inspect the level and distinguish gameplay objects from existing decoration.
- Decorate blocks with internal and external details.
- Give spikes and ramps their own shape-aware designs.
- Generate a coordinated background and atmosphere.
- Offer selectable visual styles and quality/detail presets.
- Preserve gameplay positions and collision behavior.
- Keep the original level recoverable before applying generated decoration.

## Safety rules

- Never move, replace, or alter gameplay objects as part of decoration.
- Generated decorative objects must not interfere with collisions or gameplay.
- Never overwrite the original level without a recoverable backup.
- Use only valid Geometry Dash object IDs and supported game assets.

## Current implementation

**v0.1.0 is a development foundation, not the finished generator.**

- Adds a `DECO LEVEL` entry point inside the level editor.
- Reads the editor's object list and reports how many objects were detected.
- Does not yet generate block, spike, ramp, or background decoration.

## Build

GitHub Actions is configured to build Android 32-bit and 64-bit packages and merge them into a Geode package.

The project currently targets Geode SDK `v6.2.0` and Geometry Dash `2.2091`. The installed Geode loader version on the test tablet must be checked before treating a build as install-ready.

## Development roadmap

1. **Foundation and safe level inspection** — current stage.
2. **Object classification** — gameplay, blocks, spikes, ramps, and existing decoration.
3. **Block decoration engine** — internal and external visual detail.
4. **Spike and ramp decoration** — dedicated shape-aware designs.
5. **Background engine** — coordinated background and atmosphere.
6. **Styles and quality presets** — visual themes and detail levels.
7. **Apply, save, and recovery** — backup and safe application.
8. **Android testing and optimization** — verify compatibility and large levels.

A Featured, Epic, or Legendary rating cannot be guaranteed; those ratings remain editorial decisions.
