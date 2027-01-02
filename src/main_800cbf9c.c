#include <common.h>

extern "C" {

extern u8 *animGetPtr(void);
extern void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
extern void GXSetZCompLoc(s32 beforeTex);
extern void GXSetAlphaCompare(s32 comp0, s32 ref0, s32 op, s32 comp1, s32 ref1);
extern void GXSetZMode(s32 enable, s32 func, s32 update);

void func_800cbf9c(s32 arg);

void func_800cbf9c(s32 arg)
{
    u8 *anim = animGetPtr();

    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 3, 0);
    *(s32 *)(anim + 0xe0) = arg;
}

} // extern "C"
