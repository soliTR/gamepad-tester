#!/bin/sh
# Renders the PNG sizes of the app icon from its SVG source.
# Run it after changing data/icons/io.github.soliTR.gamepad-tester.svg and commit the PNGs,
# so that building and installing needs no SVG renderer.
#
# Usage: scripts/render-icons.sh   (needs rsvg-convert from librsvg)
set -eu

cd "$(dirname "$0")/.."
svg=data/icons/io.github.soliTR.gamepad-tester.svg
for size in 32 48 64 128 256 512; do
    rsvg-convert -w "$size" -h "$size" "$svg" -o "data/icons/io.github.soliTR.gamepad-tester-$size.png"
done
