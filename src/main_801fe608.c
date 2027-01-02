#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern f32 func_801fe218(u8 *npc);
extern s32 func_801e4540(const Vec *a, const Vec *b, f32 *out1, f32 *out2);
extern void func_801fd0e4(u8 *npc);

s32 func_801fe608(u8 *evt, s32 isFirst);

s32 func_801fe608(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *work = *(u8 **)(npc + 0x518);
    u8 *mario = marioGetPtr();
    if (isFirst) {
        *(s32 *)(work + 8) = 1;
        *(f32 *)(npc + 0x45c) = 0.1f;
        *(f32 *)(npc + 0x44c) = 0.0f;
        *(f32 *)(work + 0x3658) = *(f32 *)(work + 0x3660);
    }
    *(f32 *)(work + 0x3654) += 0.1f;
    if (*(f32 *)(work + 0x3654) >= *(f32 *)(work + 0x3658)) {
        *(f32 *)(work + 0x3654) = *(f32 *)(work + 0x3658);
    }
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(f32 *)(work + 0x366c) = func_801fe218(npc);
    } else if (*(f32 *)(npc + 0x45c) <= *(f32 *)(npc + 0x44c)) {
        func_801e4540((Vec *)(npc + 0x2a0), (Vec *)(mario + 0x5c), (f32 *)(work + 0x3670), (f32 *)(work + 0x366c));
        *(f32 *)(npc + 0x45c) = 1.5f;
        *(f32 *)(npc + 0x44c) = 0.0f;
    } else if (*(s32 *)(npc + 0x408) != 0 || *(s32 *)(npc + 0x410) != 0 || *(s32 *)(npc + 0x40c) != 0) {
        func_801e4540((Vec *)(npc + 0x2a0), (Vec *)(mario + 0x5c), (f32 *)(work + 0x3670), (f32 *)(work + 0x366c));
        *(f32 *)(npc + 0x45c) = 1.5f;
        *(f32 *)(npc + 0x44c) = 0.0f;
    }
    func_801fd0e4(npc);
    return 0;
}

} // extern "C"
