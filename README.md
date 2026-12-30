# Medieval Tower Defense

An original medieval tower-defense game intended for the ModRetro Chromatic
(Game Boy Color).

## Status

The recovered knight sprite artwork and sprite prompt workshop are preserved
here, along with an initial portable C gameplay core. The core implements
tower placement, enemy movement, automatic targeting, gold, castle lives and
five waves with victory/defeat states. Host tests pass.

**This is not a playable Chromatic ROM yet.** No original GB Studio project or
compiled ROM was in the recovered files. Native graphics, controller input and
hardware integration still need implementation and real emulator testing.

## Layout
- [assets/sprites/knights/](assets/sprites/knights/) — the 12 WebP sheets and 12
  original PNGs extracted from the supplied archive without re-encoding.
- [tools/sprite-workshop/](tools/sprite-workshop/) — the original Higgsfield
  prompt workshop and its Node generator.
- [prototype/](prototype/) — portable C99 gameplay foundation and test suite.

Original PNG archive: `Knight-Walks.zip` (SHA-256:
`26d28f3cdd6cea5ee0b0ef1fe2c75daa250c580047c47cdf92828c8333114152`).
The archive exceeded the upload request size, so its individual PNG files
are stored in `assets/sprites/knights/originals/` instead.

Run the host tests with:
```sh
make -C prototype test
```

Next: clean and validate native-scale sprite frames, create or recover the
editable GB Studio project, integrate the gameplay core with a supported native
engine path, implement display and controller input, then build and playtest
the ROM.
