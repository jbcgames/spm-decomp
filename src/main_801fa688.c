#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801fa688(u8 *evt);

s32 func_801fa688(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mario = marioGetPtr();
    Vec mp, np;
    np.x = *(f32 *)(npc + 0x2a0);
    np.y = *(f32 *)(npc + 0x2a4);
    np.z = *(f32 *)(npc + 0x2a8);
    mp.x = *(f32 *)(mario + 0x5c);
    mp.y = *(f32 *)(mario + 0x60);
    mp.z = *(f32 *)(mario + 0x64);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        mp.z = np.z;
    }
    f32 ang = angleABf(np.x, np.z, mp.x, mp.z);
    if (*(s32 *)(npc + 0x2ec) == 1) {
        if (ang >= 45.0f && ang < 90.0f) {
            ang = 45.0f;
        } else if (ang >= 90.0f && ang < 135.0f) {
            ang = 135.0f;
        } else if (ang >= 225.0f && ang < 270.0f) {
            ang = 225.0f;
        } else if (ang >= 270.0f && ang < 315.0f) {
            ang = 315.0f;
        }
    }
    evtSetValue(evt, args[0], (s32)ang);
    return 2;
}

} // extern "C"
