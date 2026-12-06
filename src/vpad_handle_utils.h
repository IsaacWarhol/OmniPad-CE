#ifndef VPAD_HANDLE_UTILS_H
#define VPAD_HANDLE_UTILS_H

#include <stdint.h>

/* scePadOpen / scePadGetHandle return opaque positive client handles.
 * They are not the small VDA return values used by InsertData. */
static inline int vpad_client_handle_valid(int32_t handle)
{
    return handle > 0;
}

#endif /* VPAD_HANDLE_UTILS_H */
