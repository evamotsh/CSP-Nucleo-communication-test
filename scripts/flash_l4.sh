#!/bin/bash
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"

west flash -d "$PROJECT_DIR/build_l496zg" --dev-id 066FFF535351717867203747
