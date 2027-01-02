#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern s32 evtGetValue(u8 *evt, s32 expr);
extern f32 func_801c38b4(u8 *npc);
extern u8 *func_800afe64(s32 a0, f32 x, f32 y, f32 z, f32 a4);
extern void func_800affbc(u8 *eff, s32 a1, u8 *a2);

s32 func_80222edc(u8 *evt);

s32 func_80222edc(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 dir = evtGetValue(evt, args[0]);
    Vec v;
    v.x = *(f32 *)(npc + 0x2a0);
    v.y = *(f32 *)(npc + 0x2a4);
    v.z = *(f32 *)(npc + 0x2a8);
    switch (dir) {
        case 0:
            v.x -= 5.0f;
            v.z -= 4.0f;
            break;
        case 1:
            v.x += 5.0f;
            v.z -= 4.0f;
            break;
        case 2:
            v.z -= 5.0f;
            v.x += 4.0f;
            break;
        case 3:
            v.z += 5.0f;
            v.x += 4.0f;
            break;
    }
    v.y += 10.0f + func_801c38b4(npc);
    func_800affbc(func_800afe64(0, v.x, v.y, v.z, 1.0f), -1, npc + 0x24);
    return 2;
}

} // extern "C"
