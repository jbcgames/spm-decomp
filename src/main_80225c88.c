#include <common.h>

extern "C" {

typedef struct Work80225c88 {
    s32 a[3];
} Work80225c88;

extern s32 evtGetValue(u8 *evt, s32 expr);
extern u8 *evtNpcNameToPtr(u8 *evt, s32 name);

s32 func_80225c88(u8 *evt, s32 isFirstCall);

s32 func_80225c88(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 name = evtGetValue(evt, args[0]);
    s32 idx = evtGetValue(evt, args[1]);
    s32 val = evtGetValue(evt, args[2]);
    u8 *npc;

    (void)isFirstCall;
    if (name == 0)
    {
        return 2;
    }
    npc = evtNpcNameToPtr(evt, name);
    if (npc == NULL)
    {
        return 2;
    }
    (*(Work80225c88 **)(npc + 0x514))->a[idx] = val;
    return 2;
}

} // extern "C"
