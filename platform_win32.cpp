
#include "chip8.h"

#include <memory.h>
#include <Windows.h>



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
static void
win32_start_perf_clock()
{
    LARGE_INTEGER last_counts;
    QueryPerformanceCounter(&last_counts);
}

static void
win32_end_perf_clock()
{
    LARGE_INTEGER end_counts;
    QueryPerformanceCounter(&end_counts);

    long long elapsed_counts = end_counts.QuadPart - last_counts.QuadPart;
    float elapsed_seconds = ((float)elapsed_counts) / perf_freq.QuadPart;

    while (elapsed_seconds < target_seconds_per_frame) {
        QueryPerformanceCounter(&end_counts);
        elapsed_counts = end_counts.QuadPart - last_counts.QuadPart;
        elapsed_seconds = ((float)elapsed_counts) / perf_freq.QuadPart;
    }

}

int WINAPI
WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine)
{
   return 0;
}
