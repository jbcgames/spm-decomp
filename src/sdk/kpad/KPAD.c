#include <common.h>
extern void *memset(void *dst, s32 val, u32 n);
#include <wii/mtx.h>

extern f64 sqrt(f64 x);
extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void OSRegisterVersion(const char *id);

typedef void (*WPADSamplingCallback)(s32 chan);
typedef void (*WPADCallback)(s32 chan, s32 result);

typedef struct WPADAccGravityUnit {
    s16 x;
    s16 y;
    s16 z;
} WPADAccGravityUnit;

typedef struct DPDObject {
    s16 x;
    s16 y;
    u16 size;
    u8 traceId;
    u8 pad;
} DPDObject;

typedef struct WPADUnifiedStatus {
    u16 button;
    s16 accX;
    s16 accY;
    s16 accZ;
    DPDObject obj[4];
    u8 dev;
    s8 err;
    union {
        struct {
            s16 fsAccX;
            s16 fsAccY;
            s16 fsAccZ;
            s8 fsStickX;
            s8 fsStickY;
        } fs;
        struct {
            u16 clButton;
            s16 clLStickX;
            s16 clLStickY;
            s16 clRStickX;
            s16 clRStickY;
            u8 clTriggerL;
            u8 clTriggerR;
        } cl;
    } ext;
    u8 data_format;
    u8 pad;
} WPADUnifiedStatus;

extern void WPADInit(void);
extern s32 WPADGetStatus(void);
extern u8 WPADGetSensorBarPosition(void);
extern u8 WPADGetDpdSensitivity(void);
extern s32 WPADProbe(s32 chan, u32 *type);
extern WPADSamplingCallback WPADSetSamplingCallback(s32 chan, WPADSamplingCallback cb);
extern u32 WPADGetDataFormat(s32 chan);
extern s32 WPADSetDataFormat(s32 chan, u32 fmt);
extern void WPADControlMotor(s32 chan, u32 command);
extern void WPADRead(s32 chan, void *status);
extern s32 WPADIsDpdEnabled(s32 chan);
extern s32 WPADControlDpd(s32 chan, u32 command, WPADCallback cb);
extern void WPADGetAccGravityUnit(s32 chan, u32 type, WPADAccGravityUnit *acc);

typedef void (*KPADControlDpdCallback)(s32 chan, s32 reason);
typedef void (*KPADSamplingCallback)(s32 chan);

typedef struct KPADFsExt {
    Vec2 stick;
    Vec3 acc;
    f32 acc_value;
    f32 acc_speed;
} KPADFsExt;

typedef struct KPADClExt {
    u32 hold;
    u32 trig;
    u32 release;
    Vec2 lstick;
    Vec2 rstick;
    f32 ltrigger;
    f32 rtrigger;
} KPADClExt;

typedef struct KPADStatus {
    u32 hold;
    u32 trig;
    u32 release;
    Vec3 acc;
    f32 acc_value;
    f32 acc_speed;
    Vec2 pos;
    Vec2 vec;
    f32 speed;
    Vec2 horizon;
    Vec2 hori_vec;
    f32 hori_speed;
    f32 dist;
    f32 dist_vec;
    f32 dist_speed;
    Vec2 acc_vertical;
    u8 dev_type;
    s8 wpad_err;
    s8 dpd_valid_fg;
    u8 data_format;
    union {
        KPADFsExt fs;
        KPADClExt cl;
    } ex_status;
} KPADStatus;

typedef struct KPADObject {
    Vec2 center;
    s8 error_fg;
    s8 state_fg;
    u16 pad;
} KPADObject;

typedef struct KPADInsideStatus {
    KPADStatus status;
    f32 pos_play_radius;
    f32 pos_sensitivity;
    f32 hori_play_radius;
    f32 hori_sensitivity;
    f32 dist_play_radius;
    f32 dist_sensitivity;
    f32 acc_play_radius;
    f32 acc_sensitivity;
    f32 dist_org;
    Vec2 acc_horizon;
    Vec2 dpd_horizon;
    Vec2 center_org;
    f32 dpd_scale;
    KPADObject dpd_objs[4];
    KPADObject dpd_selected[2];
    s16 dpd_valid_cnt;
    u8 buf_idx;
    u8 buf_cnt;
    WPADUnifiedStatus uni_ring_buf[16];
    f32 sec_length;
    Vec2 sec_nrm;
    f32 sec_dist;
    f32 sec_nrm_len_1obj;
    Vec3 acc_raw;
    Vec2 dpd_horizon_cur;
    Vec2 acc_horizon_cur;
    Vec2 ah_circle_pos;
    u16 ah_circle_ct;
    u8 dpd_2obj_cnt;
    u8 pad0;
    u16 btn_repeat_time;
    u16 btn_repeat_next;
    u16 btn_repeat_delay;
    u16 btn_repeat_pulse;
    u16 cl_repeat_time;
    u16 cl_repeat_next;
    KPADControlDpdCallback control_dpd_cb;
    f32 acc_scale[3];
    f32 fs_acc_scale[3];
    f32 dpd_min_x;
    f32 dpd_min_y;
    f32 dpd_max_x;
    f32 dpd_max_y;
    f32 dist_vv1_pos_scale;
    f32 dist_vv1_neg_scale;
    f32 ah_circle_radius_sq;
    f32 dist_vv1;
    f32 dist_min;
    KPADSamplingCallback sampling_cb;
    u8 reading_fg;
    u8 reset_req_fg;
    u8 dev_changed_fg;
    u8 dpd_ctrl_busy;
    u8 dpd_enabled;
    u8 dpd_cmd;
    u8 dpd_cb_start_sent;
    u8 dpd_cb_end_sent;
} KPADInsideStatus;

static const char *__KPADVersion =
    "<< RVL_SDK - KPAD \trelease build: May 17 2007 15:52:00 (0x4199_60831) >>";

static f32 kp_dist_org = 1.0f;
static Vec2 kp_acc_horizon = { 0.0f, -1.0f };
static Vec2 kp_dpd_horizon = { 1.0f, 0.0f };
static Vec2 kp_center_org = { 0.0f, 0.0f };
static f32 kp_obj_interval = 0.2f;
static f32 kp_acc_horizon_pw = 0.05f;
static f32 kp_ah_circle_radius = 0.07f;
static f32 kp_ah_circle_pw = 0.06f;
static u16 kp_ah_circle_ct = 100;
static f32 kp_dpd_frame_margin = 0.05f;
static f32 kp_dist_max = 3.0f;
static f32 kp_dist_vv1_max = 0.04f;
static f32 kp_select_2obj_first_cos = 0.9f;
static f32 kp_select_2obj_cont_cos = 0.9f;
static f32 kp_dpd_acc_cos = 0.9f;
static f32 kp_acc_vert_min = 0.7f;
static f32 kp_select_1obj_radius = 0.1f;

static s32 kp_fs_stick_min = 15;
static s32 kp_fs_stick_max = 71;
static s32 kp_cl_stick_min = 60;
static s32 kp_cl_stick_max = 308;
static s32 kp_cl_trigger_min = 30;
static s32 kp_cl_trigger_max = 180;
static u32 kp_stick_clamp_mode = 0;

static f32 kp_acc_max = 3.4f;
static f32 kp_fs_acc_max = 2.1f;

