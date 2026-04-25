// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

void *malloc(size_t size)
{
	/* TODO: Implement malloc(). */

		void *ptr;

	if (size == 0) {
		errno = EINVAL;
		return NULL;
	}

	ptr = mmap(NULL, size, PROT_READ | PROT_WRITE,
			   MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

	if (ptr == MAP_FAILED) {
		errno = ENOMEM;
		return NULL;
	}

	if (mem_list_add(ptr, size) < 0) {
		munmap(ptr, size);
		errno = ENOMEM;
		return NULL;
	}

	return ptr;

	return NULL;
}

void *calloc(size_t nmemb, size_t size)
{
	/* TODO: Implement calloc(). */

	void *ptr;
	size_t total_size;

	if (nmemb == 0 || size == 0)
		return NULL;

	if (__builtin_mul_overflow(nmemb, size, &total_size)) {
		errno = ENOMEM;
		return NULL;
	}

	ptr = malloc(total_size);
	if (ptr == NULL)
		return NULL;

	memset(ptr, 0, total_size);

	return ptr;


	return NULL;
}

void free(void *ptr)
{
	/* TODO: Implement free(). */
	struct mem_list *item;

	if (ptr == NULL)
		return;

	item = mem_list_find(ptr);
	if (item == NULL) {
		return;
	}

	munmap(item->start, item->len);

	mem_list_del(ptr);

	return;
}

void *realloc(void *ptr, size_t size)
{
	/* TODO: Implement realloc(). */

	struct mem_list *item;
	void *new_ptr;
	size_t copy_size;

	if (ptr == NULL)
		return malloc(size);

	if (size == 0) {
		free(ptr);
		return NULL;
	}

	item = mem_list_find(ptr);
	if (item == NULL) {
		errno = EINVAL;
		return NULL;
	}

	new_ptr = malloc(size);
	if (new_ptr == NULL)
		return NULL;

	copy_size = (size < item->len) ? size : item->len;
	memcpy(new_ptr, ptr, copy_size);

	free(ptr);

	return new_ptr;

	return NULL;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	/* TODO: Implement reallocarray(). */

	size_t total_size;

	if (__builtin_mul_overflow(nmemb, size, &total_size)) {
		errno = ENOMEM;
		return NULL;
	}

	return realloc(ptr, total_size);

	return NULL;
}
