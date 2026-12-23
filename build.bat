@echo off
setlocal

set clear_all=%1

set CFLAGS=-std:c++20 -nologo -WX -W4 -wd4100 -wd4189 -wd4505 -Zi
set LDFLAGS=Kernel32.lib User32.lib

if "%clear_all%"=="1" (rmdir /s build)

mkdir build
pushd build

cl %CFLAGS% ..\platform_win32.cpp %LDFLAGS%

popd
