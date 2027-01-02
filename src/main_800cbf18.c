#include <common.h>

extern "C" {

extern u8 *gp;
extern void **lbl_8040a540[];
extern s32 animGroupBaseAsync(void *p, s32 arg, s32 flag);

s32 func_800cbf18(s32 arg);

s32 func_800cbf18(s32 arg)
{
    s32 i;
    s32 ret = 1;

    for (i = 0; i < 7; i++)
    {
        void *p = lbl_8040a540[*(s32 *)(gp + 8)][i];
        if (p != NULL && !animGroupBaseAsync(p, arg, 0))
        {
            ret = 0;
        }
    }
    return ret;
}

} // extern "C"
