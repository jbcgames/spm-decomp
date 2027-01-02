#include <common.h>

extern "C" {

extern u8 *evtNpcNameToPtr(u8 *evt, const char *name);
extern void *memset(void *dst, s32 val, u32 n);
extern u8 *npcEntryFromSetupEnemy(s32 a0, f32 *pos, s32 type, u8 *setup);
extern s32 evtCheckID(s32 id);
extern void *npcGetScript(u8 *npc, s32 id);
extern u8 *evtEntry(void *script, s32 prio, s32 flags);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern char lbl_8033ed98[];

s32 func_801f38c8(u8 *evt, s32 isFirst);

s32 func_801f38c8(u8 *evt, s32 isFirst) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 outVar = args[0];
    u8 setup[0x60];
    f32 pos[3];
    if (isFirst != 0) {
        u8 *other = evtNpcNameToPtr(evt, lbl_8033ed98);
        pos[0] = 0.4000000059604645f * *(f32 *)(npc + 0x2a0) + 0.6000000238418579f * *(f32 *)(other + 0x5c);
        pos[1] = 0.4000000059604645f * *(f32 *)(npc + 0x2a4) + 0.6000000238418579f * *(f32 *)(other + 0x60);
        pos[2] = 0.4000000059604645f * *(f32 *)(npc + 0x2a8) + 0.6000000238418579f * *(f32 *)(other + 0x64);
        memset(setup, 0, 0x60);
        *(s32 *)(setup + 4) = 0xfa0;
        *(s32 *)(setup + 8) = 0xfa0;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(setup + 0x58) = 0x00ffffff;
        *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);
        u8 *spawned = npcEntryFromSetupEnemy(0, pos, 0xc6, setup);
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
        evtSetValue(evt, outVar, *(s32 *)(spawned + 0));
        return 2;
    }
    return 0;
}

} // extern "C"
