#!/bin/sh
# Turns the C++ code into WebAssembly and puts it in web/.
# Run it after you change anything in src/, then commit the new files in web/.
set -e
cd "$(dirname "$0")"

if ! command -v emcmake > /dev/null; then
  echo "This needs Emscripten. See: https://emscripten.org/docs/getting_started/downloads.html"
  exit 1
fi

emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release
cmake --build build-web

cp build-web/scorer.js build-web/scorer.wasm web/
cp data/american-star-ball-2026.txt web/
echo "Done. The new files are in web/."
