#define _GNU_SOURCE

#include <errno.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>

int memfd_create(const char *name, unsigned int flags) {
	if (name != NULL && strcmp(name, "xdpw-shm") == 0) {
		errno = ENOSYS;
		return -1;
	}

	return syscall(SYS_memfd_create, name, flags);
}
