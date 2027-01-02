#include <common.h>

extern "C" {

extern u8 lbl_8046ed10[];
extern void * memset(void * dst, s32 val, u32 size);
extern u8 * npcEntryFromSetupEnemy(s32 a, void * pos, s32 type, void * setup);
extern void func_801ca2d8(u8 * npc);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);
extern void evtDeleteID(s32 id);

s32 func_801f45e0(s32 a, u8 * part);

s32 func_801f45e0(s32 a, u8 * part)
{
    u8 setup[0x60];
    f32 pos[3];
    s32 zero = 0;
    u8 * npc = *(u8 **)(part + 0x388);
    u8 * pSetup = setup;
    u8 * child;
    u8 * e;

    (void)a;
    if (*(u16 *)(part + 0x00) == 2)
    {
        return 4;
    }
    if (*(s32 *)(npc + 0x520) == 0)
    {
        return 4;
    }
    if (*(s32 *)(npc + 0x4f0) <= 0)
    {
        *(s32 *)(npc + 0x520) = 0;
        return 4;
    }
    if (*(s32 *)(npc + 0x620) != 0 && *(f32 *)(npc + 0x624) > 0.0f)
    {
        *(s32 *)(npc + 0x520) = 0;
        return 4;
    }

    pos[0] = *(f32 *)(npc + 0x2a0);
    pos[1] = *(f32 *)(npc + 0x2a4);
    pos[2] = *(f32 *)(npc + 0x2a8);

    memset(setup, 0, 0x60);
    *(s32 *)(setup + 0x04) = 4000;
    *(s32 *)(setup + 0x08) = 4000;
    *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
    *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
    *(s32 *)(setup + 0x58) = zero;
    *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);

    child = npcEntryFromSetupEnemy(0, pos, 0xc9, pSetup);
    *(s32 *)(child + 0x2ec) = *(s32 *)(npc + 0x2ec);
    *(s32 *)(child + 0x508) = *(s32 *)(npc + 0x508);
    func_801ca2d8(child);

    e = evtEntry(npcGetScript(child, 1), 0, 0x20);
    *(u8 **)(e + 0x168) = child;
    *(s32 *)(child + 0x394) = *(s32 *)(e + 0x158);
    *(s32 *)(child + 0x42c) = zero;
    *(s32 *)(child + 0x428) = zero;
    *(u32 *)(part + 0x30) |= 0x80000000;

    if (*(s32 *)(npc + 0x524) != 0)
    {
        evtDeleteID(*(s32 *)(npc + 0x524));
    }
    e = evtEntry(lbl_8046ed10, 0, 0x20);
    *(s32 *)(npc + 0x524) = *(s32 *)(e + 0x158);
    *(u8 **)(e + 0x168) = npc;
    return 2;
}

} // extern "C"
