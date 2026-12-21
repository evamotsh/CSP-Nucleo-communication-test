#!/bin/bash

# Get the absolute path to the comm-test project
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"

# Select board
BOARD="nucleo_l496zg"

# Build application
west build -p always -b "$BOARD" "$PROJECT_DIR" -d "$PROJECT_DIR/build_l496zg"

# west build -p always -b nucleo_l496zg 