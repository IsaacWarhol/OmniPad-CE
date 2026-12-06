#ifndef SHELLUI_INJECT_H
#define SHELLUI_INJECT_H

#include <stdint.h>
#include <sys/types.h>

/* Elevated authid & capability helpers */
int elevate_privileges(void);
void restore_privileges(void);

/* Process search */
pid_t find_process_by_name(const char *name);

/* Inject synthesized PS button tap to smoothly trigger the assignment screen.
 * If handle <= 0 or not plausible, searches inside SceShellUI using scePadGetHandle.
 * Returns the confirmed valid handle (>0) on success, or -1 on error. */
int shellui_press_ps_button(int32_t handle);

typedef struct {
    int32_t pid;
    int32_t handle;
    int32_t pad_index;
    int32_t device_id_result;
    uint32_t observed_device_id;
    int32_t sensor_result;
    int32_t deadband_result;
    int32_t candidates;
    int32_t last_index;
    int32_t last_get_handle_result;
    int32_t last_handle;
    int32_t last_device_id_result;
    uint32_t last_observed_device_id;
} shellui_game_motion_result_t;

/* Enables motion on the eboot.bin handle matching this VDA device ID. */
int shellui_inject_game_motion_state(int32_t user_id, uint32_t vda_device_id,
                                     shellui_game_motion_result_t *out);

/* Direct remote bind in SceShellCore/SceShellUI */
int shellui_remote_bind_device(uint64_t device_id, int32_t user_id);

/* Remote unbind / disconnect */
int shellui_remote_unbind_device(uint64_t device_id, int32_t user_id);
int shellui_remote_disconnect_device(uint64_t device_id);

/* Remote scePadVirtualDeviceAddDevice execution inside SceShellCore */
int shellcore_vda(int *code);

#endif /* SHELLUI_INJECT_H */
