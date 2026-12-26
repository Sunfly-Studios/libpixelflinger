#pragma once
#include <stdint.h>
#include <system/window.h>

// minimal_hw_module_struct
typedef struct hw_module_t {
    uint32_t tag;
    uint16_t module_api_version;
    uint16_t hal_api_version;
    const char* id;
    const char* name;
    const char* author;
} hw_module_t;
// stub_hardware_module_loader
static inline int hw_get_module(const char* id, const struct hw_module_t** module) {
    (void)id;
    if (module) *module = NULL;
    return -1;
}
// gralloc_module_identifier
#define GRALLOC_HARDWARE_MODULE_ID "gralloc"
// gralloc_usage_flags
enum {
    GRALLOC_USAGE_SW_READ_NEVER   = 0x00000000,
    GRALLOC_USAGE_SW_READ_RARELY  = 0x00000002,
    GRALLOC_USAGE_SW_READ_OFTEN   = 0x00000003,
    GRALLOC_USAGE_SW_READ_MASK    = 0x0000000F,
    GRALLOC_USAGE_SW_WRITE_NEVER  = 0x00000000,
    GRALLOC_USAGE_SW_WRITE_RARELY = 0x00000020,
    GRALLOC_USAGE_SW_WRITE_OFTEN  = 0x00000030,
    GRALLOC_USAGE_SW_WRITE_MASK   = 0x000000F0,
    GRALLOC_USAGE_HW_TEXTURE      = 0x00000100,
    GRALLOC_USAGE_HW_RENDER       = 0x00000200,
    GRALLOC_USAGE_HW_2D           = 0x00000400,
    GRALLOC_USAGE_HW_FB           = 0x00001000,
};
// forward_declare_native_handle
typedef const struct native_handle* buffer_handle_t;
// minimal_gralloc_module_struct
typedef struct gralloc_module_t {
    int (*registerBuffer)(struct gralloc_module_t const* module, buffer_handle_t handle);
    int (*unregisterBuffer)(struct gralloc_module_t const* module, buffer_handle_t handle);
    int (*lock)(struct gralloc_module_t const* module, buffer_handle_t handle, int usage, int l, int t, int w, int h, void** vaddr);
    int (*unlock)(struct gralloc_module_t const* module, buffer_handle_t handle);
} gralloc_module_t;