// SPDX-License-Identifier: BSD-3-Clause
#include <time.h>
#include <unistd.h>
#include <internal/syscall.h>
#include <internal/types.h>
#include <errno.h>

unsigned int sleep(unsigned int seconds)
{
	struct timespec req, rem;

	req.tv_sec = seconds;
	req.tv_nsec = 0;

	int ret = nanosleep(&req, &rem);

	if (ret < 0) {
		if (errno == EINTR)
			return rem.tv_sec;
		return seconds;
	}

	return 0;
}
