#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void func_801c2558(u8 *part, u8 *arg1);
extern u8 *npcGetPartById(u8 *npc, s32 id);

void func_8020018c(u8 *part, u8 *arg1);

void func_8020018c(u8 *part, u8 *arg1) {
    u8 *npc = *(u8 **)(part + 0x388);
    u8 *mario = marioGetPtr();
    f32 baseY = *(f32 *)(*(u8 **)(part + 0x388) + 0x2a4);
    f32 curY = baseY + *(f32 *)(part + 0x24);
    f32 dy;
    switch (*(s32 *)(npc + 0x514)) {
        case 1:
            if (*(u8 **)(mario + 0x3b0) != 0 && *(u8 **)(*(u8 **)(mario + 0x3b0) + 0x388) == npc) {
                dy = 0.0f;
            } else {
                dy = (30.0f + *(f32 *)(mario + 0x60)) - curY;
            }
            break;
        case 2:
            dy = (84.0f + baseY) - curY;
            break;
        default:
            func_801c2558(part, arg1);
            return;
    }
    f32 ady = __fabsf(dy);
    f32 dt = *(f32 *)(npc + 0x444);
    if (ady > 300.0f * dt) {
        dy = dt * (300.0f * (dy / ady));
    }
    *(f32 *)(part + 0x24) += dy;
    if (*(f32 *)(part + 0x24) < 84.0f) {
        *(f32 *)(part + 0x24) = 84.0f;
    } else if (*(f32 *)(part + 0x24) > 192.00001525878906f) {
        *(f32 *)(part + 0x24) = 192.00001525878906f;
    }
    *(f32 *)(part + 0x28) = 0.0f;
    u8 *p4 = npcGetPartById(npc, 4);
    *(f32 *)(p4 + 0x20) = *(f32 *)(part + 0x20) - 18.0f;
    *(f32 *)(p4 + 0x24) = *(f32 *)(part + 0x24) - (-12.0f);
    *(f32 *)(p4 + 0x28) = *(f32 *)(part + 0x28);
    func_801c2558(part, arg1);
}

} // extern "C"
