#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern u8 *npcIdToPtr(s32 id);
extern s32 camCheck3d(s32 camId);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void animPoseDrawMtx(s32 id, Mtx m, s32 a2, f32 a3, f32 a4);
extern u8 *lbl_805aea10;

void func_80228668(void);

void func_80228668(void) {
    for (s32 i = 0; i < 4; i++) {
        u8 *npc;
        if (i == 0) {
            npc = *(u8 **)(lbl_805aea10 + 0x20);
        } else {
            npc = npcIdToPtr((i + 9) | 0x10000000);
        }
        u16 flags = *(u16 *)(lbl_805aea10 + 0);
        if ((flags & (1 << i)) != 0 || npc == 0) {
            continue;
        }
        if (i > 0 && (flags & 0x10) != 0 && *(s32 *)(npc + 0x510) == 2) {
            continue;
        }
        for (s32 j = 0; j < 10; j++) {
            if (i == 0 && j == 9) {
                continue;
            }
            if (i == 0 && *(s32 *)(lbl_805aea10 + 0x9ac + j * 4) != 0) {
                continue;
            }
            s32 pose = (i > 0) ? *(s32 *)(lbl_805aea10 + 4) : *(s32 *)(lbl_805aea10 + 8);
            Mtx m;
            if (camCheck3d(5) == 0) {
                u8 *p = lbl_805aea10 + i * 0x78 + j * 0xc;
                PSMTXTrans(m, *(f32 *)(p + 0x104), *(f32 *)(p + 0x108), *(f32 *)(p + 0x10c) - 5.0f);
            } else {
                u8 *p = lbl_805aea10 + i * 0x78 + j * 0xc;
                PSMTXTrans(m, *(f32 *)(p + 0x104), *(f32 *)(p + 0x108), *(f32 *)(p + 0x10c));
            }
            animPoseDrawMtx(pose, m, 2, 0.0f, 2.0f);
        }
    }
}

} // extern "C"
