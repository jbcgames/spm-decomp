#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern s32 evtGetValue(u8 *, s32);
extern f32 PSVECDistance(const Vec *, const Vec *);

s32 func_801f9694(u8 *evt, s32 isFirst);

s32 func_801f9694(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    f32 x = (f32)evtGetValue(evt, args[0]);
    f32 y = (f32)evtGetValue(evt, args[1]);
    f32 z = (f32)evtGetValue(evt, args[2]);
    f32 h = (f32)evtGetValue(evt, args[3]);

    if (isFirst) {
        *(f32 *)(evt + 0xcc) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(evt + 0xd0) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(evt + 0xd4) = *(f32 *)(npc + 0x2a8);
        *(u32 *)(evt + 0x190) = *(u32 *)(evt + 0);
        *(u32 *)(evt + 0x194) = *(u32 *)(evt + 4);
        *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
        f32 a = -4.0f * h;
        *(f32 *)(evt + 0x74) = a;
        *(f32 *)(evt + 0x78) = y - *(f32 *)(npc + 0x480) - a;

        Vec v1, v2;
        v1.x = *(f32 *)(npc + 0x2a0);
        v1.y = *(f32 *)(npc + 0x2a4);
        v1.z = *(f32 *)(npc + 0x2a8);
        v2.x = (*(f32 *)(npc + 0x2a0) + x) * 0.5f;
        v2.y = *(f32 *)(npc + 0x2a4) + h;
        v2.z = (*(f32 *)(npc + 0x2a8) + z) * 0.5f;
        f32 d1 = PSVECDistance(&v1, &v2);

        v1.x = (*(f32 *)(npc + 0x2a0) + x) * 0.5f;
        v1.y = *(f32 *)(npc + 0x2a4) + h;
        v1.z = (*(f32 *)(npc + 0x2a8) + z) * 0.5f;
        v2.x = x;
        v2.y = y;
        v2.z = z;
        f32 d2 = PSVECDistance(&v1, &v2);

        s32 dur = (s32)(400.0f * ((d1 + d2) / 100.0f));
        *(s32 *)(evt + 0x7c) = dur;
        *(s32 *)(evt + 0x80) = dur;
    }

    u32 ms = (*(u32 *)(evt + 4) - *(u32 *)(evt + 0x194)) / ((*(u32 *)0x800000f8 >> 2) / 1000);
    f32 nx = *(f32 *)(npc + 0x47c) + ((f32)(s32)ms * (x - *(f32 *)(npc + 0x47c))) / (f32)*(s32 *)(evt + 0x7c);
    f32 t = (f32)(s32)ms / (f32)*(s32 *)(evt + 0x7c);
    f32 ny = *(f32 *)(npc + 0x480) + ((f32)(s32)ms / (f32)*(s32 *)(evt + 0x80)) * (*(f32 *)(evt + 0x74) * t + *(f32 *)(evt + 0x78));
    f32 nz = *(f32 *)(npc + 0x484) + ((f32)(s32)ms * (z - *(f32 *)(npc + 0x484))) / (f32)*(s32 *)(evt + 0x7c);

    *(f32 *)(npc + 0x3f0) = nx - *(f32 *)(evt + 0xcc);
    *(f32 *)(npc + 0x3f4) = ny - *(f32 *)(evt + 0xd0);
    *(f32 *)(npc + 0x3f8) = nz - *(f32 *)(evt + 0xd4);
    *(f32 *)(evt + 0xcc) = nx;
    *(f32 *)(evt + 0xd0) = ny;
    *(f32 *)(evt + 0xd4) = nz;
    return 0;
}

}
