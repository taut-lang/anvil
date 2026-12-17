#ifndef _CARVE_FCNTL_H
#define _CARVE_FCNTL_H
#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR 2
#define O_CREAT 0x0040
#define O_TRUNC 0x0200
#define O_APPEND 0x0400
int open(const char *path, int oflag, ...);
#endif
