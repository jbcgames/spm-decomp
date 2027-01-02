#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void *camGetPtr(s32 id);
extern s32 camCheck3d(s32 camId);
extern void func_80058404(s32 camId, s32 flag);

s32 func_8020227c(u8 *evt, s32 isFirstCall);

s32 func_8020227c(u8 *evt, s32 isFirstCall)
{
    u8 *mario = marioGetPtr();

    (void)evt;
    camGetPtr(5);
    if (isFirstCall != 0)
    {
        if (!camCheck3d(*(s32 *)(mario + 0x120)))
        {
            return 2;
        }
        func_80058404(*(s32 *)(mario + 0x120), 1);
    }
    return 2;
}

} // extern "C"
