#include <common.h>

extern "C" {

s32 func_801fce94(u8 *work, u8 *npc);

s32 func_801fce94(u8 *work, u8 *npc)
{
    f32 pos[3];
    pos[0] = *(f32 *)(npc + 0x2a0);
    pos[1] = *(f32 *)(npc + 0x2a4);
    pos[2] = *(f32 *)(npc + 0x2a8);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (pos[0] < *(f32 *)(work + 0x3678)) {
            return 1;
        }
        if (pos[0] > *(f32 *)(work + 0x367c)) {
            return 1;
        }
        if (pos[1] > *(f32 *)(work + 0x3680)) {
            return 1;
        }
        return pos[1] < *(f32 *)(work + 0x3684);
    } else {
        if (pos[0] < *(f32 *)(work + 0x3678)) {
            return 1;
        }
        if (pos[0] > *(f32 *)(work + 0x367c)) {
            return 1;
        }
        if (pos[1] > *(f32 *)(work + 0x3680)) {
            return 1;
        }
        if (pos[1] < *(f32 *)(work + 0x3684)) {
            return 1;
        }
        if (pos[2] < *(f32 *)(work + 0x3688)) {
            return 1;
        }
        return pos[2] > *(f32 *)(work + 0x368c);
    }
}

} // extern "C"
