#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *npcGetWorkPtr(void);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void evtDeleteID(s32 id);
extern void func_801aaca4(u8 *npc);
extern void func_800c7944(s32 a0, f32 x, f32 y, f32 z, f32 scale);

void func_8022e7e0(u8 *npc);

void func_8022e7e0(u8 *npc) {
    u8 *wp = npcGetWorkPtr();
    u8 *part = npcGetPartById(npc, 9);
    if (part != 0 && *(s32 *)(part + 0x2ac) != 0) {
        evtDeleteID(*(s32 *)(part + 0x2ac));
        *(s32 *)(part + 0x2ac) = 0;
    }
    if (*(s32 *)(npc + 0x52c) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x52c));
        *(s32 *)(npc + 0x52c) = 0;
        s32 i;
        u8 *cur = *(u8 **)(wp + 8);
        for (i = 0; i < *(s32 *)(wp + 4); i++, cur += 0x748) {
            u32 flags = *(u32 *)(cur + 8);
            if ((flags & 1) && !(flags & 0x80000000)) {
                s32 kind = *(s32 *)(cur + 0x49c);
                if (kind == 0xd3 || kind == 0xd6 || kind == 0xd9) {
                    s32 state = *(s32 *)(cur + 0x2f8);
                    if (state < 6 || state >= 8) {
                        Vec pos;
                        pos.x = *(f32 *)(cur + 0x2a0);
                        pos.y = *(f32 *)(cur + 0x2a4);
                        pos.z = *(f32 *)(cur + 0x2a8);
                        func_801aaca4(cur);
                        func_800c7944(0, pos.x, 10.0f + pos.y, pos.z - 1.0f, 2.0f);
                    }
                }
            }
        }
    }
}

} // extern "C"
