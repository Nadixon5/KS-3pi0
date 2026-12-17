#!/bin/bash
set -e

PROJECT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)"
OUTFILE_DIR="$PROJECT_DIR/build"

cd "$PROJECT_DIR"
"$OUTFILE_DIR"/ks3pi0