#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 expr);
extern f32 evtGetFloat(u8 *evt, s32 expr);
extern u8 *effNameToPtr(const char *name);
extern void func_80095258(u8 *eff, f32 *px, f32 *py, f32 *pz);
extern void sincosf(f32 x, f32 *s, f32 *c);
extern void func_80095244(u8 *eff, f32 x, f32 y, f32 z);
extern f32 reviseAngle(f32 angle);

s32 func_801f48ec(u8 *evt, s32 isFirst);

s32 func_801f48ec(u8 *evt, s32 isFirst) {
    s32 *args = *(s32 **)(evt + 0x14);
    const char *name = (const char *)evtGetValue(evt, args[0]);
    f32 ang = evtGetFloat(evt, args[1]);
    u8 *eff = effNameToPtr(name);
    f32 *px = (f32 *)(evt + 0x7c);
    f32 *py = (f32 *)(evt + 0x80);
    f32 *pz = (f32 *)(evt + 0x84);
    if (isFirst) {
        *(f32 *)(evt + 0x74) = ang;
        *(f32 *)(evt + 0x78) = 0.0f;
        func_80095258(eff, px, py, pz);
    }
    f32 cx = evtGetFloat(0, -50000000);
    f32 cy = evtGetFloat(0, -49999999);
    f32 s, c;
    sincosf(*(f32 *)(evt + 0x74), &s, &c);
    f32 tx = cx + 60.0f * s;
    f32 ty = cy + 60.0f * c;
    f32 t = *(f32 *)(evt + 0x78);
    f32 tz;
    if (t < 1.0f) {
        tx = *px + t * (tx - *px);
        ty = *py + t * (ty - *py);
        tz = *pz;
        *(f32 *)(evt + 0x78) = t + 0.03f;
    } else {
        tz = *pz;
    }
    func_80095244(eff, tx, ty, tz);
    *(f32 *)(evt + 0x74) = reviseAngle(*(f32 *)(evt + 0x74) - 1.0f);
    return 0;
}

} // extern "C"
