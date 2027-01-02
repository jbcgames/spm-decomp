#include <common.h>

extern "C" {

extern char lbl_8033f170[];
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void spsndSFXOn_3D(const char *name, u8 *pos);

s32 func_801f7718(u8 *evt, s32 isFirstCall);

s32 func_801f7718(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    if (isFirstCall != 0) {
        *(f32 *)(evt + 0x74) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(evt + 0x78) = *(f32 *)(npc + 0x2a4);
    }
    if (distABf(*(f32 *)(evt + 0x74), *(f32 *)(evt + 0x78), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4)) > 50.0) {
        *(f32 *)(evt + 0x74) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(evt + 0x78) = *(f32 *)(npc + 0x2a4);
        if (*(f32 *)(npc + 0xf4) < 0.35f) {
            spsndSFXOn_3D(lbl_8033f170, npc + 0x2a0);
        } else if (*(f32 *)(npc + 0xf4) < 0.425f) {
            spsndSFXOn_3D(lbl_8033f170 + 0x13, npc + 0x2a0);
        } else {
            spsndSFXOn_3D(lbl_8033f170 + 0x25, npc + 0x2a0);
        }
    }
    return 0;
}

} // extern "C"
