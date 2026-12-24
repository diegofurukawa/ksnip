#!/bin/bash
# Builds and tests ksnip and creates the .deb and the AppImage in build/packages.
# Only Docker is required. Usage: packaging/build.sh [version suffix, e.g. mod1]
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
suffix="${1:-dev}"
output="$root/build/packages"

if [[ ! "$suffix" =~ ^[a-z][a-z0-9.]*$ ]]; then
	echo "Invalid version suffix '$suffix', expected something like mod1." >&2
	exit 1
fi

mkdir -p "$output"
docker build -t ksnip-packaging "$root/packaging"
docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp \
	-v "$root:/src:ro" -v "$output:/out" \
	ksnip-packaging bash /src/packaging/package.sh "$suffix"

echo "Packages created in $output:"
ls -lh "$output"
