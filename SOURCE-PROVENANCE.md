# Where this source comes from

## Bungee Basic

- **Version:** v2.4.24
- **Upstream repository:** <https://github.com/bungee-audio-stretch/bungee>
- **Commit:** `746833f68a574d997ec50443e7cfd2d37b026302` (tagged `v2.4.24`
  upstream)
- **Licence:** MPL-2.0 (`source/LICENSE`, unchanged)

## Submodules at this commit

| Path | Upstream address | Commit | Licence |
|---|---|---|---|
| `source/submodules/eigen` | <https://gitlab.com/libeigen/eigen.git> | `c29c800126982c561e8d0b9255dc65474cd98de3` | Primarily MPL-2.0 (`COPYING.MPL2`); also carries `COPYING.APACHE`, `COPYING.BSD`, `COPYING.MINPACK` for some files |
| `source/submodules/pffft` | <https://bitbucket.org/jpommier/pffft.git> | `02fe7715a5bf8bfd914681c53429600f94e0f536` (tag `v1.0.0`) | FFTPACK licence, in `pffft.h` |
| `source/submodules/cxxopts` | <https://github.com/jarro2783/cxxopts.git> | `4bf61f08697b110d9e3991864650a405b3dd515d` | MIT (`LICENSE`) |

cxxopts is used only by Bungee's command-line tool. It is not compiled into
Altisono.

## Changed files

Five files differ from upstream: `source/src/Grain.cpp`,
`source/src/Grain.h`, `source/src/Stretcher.cpp`, `source/src/Synthesis.cpp`
and `source/src/Synthesis.h`. They are the upstream files with
`patches/altisono-loop.patch` applied (see [`CHANGES.md`](CHANGES.md)).
No other file under `source/` was added, removed or changed. Line endings,
licence texts and copyright notices are as upstream stores them.

## Outside `source/`

`altisono/preroll-anchor.js` is not an upstream file. Altisono wrote it to
repeat the preroll arithmetic of `src/Timing.cpp`, `src/Resample.h` and
`src/log2.h` in JavaScript; it is published under MPL-2.0 with the upstream
copyright line. The function is as it stands in Altisono.

## How it was put together

Upstream Bungee was checked out at the commit above with its three submodules,
and each submodule was stored as an ordinary folder of its files. That is why
this repository's Git tree is not the same as upstream's, although the file
contents are. All 1,966 upstream files were checked against their upstream Git
objects, and their Git modes against upstream's (`SOURCE-GIT-MODES.txt`). The
patch was then applied to the five files.
