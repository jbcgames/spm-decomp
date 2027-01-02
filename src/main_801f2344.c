#include <common.h>

extern "C" {

typedef struct Vec { f32 x, y, z; } Vec;

u8 *marioGetPtr(void);
s32 evtGetValue(void *, s32);
s32 marioCheck3d(void);
s32 func_801f1630(Vec *);

s32 func_801f2344(u8 *evt, s32 isFirstCall);

s32 func_801f2344(u8 *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *mp = marioGetPtr();
    f32 dx = (f32)evtGetValue(evt, args[0]);
    f32 dz = (f32)evtGetValue(evt, args[1]);
    f32 height = (f32)evtGetValue(evt, args[2]);
    f32 ms = (f32)evtGetValue(evt, args[3]);
    s32 curMs, maxMs;
    f32 t;
    Vec nextPos, delta;

    if (isFirstCall != 0) {
        *(Vec *)(evt + 0xcc) = *(Vec *)(npc + 0x47c) = *(Vec *)(mp + 0x5c);
        *(Vec *)(evt + 0xc0) = *(Vec *)(mp + 0x5c);
        if (marioCheck3d() == 0) {
            *(f32 *)(evt + 0xc0) += dx;
        } else {
            *(f32 *)(evt + 0xc8) += dz;
        }
        *(f32 *)(npc + 0x460) = ms / 1000.0f;
        *(f32 *)(npc + 0x450) = 0.0f;
        *(f32 *)(evt + 0x74) = -4.0f * height;
        *(f32 *)(evt + 0x78) = -*(f32 *)(evt + 0x74);
        *(u32 *)(npc + 0xc) |= 1;
    }

    curMs = (s32)(1000.0f * *(f32 *)(npc + 0x450));
    maxMs = (s32)(1000.0f * *(f32 *)(npc + 0x460));
    *(Vec *)(evt + 0xcc) = *(Vec *)(mp + 0x5c);
    t = (f32)curMs / (f32)maxMs;

    nextPos.x = *(f32 *)(npc + 0x47c) + ((f32)curMs * (*(f32 *)(evt + 0xc0) - *(f32 *)(npc + 0x47c))) / (f32)maxMs;
    nextPos.y = t * (*(f32 *)(evt + 0x74) * t + *(f32 *)(evt + 0x78)) + *(f32 *)(npc + 0x480);
    nextPos.z = *(f32 *)(npc + 0x484) + ((f32)curMs * (*(f32 *)(evt + 0xc8) - *(f32 *)(npc + 0x484))) / (f32)maxMs;

    delta.x = nextPos.x - *(f32 *)(mp + 0x5c);
    delta.y = nextPos.y - *(f32 *)(mp + 0x60);
    delta.z = nextPos.z - *(f32 *)(mp + 0x64);

    if (func_801f1630(&delta) == 0) {
        *(f32 *)(mp + 0x5c) = nextPos.x;
        *(f32 *)(mp + 0x64) = nextPos.z;
    }
    *(f32 *)(mp + 0x60) = nextPos.y;

    if (curMs >= maxMs) {
        *(u32 *)(npc + 0xc) &= ~1;
        return 2;
    }
    return 0;
}

}
