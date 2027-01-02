#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_802302f4(u8 *evt);

s32 func_802302f4(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part = npcGetPartById(npc, 9);
    if (part != 0) {
        u8 *eff = *(u8 **)(part + 0x2a8);
        if (eff != 0) {
            Vec v;
            v.x = *(f32 *)(npc + 0x2a0);
            v.y = *(f32 *)(npc + 0x2a4);
            v.z = *(f32 *)(npc + 0x2a8);
            v.y += 50.0f;
            if (*(s32 *)(npc + 0x2ec) == 0) {
                v.x += 25.0f * (f32)*(s32 *)(npc + 0x508);
            } else {
                v.z += 25.0f * (f32)*(s32 *)(npc + 0x508);
            }
            *(f32 *)(*(u8 **)(eff + 0xc) + 4) = v.x;
            *(f32 *)(*(u8 **)(eff + 0xc) + 8) = v.y;
            *(f32 *)(*(u8 **)(eff + 0xc) + 0xc) = v.z;
            u8 *sub = *(u8 **)(*(u8 **)(eff + 0xc) + 0x4c);
            if (sub != 0) {
                *(f32 *)(*(u8 **)(sub + 0xc) + 4) = v.x;
                *(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(eff + 0xc) + 0x4c) + 0xc) + 8) = v.y;
                *(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(eff + 0xc) + 0x4c) + 0xc) + 0xc) = v.z;
            }
        }
    }
    return 2;
}

} // extern "C"
