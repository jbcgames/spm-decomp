#include <common.h>

extern "C" {

extern double sin(double);
extern double cos(double);

s32 func_801f6124(u8 *evt);

s32 func_801f6124(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *work = *(u8 **)(npc + 0x510);

    if (*(s32 *)(work + 0x6f4) != 0) {
        return 0;
    }
    if (*(s32 *)(npc + 0x40c) != 0) {
        return 1;
    }

    if (*(s32 *)(npc + 0x410) != 0) {
        *(s32 *)(work + 0x748) = 1;
        s32 dur = *(s32 *)(work + 0x734);
        s32 rem = dur - (s32)(1000.0f * *(f32 *)(npc + 0x450));
        *(f32 *)(work + 0x74c) = (f32)rem;
        *(f32 *)(npc + 0x450) = 0.0f;
        s32 t0 = (s32)(1000.0f * 0.0f);
        f32 u = (*(f32 *)(work + 0x74c) + (f32)t0) / (f32)dur;
        *(f32 *)(work + 0x72c) = u * (*(f32 *)(work + 0x73c) * u + *(f32 *)(work + 0x740)) + *(f32 *)(work + 0x714);
    }

    if (*(s32 *)(npc + 0x408) != 0) {
        *(f32 *)(work + 0x744) = (f32)(*(f32 *)(work + 0x744) * -1.0);
    }

    if (*(s32 *)(work + 0x758) == 1 && *(s32 *)(work + 0x75c) == 1) {
        *(f32 *)(npc + 0x44c) = *(f32 *)(work + 0x750);
        *(f32 *)(npc + 0x450) = *(f32 *)(work + 0x754);
        *(s32 *)(work + 0x758) = 0;
        *(s32 *)(work + 0x75c) = 0;
    }

    s32 dur = *(s32 *)(work + 0x734);
    *(f32 *)(work + 0x750) = *(f32 *)(npc + 0x44c);
    *(f32 *)(work + 0x754) = *(f32 *)(npc + 0x450);

    s32 curX = (s32)(1000.0f * *(f32 *)(npc + 0x44c));
    s32 curY = (s32)(1000.0f * *(f32 *)(npc + 0x450));

    f32 u = (*(f32 *)(work + 0x74c) + (f32)curY) / (f32)dur;
    f32 nx = *(f32 *)(work + 0x710) + ((f32)curX * (*(f32 *)(work + 0x71c) - *(f32 *)(work + 0x710))) / (f32)dur;
    f32 ny = u * (*(f32 *)(work + 0x73c) * u + *(f32 *)(work + 0x740)) + *(f32 *)(work + 0x714);
    f32 nz = *(f32 *)(work + 0x718) + ((f32)curX * (*(f32 *)(work + 0x724) - *(f32 *)(work + 0x718))) / (f32)dur;

    f32 dx = nx - *(f32 *)(work + 0x728);
    *(f32 *)(npc + 0x3f0) = dx;
    *(f32 *)(npc + 0x3f4) = ny - *(f32 *)(work + 0x72c);
    f32 dz = nz - *(f32 *)(work + 0x730);
    *(f32 *)(npc + 0x3f8) = dz;

    *(f32 *)(npc + 0x3f0) = dx * *(f32 *)(work + 0x744);
    *(f32 *)(npc + 0x3f8) = dz * *(f32 *)(work + 0x744);

    *(f32 *)(work + 0x728) = nx;
    *(f32 *)(work + 0x72c) = ny;
    *(f32 *)(work + 0x730) = nz;

    f32 ang = *(f32 *)(npc + 0x618);
    f32 vx = *(f32 *)(npc + 0x3f0);
    f32 vy = *(f32 *)(npc + 0x3f4);
    f32 rx = vx * (f32)cos(0.01745329238474369f * ang) - vy * (f32)sin(0.01745329238474369f * ang);
    f32 ry = vx * (f32)sin(0.01745329238474369f * ang) + vy * (f32)cos(0.01745329238474369f * ang);
    *(f32 *)(npc + 0x3f0) = rx;
    *(f32 *)(npc + 0x3f4) = ry;

    return 0;
}

}
