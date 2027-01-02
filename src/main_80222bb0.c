#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *func_800b9358(s32 a0, f32 x, f32 y, f32 z, f32 scale);
extern void func_800b9508(u8 *eff, f32 ang);
extern u8 *func_800b862c(s32 a0, f32 x, f32 y, f32 z, f32 scale);
extern void func_800b8898(u8 *eff, f32 ang);

s32 func_80222bb0(u8 *evt);

s32 func_80222bb0(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 mode = evtGetValue(evt, args[0]);
    evtGetValue(evt, args[1]);
    evtGetValue(evt, args[2]);
    evtGetValue(evt, args[3]);
    evtGetValue(evt, args[4]);
    f32 pos[3];
    pos[0] = *(f32 *)(npc + 0x2a0);
    pos[1] = *(f32 *)(npc + 0x2a4) + 16.0f;
    pos[2] = *(f32 *)(npc + 0x2a8);
    f32 ang;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        pos[0] += (f32)(*(s32 *)(npc + 0x508) * -25);
        ang = (*(s32 *)(npc + 0x508) == 1) ? 180.0f : 0.0f;
    } else {
        pos[2] += (f32)(*(s32 *)(npc + 0x508) * -25);
        ang = (*(s32 *)(npc + 0x508) == 1) ? 90.0f : 270.0f;
    }
    u8 *eff;
    if (mode == 0) {
        eff = func_800b9358(0, pos[0], pos[1], pos[2], 1.5f);
        func_800b9508(eff, ang);
    } else {
        eff = func_800b862c(0, pos[0], pos[1], pos[2], 1.5f);
        func_800b8898(eff, ang);
    }
    *(u8 **)(npc + 0x510) = eff;
    return 2;
}

} // extern "C"
