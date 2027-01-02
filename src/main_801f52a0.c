#include <common.h>

extern "C" {

typedef struct Vec3_52A0 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_52A0;

typedef struct Part801F52A0 {
    u8 pad_00[0x2c];
    u32 flags2c; // 0x2c
} Part801F52A0;

typedef struct Work801F52A0 {
    u8 pad_00[0x4];
    Vec3_52A0 hist[140]; // 0x04..0x694
    Vec3_52A0 unk_694;   // 0x694
    u8 pad_6a0[0x1c];
    s32 offsets[7];      // 0x6bc..0x6d8
    s32 step;            // 0x6d8
    u8 pad_6dc[0x1c];
    f32 unk_6f8;         // 0x6f8
    u8 pad_6fc[0x64];
} Work801F52A0; // size 0x760

typedef struct Npc801F52A0 {
    u8 pad_00[0x2a0];
    Vec3_52A0 pos;      // 0x2a0
    u8 pad_2ac[0x264];
    Work801F52A0 * work; // 0x510
    u8 pad_514[0x8];
    s32 unk_51c;        // 0x51c
} Npc801F52A0;

typedef struct Evt801F52A0 {
    u8 pad_00[0x168];
    Npc801F52A0 * npc; // 0x168
} Evt801F52A0;

extern void * __memAlloc(s32 heap, u32 size);
extern void * memset(void * ptr, s32 val, u32 size);
extern Part801F52A0 * npcGetPartById(Npc801F52A0 * npc, s32 id);

s32 func_801f52a0(Evt801F52A0 * evt);

s32 func_801f52a0(Evt801F52A0 * evt) {
    s32 i;
    Npc801F52A0 * npc = evt->npc;
    Work801F52A0 * w = (Work801F52A0 *)__memAlloc(1, sizeof(Work801F52A0));
    npc->work = w;
    memset(w, 0, sizeof(Work801F52A0));

    if (npc->unk_51c == 0) {
        w->step = 18;
    } else {
        w->step = 12;
    }

    for (i = 0; i < 140; i++) {
        w->hist[i].x = npc->pos.x;
        w->hist[i].y = npc->pos.y;
        w->hist[i].z = npc->pos.z;
    }

    for (i = 0; i < 7; i++) {
        w->offsets[i] = i * w->step;
    }

    for (i = 1; i < 7; i++) {
        Part801F52A0 * part = npcGetPartById(npc, i + 2);
        part->flags2c |= 0x01000000;
    }

    w->unk_694.x = npc->pos.x;
    w->unk_694.y = npc->pos.y;
    w->unk_694.z = npc->pos.z;
    w->unk_6f8 = -1.0f;

    return 2;
}

}
