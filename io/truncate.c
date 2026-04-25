// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

int truncate(const char *path, off_t length)
{
	/* TODO: Implement truncate(). */

	long ret = syscall(76, path, length);  // syscall truncate

	if (ret >= 0) {
		return 0;
	}

	errno = -ret;

	return -1;
}
