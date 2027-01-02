#include <common.h>

extern "C" {

typedef struct Vec3_F7C0 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_F7C0;

struct Eff8022F7C0;

typedef struct EffData8022F7C0 {
    u8 pad_00[0x4];
    Vec3_F7C0 pos;             // 0x04
    u8 pad_10[0x32];
    s16 unk_42;                // 0x42
    f32 unk_44;                // 0x44
    f32 unk_48;                // 0x48
    struct Eff8022F7C0 * child; // 0x4c
} EffData8022F7C0;

typedef struct Eff8022F7C0 {
    u8 pad_00[0xc];
    EffData8022F7C0 * data;    // 0x0c
} Eff8022F7C0;

typedef struct Part8022F7C0 {
    u8 pad_00[0x2a8];
    Eff8022F7C0 * eff;         // 0x2a8
} Part8022F7C0;

typedef struct Npc8022F7C0 {
    u8 pad_00[0x2a0];
    Vec3_F7C0 pos;             // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;                  // 0x2ec
    u8 pad_2f0[0x218];
    s32 dir;                   // 0x508
} Npc8022F7C0;

typedef struct Evt8022F7C0 {
    u8 pad_00[0x168];
    Npc8022F7C0 * npc;         // 0x168
} Evt8022F7C0;

extern Part8022F7C0 * npcGetPartById(Npc8022F7C0 * npc, s32 partId);
extern Eff8022F7C0 * func_800c63a0(s32 a, s32 b, f32 x, f32 y, f32 z, f32 scale);

s32 func_8022f7c0(Evt8022F7C0 * evt);

s32 func_8022f7c0(Evt8022F7C0 * evt) {
    Npc8022F7C0 * npc = evt->npc;
    Part8022F7C0 * part = npcGetPartById(npc, 9);

    Vec3_F7C0 pos;
    pos.x = npc->pos.x;
    pos.y = npc->pos.y;
    pos.z = npc->pos.z;
    pos.y += 50.0f;
    if (npc->is3D == 0) {
        pos.x += 25.0f * (f32)npc->dir;
    } else {
        pos.z += 25.0f * (f32)npc->dir;
    }

    Eff8022F7C0 * eff = func_800c63a0(0, 1000, pos.x, pos.y, pos.z, 1.0f);
    eff->data->unk_42 = 1;
    if (eff->data->child != NULL) {
        eff->data->child->data->unk_42 = 1;
    }
    part->eff = eff;

    eff->data->unk_44 = 90.0f * (f32)npc->dir + 90.0f;
    if (eff->data->child != NULL) {
        eff->data->child->data->unk_44 = 90.0f * (f32)npc->dir + 90.0f;
    }

    if (npc->dir >= 0) {
        eff->data->unk_48 = -36.0f;
        if (eff->data->child != NULL) {
            eff->data->child->data->unk_48 = -36.0f;
        }
    } else {
        eff->data->unk_48 = 36.0f;
        if (eff->data->child != NULL) {
            eff->data->child->data->unk_48 = 36.0f;
        }
    }

    Vec3_F7C0 pos2;
    pos2.x = npc->pos.x;
    pos2.y = npc->pos.y;
    pos2.z = npc->pos.z;
    pos2.y += 50.0f;
    if (npc->is3D == 0) {
        pos2.x += 25.0f * (f32)npc->dir;
    } else {
        pos2.z += 25.0f * (f32)npc->dir;
    }

    eff->data->pos.x = pos2.x;
    eff->data->pos.y = pos2.y;
    eff->data->pos.z = pos2.z;
    if (eff->data->child != NULL) {
        eff->data->child->data->pos.x = pos2.x;
        eff->data->child->data->pos.y = pos2.y;
        eff->data->child->data->pos.z = pos2.z;
    }

    return 2;
}

}
