#include <common.h>

extern "C" {

extern void func_8014b518(s32 a, f32 b);
extern s32 func_80131054(s32 a);
extern s32 func_801310c4(s32 a);
extern u8 *func_80131124(s32 a);
extern void func_8016436c(u8 *p, s32 a, f32 b);

s32 func_8020b898(u8 *evt, s32 isFirstCall);

s32 func_8020b898(u8 *evt, s32 isFirstCall)
{
    s32 id;
    (void)evt;
    (void)isFirstCall;
    func_8014b518(0, 0.0f);
    for (id = func_80131054(0); id >= 0; id = func_801310c4(id)) {
        u8 *p = func_80131124(id);
        if (p != NULL) {
            func_8016436c(p, 0, 0.0f);
        }
        return 2;
    }
    return 2;
}

} // extern "C"
