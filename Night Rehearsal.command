#!/bin/zsh
set -e
cd "$(dirname "$0")"
make -s build/night-rehearsal
export EISENBERG_ASSETS="$PWD/assets"
exec ./build/night-rehearsal
