#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern f32 evtGetFloat(u8 *evt, s32 arg);
extern f32 func_801317a0(void);
extern f32 func_801318bc(void);

s32 func_801d6b60(u8 *evt, s32 isFirstCall);

s32 func_801d6b60(u8 *evt, s32 isFirstCall)
{
    u8 *m = marioGetPtr();
    f32 val = evtGetFloat(evt, (*(s32 **)(evt + 0x14))[0]);
    if (isFirstCall != 0) {
        *(f32 *)(evt + 0x74) = val / func_801317a0();
        *(f32 *)(evt + 0x78) = val / func_801318bc();
        if (*(f32 *)(evt + 0x74) > 1.0f) {
            *(f32 *)(evt + 0x74) = 1.0f;
        }
        if (*(f32 *)(evt + 0x78) > 1.0f) {
            *(f32 *)(evt + 0x78) = 1.0f;
        }
    }
    *(f32 *)(m + 0xbc) += (*(f32 *)(evt + 0x74) - *(f32 *)(m + 0xbc)) * 0.25f;
    *(f32 *)(m + 0xc0) += (*(f32 *)(evt + 0x78) - *(f32 *)(m + 0xc0)) * 0.25f;
    return 0;
}

} // extern "C"
