#ifndef CALIBRAGE_H
#define CALIBRAGE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define JC_CONFIG_FIELD_COUNT 6
#define JC_PATH_MAX 512
#define JC_RAW_MAX_PACKET 20

typedef enum {
    JC_STICK_LEFT = 0,
    JC_STICK_RIGHT = 1,
} jc_stick;

typedef enum {
    JC_PLATFORM_MY355 = 0,
    JC_PLATFORM_TG5040 = 1,
    JC_PLATFORM_TG5050 = 2,
    JC_PLATFORM_MLP1 = 3,
    JC_PLATFORM_RGDSPLUS = 4,
} jc_platform_id;

typedef enum {
    JC_RAW_FORMAT_MY355 = 0,
    JC_RAW_FORMAT_TG5040 = 1,
    JC_RAW_FORMAT_TG5050 = 2,
    JC_RAW_FORMAT_MLP1 = 3,   /* evdev EV_ABS (ABS_X/ABS_Y), not a serial stream */
} jc_raw_format;

/* MLP1 and RG DS Plus have a single analog stick (no right stick). */
#define JC_PLATFORM_HAS_RIGHT_STICK(p) \
    ((p)->id != JC_PLATFORM_MLP1 && (p)->id != JC_PLATFORM_RGDSPLUS)

typedef struct {
    jc_platform_id id;
    const char *id_name;
    const char *display_name;
    int raw_min;
    int raw_max;
    int min_range;
    int default_x_min;
    int default_x_max;
    int default_y_min;
    int default_y_max;
    int default_x_zero;
    int default_y_zero;
    const char *sd_userdata_root;
    const char *runtime_userdata_root;
    const char *inputd_dir;
    const char *reload_trigger_path;
    const char *joy_type_path;
    const char *raw_combined_device;
    const char *raw_left_device;
    const char *raw_right_device;
    const char *calibration_flag_path;
    int raw_baud;
    jc_raw_format raw_format;
    int driver_deadzone;   /* >0: floor for runtime deadzone & default center_noise */
    bool driver_centered;  /* true: driver centers stick at boot (no center step) */
    /* MLP1 only: the stick's evdev device, found by name; the profile Leaf's
       input proxy reads under $USERDATA_PATH/input, and its previous copy; and
       whether the driver can re-read its center (stock's adc_cal). */
    const char *input_name;
    const char *profile_name;
    const char *profile_previous_name;
    bool can_recenter;
    /* An SDL game controller mapping for the stick's own device, or NULL. The
       app reads the board's pad directly (pak.json raw_input), and SDL's own
       mapping for it goes by position, which swaps a Nintendo layout's A and
       B; this one goes by the labels. */
    const char *sdl_mapping;
    bool y_reversed;
} jc_platform_info;

/* True when the stick driver re-centers at boot and reports 0 inside its own
   deadzone, so there is no center to capture: the zero is the platform default
   and the rest band is the driver's deadzone. */
#define JC_PLATFORM_DRIVER_CENTERED(p) ((p)->driver_centered)

typedef struct {
    int x_min;
    int x_max;
    int y_min;
    int y_max;
    int x_zero;
    int y_zero;
    int center_noise;   /* peak center jitter from capture (0 if unknown) */
} jc_config;

typedef struct {
    jc_config left;
    jc_config right;
    bool have_left;
    bool have_right;
} jc_config_pair;

typedef struct {
    int left_x;
    int left_y;
    int right_x;
    int right_y;
    int left_buttons;
    int right_buttons;
    bool valid;
    bool left_valid;
    bool right_valid;
} jc_raw_sample;

typedef struct {
    int x_min;
    int x_max;
    int y_min;
    int y_max;
    long x_zero_sum;
    long y_zero_sum;
    int zero_count;
    int range_count;
    int x_zero_min;   /* center-sample extent, for peak-jitter (deadzone) sizing */
    int x_zero_max;
    int y_zero_min;
    int y_zero_max;
} jc_calibration_capture;

typedef struct {
    int fd;
    unsigned char packet[JC_RAW_MAX_PACKET];
    int packet_pos;
    jc_stick stick;
    bool combined;
    const char *path;
} jc_raw_stream;

typedef struct {
    jc_raw_stream streams[2];
    int stream_count;
    jc_raw_sample last;
    bool have_left;
    bool have_right;
    char error[160];
} jc_raw_reader;

const jc_platform_info *jc_platform_current(void);
/* Whether an input device list (/proc/bus/input/devices) is an MLP1 on xylem,
   Leaf's own OS: mainline's "retrogame_joypad" and no stock "Loong Gamepad". */
bool jc_platform_input_devices_are_xylem(const char *path);
const char *jc_platform_id_name(void);
const char *jc_platform_display_name(void);

void jc_config_default(jc_config *cfg);
int jc_config_parse_text(const char *text, jc_config *out, char *err, size_t err_size);
int jc_config_format(const jc_config *cfg, char *buf, size_t buf_size);
bool jc_config_valid(const jc_config *cfg);
int jc_config_load_pair(jc_config_pair *pair, char *err, size_t err_size);
int jc_config_save_stick(jc_stick stick, const jc_config *cfg, char *err, size_t err_size);
int jc_profile_load_mlp1(jc_config *out);   /* read back the MLP1 JSON profile */
int jc_center_recalibrate_mlp1(char *result, size_t result_size);  /* adc_cal recenter */
int jc_config_restore_backup(char *err, size_t err_size);
int jc_config_trigger_reload(char *err, size_t err_size);
int jc_config_apply_reload(char *err, size_t err_size);
const char *jc_config_sd_userdata_root(void);
const char *jc_config_runtime_userdata_root(void);
const char *jc_config_inputd_dir(void);
const char *jc_config_reload_trigger_path(void);
int jc_read_joy_type(char *buf, size_t buf_size);

void jc_capture_reset(jc_calibration_capture *cap);
void jc_capture_add_range(jc_calibration_capture *cap, int x, int y);
void jc_capture_add_center(jc_calibration_capture *cap, int x, int y);
int jc_capture_make_config(const jc_calibration_capture *cap, jc_config *out,
                           char *err, size_t err_size);
int jc_clamp_raw(int value);
float jc_config_normalize_axis(int raw, int min, int zero, int max);
float jc_config_normalize_axis_dz(int raw, int min, int zero, int max, int deadzone);
int jc_config_runtime_deadzone(const jc_config *cfg);   /* what Leaf applies */
void jc_config_map_raw_stick(const jc_config *cfg, int raw_x, int raw_y,
                             float *out_x, float *out_y);

void jc_raw_reader_init(jc_raw_reader *reader);
int jc_raw_reader_open(jc_raw_reader *reader);
int jc_raw_reader_open_stick(jc_raw_reader *reader, jc_stick stick);
void jc_raw_reader_close(jc_raw_reader *reader);
int jc_raw_reader_poll(jc_raw_reader *reader, jc_raw_sample *out);
int jc_raw_parse_byte(jc_raw_reader *reader, unsigned char byte, jc_raw_sample *out);
int jc_raw_parse_packet(const unsigned char *packet, size_t packet_size,
                        jc_stick stick, jc_raw_sample *out);
int jc_raw_begin_calibration(char *err, size_t err_size);
void jc_raw_end_calibration(void);
const char *jc_raw_device_path(void);
const char *jc_raw_left_device_path(void);
const char *jc_raw_right_device_path(void);

#endif
