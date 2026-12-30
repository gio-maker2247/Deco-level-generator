# Changelog

## v0.4.0
- Replaced the tiny central-square treatment with multi-part decoration compositions.
- Uses catalogued vanilla Geometry Dash visual objects: highlight corners, light-brick textures, wavy motifs, hexagonal pipes, gears, decorative spikes and clouds.
- Builds layered block-face motifs, spike overlays, diagonal ramp accents and repeating background scenes.
- Narrows block detection to explicit solid-block families rather than treating every low object ID as a block.
- Generated additions are marked passable and do not replace the original gameplay objects.
- Android64 build; requires in-game visual testing before calling the design finished.

## v0.3.0
- Expanded block recognition and added an early layered decoration prototype.
- Added spike and ramp overlays and a repeating background pass.

## v0.2.1
- Prevents repeated generation from the same unchanged editor layout.

## v0.2.0
- Added a first-pass decoration pass for blocks, spikes, ramps and background.
- Generated objects are marked as passable decorations.
- Added style tint and quality density settings.
- Saves the original serialized level string when backup is enabled.

## v0.1.0
- Initial Geode project foundation and editor entry point.
