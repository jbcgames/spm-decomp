#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern s32 irand(s32);
extern s32 marioCheck3d(void);
extern s32 func_801f54f8(u8 *, u8 *);
extern f32 angleABf(f32, f32, f32, f32);
extern double sin(double);
extern double cos(double);

s32 func_801f5dcc(u8 *evt);

s32 func_801f5dcc(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *work = *(u8 **)(npc + 0x510);

    f32 dist = (f32)(irand(100) + 50);
    f32 h = (f32)(irand(60) + 50);

    Vec cur;
    cur.x = *(f32 *)(npc + 0x2a0);
    cur.y = *(f32 *)(npc + 0x2a4);
    cur.z = *(f32 *)(npc + 0x2a8);

    f32 tx = *(f32 *)(npc + 0x2a0);
    f32 ty = *(f32 *)(npc + 0x2a4);
    f32 tz = *(f32 *)(npc + 0x2a8);

    Vec home;
    home.x = *(f32 *)(work + 0x694);
    home.y = *(f32 *)(work + 0x698);
    home.z = *(f32 *)(work + 0x69c);

    s32 dur = (s32)(16.0f * (dist + h));

    if (marioCheck3d() == 0) {
        f32 ang = 90.0f + (f32)(irand(1) * 180);
        if (func_801f54f8(work, npc) != 0) {
            f32 gravAng = *(f32 *)(npc + 0x618);
            if (gravAng == 0.0f || gravAng == 180.0f) {
                ang = angleABf(cur.x, 0.0f, home.x, 0.0f);
            } else {
                ang = angleABf(-cur.y, 0.0f, -home.y, 0.0f);
            }
        }
        tx += dist * (f32)sin(0.01745329238474369f * ang);
        ty += dist * -(f32)cos(0.01745329238474369f * ang);
    } else {
        f32 ang = (f32)irand(359);
        if (func_801f54f8(work, npc) != 0) {
            f32 gravAng = *(f32 *)(npc + 0x618);
            if (gravAng == 0.0f || gravAng == 180.0f) {
                ang = angleABf(cur.x, cur.z, home.x, home.z);
            } else {
                ang = angleABf(-cur.y, cur.z, -home.y, home.z);
            }
        }
        tx += dist * (f32)sin(0.01745329238474369f * ang);
        tz += dist * -(f32)cos(0.01745329238474369f * ang);
    }

    *(f32 *)(npc + 0x45c) = 120.0f;
    *(f32 *)(npc + 0x44c) = 0.0f;
    *(f32 *)(npc + 0x460) = 120.0f;
    *(f32 *)(npc + 0x450) = 0.0f;

    *(f32 *)(work + 0x710) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(work + 0x714) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(work + 0x718) = *(f32 *)(npc + 0x2a8);
    *(f32 *)(work + 0x728) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(work + 0x72c) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(work + 0x730) = *(f32 *)(npc + 0x2a8);
    *(f32 *)(work + 0x71c) = tx;
    *(f32 *)(work + 0x720) = ty;
    *(f32 *)(work + 0x724) = tz;
    *(s32 *)(work + 0x734) = dur;
    *(f32 *)(work + 0x738) = h;

    f32 a = -4.0f * h;
    *(f32 *)(work + 0x73c) = a;
    *(f32 *)(work + 0x740) = -a;
    *(f32 *)(work + 0x744) = 1.0f;
    *(s32 *)(work + 0x748) = 0;
    *(f32 *)(work + 0x74c) = 0.0f;
    *(f32 *)(work + 0x750) = 0.0f;
    *(f32 *)(work + 0x754) = 0.0f;

    return 2;
}

}
