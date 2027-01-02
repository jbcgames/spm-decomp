#include <common.h>

extern "C" {

typedef struct Vec3_1E50 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_1E50;

typedef struct Mario80211E50 {
    u8 pad_00[0x5c];
    Vec3_1E50 pos; // 0x5c
} Mario80211E50;

typedef struct Npc80211E50 {
    u8 pad_00[0x2ec];
    s32 is3D; // 0x2ec
} Npc80211E50;

typedef struct Out80211E50 {
    s32 valid;     // 0x00
    Vec3_1E50 pos; // 0x04
} Out80211E50;

typedef struct HitCheck80211E50 {
    u8 pad_00[0xc];
    Vec3_1E50 pos;      // 0x0c (r1+0x50)
    Vec3_1E50 dir;      // 0x18 (r1+0x5c)
    u8 pad_24[0x18];
    f32 len;            // 0x3c (r1+0x80)
    Npc80211E50 * npc;  // 0x40 (r1+0x84)
} HitCheck80211E50;

extern const u8 _pad_rodata_80211e50[0x18] = { 0 };

extern Mario80211E50 * marioGetPtr(void);
extern s32 func_801bcc8c(void);
extern s32 hitCheckVecFilter(HitCheck80211E50 * chk, void * filter);

s32 func_80211e50(Npc80211E50 * npc, Out80211E50 * arr, s32 idx, s32 is3D);

s32 func_80211e50(Npc80211E50 * npc, Out80211E50 * arr, s32 idx, s32 is3D) {
    Mario80211E50 * m = marioGetPtr();
    HitCheck80211E50 chk;
    s32 step;
    if (idx < 12) {
        step = idx;
    } else {
        step = -(idx - 12);
    }

    s32 saved3D = npc->is3D;
    if (is3D == 0) {
        npc->is3D = 0;
    } else {
        npc->is3D = 1;
    }

    chk.pos.x = m->pos.x;
    chk.pos.y = m->pos.y;
    chk.pos.z = m->pos.z;
    chk.pos.y += 1.0f;

    if (is3D == 0) {
        chk.pos.x += (f32)(step * 15);
    } else {
        chk.pos.z += (f32)(step * 15);
    }

    chk.npc = npc;
    chk.len = 5.0f;
    Vec3_1E50 down = { 0.0f, -1.0f, 0.0f };
    chk.dir.x = down.x;
    chk.dir.y = down.y;
    chk.dir.z = down.z;

    if (hitCheckVecFilter(&chk, (void *)func_801bcc8c) != 0) {
        arr[idx].valid = 1;
        arr[idx].pos.x = chk.pos.x;
        arr[idx].pos.y = chk.pos.y;
        arr[idx].pos.z = chk.pos.z;
    }

    chk.len = 15.0f;
    if (is3D == 0) {
        if (idx < 12) {
            Vec3_1E50 d = { 1.0f, 0.0f, 0.0f };
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        } else {
            Vec3_1E50 d = { -1.0f, 0.0f, 0.0f };
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        }
    } else {
        if (idx < 12) {
            Vec3_1E50 d = { 0.0f, 0.0f, 1.0f };
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        } else {
            Vec3_1E50 d = { 0.0f, 0.0f, -1.0f };
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        }
    }

    s32 hit = hitCheckVecFilter(&chk, (void *)func_801bcc8c);
    npc->is3D = saved3D;
    if (hit != 0) {
        return (idx < 12) ? 1 : 2;
    }
    return 0;
}

}
