# Bungee source used by Altisono

This repository holds the source of **Bungee Basic**, the audio
time-stretch and pitch-shift engine, as it is compiled into Altisono, a practice app for musicians. Apart from the one file named
below, it is not the source of Altisono itself, which is separate and
proprietary.

## What this is

Bungee Basic **v2.4.24** (upstream commit
[`746833f68a574d997ec50443e7cfd2d37b026302`](https://github.com/bungee-audio-stretch/bungee/tree/746833f68a574d997ec50443e7cfd2d37b026302),
(c) Parabola Research Limited) **with five files changed by Altisono**. See
[`CHANGES.md`](CHANGES.md) for which files, what for and when.

One part of Altisono itself is here too:
[`altisono/preroll-anchor.js`](altisono/preroll-anchor.js), a JavaScript
function that repeats Bungee's preroll arithmetic. It is under MPL-2.0.

Bungee's submodules Eigen, pffft and cxxopts are included unchanged, as
ordinary folders, at the versions that commit names, so nothing has to be
fetched from elsewhere. See [`SOURCE-PROVENANCE.md`](SOURCE-PROVENANCE.md).

[`BUILDING.md`](BUILDING.md) says how the source is compiled, with which
Emscripten version, and gives the sha256 of the shipped binary.

## Licences

Nothing here is relicensed. Each component stays under its own licence, as its
files under `source/` state: Bungee and Eigen under MPL-2.0 (Eigen also
carries files under other licences, see its `COPYING` files), pffft under the
FFTPACK licence (in `pffft.h`), cxxopts under MIT. Altisono's changes to
Bungee are under MPL-2.0. Altisono is not affiliated with or endorsed by any
of these projects.

## Contents

```
README.md                 this file
CHANGES.md                what was changed, what for, when
BUILDING.md               how it is compiled
SOURCE-PROVENANCE.md      upstream addresses and versions, how this was made
SHA256SUMS                hash of the published patch
SOURCE-SHA256SUMS.txt     hash of every file under source/
SOURCE-GIT-MODES.txt      Git mode (644 or 755) of every file
patches/                  the change as a patch against upstream
altisono/                 Bungee's preroll arithmetic in JavaScript
source/                   Bungee v2.4.24 with the change applied
  submodules/eigen        unchanged
  submodules/pffft        unchanged
  submodules/cxxopts      unchanged
```

## Version

**`bungee-v2.4.24-altisono-1`**: the source described above. The sha256 of its
archive is given with the release and in Altisono's third-party notices (a file
inside the archive cannot hold its own hash).

With thanks to Parabola Research, the makers of Bungee.
