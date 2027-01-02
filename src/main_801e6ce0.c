#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern u8 *marioGetPtr(void);
extern void func_800c0b74(s32 a0, s32 a1);
extern u8 *lbl_805ae190;

s32 func_801e6ce0(u8 *evt, s32 isFirstCall);

s32 func_801e6ce0(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 id = evtGetValue(evt, args[0]);
    s32 mode = evtGetValue(evt, args[1]);
    u8 *entry;

    (void)isFirstCall;
    marioGetPtr();
    {
        u8 *wp = lbl_805ae190;
        u8 *e = *(u8 **)(wp + 4);
        s32 n = *(s32 *)wp;
        s32 i;
        entry = NULL;
        for (i = 0; i < n; i++, e += 0x220)
        {
            if ((*(u16 *)(e + 2) & 1U) && *(s8 *)e == id)
            {
                entry = e;
                break;
            }
        }
    }

    if (entry == NULL)
    {
        return 2;
    }

    switch (mode)
    {
        case 1:
            *(u16 *)(entry + 2) &= (u16)~6U;
            func_800c0b74(*(s32 *)(entry + 0x21c), 0);
            break;
        case 2:
            *(u16 *)(entry + 2) = (u16)((*(u16 *)(entry + 2) & ~2U) | 4U);
            func_800c0b74(*(s32 *)(entry + 0x21c), 1);
            break;
        default:
            *(u16 *)(entry + 2) = (u16)((*(u16 *)(entry + 2) | 2U) & ~4U);
            func_800c0b74(*(s32 *)(entry + 0x21c), 0);
            break;
    }

    return 2;
}

} // extern "C"
