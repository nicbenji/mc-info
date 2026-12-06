#!/usr/bin/env bash
 
ROOT="$(cd "$(dirname "$0")" && pwd)"
BUILD_PATH="$ROOT/build"
ASSET_PATH="$ROOT/assets"
PROJECT_NAME="mcinf"
MAIN_FILE="$ROOT/src/main.c"
LIBS=""
COMPILE_FLAGS="-DBUILD_DEBUG=1"
DEBUG_FLAGS="-g3 -ggdb -O0 -fsanitize=address,undefined"
OPTIMIZATION_FLAGS="-fbuiltin -fno-exceptions -fno-rtti -fno-omit-frame-pointer"
WARNINGS="-Wall -Werror=vla -Wextra -pedantic -Wshadow -Wsign-conversion -Wno-undef
    -Wno-unused-function -Wno-unused-variable"

if [[ ! -d $BUILD_PATH ]]; then
    mkdir $BUILD_PATH
fi
cd $BUILD_PATH

clang $COMPILE_FLAGS $WARNINGS $DEBUG_FLAGS $OPTIMIZATION_FLAGS $MAIN_FILE \
    -o $PROJECT_NAME.out
