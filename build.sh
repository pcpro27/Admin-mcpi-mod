#!/bin/bash
set -e

CMAKE=$(find /home/tiago-moulin/Android/Sdk/cmake -name cmake -type f 2>/dev/null | head -1)
if [ -z "$CMAKE" ]; then
    CMAKE=$(which cmake 2>/dev/null || echo "")
fi
if [ -z "$CMAKE" ]; then
    echo "cmake introuvable. Installe-le avec: sudo apt install cmake"
    exit 1
fi

DIR="$(dirname "$0")"
BUILD="$DIR/build"
rm -rf "$BUILD"
mkdir -p "$BUILD"
cd "$BUILD"

"$CMAKE" -G "Unix Makefiles" ..
"$CMAKE" --build .

echo ""
echo "Compilation terminee !"
echo "Fichier: $BUILD/libadmin-mod.so"
echo ""
echo "Copie-le dans le dossier mods de MCPI-Reborn :"
echo "cp $BUILD/libadmin-mod.so ~/.minecraft-pi/mods/"
