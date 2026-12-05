#include "pad_feedback.h"

#include <string.h>

int pad_feedback_parse_remote(const uint8_t *remote, size_t len, pad_feedback_t *out)
{
    /*
     * The remote-setting block has reserved bytes 0..2, then strong/weak
     * motors at 3..4 and light-bar RGB at 5..7. Byte 0 is not an update flag:
     * valid settings commonly have it clear, including while a game is
     * changing the feedback values.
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
