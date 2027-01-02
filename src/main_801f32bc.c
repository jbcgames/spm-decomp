#include <common.h>

extern "C" {

extern u8 *gp;
extern void evtDeleteID(s32 id);
extern u8 *marioGetPtr(void);
extern void marioEffectFlagOff(s32 flag);

void func_801f32bc(u8 *npc);

void func_801f32bc(u8 *npc)
{
    if (*(s32 *)(npc + 0x524) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x524));
        *(s32 *)(npc + 0x524) = 0;
    }
    if (*(s32 *)(npc + 0x530) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x530));
        *(s32 *)(npc + 0x530) = 0;
    }
    if (*(s32 *)(npc + 0x534) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x534));
        *(s32 *)(npc + 0x534) = 0;
        *(f32 *)(gp + 0x1c) = 1.0f;
        if (*(u8 *)(marioGetPtr() + 0x14) & 8U) {
            marioEffectFlagOff(8);
        }
    }
}

} // extern "C"
