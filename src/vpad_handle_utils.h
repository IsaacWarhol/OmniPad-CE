#ifndef VPAD_HANDLE_UTILS_H
#define VPAD_HANDLE_UTILS_H

#include <stdint.h>

static inline int vpad_client_handle_valid(int32_t handle)
{
    return handle > 0;
}

static inline int vpad_motion_device_id_matches(int32_t result,
                                                uint32_t observed_device_id,
                                                uint32_t expected_device_id)
{
    return result == 0 && expected_device_id != 0 &&
           observed_device_id == expected_device_id;
}

#endif
