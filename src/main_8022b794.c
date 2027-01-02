#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern u8 *npcNameToPtr(const char *name);
extern u8 *marioGetPtr(void);
extern s32 func_8012b498(void);
extern s32 func_80176a10(void);
extern s32 irand(s32 max);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);
extern f64 fabs(f64 x);
extern u8 *lbl_805aea10;

s32 func_8022b794(u8 *evt);

s32 func_8022b794(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 vx = args[0];
    f32 x = evtGetFloat(evt, vx);
    s32 vy = args[1];
    f32 y = evtGetFloat(evt, vy);
    s32 vz = args[2];
    f32 z = evtGetFloat(evt, vz);
    u8 *npc = npcNameToPtr((const char *)(lbl_805aea10 + 0x24));
    u8 *mario = marioGetPtr();
    if (func_8012b498() != 0 || func_80176a10() != 0) {
        do {
            x = (*(f32 *)(npc + 0x2a0) + (f32)irand(0xb4)) - 90.0f;
        } while ((f32)fabs(x) < 40.0f);
        do {
            z = (*(f32 *)(npc + 0x2a8) + (f32)irand(0x64)) - 50.0f;
        } while ((f32)fabs(z) < 25.0f);
    }
    if (*(s32 *)(mario + 0x3b0) != 0) {
        y = 0.0f;
    }
    evtSetFloat(evt, vx, x);
    evtSetFloat(evt, vy, y);
    evtSetFloat(evt, vz, z);
    return 2;
}

} // extern "C"
