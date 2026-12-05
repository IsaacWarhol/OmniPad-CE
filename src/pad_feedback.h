#ifndef PAD_FEEDBACK_H
#define PAD_FEEDBACK_H

#include <stddef.h>
#include <stdint.h>

/* scePadVirtualDeviceGetRemoteSetting writes a 128-byte remote-setting block. */
#define VPAD_REMOTE_SETTING_LEN 128
#define DS4_USB_OUTPUT_LEN      32

typedef struct {
    uint8_t strong, weak;
    uint8_t r, g, b;
} pad_feedback_t;

/* Reads the current game-requested motor levels and light-bar RGB from bytes 3..7. */
int pad_feedback_parse_remote(const uint8_t *remote, size_t len, pad_feedback_t *out);
/* Builds the DualShock 4 USB output report for motors and light-bar color. */
size_t pad_feedback_build_ds4_usb(const pad_feedback_t *feedback, uint8_t out[DS4_USB_OUTPUT_LEN]);

#endif /* PAD_FEEDBACK_H */
