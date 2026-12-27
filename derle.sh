#!/bin/sh
# Gerekli: mingw-w64 (gcc, g++, windres)
set -e
F="-O2 -s -static-libgcc -fno-ident -ffunction-sections -fdata-sections -Wl,--gc-sections -Wl,--no-insert-timestamp"
x86_64-w64-mingw32-gcc $F -shared -o hook.dll hook.c -luser32
x86_64-w64-mingw32-windres r.rc r.o
x86_64-w64-mingw32-g++ $F -static-libstdc++ -mwindows -municode -o KingdomTwoCrownsTrainer.exe main.cpp r.o -lgdiplus -lgdi32 -lwinmm -lshlwapi -lole32 -lwinhttp -ladvapi32
rm r.o hook.dll
