# Medieval Tower Defense

Original medieval tower-defense game intended for the ModRetro Chromatic (Game Boy Color).

## Project status
This repository starts with the recovered character artwork and sprite prompt workshop, plus a portable gameplay foundation. No original GB Studio project or compiled ROM was included among the recovered files. The gameplay foundation is a starting point for native integration, not a Chromatic build.

## Layout
- `assets/sprites/knights/` — twelve walking-animation reference sheets, plus the original PNG archive if available.
- `tools/sprite-workshop/` — original Higgsfield prompt workshop and generator.
- `prototype/` — portable, deterministic tower-defense gameplay core and host tests.

The source artwork is kept at its original resolution. It still needs frame alignment, transparency, tile conversion, and palette validation before use on Game Boy Color hardware.
