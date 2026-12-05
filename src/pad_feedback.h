#ifndef PAD_FEEDBACK_H
#define PAD_FEEDBACK_H

#include <stddef.h>
#include <stdint.h>

/* The PS5 virtual-pad remote setting uses a 64-byte output block. */
#define VPAD_REMOTE_SETTING_LEN 64
#define DS4_USB_OUTPUT_LEN      32

typedef struct {
    uint8_t strong, weak;
    uint8_t r, g, b;
} pad_feedback_t;

/* Reads a fresh game-requested output when the remote-setting update flag is set. */
int pad_feedback_parse_remote(const uint8_t *remote, size_t len, pad_feedback_t *out);
/* Builds the DualShock 4 USB output report for motors and light-bar color. */
size_t pad_feedback_build_ds4_usb(const pad_feedback_t *feedback, uint8_t out[DS4_USB_OUTPUT_LEN]);

#endif /* PAD_FEEDBACK_H */
