#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(u32 id);
extern void spsndSFXOff(s32 sfx);
extern u8 *lbl_805aea10;

void func_8022bab4(u8 *npc);

void func_8022bab4(u8 *npc) {
    switch (*(s32 *)(npc + 0x518)) {
        case 0:
            *(u16 *)(lbl_805aea10 + 0) |= 1;
            break;
        case 1:
            *(u16 *)(lbl_805aea10 + 0) |= 2;
            *(f32 *)(*(u8 **)(lbl_805aea10 + 0x20) + 0x460) = 10.0f;
            *(f32 *)(*(u8 **)(lbl_805aea10 + 0x20) + 0x450) = 0.0f;
            break;
        case 2:
            *(u16 *)(lbl_805aea10 + 0) |= 4;
            *(f32 *)(*(u8 **)(lbl_805aea10 + 0x20) + 0x464) = 10.0f;
            *(f32 *)(*(u8 **)(lbl_805aea10 + 0x20) + 0x454) = 0.0f;
            break;
        case 3:
            *(u16 *)(lbl_805aea10 + 0) |= 8;
            *(f32 *)(*(u8 **)(lbl_805aea10 + 0x20) + 0x468) = 10.0f;
            *(f32 *)(*(u8 **)(lbl_805aea10 + 0x20) + 0x458) = 0.0f;
            break;
    }
    s32 i;
    for (i = 1; i < 4; i++) {
        if (npc == npcIdToPtr(0x10000000 | (u32)(i + 10))) {
            u8 *slot = lbl_805aea10 + i * 0x120;
            if (*(s32 *)(slot + 0x3fc) != -1) {
                spsndSFXOff(*(s32 *)(slot + 0x3fc));
                *(s32 *)(slot + 0x3fc) = -1;
            }
        }
    }
}

} // extern "C"
