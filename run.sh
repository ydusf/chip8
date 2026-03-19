#!/bin/zsh

set -e

echo "Compiling..."

g++ -std=c++23 src/*.cpp \
    -I./lib/SDL/include \
    -L./lib/SDL/build \
    -Wl,-rpath,./lib/SDL/build \
    -lSDL2 -lSDL2main \
    -o main

echo "Running..."
./main