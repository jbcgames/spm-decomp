#include <common.h>

extern "C" {

extern const char lbl_8033a3e0[];
extern void spsndSFXOn_3D(const char *name, u8 *pos);

s32 func_801d3c74(u8 *evt, s32 isFirstCall);

s32 func_801d3c74(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (*(f32 *)(npc + 0x2a4) < *(f32 *)(npc + 0x2c0)) {
        spsndSFXOn_3D(lbl_8033a3e0, npc + 0x2a0);
        return 2;
    }
    return 0;
}

} // extern "C"
