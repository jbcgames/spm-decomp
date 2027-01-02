#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *evtNpcNameToPtr(u8 *evt, const char *name);
extern void *memset(void *dst, s32 val, u32 size);
extern u8 *npcEntryFromSetupEnemy(s32 a0, Vec *pos, s32 kind, void *setup);
extern void spsndSFXOn_3D(const char *name, Vec *pos);
extern s32 evtCheckID(s32 id);
extern void *npcGetScript(u8 *npc, s32 idx);
extern u8 *evtEntry(void *script, s32 priority, u32 flags);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern char lbl_8033ed98[];

s32 func_801f3a94(u8 *evt, s32 isFirst);

s32 func_801f3a94(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 out = (*(s32 **)(evt + 0x14))[0];
    u8 setup[0x60];
    if (isFirst) {
        evtNpcNameToPtr(evt, lbl_8033ed98);
        Vec pos;
        pos.x = *(f32 *)(npc + 0x2a0);
        pos.y = *(f32 *)(npc + 0x2a4) + 100.0f;
        pos.z = *(f32 *)(npc + 0x2a8);
        memset(setup, 0, 0x60);
        *(s32 *)(setup + 4) = 4000;
        *(s32 *)(setup + 8) = 4000;
        *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(setup + 0x58) = 0x00ffffff;
        *(f32 *)(setup + 0x5c) = *(f32 *)(npc + 0x618);
        u8 *child = npcEntryFromSetupEnemy(0, &pos, 0xc5, setup);
        *(u8 **)(evt + 0x74) = child;
        *(s32 *)(evt + 0x78) = *(s32 *)(child + 0x390);
        spsndSFXOn_3D(lbl_8033ed98 + 7, &pos);
    }
    u8 *child = *(u8 **)(evt + 0x74);
    if (*(s32 *)(evt + 0x78) != 0) {
        if (evtCheckID(*(s32 *)(evt + 0x78)) != 0) {
            return 0;
        }
        *(s32 *)(evt + 0x78) = 0;
    }
    if (*(s32 *)(evt + 0x78) == 0) {
        u8 *e = evtEntry(npcGetScript(child, 1), 0, 0x20);
        *(u8 **)(e + 0x168) = child;
        *(s32 *)(child + 0x394) = *(s32 *)(e + 0x158);
        *(s64 *)(child + 0x428) = 0;
        evtSetValue(evt, out, *(s32 *)(child + 0));
        return 2;
    }
    return 0;
}

} // extern "C"
