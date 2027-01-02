#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_802165e8(u8 *evt, s32 isFirstCall);

s32 func_802165e8(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 val;

    (void)isFirstCall;
    switch (evtGetValue(evt, args[0]))
    {
        case 0:
            if (*(u32 *)(npc + 0x4fc) & 0x400000U)
            {
                val = 3;
            }
            else
            {
                val = 4;
            }
            break;
        case 1:
            val = 3;
            break;
        case 2:
            val = 2;
            break;
        case 3:
            val = 1;
            break;
        default:
            val = 3;
            break;
    }
    evtSetValue(evt, args[1], val);
    return 2;
}

} // extern "C"
