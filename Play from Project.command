#!/bin/zsh
set -e
cd "$(dirname "$0")"
make -s build/eisenberg
export EISENBERG_ASSETS="$PWD/assets"
exec ./build/eisenberg
