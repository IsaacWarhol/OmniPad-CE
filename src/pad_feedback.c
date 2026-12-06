#include "pad_feedback.h"

#include <string.h>

int pad_feedback_parse_remote(const uint8_t *remote, size_t len, pad_feedback_t *out)
{
    /*
     * On PS5 13.42, the remote-setting update flag in byte 0 is transient:
     * the motor and RGB fields continue to change while byte 0 is clear.
     * Treat the returned block as the current state and always consume bytes
     * 3..7 after a successful GetRemoteSetting call.
     */
    if (!remote || !out || len < 8) return 0;
    out->strong = remote[3];
    out->weak = remote[4];
    out->r = remote[5];
    out->g = remote[6];
    out->b = remote[7];
    return 1;
}

size_t pad_feedback_build_ds4_usb(const pad_feedback_t *feedback, uint8_t out[DS4_USB_OUTPUT_LEN])
{
    if (!feedback || !out) return 0;
    memset(out, 0, DS4_USB_OUTPUT_LEN);
    out[0] = 0x05;
    out[1] = 0x07;
    out[4] = feedback->weak;
    out[5] = feedback->strong;
    out[6] = feedback->r;
    out[7] = feedback->g;
    out[8] = feedback->b;
    return DS4_USB_OUTPUT_LEN;
}
