#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
if [ ! -x build/nemesis_wm ]; then
  echo "Compila primeiro: cmake -S . -B build && cmake --build build"
  exit 1
fi
exec startx "$PWD/build/nemesis_wm $PWD/config/nemesis.yml" -- :0
