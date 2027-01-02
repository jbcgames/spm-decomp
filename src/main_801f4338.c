#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern char lbl_8033ed98[];
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);
extern void *func_8009ad28(s32 a, f32 x, f32 y, f32 z);
extern s32 npcSfxOn(u8 *npc, const char *name, struct Vec3 *pos);

s32 func_801f4338(u8 *evt, s32 isFirstCall);

s32 func_801f4338(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    struct Vec3 pos;
    (void)isFirstCall;
    func_801b4fcc(npcGetPartById(npc, 1), &pos);
    *(void **)(npc + 0x518) = func_8009ad28(0, pos.x, pos.y, pos.z);
    *(s32 *)(npc + 0x51c) = npcSfxOn(npc, lbl_8033ed98 + 0x4a, &pos);
    return 2;
}

} // extern "C"
