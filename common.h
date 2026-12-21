#ifndef COMMON_H
#define COMMON_H

#define KIBIBYTES(a) ((a) * 1024)
#define ASSERT(expr) (expr) ? 0 : *(int *)0 = 0;
#define ARRAY_LEN(a) sizeof((a)) / sizeof((a)[0])

#endif // COMMON_H
