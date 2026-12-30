# Changelog

## v0.3.0
- Expanded block recognition beyond object ID 1 to common solid block families.
- Reworked block decoration into a layered face treatment with corner marks, inset details and style accent colors.
- Added more substantial spike and ramp overlays.
- Replaced the fixed-height cloud pass with a repeating background composition distributed across the detected level width and vertical range.
- Generation report now shows how many blocks, spikes and ramps were processed.
- Generated visual objects remain passable; this is an improved prototype and still requires in-game testing.

## v0.2.1
- Prevents repeated generation from the same unchanged editor layout.

## v0.2.0
- Added a first-pass decoration pass for standard blocks, spikes, ramps, and background atmosphere.
- Generated objects are marked as passable decorations.
- Added style-based tint and quality-based detail density.
- Saves the original serialized level string when the backup option is enabled.
- Early prototype; in-game testing is still required.

## v0.1.0
- Initial Geode project foundation.
- Added the editor entry point and configurable decoration presets.
- Added level object-count inspection.
