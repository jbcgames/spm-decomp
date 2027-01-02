#include <common.h>

extern "C" {

extern void animPoseRelease(s32 id);
extern void evtDeleteID(s32 id);
extern void spsndSFXOff(u32 id);
extern u8 *npcNameToPtr_NoAssert(const char *name);

void func_8022d62c(u8 *npc);

void func_8022d62c(u8 *npc)
{
    u8 *other;
    animPoseRelease(*(s32 *)(npc + 0x520));
    *(s32 *)(npc + 0x520) = -1;
    evtDeleteID(*(s32 *)(npc + 0x51c));
    *(s32 *)(npc + 0x51c) = 0;
    if (*(s32 *)(npc + 0x530) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x530));
        *(s32 *)(npc + 0x530) = 0;
    }
    if (*(u32 *)(npc + 0x534) != 0xFFFFFFFFU) {
        spsndSFXOff(*(u32 *)(npc + 0x534));
        *(s32 *)(npc + 0x534) = -1;
    }
    other = npcNameToPtr_NoAssert(*(const char **)(npc + 0x514));
    if (other != NULL) {
        switch (*(s32 *)(npc + 0x510)) {
        case 2:
            *(f32 *)(other + 0x460) = 8000.0f;
            *(f32 *)(other + 0x450) = 0.0f;
            break;
        case 3:
            *(f32 *)(other + 0x464) = 8000.0f;
            *(f32 *)(other + 0x454) = 0.0f;
            break;
        case 4:
            *(f32 *)(other + 0x468) = 8000.0f;
            *(f32 *)(other + 0x458) = 0.0f;
            break;
        }
    }
}

} // extern "C"