static Vec2 kp_zero_vec2 = { 0.0f, 0.0f };
static f32 kp_dist_vv1;
static f32 kp_dist_min;

static KPADInsideStatus inside_kpads[4];

static const u8 dpd_fmt_table[6][2] = {
    { 0, 1 },
    { 3, 2 },
    { 0, 4 },
    { 1, 5 },
    { 0, 7 },
    { 1, 8 },
};

void KPADSetFSStickClamp(s8 min, s8 max);
void KPADSetBtnRepeat(s32 chan, f32 delay_sec, f32 pulse_sec);
void KPADSetPosParam(s32 chan, f32 play_radius, f32 sensitivity);
void KPADSetHoriParam(s32 chan, f32 play_radius, f32 sensitivity);
void KPADSetDistParam(s32 chan, f32 play_radius, f32 sensitivity);
void KPADSetAccParam(s32 chan, f32 play_radius, f32 sensitivity);
void reset_kpad(KPADInsideStatus *kp);
void KPADCalibrateDPD(s32 chan);
void calc_button_repeat(KPADInsideStatus *kp, u32 dev_type, u32 count);
void calc_acc_horizon(KPADInsideStatus *kp);
void calc_acc_vertical(KPADInsideStatus *kp);
void read_kpad_acc(KPADInsideStatus *kp, WPADUnifiedStatus *uni);
s8 select_2obj_first(KPADInsideStatus *kp);
s8 select_2obj_continue(KPADInsideStatus *kp);
s8 select_1obj_first(KPADInsideStatus *kp);
s8 select_1obj_continue(KPADInsideStatus *kp);
void calc_dpd_variable(KPADInsideStatus *kp, s8 valid_fg);
void read_kpad_dpd(KPADInsideStatus *kp, WPADUnifiedStatus *uni);
void clamp_stick_circle(Vec2 *stick, s32 x, s32 y, s32 min, s32 max);
void clamp_stick_cross(Vec2 *stick, s32 x, s32 y, s32 min, s32 max);
void read_kpad_stick(KPADInsideStatus *kp, WPADUnifiedStatus *uni);
s32 KPADRead(s32 chan, KPADStatus *dest, u32 max_statuses);
void KPADInit(void);
void KPADDisableDPD(s32 chan);
void KPADEnableDPD(s32 chan);
void KPADiSamplingCallback(s32 chan);
void KPADiControlDpdCallback(s32 chan, s32 result);

void KPADSetFSStickClamp(s8 min, s8 max) {
    kp_fs_stick_min = min;
    kp_fs_stick_max = max;
}

void KPADSetBtnRepeat(s32 chan, f32 delay_sec, f32 pulse_sec) {
    KPADInsideStatus *kp = &inside_kpads[chan];

    if (pulse_sec) {
        kp->btn_repeat_delay = (u16)(0.5f + 200.0f * delay_sec);
        kp->btn_repeat_pulse = (u16)(0.5f + 200.0f * pulse_sec);
    } else {
        kp->btn_repeat_delay = 40000;
        kp->btn_repeat_pulse = 0;
    }

    kp->btn_repeat_time = 0;
    kp->btn_repeat_next = kp->btn_repeat_delay;
    kp->cl_repeat_time = 0;
    kp->cl_repeat_next = kp->btn_repeat_delay;
}

void KPADSetPosParam(s32 chan, f32 play_radius, f32 sensitivity) {
    inside_kpads[chan].pos_play_radius = play_radius;
    inside_kpads[chan].pos_sensitivity = sensitivity;
}

void KPADSetHoriParam(s32 chan, f32 play_radius, f32 sensitivity) {
    inside_kpads[chan].hori_play_radius = play_radius;
    inside_kpads[chan].hori_sensitivity = sensitivity;
}

void KPADSetDistParam(s32 chan, f32 play_radius, f32 sensitivity) {
    inside_kpads[chan].dist_play_radius = play_radius;
    inside_kpads[chan].dist_sensitivity = sensitivity;
}

void KPADSetAccParam(s32 chan, f32 play_radius, f32 sensitivity) {
    inside_kpads[chan].acc_play_radius = play_radius;
    inside_kpads[chan].acc_sensitivity = sensitivity;
}

static inline void calc_dpd_scale(KPADInsideStatus *kp) {
    f32 sx = 1.0f;
    f32 sy = 0.75f;
    f32 r = (f32)sqrt(sx * sx + sy * sy);

    if (kp->center_org.x < 0.0f) {
        sx += kp->center_org.x;
    } else {
        sx -= kp->center_org.x;
    }

    if (kp->center_org.y < 0.0f) {
        sy += kp->center_org.y;
    } else {
        sy -= kp->center_org.y;
    }

    kp->dpd_scale = r / (sx < sy ? sx : sy);
}

void reset_kpad(KPADInsideStatus *kp) {
    KPADObject *obj;

    kp->reset_req_fg = 0;

    kp->dpd_min_x = -1.0f + kp_dpd_frame_margin;
    kp->dpd_max_x = 1.0f - kp_dpd_frame_margin;
    kp->dpd_min_y = -0.75f + kp_dpd_frame_margin;
    kp->dpd_max_y = 0.75f - kp_dpd_frame_margin;

    kp->dist_vv1_pos_scale = 1.0f / kp_dist_vv1_max;
    kp->dist_vv1_neg_scale = -1.0f / kp_dist_vv1_max;
    kp->ah_circle_radius_sq = kp_ah_circle_radius * kp_ah_circle_radius;

    kp->dist_min = kp_dist_min;
    kp->dist_vv1 = kp_dist_vv1;

    kp->status.hold = kp->status.trig = kp->status.release = 0;
    kp->btn_repeat_time = 0;
    kp->btn_repeat_next = kp->btn_repeat_delay;

    kp->status.dpd_valid_fg = 0;
    kp->dpd_2obj_cnt = 0;

    kp->status.pos = kp->status.vec = kp_zero_vec2;
    kp->status.speed = 0.0f;

    kp->status.horizon.x = kp->dpd_horizon_cur.x = 1.0f;
    kp->status.horizon.y = kp->dpd_horizon_cur.y = 0.0f;
    kp->status.hori_vec = kp_zero_vec2;
    kp->status.hori_speed = 0.0f;

    kp->status.acc_vertical.x = 1.0f;
    kp->status.acc_vertical.y = 0.0f;

    kp->status.dist = kp->dist_org;
    kp->status.dist_vec = kp->status.dist_speed = 0.0f;

    kp->sec_dist = kp->dist_org;
    kp->sec_length = kp->sec_nrm_len_1obj = kp->dist_vv1 / kp->dist_org;
    kp->sec_nrm = kp->dpd_horizon;

    kp->status.acc.x = kp->status.acc.z = 0.0f;
    kp->status.acc.y = -1.0f;
    kp->status.acc_value = 1.0f;
    kp->status.acc_speed = 0.0f;

    kp->acc_raw = kp->status.acc;
    kp->acc_horizon_cur.x = 1.0f;
    kp->acc_horizon_cur.y = 0.0f;
    kp->ah_circle_pos = kp->acc_horizon_cur;
    kp->ah_circle_ct = kp_ah_circle_ct;

    kp->dpd_valid_cnt = 0;
    obj = &kp->dpd_objs[3];
    do {
        obj->error_fg = -1;
    } while (--obj >= &kp->dpd_objs[0]);

    obj = &kp->dpd_selected[1];
    do {
        obj->error_fg = -1;
    } while (--obj >= &kp->dpd_selected[0]);

    kp->buf_cnt = 0;
    kp->dev_changed_fg = 1;
}

