#include <common.h>

extern "C" {

extern void func_8023b38c(u32 id, s32 arg);
extern void func_801c23b0(u8 *npc, u16 partId);
extern void __memFree(s32 heap, void *ptr);

s32 func_80214ebc(u8 *evt, s32 isFirstCall);

s32 func_80214ebc(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *work;

    (void)isFirstCall;
    if (*(u32 *)(npc + 0x534) != 0xffffffffU)
    {
        func_8023b38c(*(u32 *)(npc + 0x534), 500);
        *(u32 *)(npc + 0x534) = 1;
    }
    *(s32 *)(npc + 0x530) = 0;

    work = *(u8 **)(npc + 0x524);
    if (work != NULL)
    {
        u8 **parts = (u8 **)work;
        s32 i;
        for (i = 0; i < *(s32 *)(work + 0x300); i++)
        {
            u8 *part = parts[i];
            func_801c23b0(*(u8 **)(part + 0x388), *(u16 *)part);
        }
        __memFree(1, work);
        *(u8 **)(npc + 0x524) = NULL;
    }
    return 2;
}

} // extern "C"
