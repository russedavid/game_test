#!/bin/zsh
set -e
cd "$(dirname "$0")"
make -s build/story-desk
exec ./build/story-desk
