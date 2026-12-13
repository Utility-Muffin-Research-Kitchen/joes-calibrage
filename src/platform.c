#include "calibrage.h"

#include <stdio.h>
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

/* Miniloong Pocket 1 (Leaf). Single analog stick read from evdev EV_ABS, signed
   16-bit axes. Calibration persists as a JSON profile under USERDATA_PATH/input
   (see config.c), not the stock joypad.config files; the runtime that consumes
   it is Jawaka's input proxy. */
static const jc_platform_info platform_mlp1 = {
    .id = JC_PLATFORM_MLP1,
    .id_name = "mlp1",
    .display_name = "Miniloong Pocket 1",
    .raw_min = -32768,
    .raw_max = 32767,
    .min_range = 12000,
    /* Leaf's built-in calibration (Jawaka jw_calibration_default), which every
       measured unit reaches. Keep the two in step. */
    .default_x_min = -21000,
    .default_x_max = 23000,
    .default_y_min = -21000,
    .default_y_max = 23000,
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
    /* loong1-joystick re-centers at every boot (median of its last nine
       boot-time readings) and reports exactly 0 within 1800 of center (DT
       button-adc-deadzone). The kernel's fuzz (1152) then averages that 0 into
       a leftover that latches, so a resting stick's reading is not its rest
       and a center capture only measures that leftover. */
    .driver_deadzone = 1800,
    .driver_centered = true,
    .input_name = "Loong Gamepad",
    .profile_name = "loong-gamepad-calibration.json",
    .profile_previous_name = "loong-gamepad-calibration.previous.json",
    .can_recenter = true,
};

/* The same Miniloong Pocket 1 on xylem, Leaf's own OS: the stick is
   mainline's rocknix-joypad, named "retrogame_joypad" by the device tree,
   with axes of -1800..1800 centred at 0 by the driver, flat 54, and every
   unit reaching the full range. Leaf's input proxy on xylem reads its own
   profile in these units (Jawaka's leaf-gamepad-calibration.json), never
   stock's, and the driver has no center to re-read. */
static const jc_platform_info platform_mlp1_xylem = {
    .id = JC_PLATFORM_MLP1,
    .id_name = "mlp1",
    .display_name = "Miniloong Pocket 1",
    .raw_min = -1800,
    .raw_max = 1800,
    /* Stock's 12000 of 65535, on this scale */
    .min_range = 660,
    /* Leaf's built-in calibration on xylem (Jawaka's board table) */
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
    .can_recenter = false,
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
    .can_recenter = false,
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

bool jc_platform_input_devices_are_xylem(const char *path)
{
    FILE *f = fopen(path, "r");
    bool loong = false;
    bool xylem = false;
    if (f) {
        char line[512];
        while (fgets(line, sizeof(line), f)) {
            if (strncmp(line, "N: Name=", 8) != 0)
                continue;
            if (strstr(line, "\"" "Loong Gamepad" "\""))
                loong = true;
            else if (strstr(line, "\"" "retrogame_joypad" "\""))
                xylem = true;
        }
        fclose(f);
    }
    return xylem && !loong;
}

#if defined(PLATFORM_MLP1)
/* Read once; CALIBRAGE_INPUT_DEVICES stands in for /proc/bus/input/devices. */
static bool mlp1_on_xylem(void)
{
    static int cached = -1;
    if (cached < 0) {
        const char *path = getenv("CALIBRAGE_INPUT_DEVICES");
        cached = jc_platform_input_devices_are_xylem(
            path && path[0] ? path : "/proc/bus/input/devices") ? 1 : 0;
    }
    return cached == 1;
}
#endif

const jc_platform_info *jc_platform_current(void)
{
    const char *env = getenv("CALIBRAGE_PLATFORM");
    if (env_is(env, "tg5050"))
        return &platform_tg5050;
    if (env_is(env, "tg5040"))
        return &platform_tg5040;
    if (env_is(env, "my355"))
        return &platform_my355;
    if (env_is(env, "mlp1"))
        return &platform_mlp1;
    if (env_is(env, "mlp1-xylem"))
        return &platform_mlp1_xylem;
    if (env_is(env, "rgdsplus"))
        return &platform_rgdsplus;

#if defined(PLATFORM_MLP1)
    return mlp1_on_xylem() ? &platform_mlp1_xylem : &platform_mlp1;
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
