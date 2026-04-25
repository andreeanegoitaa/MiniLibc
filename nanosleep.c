// SPDX-License-Identifier: BSD-3-Clause
#include <time.h>
#include <internal/syscall.h>
#include <internal/types.h>
#include <errno.h>

int nanosleep(const struct timespec *req, struct timespec *rem)
{
	long ret;

	if (!req) {
		errno = EFAULT;
		return -1;
	}

	ret = syscall(__NR_nanosleep, req, rem);

	if (ret < 0) {
		errno = -ret;
		return -1;
	}

	return 0;
}
