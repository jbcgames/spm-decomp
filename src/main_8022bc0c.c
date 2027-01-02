#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(u32 id);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern f32 func_801c38b4(u8 *npc);
extern void func_800c7944(s32 a0, f32 x, f32 y, f32 z, f32 scale);
extern u8 *lbl_805aea10;

s32 func_8022bc0c(u8 *evt);

s32 func_8022bc0c(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 isHead = (i == 0);
        u8 *cur = isHead ? *(u8 **)(lbl_805aea10 + 0x20) : npcIdToPtr(0x10000000 | (u32)(i + 9));
        if (cur == npc) {
            u8 *p1 = npcGetPartById(*(u8 **)(lbl_805aea10 + 0x20), 1);
            npcGetPartById(cur, isHead ? 2 : 1);
            f32 h = func_801c38b4(cur);
            func_800c7944(0, *(f32 *)(p1 + 8), *(f32 *)(p1 + 0xc) + 0.5f * h, *(f32 *)(p1 + 0x10) - 2.0f, 2.0f);
            u8 *slot = lbl_805aea10 + i * 0x78;
            func_800c7944(0, *(f32 *)(slot + 0x170), *(f32 *)(slot + 0x174), *(f32 *)(slot + 0x178) - 2.0f, 2.0f);
            s32 j;
            for (j = 0; j < 8; j++) {
                u8 *seg = lbl_805aea10 + i * 0x78 + j * 0xc;
                func_800c7944(0, *(f32 *)(seg + 0x104), *(f32 *)(seg + 0x108), *(f32 *)(seg + 0x10c) - 2.0f, 2.0f);
            }
        }
    }
    return 2;
}

} // extern "C"
