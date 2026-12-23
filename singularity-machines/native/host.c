#define _GNU_SOURCE
#include "host.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <unistd.h>

#if defined(__has_include)
#if __has_include("singularity_machines_build.h")
#include "singularity_machines_build.h"
#endif
#endif

#ifndef MACHINES_SYSCONFDIR
#define MACHINES_SYSCONFDIR "/etc"
#endif
#ifndef MACHINES_DATADIR
#define MACHINES_DATADIR "/usr/share"
#endif
#ifndef MACHINES_DEFAULT_BACKEND
#define MACHINES_DEFAULT_BACKEND "auto"
#endif
#ifndef MACHINES_DEFAULT_QEMU
#define MACHINES_DEFAULT_QEMU ""
#endif
#ifndef MACHINES_FIRMWARE_DIRS
#define MACHINES_FIRMWARE_DIRS ""
#endif
#ifndef MACHINES_OSINFO_DIRS
#define MACHINES_OSINFO_DIRS ""
#endif
#ifndef MACHINES_LIBVIRT
#define MACHINES_LIBVIRT 1
#endif

const char *machines_sysconfdir(void) { return MACHINES_SYSCONFDIR; }

const char *machines_datadir(void) { return MACHINES_DATADIR; }

const char *machines_default_backend(void) { return MACHINES_DEFAULT_BACKEND; }

const char *machines_default_qemu(void) { return MACHINES_DEFAULT_QEMU; }

const char *machines_firmware_dirs(void) { return MACHINES_FIRMWARE_DIRS; }

const char *machines_osinfo_dirs(void) { return MACHINES_OSINFO_DIRS; }

int32_t machines_has_libvirt(void) { return MACHINES_LIBVIRT; }

const char *machines_architecture(void) {
    static struct utsname names;
    if (uname(&names) != 0) return "";
    return names.machine;
}

int32_t machines_access(const char *path, int32_t mode) { return access(path, mode); }

int32_t machines_terminate(int32_t pid) {
    if (pid <= 1) return -1;
    return kill(pid, SIGTERM);
}

int32_t machines_port_free(uint16_t port) {
    struct sockaddr_in address;
    int fd = socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, IPPROTO_TCP);
    int bound;
    if (fd < 0) return 0;
    memset(&address, 0, sizeof address);
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    bound = bind(fd, (struct sockaddr *)&address, sizeof address);
    close(fd);
    return bound == 0;
}

int32_t machines_make_directory(const char *path, uint32_t mode) { return mkdir(path, (mode_t)mode); }
