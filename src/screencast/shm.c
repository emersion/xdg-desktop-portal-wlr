#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include "screencast_shm.h"

#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include "string_util.h"

static int anonymous_shm_open(void) {
	char name[] = "/xdpw-shm-XXXXXX";
	int retries = 100;

	do {
		randname(name + strlen(name) - 6);

		--retries;
		// shm_open guarantees that O_CLOEXEC is set
		int fd = shm_open(name, O_RDWR | O_CREAT | O_EXCL, S_IRUSR | S_IWUSR);
		if (fd >= 0) {
			shm_unlink(name);
			return fd;
		}
	} while (retries > 0 && errno == EEXIST);

	return -1;
}

int xdpw_create_sized_shm(off_t size) {
#if defined(__linux__) && defined(MFD_ALLOW_SEALING) && defined(F_ADD_SEALS) && defined(F_SEAL_SHRINK)
	int memfd = memfd_create("xdpw-shm", MFD_CLOEXEC | MFD_ALLOW_SEALING);
	if (memfd >= 0) {
		if (ftruncate(memfd, size) == 0 &&
				fcntl(memfd, F_ADD_SEALS, F_SEAL_SHRINK) == 0) {
			return memfd;
		}
		close(memfd);
	}
#endif
	int fd = anonymous_shm_open();
	if (fd >= 0 && ftruncate(fd, size) < 0) {
		close(fd);
		return -1;
	}
	return fd;
}
