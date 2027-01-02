#include <common.h>

extern "C" {

extern u8 *npcGetWorkPtr(void);
extern u8 *camGetPtr(s32 id);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern s32 func_801b0ed4(s32 is3d, u8 *part1, u8 *part2);
extern void func_801c65e8(u8 *npc, u8 *part, s32 a2, s32 a3, s32 a4, s32 a5);
extern void func_800a98bc(s32 a0, f32 x, f32 y, f32 z, f32 scale);
extern void func_800a1260(s32 a0, s32 a1, s32 a2, s32 a3, f32 x, f32 y, f32 z, f32 scale);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_802322a0(u8 *evt);

s32 func_802322a0(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *self = *(u8 **)(evt + 0x168);
    s32 outVar = args[0];
    u8 *work = npcGetWorkPtr();
    u8 *npc = *(u8 **)(work + 8);
    for (s32 i = 0; i < *(s32 *)(work + 4); i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1) == 0) {
            continue;
        }
        if (*(s32 *)(npc + 0x49c) != 0x148) {
            continue;
        }
        s32 ok = 0;
        if (*(s32 *)(npc + 0x2f8) == 2) {
            if (*(s32 *)(npc + 0x18) == 0x2c || *(s32 *)(npc + 0x18) == 0x22) {
                ok = 1;
            }
        }
        if (ok == 0) {
            continue;
        }
        s32 mode = 0;
        if (*(s32 *)(camGetPtr(5) + 0x158) != 1) {
            mode = 1;
        }
        u8 *partOther = npcGetPartById(npc, 1);
        u8 *partSelf = npcGetPartById(self, 1);
        if (func_801b0ed4(mode, partSelf, partOther) == 0) {
            continue;
        }
        func_801c65e8(npc, npcGetPartById(npc, 1), 0, 5, 0x400, 0);
        func_800a98bc(2, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8), 1.0f);
        func_800a1260(3, 1, 0, 0, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8), 1.0f);
        evtSetValue(evt, outVar, 1);
        return 2;
    }
    evtSetValue(evt, outVar, 0);
    return 2;
}

} // extern "C"
