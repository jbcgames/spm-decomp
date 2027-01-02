#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 func_801b20dc(u8 *npc);

s32 func_80222090(u8 *npc);

s32 func_80222090(u8 *npc)
{
    u8 *mario = marioGetPtr();

    if (mario == NULL)
    {
        return 0;
    }
    if (*(u16 *)(mario + 0x2c) == 0x20 || *(u16 *)(mario + 0x2c) == 0x21)
    {
        return 0;
    }
    return func_801b20dc(npc);
}

} // extern "C"
