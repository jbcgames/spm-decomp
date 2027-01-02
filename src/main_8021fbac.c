#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern u8 *marioGetPtr(void);
extern f32 PSVECSquareDistance(u8 *a, u8 *b);
extern void func_801cc150(u8 *npc, u8 *part, u8 *pos, s32 a, s32 b, s32 c);

s32 func_8021fbac(u8 *evt, s32 isFirstCall);

s32 func_8021fbac(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part = npcGetPartById(npc, 1);
    u8 *m = marioGetPtr();
    (void)isFirstCall;
    if (2500.0f > PSVECSquareDistance(npc + 0x2a0, m + 0x5c)) {
        func_801cc150(npc, part, part + 8, 0, *(s32 *)(part + 0x378), 4);
    }
    return 2;
}

} // extern "C"
