#!/usr/bin/env bash
set -euo pipefail

# Set this to the directory containing the png2asset binary
PNG2ASSET_HOME="/var/home/max/Programs/GameBoyDev/gbdk/bin/"

SPRITES_DIR="./art/sprites"
RES_DIR="./res"
TMP_DIR="./.png2asset_tmp"

mkdir -p "$RES_DIR" "$TMP_DIR"

# Ensure temporary files are cleaned up on exit
trap 'rm -rf "$TMP_DIR"' EXIT

shopt -s nullglob
png_files=("$SPRITES_DIR"/*.png)

if [ ${#png_files[@]} -eq 0 ]; then
  echo "No .png files found in $SPRITES_DIR"
  exit 0
fi

for png_path in "${png_files[@]}"; do
  filename="$(basename "$png_path")"
  stem="${filename%.png}"

  # Match an "AxB" dimension token (e.g., 8x16, 16x16, 32x32)
  if [[ "$stem" =~ ^(.*)_([0-9]+)x([0-9]+)$ ]]; then
    base_name="${BASH_REMATCH[1]}"
    width="${BASH_REMATCH[2]}"
    height="${BASH_REMATCH[3]}"
  elif [[ "$stem" =~ ([0-9]+)x([0-9]+) ]]; then
    width="${BASH_REMATCH[1]}"
    height="${BASH_REMATCH[2]}"
    # Strip the matched AxB token and any adjacent underscores
    base_name="${stem/${BASH_REMATCH[0]}/}"
    base_name="${base_name//__/_}"
    base_name="${base_name#_}"
    base_name="${base_name%_}"
  else
    echo "Skipping '$filename': no AxB dimensions found in filename." >&2
    continue
  fi

  # Stage a clean-named copy in TMP_DIR so png2asset generates headers/files
  # using base_name rather than the AxB-suffixed filename
  staged_png="$TMP_DIR/${base_name}.png"
  cp "$png_path" "$staged_png"

  echo "Converting '$filename' (${width}x${height}) -> '$base_name'..."
  "$PNG2ASSET_HOME/png2asset" "$staged_png" -sw "$width" -sh "$height" -spr8x16 -noflip

  # Move generated output files (excluding the staged input copy) to ./res/
  for generated in "$TMP_DIR"/*; do
    if [ "$generated" != "$staged_png" ] && [ -e "$generated" ]; then
      mv -f "$generated" "$RES_DIR/"
    fi
  done

  rm -f "$staged_png"
done

echo "Done. Output files are in $RES_DIR"