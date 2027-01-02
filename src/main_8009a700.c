#include <common.h>
#include <wii/mtx.h>

extern "C" {

typedef struct EffEntry8009A700 {
    u16 flags;
    u16 unk_02;
    u8 pad_04[0x8];
    void * userWork;
} EffEntry8009A700;

typedef struct Sub8009A700 {
    s32 state;   // +0x00 (0x58)
    s32 active;  // +0x04 (0x5c)
    s32 timer;   // +0x08 (0x60)
    f32 x;       // +0x0c (0x64)
    f32 y;       // +0x10 (0x68)
    f32 z;       // +0x14 (0x6c)
    f32 vx;      // +0x18 (0x70)
    f32 vy;      // +0x1c (0x74)
    f32 vz;      // +0x20 (0x78)
    f32 ox;      // +0x24 (0x7c)
    f32 oy;      // +0x28 (0x80)
    f32 ovx;     // +0x2c (0x84)
    f32 ovy;     // +0x30 (0x88)
} Sub8009A700;   // size = 0x34

typedef struct EffWork8009A700 {
    s32 state;      // 0x00
    f32 x;          // 0x04
    f32 y;          // 0x08
    f32 z;          // 0x0c
    f32 alpha;      // 0x10
    f32 unk_14;     // 0x14
    u8 pad_18[0x18];
    s32 flag30;     // 0x30
    s32 timer;      // 0x34
    s32 maxTime0;   // 0x38
    s32 unk_3c;     // 0x3c
    s32 maxTime2;   // 0x40
    f32 angle;      // 0x44
    f32 angleStep;  // 0x48
    s32 subActive;  // 0x4c
    s32 subTimer;   // 0x50
    s32 subMax;     // 0x54
    Sub8009A700 sub[3]; // 0x58..0xf4
    s32 subMaxTime0;// 0xf4
    u8 unk_f8[0x4]; // 0xf8
} EffWork8009A700;

extern void effDelete(EffEntry8009A700 * entry);
extern void func_80061eb8(void * a, s32 b, f32 * px, f32 * py, f32 * pz, s32 f, f32 * g, f32 * h, f32 i, f32 j, s32 k, f32 * l, f32 * m);
extern f32 dispCalcZ(Vec3 * pos);
extern void dispEntry(s32 cameraId, s32 renderMode, f32 order, void (*cb)(s32, void *), void * param);
extern void func_8009aa68(s32 cameraId, void * param);

void func_8009a700(EffEntry8009A700 * entry);

void func_8009a700(EffEntry8009A700 * entry) {
    EffWork8009A700 * wp = (EffWork8009A700 *)entry->userWork;
    s32 i;
    f32 outX;
    f32 outY;
    f32 outZ;
    Vec3 pos;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        wp->flag30 = 1;
    }

    switch (wp->state) {
        case 0:
            if (wp->timer > wp->maxTime0) {
                wp->timer = 0;
                wp->state++;
            }
            break;
        case 1:
            if (wp->flag30 == 1) {
                wp->timer = 0;
                wp->state++;
            } else {
                if (wp->sub[0].active == 0 && wp->timer > 8) {
                    wp->sub[0].active = 1;
                }
                if (wp->sub[1].active == 0 && wp->timer > 16) {
                    wp->sub[1].active = 1;
                }
                if (wp->sub[2].active == 0 && wp->timer > 24) {
                    wp->sub[2].active = 1;
                }
            }
            break;
        case 2:
            if (wp->timer > wp->maxTime2 + 60) {
                effDelete(entry);
                return;
            }
            break;
    }

    if (wp->flag30 == 2) {
        wp->alpha -= 0.1f;
        if (wp->alpha <= 0.0f) {
            effDelete(entry);
            return;
        }
    }

    wp->timer++;
    wp->angle += wp->angleStep;
    if (wp->subActive != 0) {
        if (wp->subTimer > wp->subMax) {
            wp->subActive = 0;
        }
        wp->subTimer++;
    }

    for (i = 0; i < 3; i++) {
        if (wp->sub[i].active != 0) {
            switch (wp->sub[i].state) {
                case 0:
                    if (wp->sub[i].timer > wp->subMaxTime0) {
                        wp->sub[i].timer = 0;
                        wp->sub[i].state++;
                    }
                    break;
                case 1:
                    if (wp->flag30 == 1) {
                        wp->sub[i].vx = 0.0f;
                        wp->sub[i].vz = 0.0f;
                        wp->sub[i].vy = 0.0f;
                        wp->sub[i].state++;
                    }
                    break;
                case 2:
                    wp->sub[i].ox += wp->sub[i].ovx;
                    wp->sub[i].oy += wp->sub[i].ovy;
                    wp->sub[i].ovy -= 0.2f;
                    wp->sub[i].timer--;
                    break;
            }
            wp->sub[i].timer++;
            wp->sub[i].x += wp->sub[i].vx;
            wp->sub[i].z += wp->sub[i].vz;
            wp->sub[i].y += wp->sub[i].vy;
        }
    }

    func_80061eb8(wp->unk_f8, 0, &wp->x, &wp->y, &wp->z, 0, &outX, &outY, 0.0f, 0.5f, 0, &wp->unk_14, &outZ);

    pos = (Vec3){ wp->x, wp->y, wp->z };
    dispEntry(5, 13, dispCalcZ(&pos), func_8009aa68, entry);
}

}
