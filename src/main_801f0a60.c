#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *func_80130e80(s32 a);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z);
extern void func_80163fe0(u8 *p);
extern void func_80164028(u8 *p);

s32 func_801f0a60(u8 *evt, s32 isFirstCall);

s32 func_801f0a60(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 flag = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    u8 *p = func_80130e80(0);
    (void)isFirstCall;
    if (p == NULL) {
        return 2;
    }
    if ((*(u16 *)(p + 0) & 0x10U) != 0) {
        return 2;
    }
    if (flag != 0) {
        func_800c7944(0, *(f32 *)(p + 0x34), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3c) - 2.0f);
    }
    func_80163fe0(p);
    func_80164028(p);
    *(s32 *)(npc + 0x510) = -1;
    return 2;
}

} // extern "C"
