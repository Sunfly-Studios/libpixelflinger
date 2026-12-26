#pragma once
#include <string.h>

#define PROPERTY_KEY_MAX   32
#define PROPERTY_VALUE_MAX 92

static inline int property_get(const char* key, char* value, const char* default_value) {
    (void)key;
    if (default_value) {
        strncpy(value, default_value, PROPERTY_VALUE_MAX - 1);
        value[PROPERTY_VALUE_MAX - 1] = '\0';
        return (int)strlen(value);
    }
    value[0] = '\0';
    return 0;
}