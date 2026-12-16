#!/bin/sh
# shaders: edit shaders/s.vert|frag, then regenerate src/engine/shaders.h with glslangValidator -V --vn kVert|kFrag
# needs mingw-w64 and SDL3 built for it (set PKG_CONFIG_PATH)
x86_64-w64-mingw32-g++ -std=c++20 -O3 src/main.cpp -Isrc -o ProtocolZero.exe -static -mwindows $(pkg-config --static --cflags --libs sdl3)
