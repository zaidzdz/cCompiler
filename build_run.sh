#!/bin/bash
src_dir="src"
mkdir -p build
clang++ "$src_dir/main.cpp" -o build/main && ./build/main
