#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad000[0x2a0];
    Vec3 pos;
    u8 pad2ac[0x144];
    Vec3 v3f0;
    u8 pad3fc[0xc];
    s32 i408;
    s32 i40c;
    s32 i410;
    u8 pad414[0x38];
    f32 f44c;
    f32 f450;
    u8 pad454[0x8];
    f32 f45c;
    f32 f460;
    u8 pad464[0x18];
    Vec3 v47c;
    Vec3 v488;
    u8 pad494[0x80];
    s32 i514;
    f32 f518;
    s32 i51c;
    u8 pad520[0x8];
    Vec3 v528;
    u8 pad534[0x1a0];
    void (*func6d4)(void *);
} Npc802347d0;

typedef struct {
    u8 pad00[0x14];
    s32 *pCurData;
    u8 pad18[0x5c];
    f32 f74;
    f32 f78;
    u8 pad7c[0xec];
    Npc802347d0 *npc;
} Evt802347d0;

extern "C" {
s32 evtGetValue(Evt802347d0 *evt, s32 val);
void func_801e46a4(void *);

s32 func_802347d0(Evt802347d0 *evt, s32 isFirstCall);
}

s32 func_802347d0(Evt802347d0 *evt, s32 isFirstCall) {
    s32 *args = evt->pCurData;
    Npc802347d0 *npc = evt->npc;

    f32 targetX = (f32)evtGetValue(evt, args[0]);
    f32 targetY = (f32)evtGetValue(evt, args[1]);
    f32 targetZ = (f32)evtGetValue(evt, args[2]);
    s32 duration = evtGetValue(evt, args[3]);
    f32 height = (f32)evtGetValue(evt, args[4]);

    if (isFirstCall != 0) {
        npc->f44c = 0.0f;
        npc->f45c = 100.0f;
        npc->f450 = 0.0f;
        npc->f460 = 100.0f;
        npc->v47c = npc->pos;
        npc->v488 = npc->pos;
        evt->f74 = -4.0f * height;
        evt->f78 = (targetY - npc->v47c.y) - evt->f74;
        npc->f518 = npc->pos.y;
        npc->i51c = 0;
        npc->v528 = npc->pos;
        npc->func6d4 = func_801e46a4;
    } else {
        if (npc->i40c != 0) {
            return 2;
        }
        if (npc->i410 != 0) {
            npc->f44c = 0.001f * (f32)duration - npc->f44c;
            s32 cur = (s32)(1000.0f * npc->f44c);
            f32 ratio = (f32)cur / (f32)duration;
            npc->v528.x = npc->v47c.x + ((f32)cur * (targetX - npc->v47c.x)) / (f32)duration;
            npc->v528.z = npc->v47c.z + ((f32)cur * (targetZ - npc->v47c.z)) / (f32)duration;
            npc->v528.y = npc->v47c.y + ratio * (evt->f74 * ratio + evt->f78);
        } else if (npc->i408 != 0) {
            npc->i514 -= npc->i514 * 2;
        }
    }

    if (npc->f518 < npc->pos.y) {
        npc->f518 = npc->pos.y;
    }

    s32 cur = (s32)(1000.0f * npc->f44c);
    npc->i51c = (s32)(1000.0f * npc->f450);
    f32 ratio = (f32)cur / (f32)duration;
    f32 nx = npc->v47c.x + ((f32)cur * (targetX - npc->v47c.x)) / (f32)duration;
    f32 nz = npc->v47c.z + ((f32)cur * (targetZ - npc->v47c.z)) / (f32)duration;
    f32 ny = npc->v47c.y + ratio * (evt->f74 * ratio + evt->f78);
    npc->v3f0.x = nx - npc->v528.x;
    npc->v3f0.y = ny - npc->v528.y;
    npc->v3f0.z = nz - npc->v528.z;
    npc->v3f0.x *= npc->i514;
    npc->v528.x = nx;
    npc->v528.y = ny;
    npc->v528.z = nz;
    return 0;
}
