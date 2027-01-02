#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern s32 evtGetValue(u8 *, s32);
extern f32 PSVECDistance(const Vec *, const Vec *);

s32 func_80203230(u8 *evt, s32 isFirst);

s32 func_80203230(u8 *evt, s32 isFirst) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);

    f32 tx = (f32)evtGetValue(evt, args[0]);
    f32 ty = (f32)evtGetValue(evt, args[1]);
    f32 tz = (f32)evtGetValue(evt, args[2]);
    f32 h = (f32)evtGetValue(evt, args[3]);

    if (isFirst != 0) {
        if (*(s32 *)(npc + 0x51c) == 0) {
            *(f32 *)(npc + 0x530) = *(f32 *)(npc + 0x2a0);
            *(f32 *)(npc + 0x534) = *(f32 *)(npc + 0x2a4);
            *(f32 *)(npc + 0x538) = *(f32 *)(npc + 0x2a8);
            *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
            *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
            *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);

            f32 a = -4.0f * h;
            f32 b = (ty - *(f32 *)(npc + 0x2a4)) - a;
            *(f32 *)(npc + 0x53c) = a;
            *(f32 *)(npc + 0x540) = b;

            Vec v1, v2;
            v1.x = *(f32 *)(npc + 0x2a0);
            v1.y = *(f32 *)(npc + 0x2a4);
            v1.z = *(f32 *)(npc + 0x2a8);
            v2.x = (*(f32 *)(npc + 0x2a0) + tx) * 0.5f;
            v2.y = *(f32 *)(npc + 0x2a4) + h;
            v2.z = (*(f32 *)(npc + 0x2a8) + tz) * 0.5f;
            f32 d1 = PSVECDistance(&v1, &v2);

            v1.x = (*(f32 *)(npc + 0x2a0) + tx) * 0.5f;
            v1.y = *(f32 *)(npc + 0x2a4) + h;
            v1.z = (*(f32 *)(npc + 0x2a8) + tz) * 0.5f;
            v2.x = tx;
            v2.y = ty;
            v2.z = tz;
            f32 d2 = PSVECDistance(&v1, &v2);

            *(s32 *)(npc + 0x544) = (s32)(400.0f * ((d1 + d2) / 100.0f));
            *(f32 *)(npc + 0x45c) = 100.0f;
            *(f32 *)(npc + 0x44c) = 0.0f;
            *(s32 *)(npc + 0x51c) = 1;
        } else {
            *(f32 *)(npc + 0x44c) = *(f32 *)(npc + 0x548);
        }
    }

    f32 t = *(f32 *)(npc + 0x44c);
    *(f32 *)(npc + 0x548) = t;
    s32 cur = (s32)(1000.0f * t);
    s32 dur = *(s32 *)(npc + 0x544);

    f32 u = (f32)cur / (f32)dur;
    f32 nx = *(f32 *)(npc + 0x47c) + ((f32)cur * (tx - *(f32 *)(npc + 0x47c))) / (f32)dur;
    f32 ny = *(f32 *)(npc + 0x480) + u * (*(f32 *)(npc + 0x53c) * u + *(f32 *)(npc + 0x540));
    f32 nz = *(f32 *)(npc + 0x484) + ((f32)cur * (tz - *(f32 *)(npc + 0x484))) / (f32)dur;

    *(f32 *)(npc + 0x3f0) = nx - *(f32 *)(npc + 0x530);
    *(f32 *)(npc + 0x3f4) = ny - *(f32 *)(npc + 0x534);
    *(f32 *)(npc + 0x3f8) = nz - *(f32 *)(npc + 0x538);
    *(f32 *)(npc + 0x530) = nx;
    *(f32 *)(npc + 0x534) = ny;
    *(f32 *)(npc + 0x538) = nz;

    return 0;
}

}
