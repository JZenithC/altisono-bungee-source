# Changes to Bungee Basic v2.4.24

Bungee Basic is (c) Parabola Research Limited and licensed under the Mozilla
Public License 2.0 (`source/LICENSE`). Altisono changed five of its files in
November 2026. The changed files remain under MPL-2.0, with their upstream
copyright and licence headers intact. The changes are Altisono's, not
Parabola Research's.

The files under `source/` are the changed files exactly as Altisono compiles
them. No notice was added inside them, so that they stay identical to what is
built; this file is the notice.

| File | What changed | What for |
|---|---|---|
| `source/src/Grain.cpp` | Detects a jump of the request position and continues at the nominal hop | Keep phase continuity when a loop jumps back |
| `source/src/Grain.h` | Adds the flag that records such a jump | The same |
| `source/src/Stretcher.cpp` | Sets the frequency-bin values above the valid range to zero; passes the glide step to synthesis | Nothing is read before it is written; return to an exact copy |
| `source/src/Synthesis.cpp` | Keeps the last measured phase advance across a jump; moves leftover phase offsets to zero at unchanged speed and pitch | Phase continuity across a loop; an exact copy of the source at unchanged speed and pitch |
| `source/src/Synthesis.h` | Declares the state and the function for the two changes above | The same |

`patches/altisono-loop.patch` is the same change as a patch against the
upstream files (sha256
`3c5b02bdbe7fc0867d2dbbfd6ab1088a79c2ae1ad33f2b4544063e001ae56e71`). It is
already applied to `source/`. To see the upstream files again, reverse it on a
copy: `patch -R -p1 -d <copy of source> < patches/altisono-loop.patch`.

Every other file under `source/` is unchanged from upstream.

## A JavaScript version of the preroll arithmetic

`altisono/preroll-anchor.js` (written 2026) repeats Bungee's preroll
arithmetic (`src/Timing.cpp`, `src/Resample.h`, `src/log2.h`) in JavaScript,
for the case Altisono uses: the same input and output sample rate and the
automatic resampling mode. Altisono includes it, to know in advance the
position Bungee will report after a seek. It is under MPL-2.0.