void KPADCalibrateDPD(s32 chan) {
    KPADInsideStatus *kp;

    if (WPADGetSensorBarPosition() == 1) {
        kp = &inside_kpads[chan];
        kp->center_org.x = 0.0f;
        kp->center_org.y = -0.2f;
        calc_dpd_scale(kp);
    } else {
        kp = &inside_kpads[chan];
        kp->center_org.x = 0.0f;
        kp->center_org.y = 0.2f;
        calc_dpd_scale(kp);
    }
}

void calc_button_repeat(KPADInsideStatus *kp, u32 dev_type, u32 count) {
    if (kp->status.trig != 0 || kp->status.release != 0) {
        kp->btn_repeat_time = 0;
        kp->btn_repeat_next = kp->btn_repeat_delay;
        if (kp->status.trig != 0 && kp->btn_repeat_pulse != 0) {
            kp->status.hold |= 0x80000000;
        }
    } else if (kp->status.hold != 0) {
        kp->btn_repeat_time += count;
        if (kp->btn_repeat_time >= 40000) {
            kp->btn_repeat_time -= 40000;
        }
        if (kp->btn_repeat_time >= kp->btn_repeat_next) {
            kp->status.hold |= 0x80000000;
            kp->btn_repeat_next += kp->btn_repeat_pulse;
            if (kp->btn_repeat_time >= 20000) {
                kp->btn_repeat_time -= 20000;
                kp->btn_repeat_next -= 20000;
            }
        }
    }

    if (dev_type != 2) {
        return;
    }

    if (kp->status.ex_status.cl.trig != 0 || kp->status.ex_status.cl.release != 0) {
        kp->cl_repeat_time = 0;
        kp->cl_repeat_next = kp->btn_repeat_delay;
        if (kp->status.ex_status.cl.trig != 0 && kp->btn_repeat_pulse != 0) {
            kp->status.ex_status.cl.hold |= 0x80000000;
        }
    } else if (kp->status.ex_status.cl.hold != 0) {
        kp->cl_repeat_time += count;
        if (kp->cl_repeat_time >= 40000) {
            kp->cl_repeat_time -= 40000;
        }
        if (kp->cl_repeat_time >= kp->cl_repeat_next) {
            kp->status.ex_status.cl.hold |= 0x80000000;
            kp->cl_repeat_next += kp->btn_repeat_pulse;
            if (kp->cl_repeat_time >= 20000) {
                kp->cl_repeat_time -= 20000;
                kp->cl_repeat_next -= 20000;
            }
        }
    }
}

void calc_acc_horizon(KPADInsideStatus *kp) {
    f32 len = (f32)sqrt(kp->acc_raw.x * kp->acc_raw.x + kp->acc_raw.y * kp->acc_raw.y);

    if (len == 0.0f || len >= 2.0f) {
        return;
    }

    {
        f32 nx = kp->acc_raw.x / len;
        f32 ny = kp->acc_raw.y / len;
        f32 hx, hy, nlen;

        if (len > 1.0f) {
            len = 2.0f - len;
        }

        len *= len * kp_acc_horizon_pw;
        hx = kp->acc_horizon.x * nx + kp->acc_horizon.y * ny;
        hy = kp->acc_horizon.y * nx - kp->acc_horizon.x * ny;
        hx = kp->acc_horizon_cur.x + len * (hx - kp->acc_horizon_cur.x);
        hy = kp->acc_horizon_cur.y + len * (hy - kp->acc_horizon_cur.y);

        nlen = (f32)sqrt(hx * hx + hy * hy);
        if (nlen == 0.0f) {
            return;
        }

        kp->acc_horizon_cur.x = hx / nlen;
        kp->acc_horizon_cur.y = hy / nlen;

        {
            f32 dx, dy;
            kp->ah_circle_pos.x += kp_ah_circle_pw * (kp->acc_horizon_cur.x - kp->ah_circle_pos.x);
            kp->ah_circle_pos.y += kp_ah_circle_pw * (kp->acc_horizon_cur.y - kp->ah_circle_pos.y);

            dx = kp->acc_horizon_cur.x - kp->ah_circle_pos.x;
            dy = kp->acc_horizon_cur.y - kp->ah_circle_pos.y;

            if (dx * dx + dy * dy <= kp->ah_circle_radius_sq) {
                if (kp->ah_circle_ct != 0) {
                    kp->ah_circle_ct--;
                }
            } else {
                kp->ah_circle_ct = kp_ah_circle_ct;
            }
        }
    }
}

void calc_acc_vertical(KPADInsideStatus *kp) {
    f32 xy2 = kp->acc_raw.x * kp->acc_raw.x + kp->acc_raw.y * kp->acc_raw.y;
    f32 xy = (f32)sqrt(xy2);
    f32 vx;
    f32 nz = -kp->acc_raw.z;
    f32 len = (f32)sqrt(xy2 + nz * nz);

    if (len == 0.0f || len >= 2.0f) {
        return;
    }

    vx = xy / len;
    nz /= len;

    if (len > 1.0f) {
        len = 2.0f - len;
    }

    len *= len * kp_acc_horizon_pw;
    xy = kp->status.acc_vertical.x + len * (vx - kp->status.acc_vertical.x);
    nz = kp->status.acc_vertical.y + len * (nz - kp->status.acc_vertical.y);

    len = (f32)sqrt(xy * xy + nz * nz);
    if (len == 0.0f) {
        return;
    }

    kp->status.acc_vertical.x = xy / len;
    kp->status.acc_vertical.y = nz / len;
}

static inline f32 clamp_acc(f32 val, f32 max) {
    if (val < 0.0f) {
        if (val < -max) {
            return -max;
        }
    } else {
        if (val > max) {
            return max;
        }
    }
    return val;
}

static inline void calc_acc_axis(KPADInsideStatus *kp, f32 *dst, f32 raw) {
    f32 abs_dif;
    f32 dif = raw - *dst;

    if (dif < 0.0f) {
        abs_dif = -dif;
    } else {
        abs_dif = dif;
    }

    if (abs_dif >= kp->acc_play_radius) {
        abs_dif = 1.0f;
    } else {
        abs_dif /= kp->acc_play_radius;
        abs_dif *= abs_dif;
        abs_dif *= abs_dif;
    }

    abs_dif *= kp->acc_sensitivity;
    *dst += abs_dif * dif;
}

