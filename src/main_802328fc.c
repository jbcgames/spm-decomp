#include <common.h>

extern "C" {

extern char lbl_80343adc[];
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void *func_8009d9f8(s32 a, s32 b, f32 x, f32 y, f32 z);
extern void func_8009dc84(void *eff, f32 ang);
extern void func_8009dd2c(void *eff, f32 ang);
extern void spsndSFXOn_3D(const char *name, void *pos);

s32 func_802328fc(u8 *evt, s32 isFirstCall);

s32 func_802328fc(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 pos[3];
    f32 ang;
    void *eff;
    (void)isFirstCall;
    npcGetPartById(npc, 1);
    pos[0] = *(f32 *)(npc + 0x2a0);
    pos[1] = *(f32 *)(npc + 0x2a4);
    pos[2] = *(f32 *)(npc + 0x2a8);
    pos[1] += 140.0f;
    pos[0] += 90.0f * (f32)(*(s32 *)(npc + 0x508));
    ang = (*(s32 *)(npc + 0x508) >= 0) ? 180.0f : 0.0f;
    eff = func_8009d9f8(0, 0x3e8, pos[0], pos[1], pos[2]);
    func_8009dc84(eff, ang);
    func_8009dd2c(eff, -45.0f);
    spsndSFXOn_3D(lbl_80343adc + 0x81, pos);
    *(void **)(npc + 0x544) = eff;
    return 2;
}

} // extern "C"
