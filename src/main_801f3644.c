#include <common.h>

extern "C" {

extern u8 *gp;
extern u8 *marioGetPtr(void);
extern void animPoseSetLocalTimeRate(s32 id, f32 rate);
extern void marioEffectFlagOff(s32 flag);
extern void marioEffectFlagOn(s32 flag);

s32 func_801f3644(u8 *evt, s32 isFirstCall);

s32 func_801f3644(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *m = marioGetPtr();
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x538) > 0) {
        *(s32 *)(npc + 0x538) -= (s32)(1000.0f * *(f32 *)(npc + 0x444));
        if (*(s32 *)(npc + 0x538) < 0) {
            *(s32 *)(npc + 0x538) = 0;
        }
    }
    if (*(s32 *)(npc + 0x538) <= 0) {
        *(f32 *)(gp + 0x1c) = 1.0f;
        *(f32 *)(npc + 0x650) = 1.0f;
        animPoseSetLocalTimeRate(*(s32 *)(npc + 0x44), 1.0f);
        if (*(u8 *)(m + 0x14) & 8U) {
            marioEffectFlagOff(8);
        }
    } else {
        *(f32 *)(gp + 0x1c) = 0.5f;
        *(f32 *)(npc + 0x650) = 2.0f;
        animPoseSetLocalTimeRate(*(s32 *)(npc + 0x44), 2.0f);
        if (!(*(u8 *)(m + 0x14) & 8U)) {
            marioEffectFlagOn(8);
        }
    }
    return 2;
}

} // extern "C"