void read_kpad_acc(KPADInsideStatus *kp, WPADUnifiedStatus *uni) {
    Vec3 prev_acc;

    switch (uni->data_format) {
        case 1:
        case 2:
        case 4:
        case 5:
        case 7:
        case 8:
            break;
        default:
            return;
    }

    kp->acc_raw.x = clamp_acc((f32)(-uni->accX) * kp->acc_scale[0], kp_acc_max);
    kp->acc_raw.y = clamp_acc((f32)(-uni->accZ) * kp->acc_scale[2], kp_acc_max);
    kp->acc_raw.z = clamp_acc((f32)(uni->accY) * kp->acc_scale[1], kp_acc_max);

    prev_acc = kp->status.acc;
    calc_acc_axis(kp, &kp->status.acc.x, kp->acc_raw.x);
    calc_acc_axis(kp, &kp->status.acc.y, kp->acc_raw.y);
    calc_acc_axis(kp, &kp->status.acc.z, kp->acc_raw.z);

    kp->status.acc_value = (f32)sqrt(
        kp->status.acc.x * kp->status.acc.x +
        kp->status.acc.y * kp->status.acc.y +
        kp->status.acc.z * kp->status.acc.z
    );

    prev_acc.x -= kp->status.acc.x;
    prev_acc.y -= kp->status.acc.y;
    prev_acc.z -= kp->status.acc.z;
    kp->status.acc_speed = (f32)sqrt(
        prev_acc.x * prev_acc.x +
        prev_acc.y * prev_acc.y +
        prev_acc.z * prev_acc.z
    );

    calc_acc_horizon(kp);
    calc_acc_vertical(kp);

    if (uni->err == 0 && uni->dev == 1) {
        if ((u32)uni->data_format == 4) goto do_fs_acc;
        if ((u32)uni->data_format == 5) goto do_fs_acc;
        return;
        do_fs_acc: {
            Vec3 prev_fs_acc = kp->status.ex_status.fs.acc;
            f32 raw_x = clamp_acc((f32)(-uni->ext.fs.fsAccX) * kp->fs_acc_scale[0], kp_fs_acc_max);
            f32 raw_y;
            f32 raw_z;

            calc_acc_axis(kp, &kp->status.ex_status.fs.acc.x, raw_x);

            raw_y = clamp_acc((f32)(-uni->ext.fs.fsAccZ) * kp->fs_acc_scale[2], kp_fs_acc_max);
            calc_acc_axis(kp, &kp->status.ex_status.fs.acc.y, raw_y);

            raw_z = clamp_acc((f32)(uni->ext.fs.fsAccY) * kp->fs_acc_scale[1], kp_fs_acc_max);
            calc_acc_axis(kp, &kp->status.ex_status.fs.acc.z, raw_z);

            kp->status.ex_status.fs.acc_value = (f32)sqrt(
                kp->status.ex_status.fs.acc.x * kp->status.ex_status.fs.acc.x +
                kp->status.ex_status.fs.acc.y * kp->status.ex_status.fs.acc.y +
                kp->status.ex_status.fs.acc.z * kp->status.ex_status.fs.acc.z
            );

            prev_fs_acc.x -= kp->status.ex_status.fs.acc.x;
            prev_fs_acc.y -= kp->status.ex_status.fs.acc.y;
            prev_fs_acc.z -= kp->status.ex_status.fs.acc.z;
            kp->status.ex_status.fs.acc_speed = (f32)sqrt(
                prev_fs_acc.x * prev_fs_acc.x +
                prev_fs_acc.y * prev_fs_acc.y +
                prev_fs_acc.z * prev_fs_acc.z
            );
        }
    }
}

s8 select_2obj_first(KPADInsideStatus *kp) {
    KPADObject *o1;
    KPADObject *o2;
    KPADObject *best1;
    KPADObject *best2;
    f32 best_cos = kp_select_2obj_first_cos;

    o1 = &kp->dpd_objs[0];
    do {
        if (o1->error_fg == 0) {
            o2 = o1 + 1;
            do {
                f32 dy, dx, len, inv_len, dist, dot;
                Vec2 hori;

                if (o2->error_fg != 0) {
                    continue;
                }

            dx = o2->center.x - o1->center.x;
            dy = o2->center.y - o1->center.y;
            len = (f32)sqrt(dx * dx + dy * dy);
            inv_len = 1.0f / len;
            dx *= inv_len;
            dy *= inv_len;
            hori.x = kp->dpd_horizon.x * dx + kp->dpd_horizon.y * dy;
            hori.y = kp->dpd_horizon.y * dx - kp->dpd_horizon.x * dy;

            dist = kp->dist_vv1 * inv_len;
            if (dist <= kp->dist_min || dist >= kp_dist_max) {
                continue;
            }

            dot = kp->acc_horizon_cur.x * hori.x + kp->acc_horizon_cur.y * hori.y;
            if (dot < 0.0f) {
                if (-dot > best_cos) {
                    best_cos = -dot;
                    best1 = o2;
                    best2 = o1;
                }
            } else {
                if (dot > best_cos) {
                    best_cos = dot;
                    best1 = o1;
                    best2 = o2;
                }
            }
            } while (++o2 <= &kp->dpd_objs[3]);
        }
    } while (++o1 < &kp->dpd_objs[3]);

    if (best_cos == kp_select_2obj_first_cos) {
        return 0;
    }

    kp->dpd_selected[0] = *best1;
    kp->dpd_selected[1] = *best2;
    return 2;
}

s8 select_2obj_continue(KPADInsideStatus *kp) {
    KPADObject *o1;
    KPADObject *o2;
    KPADObject *best1;
    KPADObject *best2;
    f32 best_err = 2.0f;

    o1 = &kp->dpd_objs[0];
    do {
        if (o1->error_fg == 0) {
            o2 = o1 + 1;
            do {
                f32 dx, dy, len, inv_len;
                Vec2 nrm;
                f32 d_err, dot;
                s32 rev;

                if (o2->error_fg != 0) {
                    continue;
                }

            dx = o2->center.x - o1->center.x;
            dy = o2->center.y - o1->center.y;
            len = (f32)sqrt(dx * dx + dy * dy);
            inv_len = 1.0f / len;
            nrm.x = dx * inv_len;
            nrm.y = dy * inv_len;
            inv_len *= kp->dist_vv1;

            if (inv_len <= kp->dist_min || inv_len >= kp_dist_max) {
                continue;
            }

            d_err = inv_len - kp->sec_dist;
            if (d_err < 0.0f) {
                d_err *= kp->dist_vv1_neg_scale;
            } else {
                d_err *= kp->dist_vv1_pos_scale;
            }
            if (d_err >= 1.0f) {
                continue;
            }

            dot = kp->sec_nrm.x * nrm.x + kp->sec_nrm.y * nrm.y;
            if (dot < 0.0f) {
                dot = -dot;
                rev = 1;
            } else {
                rev = 0;
            }

            if (dot <= kp_select_2obj_cont_cos) {
                continue;
            }

            d_err += (1.0f - dot) / (1.0f - kp_select_2obj_cont_cos);
            if (d_err < best_err) {
                best_err = d_err;
                if (rev != 0) {
                    best1 = o2;
                    best2 = o1;
                } else {
                    best1 = o1;
                    best2 = o2;
                }
            }
            } while (++o2 <= &kp->dpd_objs[3]);
        }
    } while (++o1 < &kp->dpd_objs[3]);

    if (best_err == 2.0f) {
        return 0;
    }

    kp->dpd_selected[0] = *best1;
    kp->dpd_selected[1] = *best2;
    return 2;
}

