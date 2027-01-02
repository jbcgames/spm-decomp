#include <common.h>

extern "C" {

typedef f32 Mtx34_95B0[3][4];

typedef struct Part802095B0 {
    u8 pad_00[0x54];
    s32 unk_54; // 0x54
} Part802095B0;

typedef struct AnimInner802095B0 {
    u8 pad_00[0x14];
    s32 unk_14;  // 0x14
    u8 pad_18[0xf0];
    void * cb;   // 0x108
} AnimInner802095B0;

typedef struct Anim802095B0 {
    u8 pad_00[0x18];
    AnimInner802095B0 * inner; // 0x18
} Anim802095B0;

typedef struct Work802095B0 {
    u16 flags;      // 0x00
    u8 pad_02[0x2];
    void * npc;     // 0x04
    u8 pad_08[0x8];
    s32 unk_10;     // 0x10
    s32 unk_14;     // 0x14
    u8 pad_18[0x8];
    s32 unk_20;     // 0x20
    s32 ids3[3];    // 0x24
    s32 ids8[8];    // 0x30
    s32 ids15[15];  // 0x50
    s32 ids23[23];  // 0x8c
} Work802095B0;

extern Work802095B0 * lbl_805aea00;

extern Anim802095B0 * animGetPtr(s32 id);
extern void func_802093ec(void);
extern void PSMTXTrans(Mtx34_95B0 mtx, f32 x, f32 y, f32 z);
extern void PSMTXScale(Mtx34_95B0 mtx, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx34_95B0 a, const Mtx34_95B0 b, Mtx34_95B0 ab);
extern Part802095B0 * npcGetPartById(void * npc, s32 id);
extern void func_8004d96c(s32 id);

s32 func_802095b0(s32 animId, s32 id, Mtx34_95B0 mtx);

s32 func_802095b0(s32 animId, s32 id, Mtx34_95B0 mtx) {
    u32 i;
    AnimInner802095B0 * inner = animGetPtr(animId)->inner;
    inner->cb = NULL;

    if (lbl_805aea00->flags & 1) {
        for (s32 i = 0; i < 3; i++) {
            if (id == lbl_805aea00->ids3[i]) {
                inner->cb = (void *)func_802093ec;
                break;
            }
        }
    }

    if (lbl_805aea00->flags & 2) {
        for (s32 i = 0; i < 8; i++) {
            if (id == lbl_805aea00->ids8[i]) {
                inner->cb = (void *)func_802093ec;
                break;
            }
        }
    }

    if (lbl_805aea00->flags & 4) {
        if (id == lbl_805aea00->unk_20) {
            Mtx34_95B0 tmp;
            PSMTXTrans(tmp, 0.0f, -8.0f, 0.0f);
            PSMTXConcat(mtx, tmp, mtx);
        }
    } else {
        for (i = 0; i < 15; i++) {
            if (inner->unk_14 == lbl_805aea00->ids15[i]) {
                break;
            }
        }
        if (i >= 15) {
            for (s32 j = 0; j < 23; j++) {
                if (id == lbl_805aea00->ids23[j]) {
                    return 1;
                }
            }
        }
    }

    if ((lbl_805aea00->flags & 0x20) == 0) {
        if (id == lbl_805aea00->unk_10) {
            func_8004d96c(npcGetPartById(lbl_805aea00->npc, 6)->unk_54);
        }
        if (id == lbl_805aea00->unk_14) {
            Part802095B0 * part = npcGetPartById(lbl_805aea00->npc, 7);
            Mtx34_95B0 tmp;
            PSMTXScale(tmp, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(mtx, tmp, mtx);
            func_8004d96c(part->unk_54);
        }
    }

    return 0;
}

}
