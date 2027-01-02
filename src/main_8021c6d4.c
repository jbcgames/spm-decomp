#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 marioGetGravity(void);

s32 func_8021c6d4(u8 *npc);

s32 func_8021c6d4(u8 *npc) {
    u8 *mario = marioGetPtr();
    s32 res = 0;
    switch (marioGetGravity()) {
        case 0:
            if (*(s32 *)(npc + 0x2ec) == 0) {
                if (*(f32 *)(npc + 0x2a0) > *(f32 *)(mario + 0x5c)) {
                    res = 1;
                }
            } else {
                if (*(f32 *)(npc + 0x2a8) > *(f32 *)(mario + 0x64)) {
                    res = 1;
                }
            }
            break;
        case 1:
            if (*(s32 *)(npc + 0x2ec) == 0) {
                if (*(f32 *)(npc + 0x2a0) < *(f32 *)(mario + 0x5c)) {
                    res = 1;
                }
            } else {
                if (*(f32 *)(npc + 0x2a8) < *(f32 *)(mario + 0x64)) {
                    res = 1;
                }
            }
            break;
        case 3:
            if (*(f32 *)(npc + 0x2a4) > *(f32 *)(mario + 0x60)) {
                res = 1;
            }
            break;
        case 2:
            if (*(f32 *)(npc + 0x2a4) < *(f32 *)(mario + 0x60)) {
                res = 1;
            }
            break;
    }
    return res;
}

} // extern "C"
