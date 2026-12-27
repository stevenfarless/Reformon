# Third-party projects and licences

Reformon depends on other projects but does not copy them into this
repository. This page lists what is used, how it is obtained, and what its
licence status is. It was checked against the pinned commits on 2026-12-24.

## pret/pokefirered (the base of the game)

- **Project:** <https://github.com/pret/pokefirered>
- **Pinned commit:** `ce6406d8c2eaf46d543c8a2606de0c3cb1951982` (2026-10-20)
- **What it is:** a decompilation of English Pokémon FireRed and LeafGreen for
  the Game Boy Advance. About 9,800 tracked files of C source, assembly,
  graphics and map data.
- **How Reformon uses it:** fetched at the pinned commit into the git-ignored
  `vendor/pokefirered/` folder, modified by our overlay, then compiled.
- **Licence status:** the upstream repository has **no top-level licence
  file**. The decompiled game code and assets remain the copyright of their
  owners (Nintendo, Game Freak, Creatures, The Pokémon Company and others).
  Do not treat the upstream source as open source. Reformon does not
  redistribute it; each developer and CI runner fetches it directly from
  GitHub.
- **Bundled upstream build tools:** a few helper tools in upstream `tools/`
  carry their own licence files (for example `tools/gbafix/COPYING`,
  `tools/gbagfx/LICENSE`, `tools/preproc/LICENSE`, `tools/scaninc/LICENSE`).
  Those files stay with the fetched upstream tree. Reformon does not relicense
  or redistribute them.

## pret/agbcc (the compiler)

- **Project:** <https://github.com/pret/agbcc>
- **Pinned commit:** `da598c1d918402c42c0c0d7128ba14567f3175e9` (2026-01-20)
- **What it is:** a fork of an old GCC (2.95-based) ARM compiler that produces
  code matching the original game. The upstream pokefirered build uses it by
  default.
- **How Reformon uses it:** downloaded and compiled locally by
  `scripts/install-agbcc.sh`, then installed into
  `vendor/pokefirered/tools/agbcc/`. It is never committed.
- **Licence status:** agbcc contains GNU GCC components with their own
  `COPYING` and `COPYING.LIB` files (GPL), and a C library under
  `COPYING.NEWLIB`. These files are included in the downloaded source. The
  build is a local toolchain build, not distribution of the compiler by
  Reformon.

## Floating IPS (Flips)

- **Project:** <https://github.com/Alcaro/Flips>
- **What it is:** a widely used IPS and BPS patcher and patch creator.
- **Licence:** GPL-3.0-or-later.
- **How Reformon uses it:** not bundled and not required. It is recommended to
  players for applying Reformon patches, and it can be used to cross-check
  patches. Because Flips is GPL, Reformon does not copy its code. Our patch
  tools in `tools/patches/` are an independent implementation of the public
  IPS format and of byuu's public-domain BPS specification.

## GitHub Actions

The workflows use these official actions, pinned by major version tag:

- `actions/checkout@v4`
- `actions/cache@v4`
- `actions/upload-artifact@v4`

They are MIT-licensed. GitHub Actions runner images and the hosted Ubuntu
runner are provided by GitHub under its terms.

## Python

The patch tools and release script use only the Python 3 standard library
(PSF licence). No third-party Python packages are needed.

## Build packages installed on Linux and CI

The build installs distribution packages: `build-essential`,
`binutils-arm-none-eabi`, `gcc-arm-none-eabi`, `libpng-dev`, `curl` and (in
validation) `shellcheck`. They are installed from the distribution's package
repositories and keep their own licences. They are not copied into this
repository.

## Music

"A Mighty Fortress Is Our God" / *Ein feste Burg ist unser Gott*: words and
tune by Martin Luther, c. 1529, public domain. The title, overworld, and
debate arrangements in `docs/music/mighty-fortress/` and
`overlay/sound/songs/midi/` are original arrangements for Reformon, licensed
GPL-3.0 with the rest of the project's own work. They use only the stock
m4a voicegroup already present in the pinned upstream tree (voicegroup132);
no third-party samples, recordings, or arrangement material are included in
this repository. The Anthony Burger piano arrangement was used only as a
style reference for the title version and was not copied.

## Summary table

| Component | Fetched at build time? | Included in this repo? | Licence status |
| --- | --- | --- | --- |
| pret/pokefirered | Yes, pinned commit | No | No top-level licence; copyrighted decompilation |
| pret/agbcc | Yes, pinned commit | No | GPL (GCC) and other licences in its source tree |
| Flips | No (optional user tool) | No | GPL-3.0-or-later |
| GitHub Actions | Runner images only | No | MIT for the actions |
| Python standard library | No | No | PSF licence |
| Reformon's own work | n/a | Yes | GPL-3.0, see `LICENSE` |
