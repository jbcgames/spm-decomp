#include <common.h>

extern "C" {

extern u8 lbl_804cd3e0[];
extern void evtSetValue(u8 * evt, s32 expr, s32 val);
extern void evtSetFloat(u8 * evt, s32 expr, f32 val);
extern void func_8022e70c(void);
extern void animPoseSetDispCallback(s32 id, void * cb, u8 * npc);

s32 func_8022ea70(u8 * evt, s32 isFirstCall);

s32 func_8022ea70(u8 * evt, s32 isFirstCall)
{
    u8 * base = lbl_804cd3e0;
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * npc = *(u8 **)(evt + 0x168);
    s32 id = *(s32 *)(npc + 0x49c);
    u8 * entry;
    u8 * def;
    u8 * part;

    (void)isFirstCall;
    if (id == 0x1c9)
    {
        id = *(s32 *)(npc + 0x510) + 0x152;
    }

    if (id - 0x152 >= 0)
    {
        entry = base + (id - 0x152) * 0x14;
    }
    else
    {
        entry = base;
    }

    evtSetValue(evt, args[0], *(s32 *)(entry + 0x00));
    evtSetValue(evt, args[1], (s32)(*(u32 *)(entry + 0x04) >> 24));
    evtSetValue(evt, args[2], (s32)((*(u32 *)(entry + 0x04) >> 16) & 0xff));
    evtSetValue(evt, args[3], (s32)((*(u32 *)(entry + 0x04) >> 8) & 0xff));
    evtSetValue(evt, args[4], (s32)(*(u32 *)(entry + 0x04) & 0xff));
    evtSetValue(evt, args[5], *(s32 *)(entry + 0x08));
    evtSetValue(evt, args[6], ((s32 *)(base + 0x1490))[id - 0x152]);
    evtSetValue(evt, args[7], *(s32 *)(entry + 0x0c));
    evtSetFloat(evt, args[8], *(f32 *)(entry + 0x10));

    if (*(f32 *)(entry + 0x10) <= 1.0f)
    {
        animPoseSetDispCallback(*(s32 *)(npc + 0x44), (void *)func_8022e70c, npc);
    }

    def = base + 0x1444;
    switch (id)
    {
        case 0x16a:
            def = base + 0x1450;
            break;
        case 0x183:
            def = base + 0x145c;
            break;
        case 0x19c:
            def = base + 0x1468;
            break;
        case 0x1b5:
            def = base + 0x1474;
            break;
    }

    for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390))
    {
        switch (*(u16 *)(part + 0x00))
        {
            case 9:
            case 10:
                *(u8 **)(part + 0x4c) = base + 0x1480;
                break;
            default:
                if (*(u8 **)(part + 0x4c) == base + 0x1438)
                {
                    *(u8 **)(part + 0x4c) = def;
                }
                break;
        }
    }

    return 2;
}

} // extern "C"
