#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x14];
    s32 *pCurData;
    u8 pad18[0x150];
    void *ownerNPC;
} EvtEntry801d5184;

typedef struct {
    u8 pad00[0x2a0];
    Vec3 pos;
    u8 pad2ac[0x34];
    Vec3 homePos;
    u8 pad2ec[0x23c];
    s32 minX;
    s32 maxX;
    s32 maxY;
    s32 minY;
    s32 minZ;
    s32 maxZ;
} NPCEntry801d5184;

typedef struct {
    u8 pad00[0x5c];
    Vec3 pos;
    u8 pad68[0x118];
    f32 f180;
} MarioWork801d5184;

extern "C" {
MarioWork801d5184 *marioGetPtr(void);
s32 evtGetValue(EvtEntry801d5184 *entry, s32 arg);
void evtSetValue(EvtEntry801d5184 *entry, s32 arg, s32 val);
f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
s32 irand(s32 max);
void func_801e4540(const Vec3 *a, const Vec3 *b, f32 *outX, f32 *outY);
f64 sin(f64 x);
f64 cos(f64 x);

s32 func_801d5184(EvtEntry801d5184 *entry, bool isFirstCall);
}

static inline f32 sin_f(f32 x) {
    return (f32)sin(x);
}

static inline f32 cos_f(f32 x) {
    return (f32)cos(x);
}

s32 func_801d5184(EvtEntry801d5184 *entry, bool isFirstCall) {
    (void)isFirstCall;
    s32 *args = entry->pCurData;
    NPCEntry801d5184 *npc = (NPCEntry801d5184 *)entry->ownerNPC;
    MarioWork801d5184 *mp = marioGetPtr();

    s32 outX = args[0];
    s32 outY = args[1];
    s32 outZ = args[2];
    s32 is3D = evtGetValue(entry, args[3]);
    s32 chaseMario = evtGetValue(entry, args[4]);

    Vec3 dst;
    Vec3 home;
    home.x = npc->homePos.x;
    home.y = npc->homePos.y;
    home.z = npc->homePos.z;
    Vec3 delta;
    f32 angY;
    f32 angX;
    f32 dist;

    f32 minX = (f32)npc->minX;
    f32 maxX = (f32)npc->maxX;
    f32 maxY = (f32)npc->maxY;
    f32 minY = (f32)npc->minY;
    f32 minZ = (f32)npc->minZ;
    f32 maxZ = (f32)npc->maxZ;

    s32 outOfBounds;
    if (npc->pos.x <= minX) {
        outOfBounds = 1;
    } else if (npc->pos.x >= maxX) {
        outOfBounds = 1;
    } else if (npc->pos.y >= maxY) {
        outOfBounds = 1;
    } else if (npc->pos.y <= minY) {
        outOfBounds = 1;
    } else if (npc->pos.z <= minZ) {
        outOfBounds = 1;
    } else {
        outOfBounds = (npc->pos.z >= maxZ);
    }

    if (chaseMario) {
        dst = mp->pos;
        f32 offset = 45.0f;
        if (!is3D) {
            if (mp->f180 > 90.0f && mp->f180 < 270.0f) {
                dst.x += offset;
            } else {
                dst.x -= offset;
            }
        } else {
            if (mp->f180 > 90.0f && mp->f180 < 270.0f) {
                dst.z += offset;
            } else {
                dst.z -= offset;
            }
        }
    } else if (!is3D) {
        if (outOfBounds) {
            angY = angleABf(npc->pos.x, npc->pos.y, home.x, home.y);
            angY += (f32)(irand(10) - 5);
            dist = (f32)(irand(20) + 90);
        } else {
            angY = (f32)irand(359);
            dist = (f32)(irand(60) + 40);
        }
        delta.x = dist * sin_f(0.017453292f * angY);
        delta.y = dist * -cos_f(0.017453292f * angY);
        delta.z = 0.0f;
        dst.x = npc->pos.x + delta.x;
        dst.y = npc->pos.y + delta.y;
        dst.z = npc->pos.z + delta.z;
    } else {
        if (outOfBounds) {
            func_801e4540(&npc->pos, &home, &angX, &angY);
            dist = (f32)(irand(20) + 90);
        } else {
            angY = (f32)irand(359);
            angX = (f32)irand(359);
            dist = (f32)(irand(60) + 40);
        }
        delta.x = dist * sin_f(0.017453292f * angX) * sin_f(0.017453292f * angY);
        delta.y = dist * sin_f(0.017453292f * angX) * -cos_f(0.017453292f * angY);
        delta.z = dist * cos_f(0.017453292f * angX);
        dst.x = npc->pos.x + delta.x;
        dst.y = npc->pos.y + delta.y;
        dst.z = npc->pos.z + delta.z;
    }

    if (dst.x < minX) {
        dst.x = minX;
    }
    if (dst.x > maxX) {
        dst.x = maxX;
    }
    if (dst.y > maxY) {
        dst.y = maxY;
    }
    if (dst.y < minY) {
        dst.y = minY;
    }
    if (dst.z < minZ) {
        dst.z = minZ;
    }
    if (dst.z > maxZ) {
        dst.z = maxZ;
    }

    evtSetValue(entry, outX, (s32)dst.x);
    evtSetValue(entry, outY, (s32)dst.y);
    evtSetValue(entry, outZ, (s32)dst.z);
    return 2;
}
