# Deco Level Generator

A Geometry Dash Geode mod targeting Android first.

## Current build: v0.4.0 (build pending)

The v0.4.0 source rewrites the decoration pass to create multi-part compositions using existing Geometry Dash visual objects:

- Blocks: corner framing, layered decorative textures, geometric motifs, gears and highlights.
- Spikes: vanilla spike overlays and small decorative accents.
- Ramps: accents arranged along the ramp diagonal.
- Background: repeating scenes assembled from existing game decorations.
- Styles: Modern, Cyberpunk, Fantasy, Anime and Glow.
- Detail: Normal, Featured, Epic and Legendary.

Generated additions are marked passable and do not intentionally replace gameplay objects.

## Important limitations

This is a procedural decoration engine, not an AI artist. Object-ID recognition and the visual appearance of each vanilla sprite must be tested in Geometry Dash. Some sprites may overlap badly or look different at the chosen scale and rotation. The source has been updated, but v0.4.0 is not considered ready until the Android build succeeds and the result is tested in-game.

The backup option stores the original serialized level string, but there is no user-facing restore interface yet. Duplicate your level before testing and do not overwrite the original.

The detail presets do not guarantee Featured, Epic or Legendary ratings.

## Build target

- Geode SDK: 6.2.0
- Geometry Dash: 2.2091
- Target: Android 64-bit
