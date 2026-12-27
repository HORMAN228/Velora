set -eu
windres app.rc -O coff -o app.o
g++ -std=c++17 -Os -s -static -municode -mwindows Velora.cpp app.o -o Velora.exe -lwinhttp -ldwmapi -lgdi32 -lgdiplus -lshlwapi -ladvapi32
