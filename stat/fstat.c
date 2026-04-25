// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <internal/types.h>
#include <errno.h>

int fstat(int fd, struct stat *st)
{
	/* TODO: Implement fstat(). */
	long result = syscall(__NR_fstat, fd, st);

	if (result >= 0)
		return 0;

	errno = -result;
	return -1;
}
