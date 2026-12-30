# How the engine is compiled

Altisono ships Bungee as one WebAssembly file:

- size 69,375 bytes
- sha256 `d894238e7420cc984032d6e355bb18a0db3c74792207bf8454dbd93423889aa2`
- version string inside it: `v2.4.24-mpa-loop1-wasm`

## Toolchain

Emscripten **6.0.6**
(`ce75e06884093bcefb86a6b8fd56a5d62a4cc245`), with `emcc` and `em++` on the
path. The build ran on Ubuntu under Windows Subsystem for Linux.

## What this archive does not contain

The shipped file also links one file of Altisono's own, a C++ wrapper
(`bungee_wasm.cpp`) that offers the engine to the browser. It is a separate
file, not part of Bungee and not a modification of it, and it is not published
here. So this archive gives you all of the MPL-2.0 covered source and the
settings it is compiled with, but **not** a byte-for-byte rebuild of the
shipped file. To use the compiled library, link it with your own wrapper.

## Compiling the covered source

`source/` already has the changes applied; do not apply the patch again. Run
from the folder that holds `source/`:

```sh
export LC_ALL=C
SRC="$PWD/source"
mkdir -p build
MAP="-ffile-prefix-map=$SRC=/bungee"

# pffft (C)
for name in pffft fftpack; do
  emcc -c -O3 -ffast-math -fno-finite-math-only -fno-exceptions "$MAP" \
    "$SRC/submodules/pffft/$name.c" -o "build/$name.o"
done

# Bungee (C++20)
for file in "$SRC"/src/*.cpp; do
  em++ -c -O3 -std=c++20 -fno-exceptions -fno-rtti -fwrapv "$MAP" \
    -DBUNGEE_VISIBILITY= \
    -DBUNGEE_SELF_TEST=0 \
    -Deigen_assert=BUNGEE_ASSERT1 \
    -DEIGEN_DONT_PARALLELIZE=1 \
    '-DBUNGEE_VERSION="v2.4.24-mpa-loop1-wasm"' \
    -DBUNGEE_UNITY_GLIDE_MILLISECONDS=150 \
    -I "$SRC" -I "$SRC/submodules" -I "$SRC/submodules/eigen" \
    "$file" -o "build/$(basename "$file" .cpp).o"
done
```

## Linking

The shipped file is linked with `em++` at `-O3`, from the objects above and the
wrapper, with:

```
--no-entry
-s STANDALONE_WASM=1
-s ALLOW_MEMORY_GROWTH=1
-s INITIAL_MEMORY=33554432
-s EXPORTED_FUNCTIONS=<the functions the wrapper offers>
```

The result is a bare WebAssembly module with no JavaScript glue code.
