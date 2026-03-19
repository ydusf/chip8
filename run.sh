#!/bin/zsh

set -e

echo "Compiling..."

g++ -std=c++23 src/*.cpp \
    -I./lib/SDL/include \
    ./lib/SDL/build/libSDL2-2.0.dylib \
    -Wl,-rpath,./lib/SDL/build \
    -o main

echo "Running..."
./main