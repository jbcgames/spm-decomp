#include <common.h>

extern "C" {

extern char lbl_803402fc[];
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void spsndSFXOn_3D(const char *name, u8 *pos);

s32 func_8020466c(u8 *evt, s32 isFirstCall);

s32 func_8020466c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    if (isFirstCall != 0) {
        *(f32 *)(evt + 0x74) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(evt + 0x78) = *(f32 *)(npc + 0x2a4);
    }
    if (distABf(*(f32 *)(evt + 0x74), *(f32 *)(evt + 0x78), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4)) > 25.0) {
        *(f32 *)(evt + 0x74) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(evt + 0x78) = *(f32 *)(npc + 0x2a4);
        spsndSFXOn_3D(lbl_803402fc, npc + 0x2a0);
    }
    return 0;
}

} // extern "C"
