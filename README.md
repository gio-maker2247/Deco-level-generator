# Deco Level Generator

A Geometry Dash Geode mod targeting Android first.

## Current build: v0.2.1

The current Android 64-bit build provides an early automatic decoration pass:

- Reads the editor's existing object list.
- Adds passable visual details to standard block objects.
- Adds passable decorative spike overlays.
- Adds slope/ramp highlights using the existing object's rotation.
- Adds a simple cloud-and-glow background atmosphere across the level.
- Offers Modern, Cyberpunk, Fantasy, Anime, and Glow color themes.
- Offers Normal, Featured, Epic, and Legendary decoration-density presets.
- Lets the user enable or disable blocks, spikes, ramps, and background decoration separately.
- Stores the original serialized level string when the backup option is enabled.
- Prevents an immediate second generation pass on the same unchanged editor layout.

## Important limitations

This is an early prototype, not the finished intelligent decorator. The current generator uses a small set of existing Geometry Dash decorative object IDs and simple placement rules. It does not yet understand every custom block shape, every object type, level-wide art direction, or complex background composition.

The original level string is stored as a Geode saved value, but a user-facing restore/rollback interface is not implemented yet. Always duplicate your level before testing and inspect the generated result before saving over your original.

The mod does not guarantee Featured, Epic, or Legendary ratings. Those remain editorial decisions.

## Build target

- Geode SDK: 6.2.0
- Geometry Dash: 2.2091
- Current package: Android 64-bit

## Next development stages

1. Improve block-shape recognition and richer block decoration.
2. Improve spike and ramp-specific visual designs.
3. Build a more coherent background generator based on level geometry and colors.
4. Add a visible backup restore / undo workflow.
5. Expand object classification and test on real Android levels.
