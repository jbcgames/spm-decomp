#include <common.h>

extern "C" {

extern void *memset(void *s, s32 c, u32 n);
extern u8 *npcEntryFromSetupEnemy(s32 a, f32 *pos, s32 id, void *setup);
extern void npcFinishFlipInstant(u8 *npc);

void func_802131d4(u8 *npc, u8 *info, s32 c);

void func_802131d4(u8 *npc, u8 *info, s32 c)
{
    u8 setup[0x60];
    f32 pos[3];
    u8 *sub;
    pos[0] = *(f32 *)(info + 4);
    pos[1] = *(f32 *)(info + 8);
    pos[2] = *(f32 *)(info + 0xc);
    memset(setup, 0, 0x60);
    *(s32 *)(setup + 4) = 0xfa0;
    *(s32 *)(setup + 8) = 0xfa0;
    *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
    *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
    *(s32 *)(setup + 0x58) = 0xffffff;
    *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);
    sub = npcEntryFromSetupEnemy(0, pos, 0x25, setup);
    *(s32 *)(info + 0) = *(s32 *)(sub + 0);
    *(s32 *)(sub + 0x2ec) = 0;
    npcFinishFlipInstant(sub);
    *(s32 *)(info + 0x20) = *(s32 *)(sub + 0x390);
    *(s32 *)(sub + 0x510) = c;
    *(s32 *)(sub + 0x514) = c;
    *(s32 *)(sub + 0x518) = 0;
    *(u32 *)(sub + 0xc) |= 0x800000U;
    *(f32 *)(info + 0x10) = 0.0f;
}

} // extern "C"
