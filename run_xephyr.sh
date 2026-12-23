#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
if ! command -v Xephyr >/dev/null 2>&1; then
  echo "Falta Xephyr. Instala: sudo apt install xserver-xephyr"
  exit 1
fi
if [ ! -x build/nemesis_wm ]; then
  echo "Ainda não compilaste. Segue o README.md primeiro."
  exit 1
fi
Xephyr :1 -screen 1024x768 -ac &
XPID=$!
trap 'kill "$XPID" 2>/dev/null || true' EXIT INT TERM
sleep 1
DISPLAY=:1 ./build/nemesis_wm "$PWD/config/nemesis.yml"
