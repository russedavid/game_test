#!/bin/zsh
set -e
cd "$(dirname "$0")"
make -s build/fight-practice
exec ./build/fight-practice
