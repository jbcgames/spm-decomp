#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void func_801ca2d8(u8 *npc);

s32 func_8023094c(u8 *evt, s32 isFirst);

s32 func_8023094c(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    if (isFirst) {
        *(f32 *)(npc + 0xb8) = 0.0f;
    }
    *(f32 *)(npc + 0xb8) += (180.0f / *(f32 *)(npc + 0x614)) * *(f32 *)(npc + 0x444);
    if (*(f32 *)(npc + 0xb8) < 360.0f) {
        return 0;
    }
    *(f32 *)(npc + 0xb8) = 0.0f;
    Vec mp, np;
    mp.x = *(f32 *)(mario + 0x5c);
    mp.y = *(f32 *)(mario + 0x60);
    mp.z = *(f32 *)(mario + 0x64);
    np.x = *(f32 *)(npc + 0x2a0);
    np.y = *(f32 *)(npc + 0x2a4);
    np.z = *(f32 *)(npc + 0x2a8);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        mp.z = np.z;
    }
    f32 ang = angleABf(np.x, np.z, mp.x, mp.z);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (ang > 180.0f && ang < 360.0f) {
            *(s32 *)(npc + 0x508) = -1;
        } else {
            *(s32 *)(npc + 0x508) = 1;
        }
    } else {
        if (ang > 90.0f && ang < 270.0f) {
            *(s32 *)(npc + 0x508) = 1;
        } else {
            *(s32 *)(npc + 0x508) = -1;
        }
    }
    func_801ca2d8(npc);
    return 2;
}

} // extern "C"
