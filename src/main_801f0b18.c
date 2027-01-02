#include <common.h>

extern "C" {

extern u8 *func_80130e80(s32 arg);
extern void func_80163fe0(void);
extern void func_80164028(u8 *p);

void func_801f0b18(u8 *npc);

void func_801f0b18(u8 *npc)
{
    if (*(s32 *)(npc + 0x510) != -1)
    {
        u8 *p = func_80130e80(0);
        if (p != NULL)
        {
            func_80163fe0();
            func_80164028(p);
        }
        *(s32 *)(npc + 0x510) = -1;
    }
}

} // extern "C"
