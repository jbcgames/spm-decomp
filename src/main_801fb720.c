#include <common.h>

extern "C" {

extern char lbl_8033f48c[];
extern f32 reviseAngle(f32 angle);
extern void spsndSFXOn_3D(const char *name, u8 *pos);

s32 func_801fb720(u8 *evt, s32 isFirstCall);

s32 func_801fb720(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    *(f32 *)(npc + 0x3b8) = 180.0f;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(f32 *)(npc + 0x3b4) = reviseAngle(90.0f * (f32)*(s32 *)(npc + 0x508));
    } else {
        *(f32 *)(npc + 0x3b4) = reviseAngle(90.0f * (f32)*(s32 *)(npc + 0x508) + 90.0f);
    }
    spsndSFXOn_3D(lbl_8033f48c, npc + 0x2a0);
    return 2;
}

} // extern "C"
