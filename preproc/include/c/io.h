#ifndef _CARVE_IO_H
#define _CARVE_IO_H
#include <stddef.h>
int _open(const char *path, int oflag, ...);
int _read(int fd, void *buf, unsigned int count);
int _write(int fd, const void *buf, unsigned int count);
int _close(int fd);
long _lseek(int fd, long offset, int origin);
#endif
