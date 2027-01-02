#include <common.h>

extern "C" {

typedef struct Vec { f32 x, y, z; } Vec;

s32 evtGetValue(void *, s32);
f32 evtGetFloat(void *, s32);
u8 *evtNpcNameToPtr(void *, s32);
u8 *npcGetPartById(u8 *, s32);
s32 hitCheckFilter(s32, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32, f32, f32, f32);
void *__memAlloc(s32, u32);
void __memFree(s32, void *);
void *memset(void *, s32, u32);
f32 distABf(f32, f32, f32, f32);
f32 angleABf(f32, f32, f32, f32);
f64 sin(f64);
f64 cos(f64);
f32 reviseAngle(f32);

s32 func_80214898(u8 *evt, s32 isFirstCall);

s32 func_80214898(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    s32 name = evtGetValue(evt, args[0]);
    s32 partId = evtGetValue(evt, args[1]);
    f32 tx = evtGetFloat(evt, args[2]);
    f32 ty = evtGetFloat(evt, args[3]);
    f32 tz = evtGetFloat(evt, args[4]);
    u8 *part = npcGetPartById(evtNpcNameToPtr(evt, name), partId);
    Vec oldPos = *(Vec *)(part + 8);
    f32 hx, hy, hz, dist, nx, ny, nz;
    u8 *wk;

    dist = 1000.0f;
    if (hitCheckFilter(0, &hx, &hy, &hz, &dist, &nx, &ny, &nz, tx, 1.0f + ty, tz, 0.0f, -1.0f, 0.0f) != 0) {
        ty = hy;
    }

    if (isFirstCall != 0) {
        f32 d, dy;
        wk = (u8 *)__memAlloc(1, 0x14);
        memset(wk, 0, 0x14);
        d = distABf(*(f32 *)(part + 8), *(f32 *)(part + 0x10), tx, tz);
        *(f32 *)(wk + 0xc) = angleABf(*(f32 *)(part + 8), *(f32 *)(part + 0x10), tx, tz);
        dy = ty - *(f32 *)(part + 0xc);
        *(f32 *)(wk + 8) = 3.0f;
        *(s32 *)(wk + 0x10) = (s32)(d / 3.0f);
        if (*(s32 *)(wk + 0x10) < 40) {
            *(s32 *)(wk + 0x10) = 40;
            *(f32 *)(wk + 8) = d / 40.0f;
        }
        *(f32 *)(wk + 0) = 0.3333333432674408f;
        *(f32 *)(wk + 4) = dy / (f32)*(s32 *)(wk + 0x10) + *(f32 *)(wk + 0) * (f32)*(s32 *)(wk + 0x10) / 2.0f;
        *(u8 **)(evt + 0x74) = wk;
    }

    wk = *(u8 **)(evt + 0x74);
    *(f32 *)(part + 8) += *(f32 *)(wk + 8) * (f32)sin((f64)(0.01745329238474369f * *(f32 *)(wk + 0xc)));
    *(f32 *)(part + 0x10) += *(f32 *)(wk + 8) * -(f32)cos((f64)(0.01745329238474369f * *(f32 *)(wk + 0xc)));
    *(f32 *)(part + 0xc) += *(f32 *)(wk + 4);
    *(f32 *)(wk + 4) -= *(f32 *)(wk + 0);
    *(f32 *)(part + 0xcc) = reviseAngle(angleABf(*(f32 *)(part + 8), *(f32 *)(part + 0xc), oldPos.x, oldPos.y));

    if (--*(s32 *)(wk + 0x10) < 0) {
        Vec endPos;
        endPos.x = tx;
        endPos.y = ty;
        endPos.z = tz;
        *(Vec *)(part + 8) = endPos;
        __memFree(1, wk);
        return 1;
    }
    return 0;
}

}
