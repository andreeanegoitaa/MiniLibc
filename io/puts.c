#include <stdio.h>
#include <stddef.h>
#include "errno.h"

extern long syscall(long number, ...);
#define STDOUT 1

int puts(const char *s)
{
    const char *p = s;
    size_t len = 0;

    while (*p++) len++;

    long ret = syscall(1 , STDOUT, s, len);
    if (ret < 0) {
        errno = -ret;
        return -1;
    }

    char newline = '\n';
    ret = syscall(1, STDOUT, &newline, 1);
    if (ret < 0) {
        errno = -ret;
        return -1;
    }

    return 0;
}
