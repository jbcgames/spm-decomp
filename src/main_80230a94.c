#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern s32 npcSetAnim(u8 *npc, s32 anim, s32 a);
extern void func_801c24cc(u8 *npc, s32 a);

s32 func_80230a94(u8 *evt, s32 isFirstCall);

s32 func_80230a94(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 anim = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    f32 prev = *(f32 *)(npc + 0xb8);
    if (isFirstCall != 0) {
        *(f32 *)(npc + 0xb8) = 0.0f;
    }
    *(f32 *)(npc + 0xb8) += (180.0f / *(f32 *)(npc + 0x614)) * *(f32 *)(npc + 0x444);
    if (prev < 270.0f && *(f32 *)(npc + 0xb8) >= 270.0f) {
        if (npcSetAnim(npc, anim, 1) != 0) {
            func_801c24cc(npc, 1);
        }
    }
    if (*(f32 *)(npc + 0xb8) < 360.0f) {
        return 0;
    }
    *(f32 *)(npc + 0xb8) = 0.0f;
    return 2;
}

} // extern "C"
