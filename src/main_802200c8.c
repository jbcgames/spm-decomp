#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void func_801c2558(u8 *part, u8 *arg1);
extern s32 func_8021fce4(u8 *npc);
extern s32 func_8021fe30(u8 *npc);
extern s32 func_8021ff7c(u8 *npc);

void func_802200c8(u8 *part, u8 *arg1);

void func_802200c8(u8 *part, u8 *arg1) {
    u8 *npc = *(u8 **)(part + 0x388);
    u8 *npc2;
    s32 res;
    marioGetPtr();
    func_801c2558(part, arg1);
    npc2 = *(u8 **)(part + 0x388);
    res = func_8021fce4(npc2);
    *(s32 *)(npc2 + 0x6f4) = res;
    *(s32 *)(part + 0x4c) = res;
    if (*(u32 *)(npc2 + 0x10) & 1) {
        res = func_8021fe30(npc2);
        *(s32 *)(npc2 + 0x6f4) = res;
        *(s32 *)(part + 0x4c) = res;
    } else if (*(u32 *)(npc2 + 0x10) & 2) {
        res = func_8021ff7c(npc2);
        *(s32 *)(npc2 + 0x6f4) = res;
        *(s32 *)(part + 0x4c) = res;
    } else if (*(s32 *)(npc2 + 0x548) != 0) {
        res = func_8021fe30(npc2);
        *(s32 *)(npc2 + 0x6f4) = res;
        *(s32 *)(part + 0x4c) = res;
    }
    if (*(u32 *)(npc + 0x10) & 3) {
        *(f32 *)(npc + 0x4a4) = 0.0f;
    } else {
        *(f32 *)(npc + 0x4a4) = 0.0f;
    }
    if (*(s32 *)(npc + 0x544) != 0) {
        if (*(s32 *)(npc + 0x548) == 0) {
            *(f32 *)(npc + 0xb8) = 0.0f;
            *(f32 *)(part + 0x40) = 22.0f;
        } else {
            *(f32 *)(part + 0x40) = 16.0f;
        }
    }
}

} // extern "C"
