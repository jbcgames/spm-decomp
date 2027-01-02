#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void func_80130c80(s32 arg);
extern void func_801bcc00(s32 a, s32 b);
extern void func_801299f8(void);

s32 func_801e2000(u8 *evt, s32 isFirstCall);

s32 func_801e2000(u8 *evt, s32 isFirstCall)
{
    u8 *mario = marioGetPtr();

    (void)evt;
    (void)isFirstCall;
    if (*(s32 *)(mario + 0x3a4) != 0)
    {
        switch (*(s32 *)(mario + 0x3a8))
        {
            case 2:
                func_80130c80(4);
            case 1:
                func_801bcc00(*(s32 *)(mario + 0x3a4), 0x1b);
                *(s32 *)(mario + 0x3a4) = 0;
                *(s32 *)(mario + 0x3ac) = 0;
                func_801299f8();
                break;
        }
    }
    return 2;
}

} // extern "C"
