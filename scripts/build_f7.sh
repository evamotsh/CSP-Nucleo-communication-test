#!/bin/bash

# Get the absolute path to the comm-test project
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"

# Select board
BOARD="nucleo_f746zg"

# Build application
west build -p always -b "$BOARD" "$PROJECT_DIR" -d "$PROJECT_DIR/build_f746zg"