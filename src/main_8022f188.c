#include <common.h>

extern "C" {

typedef struct Vec3_F188 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_F188;

typedef struct Npc8022F188 {
    u8 pad_00[0x2a0];
    Vec3_F188 pos; // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;      // 0x2ec
    u8 pad_2f0[0xcc];
    f32 unk_3bc;   // 0x3bc
    u8 pad_3c0[0x48];
    s32 unk_408;   // 0x408
    s32 unk_40c;   // 0x40c
    u8 pad_410[0x5c];
    u32 flags46c;  // 0x46c
    u8 pad_470[0x98];
    s32 dir;       // 0x508
} Npc8022F188;

typedef struct Evt8022F188 {
    u8 pad_00[0x14];
    s32 * pCurData;    // 0x14
    u8 pad_18[0x150];
    Npc8022F188 * npc; // 0x168
} Evt8022F188;

typedef struct HitCheck8022F188 {
    u8 pad_00[0xc];
    Vec3_F188 pos;  // 0x0c (r1+0x44)
    Vec3_F188 dir;  // 0x18 (r1+0x50)
    u8 pad_24[0x18];
    f32 len;        // 0x3c (r1+0x74)
    u8 pad_40[0x4];
} HitCheck8022F188;

extern void PSVECNormalize(const Vec3_F188 * src, Vec3_F188 * dst);
extern void evtSetValue(Evt8022F188 * evt, s32 expr, s32 val);
extern s32 hitCheckVecFilter(HitCheck8022F188 * chk, void * filter);
extern void func_801c8d54(Npc8022F188 * npc);

extern const u8 _pad_rodata_8022f188[0x1b8] = { 0 };

s32 func_8022f188(Evt8022F188 * evt);

s32 func_8022f188(Evt8022F188 * evt) {
    s32 outVar = evt->pCurData[0];
    Npc8022F188 * npc = evt->npc;
    HitCheck8022F188 chk;
    f32 len = 40.0f;

    chk.pos.x = npc->pos.x;
    chk.pos.y = npc->pos.y;
    chk.pos.z = npc->pos.z;
    if (npc->is3D == 0) {
        if (npc->dir > 0) {
            Vec3_F188 d = { 1.0f, 0.0f, 0.0f };
            chk.dir = d;
        } else {
            Vec3_F188 d = { -1.0f, 0.0f, 0.0f };
            chk.dir = d;
        }
    } else {
        if (npc->dir > 0) {
            Vec3_F188 d = { 0.0f, 0.0f, 1.0f };
            chk.dir = d;
        } else {
            Vec3_F188 d = { 0.0f, 0.0f, -1.0f };
            chk.dir = d;
        }
    }

    chk.len = len;
    PSVECNormalize(&chk.dir, &chk.dir);
    evtSetValue(evt, outVar, 0);

    if (npc->unk_40c == 0) {
        return 2;
    }

    if (npc->unk_408 != 0) {
        chk.pos.y = 50.0f + npc->pos.y;
        if (hitCheckVecFilter(&chk, NULL) == 0) {
            func_801c8d54(npc);
            npc->unk_3bc = 400.0f;
            evtSetValue(evt, outVar, 1);
            return 2;
        }
    }

    chk.pos.y = 10.0f + npc->pos.y;
    if (hitCheckVecFilter(&chk, NULL) == 0) {
        return 2;
    }

    chk.pos.y = 50.0f + npc->pos.y;
    if (hitCheckVecFilter(&chk, NULL) == 0) {
        func_801c8d54(npc);
        npc->unk_3bc = 400.0f;
        npc->flags46c |= 0x100;
        evtSetValue(evt, outVar, 1);
        return 2;
    }

    return 2;
}

}
