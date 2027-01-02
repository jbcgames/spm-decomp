#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);
extern void *func_8009c2b4(s32 a, f32 x, f32 y, f32 z);
extern void func_8009c600(void *e, s32 a, u8 *pos);

s32 func_801f3fec(u8 *evt, s32 isFirstCall);

s32 func_801f3fec(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    struct Vec3 pos;
    void *e;
    (void)isFirstCall;
    func_801b4fcc(npcGetPartById(npc, 1), &pos);
    e = func_8009c2b4(0, pos.x, pos.y, pos.z);
    *(void **)(npc + 0x524) = e;
    func_8009c600(e, -1, npc + 0x24);
    return 2;
}

} // extern "C"
