@echo off
setlocal

set option=%1

set CFLAGS=-std:c++20 -nologo -WX -W4 -wd4100 -wd4189 -wd4505
set LDFLAGS=Kernel32.lib User32.lib Gdi32.lib

if "%option%" == "clean" (rmdir /s build_win32)
if "%option%" == "debug" (set CFLAGS=%CFLAGS% -Zi)

mkdir build_win32
pushd build_win32

cl %CFLAGS% ..\platform_win32.cpp %LDFLAGS%

popd
