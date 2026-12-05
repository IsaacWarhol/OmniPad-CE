#include "pad_feedback.h"

#include <stdio.h>
#include <string.h>

static int failures, checks;

#define CHECK(cond, ...) do { checks++; if (!(cond)) { failures++; printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

static void test_pad_feedback_parseRemote_ignoresBufferWithoutUpdateFlag(void)
{
    /* arrange */
    uint8_t remote[VPAD_REMOTE_SETTING_LEN] = { 0 };
    pad_feedback_t out = { 1, 2, 3, 4, 5 };

    /* act */
    int ok = pad_feedback_parse_remote(remote, sizeof(remote), &out);

    /* assert */
    CHECK(!ok, "a buffer without the update flag is not forwarded");
    CHECK(out.strong == 1 && out.weak == 2 && out.r == 3 && out.g == 4 && out.b == 5,
          "a buffer without an update leaves the previous output untouched");
}

static void test_pad_feedback_parseRemote_readsMotorsAndRgbWhenFlagSet(void)
{
    /* arrange */
    uint8_t remote[VPAD_REMOTE_SETTING_LEN] = { 0 };
    remote[0] = 1;
    remote[3] = 0xA1;
    remote[4] = 0xB2;
    remote[5] = 0xC3;
    remote[6] = 0xD4;
    remote[7] = 0xE5;
    pad_feedback_t out = { 0 };

    /* act */
    int ok = pad_feedback_parse_remote(remote, sizeof(remote), &out);

    /* assert */
    CHECK(ok, "a fresh remote-setting buffer is accepted");
    CHECK(out.strong == 0xA1 && out.weak == 0xB2, "the strong and weak motor levels are read from bytes 3 and 4");
    CHECK(out.r == 0xC3 && out.g == 0xD4 && out.b == 0xE5, "the light-bar RGB values are read from bytes 5 to 7");
}

static void test_pad_feedback_parseRemote_acceptsAllZeroOutputWithFlag(void)
{
    /* arrange */
    uint8_t remote[VPAD_REMOTE_SETTING_LEN] = { 0 };
    remote[0] = 1;
    pad_feedback_t out = { 1, 2, 3, 4, 5 };

    /* act */
    int ok = pad_feedback_parse_remote(remote, sizeof(remote), &out);

    /* assert */
    CHECK(ok, "an all-zero output is valid when the update flag is set");
    CHECK(out.strong == 0 && out.weak == 0 && out.r == 0 && out.g == 0 && out.b == 0,
          "the zero output turns both motors and the light bar off");
}

static void test_pad_feedback_parseRemote_rejectsShortBuffer(void)
{
    /* arrange */
    uint8_t remote[7] = { 1 };
    pad_feedback_t out = { 1, 2, 3, 4, 5 };

    /* act */
    int ok = pad_feedback_parse_remote(remote, sizeof(remote), &out);

    /* assert */
    CHECK(!ok, "a buffer shorter than the last field is rejected");
    CHECK(out.strong == 1 && out.weak == 2 && out.r == 3 && out.g == 4 && out.b == 5,
          "a short buffer leaves the previous output untouched");
}

static void test_pad_feedback_buildDs4Usb_setsMotorAndLightFlags(void)
{
    /* arrange */
    pad_feedback_t feedback = { 0x11, 0x22, 0x33, 0x44, 0x55 };
    uint8_t packet[DS4_USB_OUTPUT_LEN];

    /* act */
    size_t len = pad_feedback_build_ds4_usb(&feedback, packet);

    /* assert */
    CHECK(len == 32, "the DS4 USB output report is 32 bytes");
    CHECK(packet[0] == 0x05, "the report uses DS4 output report id 0x05");
    CHECK(packet[1] == 0x07, "motors, light-bar color and blink fields are enabled");
    CHECK(packet[4] == 0x22 && packet[5] == 0x11, "weak and strong motors use the DS4 USB offsets");
    CHECK(packet[6] == 0x33 && packet[7] == 0x44 && packet[8] == 0x55,
          "light-bar color is copied to the DS4 USB output report");
    CHECK(packet[2] == 0 && packet[3] == 0 && packet[9] == 0 && packet[31] == 0,
          "unused output bytes are zeroed");
}

int main(void)
{
    test_pad_feedback_parseRemote_ignoresBufferWithoutUpdateFlag();
    test_pad_feedback_parseRemote_readsMotorsAndRgbWhenFlagSet();
    test_pad_feedback_parseRemote_acceptsAllZeroOutputWithFlag();
    test_pad_feedback_parseRemote_rejectsShortBuffer();
    test_pad_feedback_buildDs4Usb_setsMotorAndLightFlags();
    printf("test_pad_feedback: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
