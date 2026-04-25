#ifndef __TIME_H__
#define __TIME_H__

#include <internal/types.h>
#include <errno.h>

struct timespec {
    long tv_sec;   /* seconds */
    long tv_nsec;  /* nanoseconds */
};

int nanosleep(const struct timespec *req, struct timespec *rem);
unsigned int sleep(unsigned int seconds);

#endif /* __TIME_H__ */
