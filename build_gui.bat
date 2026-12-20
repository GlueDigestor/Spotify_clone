@echo off
setlocal
set MINGW=C:\Program Files\CodeBlocks\MinGW\bin
"%MINGW%\gcc.exe" -O2 -c miniaudio.c -o miniaudio.o
if %errorlevel% neq 0 exit /b %errorlevel%

"%MINGW%\g++.exe" -std=c++17 -O2 -static -static-libgcc -static-libstdc++ -Ivendor -Ivendor\webview2\include ^
  main.cpp Song.cpp Playlist.cpp SongTree.cpp SongBST.cpp SongStack.cpp Files.cpp Menu.cpp PlayerEngine.cpp GuiApp.cpp miniaudio.o ^
  -o "Cooked by EUI.exe" ^
  -ladvapi32 -lole32 -loleaut32 -lshell32 -lshlwapi -luser32 -luuid -lversion -ldwmapi
if %errorlevel% neq 0 exit /b %errorlevel%

del miniaudio.o
echo Build succeeded: Cooked by EUI.exe
