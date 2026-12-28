#ifndef PLATFORM_H
#define PLATFORM_H

using ptrPlatformWriteIntoGraphicsBuffer = void (*)(void* buf, size_t buf_size);

extern void platformReadFile(const char* filename, char* buffer);
extern void platformWriteIntoGraphicsBuffer(void* buf, size_t buf_size);

#endif // PLATFROM_H
