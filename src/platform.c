#include "calibrage.h"

#include <stdlib.h>
#include <string.h>

static const jc_platform_info platform_my355 = {
    .id = JC_PLATFORM_MY355,
    .id_name = "my355",
    .display_name = "Miyoo Flip",
    .raw_min = 0,
    .raw_max = 255,
    .min_range = 40,
    .default_x_min = 24,
    .default_x_max = 216,
    .default_y_min = 35,
    .default_y_max = 216,
    .default_x_zero = 128,
    .default_y_zero = 128,
    .sd_userdata_root = "/mnt/SDCARD/.userdata/my355/userdata",
    .runtime_userdata_root = "/userdata",
    .inputd_dir = "/tmp/miyoo_inputd",
    .reload_trigger_path = "/tmp/miyoo_inputd/cal_update",
    .joy_type_path = "/sys/class/miyooio_chr_dev/joy_type",
    .raw_combined_device = "/dev/ttyS1",
    .raw_left_device = NULL,
    .raw_right_device = NULL,
    .calibration_flag_path = "/tmp/joypad_calibrating",
    .raw_baud = 9600,
    .raw_format = JC_RAW_FORMAT_MY355,
};

static const jc_platform_info platform_tg5040 = {
    .id = JC_PLATFORM_TG5040,
    .id_name = "tg5040",
    .display_name = "TrimUI Smart Pro",
    .raw_min = 0,
    .raw_max = 65535,
    .min_range = 300,
    .default_x_min = 1050,
    .default_x_max = 2900,
    .default_y_min = 1050,
    .default_y_max = 2900,
    .default_x_zero = 2150,
    .default_y_zero = 2150,
    .sd_userdata_root = "/mnt/SDCARD/.userdata/tg5040/joes-calibrage",
    .runtime_userdata_root = "/mnt/UDISK",
    .inputd_dir = "/tmp/trimui_inputd",
    .reload_trigger_path = "/tmp/trimui_inputd_restart",
    .joy_type_path = NULL,
    .raw_combined_device = NULL,
    .raw_left_device = "/dev/ttyS4",
    .raw_right_device = "/dev/ttyS3",
    .calibration_flag_path = "/tmp/trimui_inputd/grab",
    .raw_baud = 19200,
    .raw_format = JC_RAW_FORMAT_TG5040,
};

static const jc_platform_info platform_tg5050 = {
    .id = JC_PLATFORM_TG5050,
    .id_name = "tg5050",
    .display_name = "TrimUI Smart Pro S",
    .raw_min = 0,
    .raw_max = 4095,
    .min_range = 500,
    .default_x_min = 560,
    .default_x_max = 3600,
    .default_y_min = 400,
    .default_y_max = 3600,
    .default_x_zero = 2048,
    .default_y_zero = 2048,
    .sd_userdata_root = "/mnt/SDCARD/.userdata/tg5050/joes-calibrage",
    .runtime_userdata_root = "/mnt/UDISK",
    .inputd_dir = "/tmp/trimui_inputd",
    .reload_trigger_path = "/tmp/trimui_inputd/cal_update",
    .joy_type_path = NULL,
    .raw_combined_device = NULL,
    .raw_left_device = "/dev/ttyAS5",
    .raw_right_device = "/dev/ttyAS7",
    .calibration_flag_path = "/tmp/trimui_inputd/grab",
    .raw_baud = 19200,
    .raw_format = JC_RAW_FORMAT_TG5050,
};

/* Miniloong Pocket 1 on xylem: single analog stick on rocknix-joypad, named
   "retrogame_joypad" by the device tree, with axes of -1800..1800 centred at 0
   by the driver and flat 54. Uses Leaf's board calibration profile under
   .userdata/mlp1/input. */
