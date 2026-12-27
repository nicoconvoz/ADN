#!/usr/bin/env bash
# Builds adn.exe: first the runtime base, then the compiler that carries it inside.
cd "$(dirname "$0")" || exit 2
fasm=${FASM:-/e/DevCache/fasm/FASM.EXE}
"$fasm" base.asm base.bin && "$fasm" adn.asm adn.exe
