#!/bin/bash

# Exit on error
set -e

# Build the project first
./build.sh

# Run the project
echo "Starting Cards..."
if [[ "$OSTYPE" == "darwin"* ]]; then
    ./build/Cards
elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
    ./build/Cards
else
    # Assume windows/other
    ./build/Cards.exe
fi
