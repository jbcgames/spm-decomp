#include <common.h>

extern "C" {

extern void spsndSFXOff(s32 id);
extern void func_8014b518(s32 a, f32 b);
extern void effDelete(void *e);
extern void effSoftDelete(void *e);

void func_8020f0e8(u8 *npc);

void func_8020f0e8(u8 *npc)
{
    if (*(s32 *)(npc + 0x544) != -1) {
        spsndSFXOff(*(s32 *)(npc + 0x544));
        *(s32 *)(npc + 0x544) = -1;
    }
    if (*(s32 *)(npc + 0x548) != -1) {
        spsndSFXOff(*(s32 *)(npc + 0x548));
        *(s32 *)(npc + 0x548) = -1;
    }
    func_8014b518(0, 0.0f);
    if (*(void **)(npc + 0x538) != NULL) {
        effDelete(*(void **)(npc + 0x538));
        *(void **)(npc + 0x538) = NULL;
    }
    if (*(void **)(npc + 0x53c) != NULL) {
        effSoftDelete(*(void **)(npc + 0x53c));
        *(void **)(npc + 0x53c) = NULL;
    }
    if (*(void **)(npc + 0x540) != NULL) {
        effSoftDelete(*(void **)(npc + 0x540));
        *(void **)(npc + 0x540) = NULL;
    }
}

} // extern "C"
