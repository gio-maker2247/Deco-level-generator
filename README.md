# Deco Level Generator

A Geometry Dash Geode mod targeting Android first.

## Current build: v0.3.0

This build replaces the very limited first decoration pass with a denser procedural pass:

- Recognizes a broader set of common solid block IDs, rather than only object ID 1.
- Builds layered block faces with an inset panel, corner marks, edge accents and additional detail at higher quality settings.
- Adds coordinated overlays to recognized spikes and ramps.
- Distributes a repeating atmospheric background composition across the detected level width and vertical range.
- Uses a main and accent color for each visual style: Modern, Cyberpunk, Fantasy, Anime and Glow.
- Supports Normal, Featured, Epic and Legendary detail presets.
- Keeps generated visual objects passable and does not intentionally move or replace gameplay objects.
- Reports how many blocks, spikes and ramps it processed.

## Important limitations

This is still a procedural prototype, not an AI that understands the artistic intent of a level. The block ID list may not cover every custom or newer block family, and some decorative object IDs may look different than expected in-game. The generated background is a repeated composition, not yet a bespoke scene designed from the level's theme.

The original serialized level string is stored when backup is enabled, but a user-facing restore/rollback interface is not implemented. Always duplicate your level before testing and inspect the generated result before saving over your original.

The mod does not guarantee Featured, Epic, or Legendary ratings.

## Build target

- Geode SDK: 6.2.0
- Geometry Dash: 2.2091
- Package: Android 64-bit
