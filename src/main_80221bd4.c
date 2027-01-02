#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 func_801b24c0(u8 *npc);
extern s32 func_801b20dc(u8 *npc);

s32 func_80221bd4(u8 *npc);

s32 func_80221bd4(u8 *npc)
{
    u8 *m = marioGetPtr();
    if (func_801b24c0(npc) == 0) {
        f32 dy = *(f32 *)(m + 0x60) - *(f32 *)(npc + 0x2a4);
        if (25.0f <= dy) {
            return 0;
        }
        if (-50.0f >= dy) {
            return 0;
        }
        return func_801b20dc(npc);
    }
    return 0;
}

} // extern "C"