s8 select_1obj_first(KPADInsideStatus *kp) {
    KPADObject *obj;
    f32 dx, dy;

    dx = kp->dpd_horizon.x * kp->acc_horizon_cur.x + kp->dpd_horizon.y * kp->acc_horizon_cur.y;
    dy = kp->dpd_horizon.y * kp->acc_horizon_cur.x - kp->dpd_horizon.x * kp->acc_horizon_cur.y;
    dx *= kp->sec_nrm_len_1obj;
    dy *= kp->sec_nrm_len_1obj;

    obj = &kp->dpd_objs[0];
    do {
        Vec2 p0, p1;

        if (obj->error_fg != 0) {
            continue;
        }

        p0.x = obj->center.x - dx;
        p0.y = obj->center.y - dy;
        p1.x = obj->center.x + dx;
        p1.y = obj->center.y + dy;

        if (p0.x <= kp->dpd_min_x || p0.x >= kp->dpd_max_x ||
            p0.y <= kp->dpd_min_y || p0.y >= kp->dpd_max_y) {
            if (p1.x > kp->dpd_min_x && p1.x < kp->dpd_max_x &&
                p1.y > kp->dpd_min_y && p1.y < kp->dpd_max_y) {
                kp->dpd_selected[1] = *obj;
                kp->dpd_selected[0].center = p0;
                kp->dpd_selected[0].error_fg = 0;
                kp->dpd_selected[0].state_fg = -1;
                return -1;
            }
        } else {
            if (p1.x <= kp->dpd_min_x || p1.x >= kp->dpd_max_x ||
                p1.y <= kp->dpd_min_y || p1.y >= kp->dpd_max_y) {
                kp->dpd_selected[0] = *obj;
                kp->dpd_selected[1].center = p1;
                kp->dpd_selected[1].error_fg = 0;
                kp->dpd_selected[1].state_fg = -1;
                return -1;
            }
        }
    } while (++obj < &kp->dpd_objs[4]);

    return 0;
}

s8 select_1obj_continue(KPADInsideStatus *kp) {
    KPADObject *sel;
    KPADObject *obj;
    KPADObject *best_sel;
    KPADObject *best_obj;
    f32 min_d2 = kp_select_1obj_radius * kp_select_1obj_radius;

    sel = &kp->dpd_selected[0];
    do {
        if (sel->error_fg == 0 && sel->state_fg == 0) {
            obj = &kp->dpd_objs[0];
            do {
                f32 dx, dy, d2;
                if (obj->error_fg != 0) {
                    continue;
                }
                dx = sel->center.x - obj->center.x;
                dy = sel->center.y - obj->center.y;
                d2 = dx * dx + dy * dy;
                if (d2 < min_d2) {
                    min_d2 = d2;
                    best_sel = sel;
                    best_obj = obj;
                }
            } while (++obj < &kp->dpd_objs[4]);
        }
    } while (++sel < &kp->dpd_selected[2]);

    if (min_d2 == kp_select_1obj_radius * kp_select_1obj_radius) {
        return 0;
    }

    *best_sel = *best_obj;

    {
        f32 nx = kp->dpd_horizon.x * kp->acc_horizon_cur.x + kp->dpd_horizon.y * kp->acc_horizon_cur.y;
        f32 ny = kp->dpd_horizon.y * kp->acc_horizon_cur.x - kp->dpd_horizon.x * kp->acc_horizon_cur.y;
        f32 dx = kp->sec_length * nx;
        f32 dy = kp->sec_length * ny;

        kp->sec_nrm.x = nx;
        kp->sec_nrm.y = ny;

        if (best_sel == &kp->dpd_selected[0]) {
            kp->dpd_selected[1].center.x = best_sel->center.x + dx;
            kp->dpd_selected[1].center.y = best_sel->center.y + dy;
            kp->dpd_selected[1].error_fg = 0;
            kp->dpd_selected[1].state_fg = -1;
        } else {
            kp->dpd_selected[0].center.x = best_sel->center.x - dx;
            kp->dpd_selected[0].center.y = best_sel->center.y - dy;
            kp->dpd_selected[0].error_fg = 0;
            kp->dpd_selected[0].state_fg = -1;
        }
    }

    if (kp->status.dpd_valid_fg < 0) {
        return -1;
    }
    return 1;
}

void calc_dpd_variable(KPADInsideStatus *kp, s8 valid_fg) {
    Vec2 cur;
    Vec2 dif;
    f32 dist;

    if (valid_fg == 0) {
        kp->status.dpd_valid_fg = 0;
        return;
    }

    cur.x = kp->dpd_horizon.x * kp->sec_nrm.x + kp->dpd_horizon.y * kp->sec_nrm.y;
    cur.y = kp->dpd_horizon.y * kp->sec_nrm.x - kp->dpd_horizon.x * kp->sec_nrm.y;

    if (kp->status.dpd_valid_fg == 0) {
        kp->status.horizon = cur;
        kp->status.hori_vec = kp_zero_vec2;
        kp->status.hori_speed = 0.0f;
    } else {
        f32 len, s, nlen;

        dif.x = cur.x - kp->status.horizon.x;
        dif.y = cur.y - kp->status.horizon.y;
        len = (f32)sqrt(dif.x * dif.x + dif.y * dif.y);
        if (len >= kp->hori_play_radius) {
            s = 1.0f;
        } else {
            s = len / kp->hori_play_radius;
            s *= s;
            s *= s;
        }
        s *= kp->hori_sensitivity;

        dif.x = kp->status.horizon.x + s * dif.x;
        dif.y = kp->status.horizon.y + s * dif.y;
        nlen = (f32)sqrt(dif.x * dif.x + dif.y * dif.y);
        dif.x /= nlen;
        dif.y /= nlen;

        kp->status.hori_vec.x = dif.x - kp->status.horizon.x;
        kp->status.hori_vec.y = dif.y - kp->status.horizon.y;
        kp->status.hori_speed = (f32)sqrt(
            kp->status.hori_vec.x * kp->status.hori_vec.x +
            kp->status.hori_vec.y * kp->status.hori_vec.y
        );
        kp->status.horizon = dif;
    }

    dist = kp->dist_vv1 / kp->sec_length;
    if (kp->status.dpd_valid_fg == 0) {
        kp->status.dist = dist;
        kp->status.dist_vec = 0.0f;
        kp->status.dist_speed = 0.0f;
    } else {
        f32 abs_d;
        f32 d = dist - kp->status.dist;

        if (d < 0.0f) {
            abs_d = -d;
        } else {
            abs_d = d;
        }

        if (abs_d >= kp->dist_play_radius) {
            abs_d = 1.0f;
        } else {
            abs_d /= kp->dist_play_radius;
            abs_d *= abs_d;
            abs_d *= abs_d;
        }
        abs_d *= kp->dist_sensitivity;
        kp->status.dist_vec = abs_d * d;
        if (kp->status.dist_vec < 0.0f) {
            kp->status.dist_speed = -kp->status.dist_vec;
        } else {
            kp->status.dist_speed = kp->status.dist_vec;
        }
        kp->status.dist += kp->status.dist_vec;
    }

    {
        f32 mx = (kp->dpd_selected[0].center.x + kp->dpd_selected[1].center.x) * 0.5f;
        f32 my = (kp->dpd_selected[0].center.y + kp->dpd_selected[1].center.y) * 0.5f;
        f32 rx, ry, tx, ty;
        rx = kp->sec_nrm.x * kp->dpd_horizon.x + kp->sec_nrm.y * kp->dpd_horizon.y;
        ry = -kp->sec_nrm.y * kp->dpd_horizon.x + kp->sec_nrm.x * kp->dpd_horizon.y;
        tx = rx * mx - ry * my;
        ty = ry * mx + rx * my;
        dif.x = kp->dpd_scale * (kp->center_org.x - tx);
        dif.y = kp->dpd_scale * (kp->center_org.y - ty);

        cur.x = -kp->acc_horizon.y * dif.x + kp->acc_horizon.x * dif.y;
        cur.y = -kp->acc_horizon.x * dif.x - kp->acc_horizon.y * dif.y;

        if (kp->status.dpd_valid_fg == 0) {
            kp->status.pos = cur;
            kp->status.vec = kp_zero_vec2;
            kp->status.speed = 0.0f;
        } else {
            f32 len, s;

            dif.x = cur.x - kp->status.pos.x;
            dif.y = cur.y - kp->status.pos.y;
            len = (f32)sqrt(dif.x * dif.x + dif.y * dif.y);
            if (len >= kp->pos_play_radius) {
                s = 1.0f;
            } else {
                s = len / kp->pos_play_radius;
                s *= s;
                s *= s;
            }
            s *= kp->pos_sensitivity;
            kp->status.vec.x = s * dif.x;
            kp->status.vec.y = s * dif.y;
            kp->status.speed = (f32)sqrt(
                kp->status.vec.x * kp->status.vec.x +
                kp->status.vec.y * kp->status.vec.y
            );
            kp->status.pos.x += kp->status.vec.x;
            kp->status.pos.y += kp->status.vec.y;
        }
    }

    kp->status.dpd_valid_fg = valid_fg;
}

