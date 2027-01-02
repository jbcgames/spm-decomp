#include <common.h>

extern "C" {

extern s32 marioCheck3d(void);
extern void func_801c2480(u8 *npc, s32 a);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern s32 func_801707a8(void);

s32 func_80201c68(u8 *evt, s32 isFirstCall);

s32 func_80201c68(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 var = (*(s32 **)(evt + 0x14))[0];
    (void)isFirstCall;
    func_801c2480(npc, marioCheck3d() != 0);
    evtSetValue(evt, var, 0);
    if (func_801707a8() != 0) {
        evtSetValue(evt, var, 1);
        return 2;
    }
    if (*(s32 *)(npc + 0x524) != 0) {
        *(s32 *)(npc + 0x524) = 0;
        *(f32 *)(npc + 0x63c) = 1.0f;
        evtSetValue(evt, var, 1);
        return 2;
    }
    return 2;
}

} // extern "C"
