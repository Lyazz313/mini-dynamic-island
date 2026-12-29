#!/bin/sh
# Build di Linux/macOS (cross-compile) atau MSYS2. Butuh mingw-w64.
x86_64-w64-mingw32-gcc -Os -s -municode -mwindows src/pulau.c -o bin/Pulau.exe \
  -lgdi32 -lwinmm -lshell32 -ladvapi32 -lm
