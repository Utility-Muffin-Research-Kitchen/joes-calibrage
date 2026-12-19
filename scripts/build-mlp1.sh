#!/usr/bin/env bash
# Cross-build Joe's Calibrage for MLP1 or RG DS Plus inside the xylem-toolchain
# container, mounting the app and Catastrophe checkouts explicitly so linked
# worktrees and CATASTROPHE_DIR overrides work cleanly.
set -euo pipefail

APP_DIR="$(cd "$(dirname "$0")/.." && pwd)"
WORKSPACE="$(cd "$APP_DIR/.." && pwd)"   # siblings: joes-calibrage, Catastrophe, Jawaka
PLATFORM="${PLATFORM:-mlp1}"
CATASTROPHE_DIR="${CATASTROPHE_DIR:-$WORKSPACE/Catastrophe}"
CATASTROPHE_ABS="$(cd "$CATASTROPHE_DIR" && pwd)"
IMAGE="${MLP1_TOOLCHAIN_IMAGE:-ghcr.io/utility-muffin-research-kitchen/xylem-toolchain:local}"

echo "=== Building Joe's Calibrage for $PLATFORM (Catastrophe: $CATASTROPHE_ABS) ==="
docker run --rm \
	-e MLP1_BUILD_PROFILE="${MLP1_BUILD_PROFILE:-release}" \
	-e PLATFORM="$PLATFORM" \
	-v "$APP_DIR":/workspace/joes-calibrage \
	-v "$CATASTROPHE_ABS":/workspace/Catastrophe:ro \
	-w /workspace/joes-calibrage \
	"$IMAGE" \
	make -C ports/mlp1 PLATFORM="$PLATFORM" CATA="/workspace/Catastrophe"
