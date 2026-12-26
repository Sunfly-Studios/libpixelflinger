#pragma once
#include <stddef.h>
#include <stdint.h>
// native_handle_struct_definition
typedef struct native_handle {
    int version;
    int numFds;
    int numInts;
    int data[0];
} native_handle_t;
// minimal_native_handle_lifecycle_stubs
static inline native_handle_t* native_handle_create(int numFds, int numInts) {
    (void)numFds;
    (void)numInts;
    return NULL;
}
static inline int native_handle_delete(native_handle_t* h) {
    (void)h;
    return 0;
}
static inline int native_handle_close(const native_handle_t* h) {
    (void)h;
    return 0;
}