void read_kpad_dpd(KPADInsideStatus *kp, WPADUnifiedStatus *uni) {
    KPADObject *o1;
    KPADObject *o2;
    s8 valid_fg;

    if (uni->data_format == 2 || uni->data_format == 5 || uni->data_format == 8) {
        DPDObject *src = &uni->obj[3];
        KPADObject *dst = &kp->dpd_objs[3];
        do {
            if (src->size != 0) {
                dst->center.x = 0.001953125f * (f32)src->x - 0.9990234375f;
                dst->center.y = 0.001953125f * (f32)src->y - 0.7490234375f;
                dst->error_fg = 0;
                dst->state_fg = 0;
            } else {
                dst->error_fg = -1;
            }
            src--;
        } while (--dst >= &kp->dpd_objs[0]);
    } else {
        KPADObject *dst = &kp->dpd_objs[3];
        do {
            dst->error_fg = -1;
        } while (--dst >= &kp->dpd_objs[0]);
    }

    {
        KPADObject *start = &kp->dpd_objs[0];
        KPADObject *end = &kp->dpd_objs[3];

        o1 = end;
        do {
            if (o1->error_fg >= 0) {
                if (o1->center.x <= kp->dpd_min_x || o1->center.x >= kp->dpd_max_x ||
                    o1->center.y <= kp->dpd_min_y || o1->center.y >= kp->dpd_max_y) {
                    o1->error_fg |= 1;
                }
            }
        } while (--o1 >= start);

        o1 = start;
        do {
            if (o1->error_fg == 0) {
                o2 = o1 + 1;
                do {
                    if (o2->error_fg != 0) {
                        continue;
                    }
                    if (o1->center.x == o2->center.x && o1->center.y == o2->center.y) {
                        o2->error_fg |= 2;
                    }
                } while (++o2 <= end);
            }
        } while (++o1 < end);
    }

    kp->dpd_valid_cnt = 0;
    o1 = &kp->dpd_objs[3];
    do {
        if (o1->error_fg == 0) {
            kp->dpd_valid_cnt++;
        }
    } while (--o1 >= &kp->dpd_objs[0]);

    if (kp->status.acc_vertical.x <= kp_acc_vert_min) {
        goto invalid;
    }

    if (kp->status.dpd_valid_fg == 2 || kp->status.dpd_valid_fg == -2) {
        if (kp->dpd_valid_cnt >= 2 && (valid_fg = select_2obj_continue(kp)) != 0) {
            goto selected;
        }
        if (kp->dpd_valid_cnt >= 1 && (valid_fg = select_1obj_continue(kp)) != 0) {
            goto selected;
        }
    } else if (kp->status.dpd_valid_fg == 1 || kp->status.dpd_valid_fg == -1) {
        if (kp->dpd_valid_cnt >= 2 && (valid_fg = select_2obj_first(kp)) != 0) {
            goto selected;
        }
        if (kp->dpd_valid_cnt >= 1 && (valid_fg = select_1obj_continue(kp)) != 0) {
            goto selected;
        }
    } else {
        if (kp->dpd_valid_cnt >= 2 && (valid_fg = select_2obj_first(kp)) != 0) {
            goto selected;
        }
        if (kp->dpd_valid_cnt == 1 && (valid_fg = select_1obj_first(kp)) != 0) {
            goto selected;
        }
    }

invalid:
    valid_fg = 0;

selected:
    if (valid_fg != 0) {
        f32 dy, dx;
        f32 inv_len, len;

        dx = kp->dpd_selected[1].center.x - kp->dpd_selected[0].center.x;
        dy = kp->dpd_selected[1].center.y - kp->dpd_selected[0].center.y;
        len = (f32)sqrt(dx * dx + dy * dy);
        inv_len = 1.0f / len;

        kp->sec_length = len;
        dx *= inv_len;
        kp->sec_nrm.x = dx;
        dy *= inv_len;
        kp->sec_dist = kp->dist_vv1 * inv_len;
        kp->sec_nrm.y = dy;

        kp->dpd_horizon_cur.x = kp->dpd_horizon.x * dx + kp->dpd_horizon.y * dy;
        kp->dpd_horizon_cur.y = kp->dpd_horizon.y * dx - kp->dpd_horizon.x * dy;

        if (kp->ah_circle_ct == 0) {
            f32 dot = kp->dpd_horizon_cur.x * kp->acc_horizon_cur.x +
                      kp->dpd_horizon_cur.y * kp->acc_horizon_cur.y;
            if (dot <= kp_dpd_acc_cos) {
                valid_fg = 0;
                kp->dpd_selected[1].error_fg = 1;
                kp->dpd_selected[0].error_fg = 1;
            }
        }

        if (kp->status.dpd_valid_fg == 2 && valid_fg == 2) {
            if (kp->dpd_2obj_cnt == 200) {
                kp->sec_nrm_len_1obj = kp->sec_length;
            } else {
                kp->dpd_2obj_cnt++;
            }
        } else {
            kp->dpd_2obj_cnt = 0;
        }
    } else {
        kp->dpd_2obj_cnt = 0;
    }

    calc_dpd_variable(kp, valid_fg);
}

void clamp_stick_circle(Vec2 *stick, s32 x, s32 y, s32 min, s32 max) {
    f32 fx = (f32)x;
    f32 fy = (f32)y;
    f32 fmin = (f32)min;
    f32 fmax = (f32)max;
    f32 len = (f32)sqrt(fx * fx + fy * fy);

    if (len <= fmin) {
        stick->x = stick->y = 0.0f;
    } else if (len >= fmax) {
        stick->x = fx / len;
        stick->y = fy / len;
    } else {
        f32 scale = ((len - fmin) / (fmax - fmin)) / len;
        stick->x = fx * scale;
        stick->y = fy * scale;
    }
}

