#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);
extern void *func_80098ef4(f32 x, f32 y, f32 z);
extern void func_80099064(void *e, s32 a, u8 *pos);

s32 func_8020f198(u8 *evt, s32 isFirstCall);

s32 func_8020f198(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part3;
    u8 *part4;
    struct Vec3 pos;
    (void)(*(volatile s32 *)(npc + 0x508) == 0);
    (void)(*(volatile s32 *)(npc + 0x508) == 0);
    part3 = npcGetPartById(npc, 3);
    func_801b4fcc(part3, &pos);
    part4 = npcGetPartById(npc, 4);
    if (isFirstCall != 0) {
        void *e;
        *(u32 *)(part4 + 0x2c) &= ~6U;
        e = func_80098ef4(pos.x, pos.y, pos.z);
        func_80099064(e, -1, npc + 0x24);
        *(void **)(part3 + 0x2b4) = e;
    }
    return 0;
}

} // extern "C"
