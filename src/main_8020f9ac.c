#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, f32 *pos);
extern void func_800a77a8(u8 *eff, s32 partId);
extern void *memset(void *dst, s32 val, u32 n);
extern u8 *npcEntryFromSetupEnemy(s32 a0, f32 *pos, s32 type, u8 *setup);
extern s32 evtCheckID(s32 id);
extern void *npcGetScript(u8 *npc, s32 id);
extern u8 *evtEntry(void *script, s32 prio, s32 flags);

s32 func_8020f9ac(u8 *evt, s32 isFirst);

s32 func_8020f9ac(u8 *evt, s32 isFirst) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 partId = evtGetValue(evt, args[0]);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 setup[0x60];
    f32 pos[3];
    u8 *part = 0;
    marioGetPtr();
    if (npc != 0) {
        part = npcGetPartById(npc, partId);
    }
    if (isFirst != 0) {
        func_801b4fcc(part, pos);
        *(u32 *)(part + 0x2c) |= 1;
        *(u32 *)(part + 0x98) |= 0x80;
        if (*(u8 **)(npc + 0x534) != 0) {
            func_800a77a8(*(u8 **)(npc + 0x534), partId);
        }
        memset(setup, 0, 0x60);
        *(s32 *)(setup + 4) = 0xfa0;
        *(s32 *)(setup + 8) = 0xfa0;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(setup + 0x58) = 0x00ffffff;
        *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);
        *(s32 *)(setup + 0x10) = partId;
        *(s32 *)(setup + 0x28) = *(s32 *)(npc + 0);
        u8 *spawned = npcEntryFromSetupEnemy(0, pos, 0x18c, setup);
        *(u8 **)(evt + 0x74) = spawned;
        *(s32 *)(evt + 0x78) = *(s32 *)(spawned + 0x390);
    }
    u8 *spawned = *(u8 **)(evt + 0x74);
    if (*(s32 *)(evt + 0x78) != 0) {
        if (evtCheckID(*(s32 *)(evt + 0x78)) != 0) {
            return 0;
        }
        *(s32 *)(evt + 0x78) = 0;
    }
    if (*(s32 *)(evt + 0x78) == 0) {
        u8 *e = evtEntry(npcGetScript(spawned, 1), 0, 0x20);
        *(u8 **)(e + 0x168) = spawned;
        *(s32 *)(spawned + 0x394) = *(s32 *)(e + 0x158);
        *(s32 *)(spawned + 0x42c) = 0;
        *(s32 *)(spawned + 0x428) = 0;
        return 2;
    }
    return 0;
}

} // extern "C"
