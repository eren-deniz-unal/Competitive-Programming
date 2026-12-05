#!/usr/bin/env bash
# Installs the CP New Solution extension into VS Code (macOS / Linux).
set -e
src="$(cd "$(dirname "$0")" && pwd)"
ext_dir="$HOME/.vscode/extensions"
ver=$(grep -m1 '"version"' "$src/package.json" | sed -E 's/.*"version": *"([^"]+)".*/\1/')
dest="$ext_dir/local.cp-new-solution-$ver"

mkdir -p "$ext_dir"
rm -rf "$ext_dir"/local.cp-new-solution-*   # remove older copies
mkdir -p "$dest/media"
cp "$src/package.json" "$src/extension.js" "$dest/"
cp "$src/media/icon.svg" "$dest/media/"
echo "Installed to $dest"
echo "Fully restart VS Code to load it."
