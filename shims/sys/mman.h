#pragma once
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>
// memory_protection_flags
#define PROT_NONE  0x0
#define PROT_READ  0x1
#define PROT_WRITE 0x2
#define PROT_EXEC  0x4
// memory_mapping_flags
#define MAP_SHARED  0x01
#define MAP_PRIVATE 0x02
#define MAP_FAILED  ((void*)-1)
// minimal_mmap_and_munmap_stubs
static inline void* mmap(void* addr, size_t length, int prot, int flags, int fd, off_t offset) {
    (void)addr;
    (void)length;
    (void)prot;
    (void)flags;
    (void)fd;
    (void)offset;
    return MAP_FAILED;
}
static inline int munmap(void* addr, size_t length) {
    (void)addr;
    (void)length;
    return 0;
}