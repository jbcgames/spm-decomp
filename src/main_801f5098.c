#include <common.h>

extern "C" {

typedef struct Vec3_5098 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_5098;

typedef struct Work801F5098 {
    s32 idx;             // 0x00
    Vec3_5098 hist[140]; // 0x04..0x694
    u8 pad_694[0x60];
    s32 unk_6f4;         // 0x6f4
} Work801F5098;

typedef struct Npc801F5098 {
    u8 pad_00[0x2a0];
    Vec3_5098 pos;       // 0x2a0
    u8 pad_2ac[0x264];
    Work801F5098 * work; // 0x510
    u8 pad_514[0xc];
    s32 unk_520;         // 0x520
    s32 unk_524;         // 0x524
} Npc801F5098;

typedef struct Evt801F5098 {
    u8 pad_00[0x168];
    Npc801F5098 * npc; // 0x168
} Evt801F5098;

extern void * npcGetPartById(Npc801F5098 * npc, s32 id);
extern void func_801f4f5c(void * part);

s32 func_801f5098(Evt801F5098 * evt);

s32 func_801f5098(Evt801F5098 * evt) {
    Npc801F5098 * npc = evt->npc;
    Work801F5098 * w = npc->work;
    s32 unk520 = npc->unk_520;
    s32 unk524 = npc->unk_524;

    if (w->unk_6f4 != 0) {
        return 0;
    }

    for (s32 i = 3; i <= 8; i++) {
        void * part = npcGetPartById(npc, i);
        if (part != NULL) {
            func_801f4f5c(part);
        }
    }

    if (unk524 != 0) {
        for (s32 i = 0; i < 140; i++) {
            w->hist[i].x = npc->pos.x;
            w->hist[i].y = npc->pos.y;
            w->hist[i].z = npc->pos.z;
        }
        return 0;
    } else if (unk520 != 0) {
        s32 idx = w->idx;
        w->hist[idx].x = npc->pos.x;
        w->hist[idx].y = npc->pos.y;
        w->hist[idx].z = npc->pos.z;
        idx--;
        if (idx < 0) {
            idx = 139;
        }
        w->idx = idx;
    }

    return 0;
}

}
