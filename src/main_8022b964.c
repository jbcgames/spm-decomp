#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801c23b0(u8 *npc, s32 partId);
extern u8 *lbl_805aea10;

s32 func_8022b964(u8 *evt, s32 isFirst);

s32 func_8022b964(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    if (isFirst) {
        *(f32 *)(evt + 0x74) = 0.0f;
    }
    *(f32 *)(evt + 0x74) += *(f32 *)(npc + 0x444);
    s32 i;
    for (i = 0; i < 10; i++) {
        if (*(f32 *)(evt + 0x74) >= 0.3f * (f32)i) {
            if (npcGetPartById(npc, i + 4) != 0) {
                *(s32 *)(lbl_805aea10 + 0x9ac + i * 4) = 1;
                func_801c23b0(npc, i + 4);
            }
        }
    }
    if (*(f32 *)(evt + 0x74) >= 0.3f * (f32)i) {
        return 2;
    }
    return 0;
}

} // extern "C"
