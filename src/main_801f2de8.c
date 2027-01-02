#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void animPoseSetLocalTimeRate(s32 id, f32 rate);
extern void spsndSFXOff(s32 id);
extern void effDelete(void *e);

void func_801f2de8(u8 *npc);

void func_801f2de8(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 1);
    animPoseSetLocalTimeRate(*(s32 *)(npc + 0x44), 1.0f);
    if (*(s32 *)(part + 0x2a8) != -1) {
        spsndSFXOff(*(s32 *)(part + 0x2a8));
        *(s32 *)(part + 0x2a8) = -1;
    }
    if (*(s32 *)(part + 0x2ac) != -1) {
        spsndSFXOff(*(s32 *)(part + 0x2ac));
        *(s32 *)(part + 0x2ac) = -1;
    }
    if (*(s32 *)(part + 0x2b0) != -1) {
        spsndSFXOff(*(s32 *)(part + 0x2b0));
        *(s32 *)(part + 0x2b0) = -1;
    }
    if (*(void **)(part + 0x2b4) != NULL) {
        effDelete(*(void **)(part + 0x2b4));
        *(void **)(part + 0x2b4) = NULL;
    }
    *(s32 *)(part + 0x2b8) = 0;
    *(s32 *)(part + 0x2bc) = 0;
    *(f32 *)(npc + 0xb8) = 0.0f;
}

} // extern "C"
