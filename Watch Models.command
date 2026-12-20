#!/bin/zsh
set -eu
cd "${0:A:h}"
if [[ ! -x build/atelier/bin/python ]]; then
  ./tools/asset setup
fi
./tools/asset watch
