#!/bin/bash

echo "=== CONFIG... ==="

rm -rf ./build
mkdir build
cd build
cmake ..
cd ..