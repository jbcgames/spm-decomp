#include <common.h>

extern "C" {

extern char lbl_803402fc[];
extern void spsndSFXOn_3D(const char *name, u8 *pos);
extern void func_80058700(s32 a, s32 b, f32 c, f32 d, f32 e);

s32 func_80204700(u8 *evt, s32 isFirstCall);

s32 func_80204700(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *p = *(u8 **)(npc + 0x724);
    (void)isFirstCall;
    if (p != NULL && *(s32 *)(p + 0x49c) == 0x10b) {
        spsndSFXOn_3D(lbl_803402fc + 0x12, npc + 0x2a0);
        func_80058700(5, 0xc8, 1.0f, 1.0f, 0.0f);
    }
    return 2;
}

} // extern "C"
