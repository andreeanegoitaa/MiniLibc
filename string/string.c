// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	/* TODO: Implement strcpy(). */

	char *dest_ptr = destination;

	while (*source != '\0') {
		*dest_ptr = *source;
		dest_ptr++;
		source++;
	}

	*dest_ptr = '\0';

	destination = dest_ptr;

	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncpy(). */

	char *dest_ptr = destination;

	while (len > 0 && *source != '\0') {
		*dest_ptr = *source;
		dest_ptr++;
		source++;
		len--;
	}
	   while (len > 0) {
        *dest_ptr = '\0';
        dest_ptr++;
        len--;
    }

	return destination;
}

char *strcat(char *destination, const char *source)
{
	/* TODO: Implement strcat(). */

	char *dest_ptr = destination;

	while (*dest_ptr != '\0') {
		dest_ptr++;
	}

	while (*source != '\0') {
		*dest_ptr = *source;
		dest_ptr++;
		source++;
	}

	*dest_ptr = '\0';

	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncat(). */

	char *dest_ptr = destination;

	while (*dest_ptr != '\0') {
		dest_ptr++;
	}

	while (len > 0 && *source != '\0') {
		*dest_ptr = *source;
		dest_ptr++;
		source++;
		len--;
	}

	*dest_ptr = '\0';

	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	/* TODO: Implement strcmp(). */
	while (*str1 != '\0' && *str2 != '\0') {
		if (*str1 != *str2) {
			if (*str1 < *str2) {
				return -1;
			} else {
				return 1;
			}
			}
			str1++;
			str2++;
		}

		if (*str1 == '\0' && *str2 == '\0') {
			return 0;
		}

		if(*str2 == '\0') {
			return 1;
		}

	return -1;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	/* TODO: Implement strncmp(). */

	size_t i = 0;

	while (i < len && *str1 != '\0' && *str2 != '\0') {
			if (*str1 != *str2) {
				if (*str1 < *str2) {
					return -1;
				} else {
					return 1;
				}
				}
				str1++;
				str2++;
				i++;
			}

			if (*str1 == *str2 || i == len) {
				return 0;
			}

			if(*str2 == '\0') {
				return 1;
			}

	return -1;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	/* TODO: Implement strchr(). */

	while (*str != '\0') {
		if (*str == (char)c) {
			return (char *)str;
		}
		str++;
	}

	return NULL;
}

char *strrchr(const char *str, int c)
{
	/* TODO: Implement strrchr(). */
	const char *last_occurrence = NULL;

	while (*str != '\0') {
		if (*str == (char)c) {
			last_occurrence = str;
		}
		str++;
	}
	if (last_occurrence != NULL) {
		return (char *)last_occurrence;
	}
	return NULL;
}

char *strstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strstr(). */

	while (*haystack != '\0') {
		const char *h = haystack;
		const char *n = needle;

		while (*h != '\0' && *n != '\0' && *h == *n) {
			h++;
			n++;
		}

		if (*n == '\0') {
			return (char *)haystack;
		}

		haystack++;
	}
	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strrstr(). */
	const char *last_occurrence = NULL;

	while (*haystack != '\0') {
		const char *h = haystack;
		const char *n = needle;

		while (*h != '\0' && *n != '\0' && *h == *n) {
			h++;
			n++;
		}

		if (*n == '\0') {
			last_occurrence = haystack;
		}

		haystack++;
	}

	if (last_occurrence != NULL) {
		return (char *)last_occurrence;
	}

	return NULL;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memcpy(). */
	unsigned char *dest_ptr = (unsigned char *)destination;
	const unsigned char *src_ptr = (const unsigned char *)source;

	for (size_t i = 0; i < num; i++) {
		dest_ptr[i] = src_ptr[i];
	}

	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memmove(). */
	unsigned char *dest_ptr = (unsigned char *)destination;
	const unsigned char *src_ptr = (const unsigned char *)source;
	if (dest_ptr < src_ptr) {
		for (size_t i = 0; i < num; i++) {
			dest_ptr[i] = src_ptr[i];
		}
	} else if (dest_ptr > src_ptr) {
		for (size_t i = num; i > 0; i--) {
			dest_ptr[i - 1] = src_ptr[i - 1];
		}
	}

	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	/* TODO: Implement memcmp(). */
	const unsigned char *p1 = (const unsigned char *)ptr1;
	const unsigned char *p2 = (const unsigned char *)ptr2;

	for (size_t i = 0; i < num; i++) {
		if (p1[i] == p2[i]) {
			return 0;
		} else if (p1[i] > p2[i]) {
			return 1;
		}
	}

	return -1;
}

void *memset(void *source, int value, size_t num)
{
	/* TODO: Implement memset(). */
	unsigned char *src_ptr = (unsigned char *)source;

	for (size_t i = 0; i < num; i++) {
		src_ptr[i] = (unsigned char)value;
	}

	return source;
}
