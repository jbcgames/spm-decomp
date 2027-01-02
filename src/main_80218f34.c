#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void func_801c65e8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void func_801496cc(s32 c);

void func_80218f34(s32 a, s32 b, s32 c);

void func_80218f34(s32 a, s32 b, s32 c)
{
    u8 *mario = marioGetPtr();

    (void)a;
    func_801c65e8(0, b, 0x1c, 0, 0, 0);
    if ((s32)*(u8 *)(mario + 0x38) == 1)
    {
        func_801496cc(c);
        (*(s32 *)(mario + 0x1344))++;
    }
}

} // extern "C"
