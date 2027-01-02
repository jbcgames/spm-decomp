#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *marioGetPtr(void);
extern void PSMTXRotRad(f32 mtx[3][4], s8 axis, f32 rad);
extern void PSVECSubtract(u8 *a, u8 *b, struct Vec3 *out);
extern void PSMTXMultVecSR(f32 mtx[3][4], struct Vec3 *src, struct Vec3 *dst);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_802357d8(u8 *evt, s32 isFirstCall);

s32 func_802357d8(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *m = marioGetPtr();
    f32 mtx[3][4];
    struct Vec3 v;
    f32 ang;
    (void)isFirstCall;
    PSMTXRotRad(mtx, 'z', 0.017453292f * (-*(f32 *)(npc + 0x618)));
    PSVECSubtract(m + 0x5c, npc + 0x2a0, &v);
    PSMTXMultVecSR(mtx, &v, &v);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (v.x > 0.0f) {
            ang = 90.0f;
        } else {
            ang = 270.0f;
        }
    } else {
        ang = angleABf(0.0f, 0.0f, v.x, v.z);
    }
    evtSetFloat(evt, args[0], ang);
    return 2;
}

} // extern "C"
