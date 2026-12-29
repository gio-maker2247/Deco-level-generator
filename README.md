# Deco Level Generator

A Geode mod project for Geometry Dash.

## Goal

Turn an existing, playable level layout into a fully decorated level while preserving its original gameplay.

## Planned features

- Analyze the current level and classify gameplay objects separately from existing decoration.
- Decorate blocks with varied internal and external details.
- Give spikes and ramps their own shape-aware decoration.
- Generate a coordinated background and atmosphere.
- Offer decoration styles and quality/detail presets.
- Preserve gameplay positions and collision behavior.
- Keep the original level recoverable before applying generated decoration.

## Development roadmap

1. **Project foundation** — Geode metadata, build configuration, and a minimal loadable mod.
2. **Level inspection** — safely read and classify level objects without changing them.
3. **Decoration engine** — generate decorations for blocks, spikes, and ramps using compatible in-game objects.
4. **Background engine** — create a coordinated background without obstructing gameplay.
5. **Settings and presets** — styles, quality levels, and feature toggles.
6. **Apply, save, and recovery** — apply generated objects safely and preserve a backup.
7. **Testing** — validate on Android and desktop, including large levels and crash recovery.

## Important design rule

The generator must not move, replace, or alter gameplay objects as part of decoration. Decorative objects should be non-colliding unless a feature explicitly requires otherwise. A generated level is not guaranteed to receive a Featured, Epic, or Legendary rating; those ratings remain editorial decisions.

## Build status

Project planning stage. The first compilable scaffold will be pinned to the exact Geode SDK version used for the target installation, so the resulting package metadata matches the installed loader.
