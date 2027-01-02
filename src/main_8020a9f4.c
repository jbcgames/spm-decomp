#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *marioGetPtr(void);

s32 func_8020a9f4(u8 *evt, s32 isFirstCall);

s32 func_8020a9f4(u8 *evt, s32 isFirstCall)
{
    u8 *m = marioGetPtr();
    struct Vec3 v = { 0 };
    (void)evt;
    (void)isFirstCall;
    v.y = 20.0f * *(f32 *)(m + 0xc0);
    *(struct Vec3 *)(m + 0xa4) = v;
    return 2;
}

} // extern "C"
