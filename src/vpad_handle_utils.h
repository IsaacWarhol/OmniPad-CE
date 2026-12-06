#ifndef VPAD_HANDLE_UTILS_H
#define VPAD_HANDLE_UTILS_H

#include <stdint.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

/* scePadOpen / scePadGetHandle return opaque positive client handles.
 * They are not the small VDA return values used by InsertData. */
static inline int vpad_client_handle_valid(int32_t handle)
{
    return handle > 0;
}

static inline int32_t vpad_parse_shellui_open_handle(const char *line, uint64_t *device_id)
{
    const char *p;
    char *end = NULL;
    unsigned long long parsed_device;
    long parsed_handle;

    if (!line || !device_id || !strstr(line, "SceShellUI")) return -1;
    p = strstr(line, "Open Pad [");
    if (!p) return -1;
    p += sizeof("Open Pad [") - 1;

    errno = 0;
    parsed_device = strtoull(p, &end, 0);
    if (errno != 0 || end == p || *end != ',') return -1;

    p = strstr(end, "ret=");
    if (!p) return -1;
    p += 4;
    errno = 0;
    parsed_handle = strtol(p, &end, 0);
    if (errno != 0 || end == p || parsed_handle <= 0 || parsed_handle > INT32_MAX) return -1;

    *device_id = (uint64_t)parsed_device;
    return (int32_t)parsed_handle;
}

#endif /* VPAD_HANDLE_UTILS_H */
