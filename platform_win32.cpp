#include "chip8.cpp"

#include <memory.h>
#include <Windows.h>
#include <wingdi.h>
#include <winuser.h>

#define TERMINAL_GREEN_R 0x18
#define TERMINAL_GREEN_G 0xE6
#define TERMINAL_GREEN_B 0x99
#define BLACK 0x0

static bool g_running {true};

struct Win32PerfClock {
    LARGE_INTEGER perf_freq {};
    LARGE_INTEGER start_ticks {};
    LARGE_INTEGER last_ticks {};
};

static inline void
win32PerfClockInit(Win32PerfClock& clock)
{
    QueryPerformanceFrequency(&clock.perf_freq);
}

static inline void
win32PerfClockStart(Win32PerfClock& clock)
{
    QueryPerformanceCounter(&clock.start_ticks);
}

// could change the args to include what time interval we want to end on. (target_seconds_per_frame)
static void
win32PerfClockEnd(Win32PerfClock& clock)
{
    QueryPerformanceCounter(&clock.last_ticks);

    long long elapsed_ticks = clock.last_ticks.QuadPart - clock.start_ticks.QuadPart;
    float elapsed_seconds = ((float)elapsed_ticks) / clock.perf_freq.QuadPart;

    while (elapsed_seconds < TARGET_SECONDS_PER_FRAME) {
        QueryPerformanceCounter(&clock.last_ticks);
        elapsed_ticks = clock.last_ticks.QuadPart - clock.start_ticks.QuadPart;
        elapsed_seconds = ((float)elapsed_ticks) / clock.perf_freq.QuadPart;
    }
}

