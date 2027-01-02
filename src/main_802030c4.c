#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern s32 evtGetValue(u8 *evt, s32 expr);
extern f32 frand(f32 max);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_802030c4(u8 *evt);

s32 func_802030c4(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    s32 a0 = args[0];
    s32 a1 = args[1];
    s32 a2 = args[2];
    f32 ang = (f32)evtGetValue(evt, args[3]);
    Vec np;
    f32 mx, my, mz;
    np.x = *(f32 *)(npc + 0x2a0);
    np.y = *(f32 *)(npc + 0x2a4);
    np.z = *(f32 *)(npc + 0x2a8);
    mx = *(f32 *)(mario + 0x5c);
    my = *(f32 *)(mario + 0x60);
    mz = *(f32 *)(mario + 0x64);
    (void)mx; (void)my; (void)mz;
    f32 r = 75.0f + frand(75.0f);
    np.x += r * (f32)sin(0.01745329238474369f * ang);
    np.z += r * (-(f32)cos(0.01745329238474369f * ang));
    evtSetValue(evt, a0, (s32)np.x);
    evtSetValue(evt, a1, (s32)np.y);
    evtSetValue(evt, a2, (s32)np.z);
    return 2;
}

} // extern "C"
