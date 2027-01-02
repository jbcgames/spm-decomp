#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern u8 *marioGetPtr(void);
extern f32 func_801c38b4(u8 *npc);
extern void *memset(void *dst, s32 val, u32 n);
extern u8 *npcEntryFromSetupEnemy(s32 a0, f32 *pos, s32 type, u8 *setup);
extern s32 evtCheckID(s32 id);
extern void *npcGetScript(u8 *npc, s32 id);
extern u8 *evtEntry(void *script, s32 prio, s32 flags);

s32 func_801f9294(u8 *evt, s32 isFirst);

s32 func_801f9294(u8 *evt, s32 isFirst) {
    s32 *args = *(s32 **)(evt + 0x14);
    f32 val = evtGetFloat(evt, args[0]);
    marioGetPtr();
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 setup[0x60];
    f32 pos[3];
    if (isFirst != 0) {
        pos[0] = *(f32 *)(npc + 0x2a0);
        pos[1] = *(f32 *)(npc + 0x2a4);
        pos[2] = *(f32 *)(npc + 0x2a8);
        pos[1] += 0.75f * func_801c38b4(npc);
        memset(setup, 0, 0x60);
        *(s32 *)(setup + 4) = 0xfa0;
        *(s32 *)(setup + 8) = 0xfa0;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(setup + 0x58) = 4;
        s32 type;
        if (*(s32 *)(npc + 0x49c) == 0x2d) {
            type = 0xc7;
        } else if (*(s32 *)(npc + 0x49c) == 0x2f) {
            type = 0xa5;
        } else {
            type = 0x156;
        }
        u8 *spawned = npcEntryFromSetupEnemy(0, pos, type, setup);
        *(s32 *)(spawned + 0x510) = (s32)val;
        *(s32 *)(spawned + 0x514) = *(s32 *)(npc + 0x508);
        *(u8 **)(evt + 0x74) = spawned;
        *(u32 *)(spawned + 0xc) |= 0x80000000U;
        *(u32 *)(spawned + 8) |= 0x8000U;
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