static void
win32ReadRom(Chip8* chip8, const char* rom_filename)
{
    HANDLE rom_handle = CreateFile(
        rom_filename, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    unsigned long err = GetLastError();

    ASSERT(err == 0);

    LARGE_INTEGER file_size {};
    GetFileSizeEx(rom_handle, &file_size);

    unsigned long bytes_read {};
    ReadFile(rom_handle, (void *)(chip8->memory + PROGRAM_BASE),
        (unsigned long)file_size.QuadPart, &bytes_read, NULL);
}

struct Win32BitmapBuffer {
    BITMAPINFO info;
    uint32_t bytes_per_pixel;
    uint32_t memory_stride;
    void* memory;
    size_t memory_size;
};

// should allocate one big memory block somewhere else
static void
win32ResizeBitmapBuffer(Win32BitmapBuffer& buffer, int32_t width, int32_t height)
{
    if (buffer.memory) {
        VirtualFree(buffer.memory, 0, MEM_RELEASE);
    }

    buffer.bytes_per_pixel = 4;
    buffer.memory_stride = width * buffer.bytes_per_pixel;

    buffer.info.bmiHeader.biWidth = width;
    buffer.info.bmiHeader.biHeight = -height;
    buffer.info.bmiHeader.biPlanes = 1;
    buffer.info.bmiHeader.biBitCount = 32;
    buffer.info.bmiHeader.biCompression = BI_RGB;
    buffer.info.bmiHeader.biSize = sizeof(buffer.info);

    // maybe we could make allocation easier if we pre-rounded on the page boundry??
    buffer.memory_size = buffer.info.bmiHeader.biWidth * buffer.info.bmiHeader.biHeight * buffer.bytes_per_pixel;
    buffer.memory = VirtualAlloc(NULL, buffer.memory_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
}

static void
win32TranslateBuffers(Win32BitmapBuffer& bitmap_buf, unsigned char* chip8_buf)
{
    unsigned char* bitmap_mem_row = (unsigned char*)bitmap_buf.memory;

    for (uint32_t chip8_y {}; chip8_y < CHIP8_BUFFER_HEIGHT; ++chip8_y) {
        uint32_t chip8_col_index = chip8_y * CHIP8_BUFFER_WIDTH;

        for (uint32_t chip8_x {}; chip8_x < CHIP8_BUFFER_WIDTH; ++chip8_x) {
            uint32_t* pixel = (uint32_t*)bitmap_mem_row;

            if (chip8_buf[chip8_col_index + chip8_x] == 1) {
                *pixel = (uint32_t)TERMINAL_GREEN_B << 24;
                *pixel |= ((uint32_t)TERMINAL_GREEN_G << 16);
                *pixel |= ((uint32_t)TERMINAL_GREEN_R);
            }
            else {
                *pixel = BLACK;
            }

            bitmap_mem_row += bitmap_buf.bytes_per_pixel;
        }
    }
}

static void
win32DisplayBuffer(HDC device_context, Win32BitmapBuffer& buf)
{
    StretchDIBits(
        device_context,
        0, 0,                                                    // window x/y
        buf.info.bmiHeader.biWidth, buf.info.bmiHeader.biHeight, // window width/height
        0, 0,                                                    // src x/y
        buf.info.bmiHeader.biWidth, buf.info.bmiHeader.biHeight, // src width/height
        buf.memory,
        &buf.info,
        DIB_RGB_COLORS,
        SRCCOPY
    );
}

LRESULT CALLBACK
win32WindowProc(HWND window_handle, UINT msg_code, WPARAM wparam, LPARAM lparam)
{
    LRESULT res {};

    switch (msg_code)
    {
    case WM_SIZE:
    {
    } break;
    case WM_CLOSE:
    {
        g_running = false;
    }
    case WM_PAINT:
    {
        PAINTSTRUCT ps {};
        HDC device_context = BeginPaint(window_handle, &ps);
        uint32_t update_width = ps.rcPaint.right - ps.rcPaint.left;
        uint32_t update_height = ps.rcPaint.bottom - ps.rcPaint.top;
        FillRect(device_context, &ps.rcPaint, (HBRUSH)(COLOR_BACKGROUND + 1));
        EndPaint(window_handle, &ps);
    } break;
    default:
    {
        res = DefWindowProc(window_handle, msg_code, wparam, lparam);
    }
    }

    return res;
}

int WINAPI
WinMain(HINSTANCE hinstance, HINSTANCE hprev_instance, PSTR ip_cmd_line, int ncmd_show)
{
    const char window_class_name[] = "Chip-8 Window";

    WNDCLASS window_class {};
    window_class.lpszClassName = window_class_name;
    window_class.hInstance = hinstance;
    window_class.lpfnWndProc = win32WindowProc;
    window_class.style = CS_HREDRAW | CS_VREDRAW;

    ATOM window_id = RegisterClass(&window_class);
    if (window_id == 0) {
        return 1; // crash
    }

    HWND window_handle = CreateWindowEx(
        0, window_class_name,
        "Chip-8", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        CW_USEDEFAULT, CW_USEDEFAULT,
        NULL, NULL,
        hinstance, NULL
    );

    if (window_handle == NULL) {
        return 1;
    }

    Win32PerfClock clock {};
    win32PerfClockInit(clock);

    Win32BitmapBuffer bitmap_buf {};
    win32ResizeBitmapBuffer(bitmap_buf, CHIP8_BUFFER_WIDTH, CHIP8_BUFFER_HEIGHT);

    Chip8 chip8 {};
    chip8Init(chip8);

    win32ReadRom(&chip8, "../IBM Logo.ch8");
    win32PerfClockStart(clock);

    while (g_running) {
        MSG msg {};

        while (PeekMessageA(&msg, window_handle, 0, 0, PM_REMOVE)) {
            switch (msg.message)
            {
            case WM_QUIT:
            {
                g_running = false;
            } break;
            default:
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
            }
        }

        uint32_t instruction_count {};
        while (instruction_count < TARGET_INSTRUCTIONS_PER_FRAME) {
            uint16_t instruction = chip8FetchInstruction(chip8);
            chip8ExecInstruction(chip8, instruction);
            chip8DecreaseTimers(chip8);
            instruction_count++;
        }

        win32TranslateBuffers(bitmap_buf, chip8.buffer);
        win32PerfClockEnd(clock);

        HDC device_context = GetDC(window_handle);
        win32DisplayBuffer(device_context, bitmap_buf);
        ReleaseDC(window_handle, device_context);
    }

    return 0;
}