static inline void clamp_trigger(f32 *dst, s32 val, s32 min, s32 max) {
    if (val <= min) {
        *dst = 0.0f;
    } else if (val >= max) {
        *dst = 1.0f;
    } else {
        *dst = (f32)(val - min) / (f32)(max - min);
    }
}

void clamp_stick_cross(Vec2 *stick, s32 x, s32 y, s32 min, s32 max) {
    f32 len2;

    if (x < 0) {
        clamp_trigger(&stick->x, -x, min, max);
        stick->x = -stick->x;
    } else {
        clamp_trigger(&stick->x, x, min, max);
    }

    if (y < 0) {
        clamp_trigger(&stick->y, -y, min, max);
        stick->y = -stick->y;
    } else {
        clamp_trigger(&stick->y, y, min, max);
    }

    len2 = stick->x * stick->x + stick->y * stick->y;
    if (len2 > 1.0f) {
        f32 len = (f32)sqrt(len2);
        stick->x /= len;
        stick->y /= len;
    }
}

void read_kpad_stick(KPADInsideStatus *kp, WPADUnifiedStatus *uni) {
    void (*clamp_fn)(Vec2 *, s32, s32, s32, s32);
    KPADFsExt *fs = &kp->status.ex_status.fs;
    KPADClExt *cl = &kp->status.ex_status.cl;

    if (kp_stick_clamp_mode != 0) {
        clamp_fn = clamp_stick_circle;
    } else {
        clamp_fn = clamp_stick_cross;
    }

    if (uni->dev == 1 && (uni->data_format == 3 || uni->data_format == 4 || uni->data_format == 5)) {
        if (kp->dev_changed_fg != 0) {
            kp->dev_changed_fg = 0;
            fs->stick = kp_zero_vec2;
            fs->acc.x = fs->acc.z = 0.0f;
            fs->acc.y = -1.0f;
            fs->acc_value = 1.0f;
            fs->acc_speed = 0.0f;
        }
        clamp_fn(&fs->stick, uni->ext.fs.fsStickX, uni->ext.fs.fsStickY,
                 kp_fs_stick_min, kp_fs_stick_max);
    } else if (uni->dev == 2 && (uni->data_format == 6 || uni->data_format == 7 || uni->data_format == 8)) {
        if (kp->dev_changed_fg != 0) {
            kp->dev_changed_fg = 0;
            cl->lstick = kp_zero_vec2;
            cl->rstick = kp_zero_vec2;
            cl->ltrigger = cl->rtrigger = 0.0f;
            cl->hold = cl->trig = cl->release = 0;
            kp->cl_repeat_time = 0;
            kp->cl_repeat_next = kp->btn_repeat_delay;
        }
        clamp_fn(&cl->lstick, uni->ext.cl.clLStickX, uni->ext.cl.clLStickY,
                 kp_cl_stick_min, kp_cl_stick_max);
        clamp_fn(&cl->rstick, uni->ext.cl.clRStickX, uni->ext.cl.clRStickY,
                 kp_cl_stick_min, kp_cl_stick_max);
        clamp_trigger(&cl->ltrigger, uni->ext.cl.clTriggerL, kp_cl_trigger_min, kp_cl_trigger_max);
        clamp_trigger(&cl->rtrigger, uni->ext.cl.clTriggerR, kp_cl_trigger_min, kp_cl_trigger_max);
    }
}

s32 KPADRead(s32 chan, KPADStatus *dest, u32 max_statuses) {
    KPADInsideStatus *kp = &inside_kpads[chan];
    s32 read_cnt = 0;
    s32 intr;
    s32 probe_err;
    u32 buf_cnt;
    WPADUnifiedStatus last_uni;

    intr = OSDisableInterrupts();
    if (kp->reading_fg != 0) {
        OSRestoreInterrupts(intr);
        return 0;
    }
    kp->reading_fg = 1;

    probe_err = WPADProbe(chan, NULL);
    if (probe_err == -1) {
        if (kp->control_dpd_cb != NULL && kp->dpd_cb_start_sent != 0 && kp->dpd_cb_end_sent == 0) {
            if (kp->control_dpd_cb != NULL && kp->dpd_cb_end_sent == 0) {
                kp->dpd_cb_end_sent = 1;
                kp->control_dpd_cb(chan, 1);
                kp->dpd_cb_start_sent = 0;
            }
            kp->dpd_ctrl_busy = 0;
        }
    }
    OSRestoreInterrupts(intr);

    if (kp->reset_req_fg != 0) {
        kp->status.wpad_err = (s8)probe_err;
        reset_kpad(kp);
    }

    WPADSetSamplingCallback(chan, KPADiSamplingCallback);

    if (kp->buf_cnt != 0 && dest != NULL && max_statuses != 0) {
        s32 intr2 = OSDisableInterrupts();
        s32 idx;
        s32 i;
        KPADStatus *dst_ptr;

        buf_cnt = kp->buf_cnt;
        read_cnt = (buf_cnt <= max_statuses) ? (s32)buf_cnt : (s32)max_statuses;
        kp->buf_cnt = 0;

        idx = (s32)kp->buf_idx - read_cnt;
        if (idx < 0) {
            idx += 16;
        }

        dst_ptr = &dest[read_cnt - 1];
        for (i = read_cnt - 1; i > 0; i--) {
            dst_ptr--;
            *(WPADUnifiedStatus *)dst_ptr = kp->uni_ring_buf[idx];
            idx++;
            if (idx >= 16) {
                idx = 0;
            }
        }
        last_uni = kp->uni_ring_buf[idx];
        OSRestoreInterrupts(intr2);

        {
            WPADAccGravityUnit core_grav = { 1, 1, 1 };
            WPADAccGravityUnit fs_grav = { 1, 1, 1 };

            WPADGetAccGravityUnit(chan, 0, &core_grav);
            if (core_grav.z * core_grav.x * core_grav.y != 0) {
                kp->acc_scale[0] = 1.0f / (f32)core_grav.x;
                kp->acc_scale[1] = 1.0f / (f32)core_grav.y;
                kp->acc_scale[2] = 1.0f / (f32)core_grav.z;
            } else {
                kp->acc_scale[0] = kp->acc_scale[1] = kp->acc_scale[2] = 0.01f;
            }

            WPADGetAccGravityUnit(chan, 1, &fs_grav);
            if (fs_grav.z * fs_grav.x * fs_grav.y != 0) {
                kp->fs_acc_scale[0] = 1.0f / (f32)fs_grav.x;
                kp->fs_acc_scale[1] = 1.0f / (f32)fs_grav.y;
                kp->fs_acc_scale[2] = 1.0f / (f32)fs_grav.z;
            } else {
                kp->fs_acc_scale[0] = kp->fs_acc_scale[1] = kp->fs_acc_scale[2] = 0.005f;
            }
        }

        {
            u32 core_btn = 0xFFFF;
            u32 fs_btn = 0xFFFF;
            u32 cl_btn = 0xFFFF;
            u32 dev_type = 0xFD;
            KPADStatus *p = &dest[read_cnt - 1];
            u32 rem = (u32)read_cnt;

            do {
                WPADUnifiedStatus *u;
                p--;
                u = (rem > 1) ? (WPADUnifiedStatus *)p : &last_uni;

                switch (u->err) {
                    case 0:
                        dev_type = u->dev;
                        if (dev_type == 1) {
                            fs_btn = u->button;
                            cl_btn = 0;
                        } else if (dev_type == 2) {
                            cl_btn = u->ext.cl.clButton;
                            fs_btn = 0;
                        } else {
                            cl_btn = 0;
                            fs_btn = 0;
                        }
                        core_btn = u->button;
                        break;
                    case -2:
                    case -7:
                        core_btn = u->button;
                        break;
                }
                rem--;
            } while (rem != 0);

            if (core_btn == 0xFFFF) {
                KPADStatus *out = dest;
                s32 n = read_cnt;
                do {
                    *out = kp->status;
                    out++;
                    n--;
                } while (n != 0);
                kp->reading_fg = 0;
                return read_cnt;
            }

            if (fs_btn == 0xFFFF) {
                fs_btn = kp->status.hold;
            }
            if (cl_btn == 0xFFFF) {
                cl_btn = kp->status.ex_status.cl.hold;
            }

            {
                u32 prev_hold = kp->status.hold & 0xFFFF;
                u32 new_hold = (core_btn & 0x9FFF) | (fs_btn & 0x6000);
                u32 diff = new_hold ^ prev_hold;
                kp->status.hold = new_hold;
                kp->status.trig = diff & new_hold;
                kp->status.release = diff & prev_hold;
            }

            if (dev_type == 2) {
                u32 prev_cl = kp->status.ex_status.cl.hold & 0xFFFF;
                u32 new_cl = cl_btn & 0xFFFF;
                u32 diff = new_cl ^ prev_cl;
                kp->status.ex_status.cl.hold = new_cl;
                kp->status.ex_status.cl.trig = diff & new_cl;
                kp->status.ex_status.cl.release = diff & prev_cl;
            }

            calc_button_repeat(kp, dev_type, buf_cnt);

            {
                KPADStatus *out = &dest[read_cnt - 1];
                u32 n = (u32)read_cnt;

                do {
                    WPADUnifiedStatus *u;
                    out--;
                    u = (n > 1) ? (WPADUnifiedStatus *)out : &last_uni;

                    kp->status.wpad_err = u->err;
                    if (kp->status.dev_type != u->dev) {
                        if ((u8)(u->err + 2) <= 2) {
                            kp->status.dev_type = u->dev;
                            kp->dev_changed_fg = 1;
                        }
                    }
                    kp->status.data_format = u->data_format;

                    switch (u->err) {
                        case 0:
                            read_kpad_stick(kp, u);
                        case -7:
                            read_kpad_acc(kp, u);
                            read_kpad_dpd(kp, u);
                            break;
                        default:
                            kp->status.dpd_valid_fg = 0;
                            break;
                    }

                    out[1] = kp->status;
                    n--;
                } while (n != 0);
            }
        }
    }

    kp->reading_fg = 0;
    return read_cnt;
}

