#!/bin/bash
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"

west flash -d "$PROJECT_DIR/build_f746zg" --dev-id 066FFF565251887067044735