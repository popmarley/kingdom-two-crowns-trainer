#!/bin/sh
# Gerekli: mingw-w64 (gcc, g++, windres)
set -e
x86_64-w64-mingw32-gcc -O2 -s -shared -static -o hook.dll hook.c -luser32
x86_64-w64-mingw32-windres r.rc r.o
x86_64-w64-mingw32-g++ -O2 -s -static -mwindows -municode -o KingdomTwoCrownsTrainer.exe main.cpp r.o -lgdiplus -lgdi32 -lwinmm -lshlwapi -lole32 -lwinhttp
