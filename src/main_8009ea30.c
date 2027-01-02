#include <common.h>

extern "C" {

typedef struct Vec3_EA30 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_EA30;

typedef struct Sub8009EA30 {
    u8 unk_00;     // 0x48
    u8 timer;      // 0x49
    u8 pad_02[2];
    Vec3_EA30 pos; // 0x4c
    Vec3_EA30 vel; // 0x58
} Sub8009EA30; // size 0x1c

typedef struct Slot8009EA30 {
    u8 active;
    u8 pad[0x1f];
} Slot8009EA30; // size 0x20

typedef struct Work8009EA30 {
    u8 pad_00[0x3c];
    s32 unk_3c;           // 0x3c
    u8 pad_40[0x8];
    Sub8009EA30 sub[32];  // 0x48 (32 * 0x1c = 0x380 -> 0x3c8)
    u8 pad_3c8[0x8];
    s32 count1;           // 0x3d0
    Slot8009EA30 slot1[64]; // 0x3d4 (64 * 0x20 = 0x800 -> 0xbd4)
    u8 pad_bd4[0x8];
    s32 count2;           // 0xbdc
    Slot8009EA30 slot2[32]; // 0xbe0 (32 * 0x20 = 0x400 -> 0xfe0)
    u8 pad_fe0[0x8];
    s32 count3;           // 0xfe8
    Slot8009EA30 slot3[32]; // 0xfec
} Work8009EA30;

extern f32 frand(f32 max);
extern s32 irand(s32 max);
extern void func_8009e3e4(Work8009EA30 * w, s32 idx, Vec3_EA30 * pos, f32 ratio);
extern void func_8009e5f4(Work8009EA30 * w, s32 idx, Vec3_EA30 * pos);
extern void func_8009e76c(Work8009EA30 * w, s32 idx, Vec3_EA30 * pos);

void func_8009ea30(Work8009EA30 * w, s32 idx);

void func_8009ea30(Work8009EA30 * w, s32 idx) {
    w->sub[idx].vel.x *= 0.995f;
    w->sub[idx].vel.y *= 0.995f;
    w->sub[idx].vel.z *= 0.995f;

    w->sub[idx].vel.y *= 0.9f + frand(0.07f);

    if (w->sub[idx].pos.y > 270.0f) {
        w->sub[idx].pos.y += 0.2f * (270.0f - w->sub[idx].pos.y);
        w->sub[idx].vel.y *= 0.9f;
        w->sub[idx].vel.y -= 0.2f;
    } else if (w->sub[idx].pos.y < 30.0f) {
        w->sub[idx].pos.y += 0.2f * (30.0f - w->sub[idx].pos.y);
        w->sub[idx].vel.y *= 0.9f;
        w->sub[idx].vel.y += 0.2f;
    } else {
        w->sub[idx].vel.y += 0.1f;
    }

    w->sub[idx].vel.y += 0.1f;
    w->sub[idx].pos.x += w->sub[idx].vel.x;
    w->sub[idx].pos.y += w->sub[idx].vel.y;
    w->sub[idx].pos.z += w->sub[idx].vel.z;
    w->sub[idx].timer++;

    if (irand(3) == 0 || w->sub[idx].timer == 1) {
        for (s32 i = 0; i < w->count1; i++) {
            if (w->slot1[i].active == 0) {
                func_8009e3e4(w, i, &w->sub[idx].pos, (f32)w->sub[idx].timer / (f32)w->unk_3c);
                break;
            }
        }
    }

    if (irand(7) == 0) {
        for (s32 i = 0; i < w->count2; i++) {
            if (w->slot2[i].active == 0) {
                func_8009e5f4(w, i, &w->sub[idx].pos);
                break;
            }
        }
    }

    if (irand(7) == 0) {
        for (s32 i = 0; i < w->count3; i++) {
            if (w->slot3[i].active == 0) {
                func_8009e76c(w, i, &w->sub[idx].pos);
                break;
            }
        }
    }
}

}
