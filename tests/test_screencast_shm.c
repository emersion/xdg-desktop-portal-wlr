#define _GNU_SOURCE

#include "screencast_shm.h"

#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int fail(const char *message) {
	fprintf(stderr, "%s: %s\n", message, strerror(errno));
	return 1;
}

int main(int argc, char **argv) {
	const int expect_fallback = argc == 2 && strcmp(argv[1], "fallback") == 0;
	if (argc > 2 || (argc == 2 && !expect_fallback)) {
		fprintf(stderr, "usage: %s [fallback]\n", argv[0]);
		return 2;
	}

	const off_t size = 4096;
	int fd = xdpw_create_sized_shm(size);
	if (fd < 0) {
		return fail("xdpw_create_sized_shm failed");
	}

	struct stat st;
	if (fstat(fd, &st) < 0) {
		close(fd);
		return fail("fstat failed");
	}
	if (st.st_size != size || !S_ISREG(st.st_mode)) {
		fprintf(stderr, "unexpected buffer type or size: mode=%o size=%jd\n",
			st.st_mode, (intmax_t)st.st_size);
		close(fd);
		return 1;
	}

	char byte = 'x';
	if (pwrite(fd, &byte, sizeof(byte), 0) != sizeof(byte)) {
		close(fd);
		return fail("buffer is not writable");
	}

	int seals = fcntl(fd, F_GET_SEALS);
	if (expect_fallback) {
		if ((seals < 0 && errno != EINVAL) ||
				(seals >= 0 && (seals & (F_SEAL_SHRINK | F_SEAL_WRITE)) != 0)) {
			fprintf(stderr, "unexpected seals on shm_open fallback FD (seals=%d, errno=%d)\n",
				seals, errno);
			close(fd);
			return 1;
		}
	} else {
		if (seals < 0) {
			close(fd);
			return fail("F_GET_SEALS failed for memfd");
		}
		if ((seals & F_SEAL_SHRINK) == 0) {
			fprintf(stderr, "memfd is missing F_SEAL_SHRINK\n");
			close(fd);
			return 1;
		}
		if ((seals & F_SEAL_WRITE) != 0) {
			fprintf(stderr, "memfd unexpectedly has F_SEAL_WRITE\n");
			close(fd);
			return 1;
		}
		if (ftruncate(fd, size - 1) == 0) {
			fprintf(stderr, "shrinking the sealed memfd unexpectedly succeeded\n");
			close(fd);
			return 1;
		}
		if (fstat(fd, &st) < 0 || st.st_size != size) {
			close(fd);
			return fail("sealed memfd size changed");
		}
	}

	if (close(fd) < 0) {
		return fail("close failed");
	}
	return 0;
}
