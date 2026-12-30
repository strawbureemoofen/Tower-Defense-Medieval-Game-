# Knight walking art inventory

The 12 walking sheets in `originals/` were extracted losslessly from
`Knight-Walks.zip`. The adjacent WebP copies are preserved as supplied.
These are source/reference sheets, not usable Game Boy Color sprite tiles.

All 12 original PNGs are 1024 × 1024 pixels. The workshop calls for a 4 × 4
frame grid, with down/left/right/up rows and four animation phases per row.
At present, each logical 16 × 16 frame would need to be derived from a
256 × 256 source region. Verify that every sheet actually follows the grid
and that each silhouette fits the intended frame before conversion.

Transparency audit (PNG headers and alpha channel inspected):
- K01 GreatHelm: RGBA with non-opaque pixels.
- K03 Armet: RGBA, fully opaque.
- All other originals: RGB (no alpha channel).

The opaque sheets require deliberate background identification and cleanup.
Before import, check all sixteen frames individually; establish a stable
foot baseline and origin, reduce to three opaque colors plus transparent
per sprite palette, and verify at native 16 × 16 size. Do not treat an image
format conversion as evidence that the art meets hardware constraints.