static const jc_platform_info platform_mlp1 = {
    .id = JC_PLATFORM_MLP1,
    .id_name = "mlp1",
    .display_name = "Miniloong Pocket 1",
    .raw_min = -1800,
    .raw_max = 1800,
    .min_range = 660,
    /* Leaf's built-in calibration (Jawaka's board table) */
    .default_x_min = -1800,
    .default_x_max = 1800,
    .default_y_min = -1800,
    .default_y_max = 1800,
    .default_x_zero = 0,
    .default_y_zero = 0,
    .sd_userdata_root = "/mnt/sdcard/.userdata/mlp1/input",
    .runtime_userdata_root = "/mnt/sdcard/.userdata/mlp1/input",
    .inputd_dir = NULL,
    .reload_trigger_path = NULL,
    .joy_type_path = NULL,
    .raw_combined_device = NULL,   /* discovered by name from /proc/bus/input/devices */
    .raw_left_device = NULL,
    .raw_right_device = NULL,
    .calibration_flag_path = NULL,
    .raw_baud = 0,
    .raw_format = JC_RAW_FORMAT_MLP1,
    /* The driver centers the stick and its flat is 54, Leaf's deadzone floor */
    .driver_deadzone = 54,
    .driver_centered = true,
    .input_name = "retrogame_joypad",
    .profile_name = "leaf-gamepad-calibration.json",
    .profile_previous_name = "leaf-gamepad-calibration.previous.json",
    /* SDL 2.32's own mapping for this device with A and B by label: A is
       BTN_EAST (b1), B is BTN_SOUTH (b0), the d-pad buttons 13 to 16 */
    .sdl_mapping = "03009b4d4b4800000111000000010000,retrogame_joypad,"
                   "a:b1,b:b0,x:b2,y:b3,back:b8,guide:b10,start:b9,"
                   "leftstick:b11,rightstick:b12,leftshoulder:b4,rightshoulder:b5,"
                   "dpup:b13,dpdown:b14,dpleft:b15,dpright:b16,"
                   "leftx:a0,lefty:a1,rightx:a2,righty:a3,"
                   "lefttrigger:b6,righttrigger:b7,platform:Linux,",
};

/* Anbernic RG DS Plus on xylem: single analog stick on adc-joystick (15..940,
   X inverted by the driver, fuzz and flat 32). Y reads higher when pushed up,
   so y_reversed flips it to match Leaf's input proxy. Uses Leaf's board
   calibration profile under .userdata/rgdsplus/input. */
static const jc_platform_info platform_rgdsplus = {
    .id = JC_PLATFORM_RGDSPLUS,
    .id_name = "rgdsplus",
    .display_name = "Anbernic RG DS Plus",
    .raw_min = 15,
    .raw_max = 940,
    .min_range = 300,
    .default_x_min = 60,
    .default_x_max = 825,
    .default_y_min = 175,
    .default_y_max = 880,
    .default_x_zero = 426,
    .default_y_zero = 511,
    .sd_userdata_root = "/mnt/sdcard/.userdata/rgdsplus/input",
    .runtime_userdata_root = "/mnt/sdcard/.userdata/rgdsplus/input",
    .inputd_dir = NULL,
    .reload_trigger_path = NULL,
    .joy_type_path = NULL,
    .raw_combined_device = NULL,
    .raw_left_device = NULL,
    .raw_right_device = NULL,
    .calibration_flag_path = NULL,
    .raw_baud = 0,
    .raw_format = JC_RAW_FORMAT_MLP1,
    .driver_deadzone = 48,
    .driver_centered = false,
    .input_name = "adc-joystick",
    .profile_name = "leaf-gamepad-calibration.json",
    .profile_previous_name = "leaf-gamepad-calibration.previous.json",
    .y_reversed = true,
    /* SDL 2.32's own mapping for gpio-keys-control with A and B by label:
       A is BTN_EAST (b1), B is BTN_SOUTH (b0), X is BTN_NORTH (b2),
       Y is BTN_WEST (b3), d-pad buttons 13 to 16. */
    .sdl_mapping = "1900da20010000000100000000010000,gpio-keys-control,"
                   "a:b1,b:b0,x:b2,y:b3,back:b8,guide:b10,start:b9,"
                   "leftstick:b11,rightstick:b12,leftshoulder:b4,rightshoulder:b5,"
                   "dpup:b13,dpdown:b14,dpleft:b15,dpright:b16,"
                   "lefttrigger:b6,righttrigger:b7,platform:Linux,",
};

static int env_is(const char *env, const char *value)
{
    return env && strcmp(env, value) == 0;
}

const jc_platform_info *jc_platform_current(void)
{
    const char *env = getenv("CALIBRAGE_PLATFORM");
    if (env_is(env, "tg5050"))
        return &platform_tg5050;
    if (env_is(env, "tg5040"))
        return &platform_tg5040;
    if (env_is(env, "my355"))
        return &platform_my355;
    if (env_is(env, "mlp1") || env_is(env, "mlp1-xylem"))
        return &platform_mlp1;
    if (env_is(env, "rgdsplus"))
        return &platform_rgdsplus;

#if defined(PLATFORM_MLP1)
    return &platform_mlp1;
#elif defined(PLATFORM_RGDSPLUS)
    return &platform_rgdsplus;
#elif defined(PLATFORM_TG5050)
    return &platform_tg5050;
#elif defined(PLATFORM_TG5040)
    return &platform_tg5040;
#else
    return &platform_my355;
#endif
}

const char *jc_platform_id_name(void)
{
    return jc_platform_current()->id_name;
}

const char *jc_platform_display_name(void)
{
    return jc_platform_current()->display_name;
}
