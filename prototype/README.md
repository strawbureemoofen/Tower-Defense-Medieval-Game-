# Gameplay foundation

This is a portable C99 simulation for the planned Chromatic game, not a
GB Studio project or compiled ROM. It contains no display, controller,
sound or cartridge code.

## Rules
- Field: 20 × 16 tiles at 8 pixels per tile; reserve two additional rows
  for a 160 × 144 pixel display HUD.
- Castle: 10 lives. Each enemy that reaches the exit costs one life.
- Economy: Start with 40 gold; defeated enemies award 3; finishing a wave
  awards 8.
- Archer costs 12 gold (range 3, damage 1); Ballista costs 20 (range 4,
  damage 3). Range uses Manhattan distance, and towers target the enemy
  furthest along the road. Placement cannot overlap a road or another tower.
- Five waves increase enemy numbers, health and movement speed. Towers fire
  and enemies advance on discrete simulation ticks.
- Up to 12 towers and 10 simultaneously active enemies; fixed-size arrays,
  no dynamic allocation. The host tests confirm game state is less than
  256 bytes on the host compiler.

## Test
Run from this directory with a C99 compiler:
```sh
make test
```

The deterministic tests cover a successful five-wave strategy, loss without
towers, invalid placements, insufficient gold, capacity limits and the
end-of-game state. This validates game rules on a host, not hardware timing,
graphics or controller behavior.

## Native integration plan (not implemented)
1. Recover or create the editable native project in GB Studio when its tools
   are available. Use color mode and a 160 × 144 viewport.
2. Display the road as background tiles, two rows of HUD, enemies as
   moving objects, towers as background tiles where possible, and a cursor.
   The game logic coordinates use tile units; plan sprite/OAM usage after
   inspecting the native project. Ten 16×16 enemies may exceed the sprites
   per scanline limit, so test and reduce/dither where needed.
3. Proposed controls: D-pad moves cursor, A places selected tower, B changes
   tower type, Start starts a wave; Select opens a status/help panel.
   These are proposals and are not yet implemented.
4. Map a fixed simulation tick to the project frame loop, initially one tick
   every four frames; tune enemy speed and range against real playback.
   Connect placement results and victory/defeat to native scenes or UI.
5. Import cleaned native character artwork; build an actual ROM and verify
   controls, wave transitions and sprite visibility in an emulator before
   running on a physical Chromatic.
