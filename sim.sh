#!/bin/bash
# simulator: bash sim.sh skrip...   (keluaran /tmp/d3/*.png)
cd "$(dirname "$0")"; mkdir -p /tmp/d3; rm -f /tmp/d3/*.ppm; gcc -g -O1 -fsanitize=address,undefined -fno-sanitize=alignment -DHOST -Wall -Wno-misleading-indentation -Wno-format-truncation -Wno-unused-function src/app.c src/gambar.c src/host.c -o /tmp/d3/host || exit 1
echo "$@" | ASAN_OPTIONS=detect_leaks=0 /tmp/d3/host romfs/quran.dat ${SV:-/tmp/d3/save.dat} /tmp/d3; for f in /tmp/d3/*.ppm; do [ -f $f ] && convert $f -filter point ${f%.ppm}.png; done
