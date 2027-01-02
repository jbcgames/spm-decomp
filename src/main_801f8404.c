#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern void hitGetMapEntryBbox(s32 id, Vec *minOut, Vec *maxOut);

s32 func_801f8404(u8 *evt);

s32 func_801f8404(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    Vec bmin, bmax;
    hitGetMapEntryBbox(0, &bmin, &bmax);
    bmin.x += 10.0f;
    bmin.z += 10.0f;
    bmin.y += 35.0f;
    bmax.x -= 10.0f;
    bmax.y -= 10.0f;
    bmax.z -= 10.0f;
    *(f32 *)(npc + 0x3b4) = 90.0f;
    *(f32 *)(npc + 0x3b8) = 40.0f;
    *(f32 *)(npc + 0x528) = *(f32 *)(npc + 0x2a0) - 100.0f;
    *(f32 *)(npc + 0x52c) = *(f32 *)(npc + 0x2a0) + 100.0f;
    *(f32 *)(npc + 0x538) = *(f32 *)(npc + 0x2a8) + 100.0f;
    *(f32 *)(npc + 0x53c) = *(f32 *)(npc + 0x2a8) - 100.0f;
    if (*(f32 *)(npc + 0x528) < bmin.x) {
        *(f32 *)(npc + 0x528) = bmin.x;
    }
    if (*(f32 *)(npc + 0x52c) > bmax.x) {
        *(f32 *)(npc + 0x52c) = bmax.x;
    }
    if (*(f32 *)(npc + 0x53c) < bmin.z) {
        *(f32 *)(npc + 0x53c) = bmin.z;
    }
    if (*(f32 *)(npc + 0x538) > bmax.z) {
        *(f32 *)(npc + 0x538) = bmax.z;
    }
    *(s32 *)(npc + 0x540) = 0;
    if (*(s32 *)(npc + 0x524) != 0) {
        *(s32 *)(npc + 0x54c) = 1;
    }
    *(s32 *)(npc + 0x524) = 0;
    *(f32 *)(npc + 0x5a0) = 10.0f;
    *(s32 *)(npc + 0x5a4) = 1500;
    *(f32 *)(npc + 0x5a8) = 0.0f;
    *(s32 *)(npc + 0x59c) = 1;
    *(s32 *)(evt + 0xc0) = 1;
    return 2;
}

} // extern "C"
