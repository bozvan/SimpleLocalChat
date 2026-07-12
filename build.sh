#!/bin/bash

echo "=== BUILDING... ==="

rm -rf ./build
mkdir build
cd build
cmake ..
cmake --build .
cd ..