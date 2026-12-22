
#include "chip8.h"

#include <memory.h>
#include <Windows.h>

struct Win32PerfClock {
    LARGE_INTEGER perf_freq {};
    LARGE_INTEGER start_ticks {};
    LARGE_INTEGER last_ticks {};
};

static inline void
win32_perf_clock_init(Win32PerfClock& clock)
{
    QueryPerformanceFrequency(&clock.perf_freq);
}

static inline void
win32_perf_clock_start(Win32PerfClock& clock)
{
    QueryPerformanceCounter(&clock.start_ticks);
}

static void
win32_perf_clock_end(Win32PerfClock& clock)
{
    QueryPerformanceCounter(&clock.last_ticks);

    long long elapsed_ticks = clock.last_ticks.QuadPart - clock.start_ticks.QuadPart;
    float elapsed_seconds = ((float)elapsed_ticks) / clock.perf_freq.QuadPart;

    while (elapsed_seconds < target_seconds_per_frame) {
        QueryPerformanceCounter(&clock.last_ticks);
        elapsed_ticks = clock.last_ticks.QuadPart - clock.start_ticks.QuadPart;
        elapsed_seconds = ((float)elapsed_ticks) / clock.perf_freq.QuadPart;
    }

}

static void
win32_read_rom(Chip8* chip_8, const char* rom_filename)
{
    HANDLE rom_handle = CreateFile(rom_filename, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    unsigned long err = GetLastError();

    LARGE_INTEGER file_size {};
    GetFileSizeEx(rom_handle, &file_size);

    unsigned long bytes_read {};
    ReadFile(rom_handle, (void *)(chip_8->memory + PROGRAM_BASE),
        (unsigned long)file_size.QuadPart, &bytes_read, NULL);
}

LRESULT CALLBACK
win32_window_proc(HWND window_handle, UINT msg_code, WPARAM wparam, LPARAM lparam)
{
    return 0;
}

int WINAPI
WinMain(HINSTANCE hinstance, HINSTANCE hprev_instance, PSTR ip_cmd_line, int ncmd_show)
{
    Win32PerfClock clock {};
    win32_perf_clock_init(clock);

    WNDCLASS window_class {};
    window_class.lpszClassName = "Chip-8";
    window_class.hInstance = hinstance;
    window_class.lpfnWndProc = win32_window_proc;
    window_class.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;

    return 0;
}
