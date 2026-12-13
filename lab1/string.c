#include "string.h"

int my_strncmp(const char *s1, const char *s2, unsigned int n) {
	if (n == 0)
		return 0;

	while (--n > 0 && *s1 && *s2 && (*s1 == *s2)) {
		s1++;
		s2++;
	}

	return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

int my_strcmp(const char *s1, const char *s2) {
	while (*s1 && (*s1 == *s2)) {
		s1++;
		s2++;
	}

	return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

uint32_t hex_to_u32(const char *s1, unsigned int n) {
	unsigned int val = 0;
	if (!s1) {
		return val;
	}

	for(int i = 0; i < n; i++) {
		val <<= 4;
		char c = s1[i];
		if (c >= '0' && c <= '9') {
			val |= (uint32_t)(c - '0');
		} else if (c >= 'A' && c <= 'F') {
			val |= (uint32_t)(c - 'A');
		} else if (c >= 'a' && c <= 'f') {
			val |= (uint32_t)(c - 'a');
		}
	}
	return val;
}
