CFLAGS:=-std=c++23 -Wall -Wextra -Werror -pedantic-errors
LDFLAGS:= -lwayland-client

build: platform_linux.cpp
	g++ $(CFLAGS) platform_linux.cpp -o chip8_linux_x64 $(LDFLAGS)
