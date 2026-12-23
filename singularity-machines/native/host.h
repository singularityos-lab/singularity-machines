#ifndef MACHINES_HOST_H
#define MACHINES_HOST_H

#include <stdint.h>

const char *machines_sysconfdir(void);
const char *machines_datadir(void);
const char *machines_default_backend(void);
const char *machines_default_qemu(void);
const char *machines_firmware_dirs(void);
const char *machines_osinfo_dirs(void);
int32_t machines_has_libvirt(void);
const char *machines_architecture(void);
int32_t machines_access(const char *path, int32_t mode);
int32_t machines_terminate(int32_t pid);
int32_t machines_port_free(uint16_t port);
int32_t machines_make_directory(const char *path, uint32_t mode);

#endif