void KPADInit(void) {
    s32 chan;
    s32 intr;

    WPADInit();
    while (WPADGetStatus() != 3) {
    }

    memset(inside_kpads, 0, sizeof(inside_kpads));
    kp_dist_max = 1.0f + (f32)WPADGetDpdSensitivity();

    for (chan = 0; chan < 4; chan++) {
        KPADInsideStatus *kp = &inside_kpads[chan];
        u32 i;

        kp->dpd_enabled = 1;
        kp->dpd_cmd = 0;
        kp->status.dev_type = 0xFD;
        kp->status.data_format = 0;

        kp->dist_org = kp_dist_org;
        kp->acc_horizon = kp_acc_horizon;
        kp->dpd_horizon = kp_dpd_horizon;
        kp->center_org = kp_center_org;
        calc_dpd_scale(kp);

        kp->pos_play_radius = kp->hori_play_radius = kp->dist_play_radius = kp->acc_play_radius = 0.0f;
        kp->pos_sensitivity = kp->hori_sensitivity = kp->dist_sensitivity = kp->acc_sensitivity = 1.0f;

        KPADSetBtnRepeat(chan, 0.0f, 0.0f);

        KPADCalibrateDPD(chan);

        i = 0;
        do {
            kp->uni_ring_buf[i].err = -1;
        } while (++i < 16);
    }

    {
        f32 interval = kp_obj_interval;
        intr = OSDisableInterrupts();
        kp_obj_interval = interval;
        kp_dist_vv1 = kp_dist_min = interval / 0.383864f;
        OSRestoreInterrupts(intr);
    }

    for (chan = 3; chan >= 0; chan--) {
        WPADControlMotor(chan, 0);
        inside_kpads[chan].reset_req_fg = 1;
    }

    OSRegisterVersion(__KPADVersion);
}

void KPADDisableDPD(s32 chan) {
    inside_kpads[chan].dpd_enabled = 0;
}

void KPADEnableDPD(s32 chan) {
    inside_kpads[chan].dpd_enabled = 1;
}

void KPADiSamplingCallback(s32 chan) {
    KPADInsideStatus *kp = &inside_kpads[chan];
    u32 dev_type;

    if (WPADProbe(chan, &dev_type) != -1) {
        u32 idx = kp->buf_idx;
        WPADUnifiedStatus *dst;
        s32 tbl_idx;
        u8 cur_dpd_cmd;

        if (idx >= 16) {
            idx = 0;
        }
        dst = &kp->uni_ring_buf[idx];
        WPADRead(chan, dst);
        dst->data_format = (u8)WPADGetDataFormat(chan);

        kp->buf_idx = (u8)(idx + 1);
        if (kp->buf_cnt < 16) {
            kp->buf_cnt++;
        }

        switch (dev_type) {
            case 0:
            case 0xFB:
            case 0xFC:
            case 0xFF:
                tbl_idx = 0;
                break;
            case 1:
                tbl_idx = 2;
                break;
            case 2:
                tbl_idx = 4;
                break;
            default:
                goto done;
        }

        if (kp->dpd_enabled != 0) {
            tbl_idx++;
        }

        cur_dpd_cmd = (u8)(WPADIsDpdEnabled(chan) ? kp->dpd_cmd : 0);
        {
            const u8 *tbl = dpd_fmt_table[tbl_idx];
            if (cur_dpd_cmd != dpd_fmt_table[tbl_idx][0]) {
                if (kp->control_dpd_cb != NULL && kp->dpd_cb_start_sent == 0) {
                    kp->dpd_cb_start_sent = 1;
                    kp->control_dpd_cb(chan, 0);
                    kp->dpd_cb_end_sent = 0;
                }
                if (kp->dpd_ctrl_busy == 0) {
                    kp->dpd_ctrl_busy = 1;
                    if (WPADControlDpd(chan, tbl[0], KPADiControlDpdCallback) == 0) {
                        kp->dpd_cmd = tbl[0];
                    }
                }
            } else if (dst->data_format != tbl[1]) {
                WPADSetDataFormat(chan, tbl[1]);
            }
        }
    }

done:
    if (kp->sampling_cb != NULL) {
        kp->sampling_cb(chan);
    }
}

void KPADiControlDpdCallback(s32 chan, s32 result) {
    KPADInsideStatus *kp = &inside_kpads[chan];

    if (result == 0) {
        if (kp->control_dpd_cb != NULL && kp->dpd_cb_end_sent == 0) {
            kp->dpd_cb_end_sent = 1;
            kp->control_dpd_cb(chan, 1);
            kp->dpd_cb_start_sent = 0;
        }
    }

    kp->dpd_ctrl_busy = 0;
}
