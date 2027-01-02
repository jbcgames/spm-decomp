#include <common.h>

extern "C" {

extern void *func_800a765c(s32 type, f32 x, f32 y, f32 z);
extern void func_800a779c(void *e, s32 a, u8 *pos);

s32 func_8020f2d4(u8 *evt, s32 isFirstCall);

s32 func_8020f2d4(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (*(void **)(npc + 0x524) == NULL) {
        void *e;
        if (*(s32 *)(npc + 0x510) == 8) {
            e = func_800a765c(2, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
        } else {
            e = func_800a765c(3, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
        }
        func_800a779c(e, -1, npc + 0x24);
        *(void **)(npc + 0x524) = e;
    }
    return 2;
}

} // extern "C"
