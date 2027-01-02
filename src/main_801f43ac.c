#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);
extern void effSoftDelete(void *e);
extern void func_8009ad28(s32 a, f32 x, f32 y, f32 z);

s32 func_801f43ac(u8 *evt, s32 isFirstCall);

s32 func_801f43ac(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 mode = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    struct Vec3 pos;
    (void)isFirstCall;
    func_801b4fcc(npcGetPartById(npc, 1), &pos);
    switch (mode) {
    case 1:
        if (*(void **)(npc + 0x518) != NULL) {
            effSoftDelete(*(void **)(npc + 0x518));
            *(void **)(npc + 0x518) = NULL;
        }
        func_8009ad28(1, pos.x, pos.y, pos.z);
        break;
    default:
        if (*(void **)(npc + 0x518) != NULL) {
            effSoftDelete(*(void **)(npc + 0x518));
            if (mode != 0) {
                func_8009ad28(1, pos.x, pos.y, pos.z);
            }
            *(void **)(npc + 0x518) = NULL;
        }
        break;
    }
    return 2;
}

} // extern "C"
