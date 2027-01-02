#include <common.h>

typedef struct {
    s32 type;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    u32 pad18;
    s32 i1c;
    s32 i20;
    s32 i24;
    s32 i28;
    s32 i2c;
    s32 i30;
    s32 i34;
    s32 i38;
    f32 f3c;
    s16 s40;
    u8 pad42[0xe];
    f32 f50;
    f32 f54;
} Work800c5f98;

extern "C" {
typedef struct { u8 r1, g1, b1, a1, pad[8], r0, g0, b0, a0; } Color800c5f98;
extern Color800c5f98 *volatile lbl_8040a044[];

s32 irand(s32 max);
f32 frand(f32 max);
f64 sin(f64 x);
f64 cos(f64 x);

void func_800c5f98(Work800c5f98 *wp, s32 idx, s32 type);
}

static inline f32 sin_f(f32 x) {
    return (f32)sin(x);
}

static inline f32 cos_f(f32 x) {
    return (f32)cos(x);
}

void func_800c5f98(Work800c5f98 *wp, s32 idx, s32 type) {
    wp->type = type;
    switch (type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            wp->s40 = (s16)(idx * 4);
            wp->x = 0.0f;
            wp->y = 0.0f;
            wp->z = 0.0f;
            wp->f3c = 0.0f;
            wp->vx = -2.4f;
            wp->vy = 0.1f;
            wp->i1c = 0x40;
            wp->i38 = 0xff;
            break;
        case 7:
            wp->s40 = (s16)(idx * 8);
            wp->x = 0.0f;
            wp->y = 0.0f;
            wp->z = 0.0f;
            wp->f3c = 0.0f;
            wp->vx = -2.0f;
            wp->vy = 0.1f;
            wp->i1c = 0x40;
            wp->i38 = 0xff;
            break;
        case 8:
            wp->s40 = (s16)(idx * 6);
            wp->x = 0.0f;
            wp->y = 0.0f;
            wp->z = 0.0f;
            wp->f3c = 0.0f;
            wp->vx = -3.0f;
            wp->vy = -1.0f;
            wp->i1c = 0x2a;
            wp->i38 = 0xff;
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16: {
            f32 speed;
            f32 angle = 240.0f + (f32)irand(60);
            speed = (f32)(irand(50) + 10) / 10.0f;
            speed *= 1.5f;
            wp->s40 = (s16)idx;
            wp->x = 0.0f;
            wp->y = 0.0f;
            wp->z = 0.0f;
            wp->vx = speed * sin_f(0.0174532924f * angle);
            wp->vy = speed * cos_f(0.0174532924f * angle);
            wp->f3c = 1.0f;
            wp->i1c = 0x1e;
            wp->i38 = 0xff;
            wp->i20 = lbl_8040a044[type % 10]->r0;
            wp->i24 = lbl_8040a044[type % 10]->g0;
            wp->i28 = lbl_8040a044[type % 10]->b0;
            wp->i2c = lbl_8040a044[type % 10]->r1;
            wp->i30 = lbl_8040a044[type % 10]->g1;
            wp->i34 = lbl_8040a044[type % 10]->b1;
            break;
        }
        case 17:
        case 18: {
            f32 speed;
            f32 angle = 225.0f + (f32)irand(90);
            speed = (f32)(irand(50) + 10) / 10.0f;
            speed *= 1.5f;
            wp->s40 = (s16)irand(100);
            wp->x = 0.0f;
            wp->y = 0.0f;
            wp->z = 0.0f;
            wp->vx = speed * sin_f(0.0174532924f * angle);
            wp->vy = speed * cos_f(0.0174532924f * angle);
            wp->f3c = 1.0f;
            wp->i1c = 0x3c;
            wp->i38 = 0xff;
            wp->i20 = lbl_8040a044[type % 10]->r0;
            wp->i24 = lbl_8040a044[type % 10]->g0;
            wp->i28 = lbl_8040a044[type % 10]->b0;
            wp->i2c = lbl_8040a044[type % 10]->r1;
            wp->i30 = lbl_8040a044[type % 10]->g1;
            wp->i34 = lbl_8040a044[type % 10]->b1;
            break;
        }
    }
    wp->f50 = 0.0f;
    wp->f54 = 5.0f + frand(10.0f);
    if (irand(1000) < 500) {
        wp->f54 *= -1.0f;
    }
}
