#!/bin/bash

set -e

cmake -S . -B build
cmake --build build -j$(nproc)

SDL_VIDEODRIVER=x11 ./build/boreal
