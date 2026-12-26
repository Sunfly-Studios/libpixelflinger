#pragma once
// minimal_posix_ioctl_stub
static inline int ioctl(int fd, unsigned long request, ...) {
    (void)fd;
    (void)request;
    return -1;
}