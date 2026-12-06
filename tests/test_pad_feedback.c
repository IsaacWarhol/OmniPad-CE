#include "pad_feedback.h"

#include <stdio.h>
#include <string.h>

static int failures, checks;

#define CHECK(cond, ...) do { checks++; if (!(cond)) { failures++; printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

static void test_pad_feedback_parseRemote_acceptsChangingValuesWhenFlagIsClear(void)
{
    /* arrange: this matches the PS5 13.42 log, where byte 0 is clear while
       light-bar RGB and motor values continue changing. */
    uint8_t remote[VPAD_REMOTE_SETTING_LEN] = { 0 };
    remote[3] = 0x00;
    remote[4] = 0xC2;
    remote[5] = 0xE9;
    remote[6] = 0x00;
    remote[7] = 0x97;
    pad_feedback_t out = { 0 };

    /* act */
    int ok = pad_feedback_parse_remote(remote, sizeof(remote), &out);

    /* assert */
    CHECK(ok, "a clear update flag does not discard current feedback values");
    CHECK(out.strong == 0x00 && out.weak == 0xC2, "motor values are read while byte 0 is zero");
    CHECK(out.r == 0xE9 && out.g == 0x00 && out.b == 0x97,
          "light-bar RGB is read while byte 0 is zero");
}

static void test_pad_feedback_parseRemote_acceptsValuesWhenFlagIsSet(void)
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
    CHECK(ok, "a set update flag is also accepted");
    CHECK(out.strong == 0xA1 && out.weak == 0xB2, "the strong and weak motor levels are read from bytes 3 and 4");
    CHECK(out.r == 0xC3 && out.g == 0xD4 && out.b == 0xE5, "the light-bar RGB values are read from bytes 5 to 7");
}

static void test_pad_feedback_parseRemote_acceptsAllZeroOutput(void)
{
    /* arrange */
    uint8_t remote[VPAD_REMOTE_SETTING_LEN] = { 0 };
    pad_feedback_t out = { 1, 2, 3, 4, 5 };

    /* act */
    int ok = pad_feedback_parse_remote(remote, sizeof(remote), &out);

    /* assert */
    CHECK(ok, "an all-zero output is a valid current state");
    CHECK(out.strong == 0 && out.weak == 0 && out.r == 0 && out.g == 0 && out.b == 0,
          "zero output clears both motors and the light bar");
}

static void test_pad_feedback_parseRemote_rejectsShortBuffer(void)
{
    /* arrange */
    uint8_t remote[7] = { 0 };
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
    test_pad_feedback_parseRemote_acceptsChangingValuesWhenFlagIsClear();
    test_pad_feedback_parseRemote_acceptsValuesWhenFlagIsSet();
    test_pad_feedback_parseRemote_acceptsAllZeroOutput();
    test_pad_feedback_parseRemote_rejectsShortBuffer();
    test_pad_feedback_buildDs4Usb_setsMotorAndLightFlags();
    printf("test_pad_feedback: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
