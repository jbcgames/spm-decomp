#include <common.h>

extern "C" {

extern u8 lbl_80435c28[];
extern u8 * lbl_805ae9f0;
extern s32 evtGetValue(u8 * evt, s32 expr);
extern void animPoseSetAnim(s32 id, const char * name, s32 flag);

s32 func_801e1a00(u8 * evt, s32 isFirstCall);

s32 func_801e1a00(u8 * evt, s32 isFirstCall)
{
    s32 * args = *(s32 **)(evt + 0x14);
    s32 idx = evtGetValue(evt, args[0]);
    s32 anim = evtGetValue(evt, args[1]);
    u8 * base = lbl_80435c28;

    (void)isFirstCall;
    if (idx == -1)
    {
        s32 i;
        for (i = 0; i < *(s32 *)(lbl_805ae9f0 + 0x04); i++)
        {
            u8 * work = lbl_805ae9f0;
            u8 * npc = *(u8 **)(work + 0x7c);
            if (i >= 0 && i < *(s32 *)(work + 0x04) && anim >= 1 && anim < 9)
            {
                s32 kind = *(s32 *)(base + 0x240 + i * 8);
                if (*(s32 *)(npc + 0x510) == 0)
                {
                    animPoseSetAnim(*(s32 *)(*(u8 **)(work + 0x08) + i * 0x130 + 0x0c),
                                    *(const char **)(base + kind * 0x24 + anim * 4), 0);
                }
                else
                {
                    animPoseSetAnim(*(s32 *)(*(u8 **)(work + 0x08) + i * 0x130 + 0x0c),
                                    *(const char **)(base + 0x120 + kind * 0x24 + anim * 4), 0);
                }
            }
        }
    }
    else
    {
        u8 * work = lbl_805ae9f0;
        u8 * npc = *(u8 **)(work + 0x7c);
        if (idx >= 0 && idx < *(s32 *)(work + 0x04) && anim >= 1 && anim < 9)
        {
            s32 kind = *(s32 *)(base + 0x240 + idx * 8);
            if (*(s32 *)(npc + 0x510) == 0)
            {
                animPoseSetAnim(*(s32 *)(*(u8 **)(work + 0x08) + idx * 0x130 + 0x0c),
                                *(const char **)(base + kind * 0x24 + anim * 4), 0);
            }
            else
            {
                animPoseSetAnim(*(s32 *)(*(u8 **)(work + 0x08) + idx * 0x130 + 0x0c),
                                *(const char **)(base + 0x120 + kind * 0x24 + anim * 4), 0);
            }
        }
    }

    return 2;
}

} // extern "C"
