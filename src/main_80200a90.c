#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern s32 func_801b20dc(u8 *npc);

s32 func_80200a90(u8 *npc);

s32 func_80200a90(u8 *npc) {
    u8 *mario = marioGetPtr();
    if (mario == 0) {
        return 0;
    }
    Vec pos;
    pos.x = *(f32 *)(npc + 0x2a0);
    pos.y = *(f32 *)(npc + 0x2a4);
    pos.z = *(f32 *)(npc + 0x2a8);
    npcGetPartById(npc, 3);
    f32 sgn;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        pos.x += 10.0f * (f32)*(s32 *)(npc + 0x508);
        if (pos.x >= *(f32 *)(mario + 0x5c)) {
            sgn = -1.0f;
        } else {
            sgn = 1.0f;
        }
    } else {
        pos.z += 10.0f * (f32)*(s32 *)(npc + 0x508);
        if (pos.z >= *(f32 *)(mario + 0x64)) {
            sgn = -1.0f;
        } else {
            sgn = 1.0f;
        }
    }
    if (sgn != (f32)*(s32 *)(npc + 0x508)) {
        return 0;
    }
    return func_801b20dc(npc);
}

} // extern "C"
