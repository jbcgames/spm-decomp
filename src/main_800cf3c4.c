#include <common.h>

extern "C" {

typedef struct EffEntry800cf3c4 {
    u16 flags;
    u8 pad_02[6];
    s32 count;
    void *wp;
    void (*mainFunc)(struct EffEntry800cf3c4 *);
    const char *name;
} EffEntry800cf3c4;

typedef struct EffWork800cf3c4 {
    s32 type;
    f32 f04;
    f32 f08;
    f32 f0c;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    s32 unk20;
    s32 duration;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
} EffWork800cf3c4;

EffEntry800cf3c4 *effEntry(void);
void *__memAlloc(s32 heap, u32 size);
void func_800cf868(EffEntry800cf3c4 *);
f32 frand(f32 max);
void sincosf(f32 angle, f32 *s, f32 *c);
f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
s32 rand(void);
s32 irand(s32 max);

EffEntry800cf3c4 *func_800cf3c4(f32 x, f32 y, f32 z, s32 type, s32 duration);

}

EffEntry800cf3c4 *func_800cf3c4(f32 x, f32 y, f32 z, s32 type, s32 duration) {
    EffWork800cf3c4 *wp;
    EffEntry800cf3c4 *eff;
    s32 i;
    eff = effEntry();
    eff->name = "Audience";
    eff->count = 51;
    wp = (EffWork800cf3c4 *)__memAlloc(4, eff->count * sizeof(EffWork800cf3c4));
    eff->wp = wp;
    eff->mainFunc = func_800cf868;
    eff->flags |= 2;

    wp->type = type;
    wp->x = x;
    wp->y = y;
    wp->z = z;
    wp->unk20 = 0;
    wp->duration = (duration > 0) ? duration : 1000;
    wp->unk28 = 0;

    wp++;
    for (i = 1; i < eff->count; i++, wp++) {
        f32 ang;
        s32 flag = 0;
        if (i < 15) {
            ang = -80.0f + (160.0f * (f32)i) / 15.0f;
            ang += -5.0f + frand(10.0f);
        } else if (i < 40) {
            ang = 90.0f + (180.0f * (f32)(i - 15)) / 25.0f;
            ang += -5.0f + frand(10.0f);
        } else {
            ang = 135.0f + frand(90.0f);
            flag = 1;
        }

        f32 s, c;
        sincosf(ang, &s, &c);
        f32 absS = __fabsf(s);
        f32 absC = __fabsf(c);
        f32 scale;
        if (absS > absC) {
            scale = 1.0f / absS;
        } else {
            scale = 1.0f / absC;
        }
        if (flag != 0) {
            scale *= 0.85f + frand(0.95f - 0.85f);
        }

        wp->x = 274.0f * s * scale;
        wp->y = 210.0f * -c * scale;
        wp->angle = angleABf(0.0f, 0.0f, s, -c);
        wp->z = (f32)i;
        wp->unk28 = rand() & 0xf;
        wp->unk20 = 0;
        wp->unk30 = rand() % 5;
    }

    wp = (EffWork800cf3c4 *)eff->wp;
    EffWork800cf3c4 tmp;
    for (i = 0; i < 100; i++) {
        s32 a = irand(49) + 1;
        s32 b = irand(49) + 1;
        tmp = wp[a];
        wp[a] = wp[b];
        wp[b] = tmp;
    }

    return eff;
}
