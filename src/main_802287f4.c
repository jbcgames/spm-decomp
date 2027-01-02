#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *evtNpcNameToPtr_NoAssert(u8 *evt, s32 name);
extern f32 intplGetValue(s32 mode, s32 cur, s32 max, f32 start, f32 end);

s32 func_802287f4(u8 *evt, s32 isFirstCall);

s32 func_802287f4(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 name = evtGetValue(evt, args[0]);
    s32 cur = evtGetValue(evt, args[1]);
    s32 max = evtGetValue(evt, args[2]);
    u8 *npc = evtNpcNameToPtr_NoAssert(evt, name);
    (void)isFirstCall;
    if (npc != NULL) {
        if (max > 0) {
            *(f32 *)(npc + 0xa0) = intplGetValue(8, cur, max, 10.0f, 0.0f);
        } else {
            *(f32 *)(npc + 0xa0) = 0.0f;
        }
    }
    return 2;
}

} // extern "C"
