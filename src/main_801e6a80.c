#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *marioGetPtr(void);
extern u8 *func_801e848c(f32 x, f32 y, f32 z, f32 r);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern void func_800c0b74(void *e, s32 a);

s32 func_801e6a80(u8 *evt, s32 isFirstCall);

s32 func_801e6a80(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];
    u8 *m = marioGetPtr();
    struct Vec3 pos;
    u8 *p;
    (void)isFirstCall;
    pos.x = *(f32 *)(m + 0x5c);
    pos.y = *(f32 *)(m + 0x60);
    pos.z = *(f32 *)(m + 0x64);
    if (pos.y >= 75.0f) {
        pos.y = 75.0f;
    }
    p = func_801e848c(pos.x, pos.y, pos.z, 50.0f);
    evtSetValue(evt, var, *(s8 *)(p + 0));
    *(u16 *)(p + 2) |= 2U;
    *(u16 *)(p + 2) &= ~4U;
    func_800c0b74(*(void **)(p + 0x21c), 0);
    return 2;
}

} // extern "C"
