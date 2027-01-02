#include <common.h>
#include <wii/mtx.h>

typedef struct {
    u32 f00;         // 0x00
    u32 f04;         // 0x04
    u32 f08;         // 0x08
    Vec3 targetPos;  // 0x0C (0x38 on stack)
    Vec3 targetDir;  // 0x18 (0x44 on stack)
    Vec3 hitPos;     // 0x24 (0x50 on stack)
    Vec3 hitNormal;  // 0x30 (0x5C on stack)
    f32 dist;        // 0x3C (0x68 on stack)
    void * userData; // 0x40 (0x6C on stack)
} HitCheckQuery8021a35c;

typedef struct {
    u8 pad_00[0x10];
    f32 savedAngle;  // 0x10
    f32 f14;         // 0x14
    f32 f18;         // 0x18
    u8 pad_1c[0x68];
    void * hitObj;   // 0x84
} Work8021a35c;

typedef struct {
    u8 pad_00[0x2A0];
    Vec3 pos;            // 0x2A0
    u8 pad_2ac[0x40];
    s32 unk_2ec;         // 0x2EC
    u8 pad_2f0[0x220];
    Work8021a35c * work; // 0x510
} Npc8021a35c;

extern "C" {
void * hitCheckVecFilter(HitCheckQuery8021a35c * query, void * filter);
void func_80218af8(void);
s32 func_8021a35c(Npc8021a35c * npc, HitCheckQuery8021a35c * outQuery, s32 mode);
}

s32 func_8021a35c(Npc8021a35c * npc, HitCheckQuery8021a35c * outQuery, s32 mode) {
    HitCheckQuery8021a35c query;
    Vec3 pos = npc->pos;
    s32 axis;
    Work8021a35c * work = npc->work;
    f32 maxDist;
    s32 hitFound;
    void * hit1;
    void * hit2;
    void * hit3;

    if (npc->unk_2ec == 1 && (90.0f == work->savedAngle || 270.0f == work->savedAngle)) {
        axis = 0;
    } else {
        axis = 1;
    }

    work->hitObj = 0;
    maxDist = 6.0f;

    query.targetPos.x = pos.x;
    query.targetPos.y = pos.y;
    query.targetPos.z = pos.z;
    if (axis == 0) {
        query.targetPos.x -= work->f18 / 2.0f;
    }
    if (axis != 0) {
        query.targetPos.y += work->f18 - 1.0f;
    } else {
        query.targetPos.x += work->f18 - 1.0f;
    }

    if (mode != 0) {
        query.targetPos.x = pos.x;
        query.targetPos.y = pos.y;
        query.targetPos.z = pos.z;
        if (axis == 0) {
            query.targetPos.x -= work->f18 / 2.0f;
        }
        maxDist = work->f18 / 2.0f + 2.0f;
        if (axis != 0) {
            query.targetPos.y += work->f18 / 2.0f;
        } else {
            query.targetPos.x += work->f18 / 2.0f;
        }
    }

    query.dist = maxDist;
    if (axis != 0) {
        Vec3 dir = {0.0f, 1.0f, 0.0f};
        query.targetDir.x = dir.x;
        query.targetDir.y = dir.y;
        query.targetDir.z = dir.z;
    } else {
        Vec3 dir = {1.0f, 0.0f, 0.0f};
        query.targetDir.x = dir.x;
        query.targetDir.y = dir.y;
        query.targetDir.z = dir.z;
    }
    query.userData = npc;

    hitFound = 0;
    hit1 = hitCheckVecFilter(&query, (void *)func_80218af8);
    if (hit1 != 0 && maxDist > query.dist) {
        hitFound = 1;
        *outQuery = query;
    }

    query.targetPos.x = pos.x;
    query.targetPos.y = pos.y;
    query.targetPos.z = pos.z;
    if (axis == 0) {
        query.targetPos.x -= work->f18 / 2.0f;
    }
    if (npc->unk_2ec == 0) {
        query.targetPos.x -= work->f14 / 2.0f;
    } else {
        query.targetPos.z -= work->f14 / 2.0f;
    }
    if (axis != 0) {
        query.targetPos.y += work->f18 - 1.0f;
    } else {
        query.targetPos.x += work->f18 - 1.0f;
    }

    if (mode != 0) {
        query.targetPos.x = pos.x;
        query.targetPos.y = pos.y;
        query.targetPos.z = pos.z;
        if (axis == 0) {
            query.targetPos.x -= work->f18 / 2.0f;
        }
        if (npc->unk_2ec == 0) {
            query.targetPos.x -= work->f14 / 2.0f - 1.0f;
        } else {
            query.targetPos.z -= work->f14 / 2.0f - 1.0f;
        }
        if (axis != 0) {
            query.targetPos.y += work->f18 / 2.0f;
        } else {
            query.targetPos.x += work->f18 / 2.0f;
        }
    }

    query.dist = maxDist;
    hit2 = hitCheckVecFilter(&query, (void *)func_80218af8);
    if (hit2 != 0 && maxDist > query.dist) {
        hitFound = 1;
        *outQuery = query;
    }

    query.targetPos.x = pos.x;
    query.targetPos.y = pos.y;
    query.targetPos.z = pos.z;
    if (axis == 0) {
        query.targetPos.x -= work->f18 / 2.0f;
    }
    if (npc->unk_2ec == 0) {
        query.targetPos.x += work->f14 / 2.0f;
    } else {
        query.targetPos.z += work->f14 / 2.0f;
    }
    if (axis != 0) {
        query.targetPos.y += work->f18 - 1.0f;
    } else {
        query.targetPos.x += work->f18 - 1.0f;
    }

    if (mode != 0) {
        query.targetPos.x = pos.x;
        query.targetPos.y = pos.y;
        query.targetPos.z = pos.z;
        if (axis == 0) {
            query.targetPos.x -= work->f18 / 2.0f;
        }
        if (npc->unk_2ec == 0) {
            query.targetPos.x += work->f14 / 2.0f - 1.0f;
        } else {
            query.targetPos.z += work->f14 / 2.0f - 1.0f;
        }
        if (axis != 0) {
            query.targetPos.y += work->f18 / 2.0f;
        } else {
            query.targetPos.x += work->f18 / 2.0f;
        }
    }

    query.dist = maxDist;
    hit3 = hitCheckVecFilter(&query, (void *)func_80218af8);
    if (hit3 != 0 && maxDist > query.dist) {
        hitFound = 1;
        *outQuery = query;
    }

    if (hitFound != 0) {
        if (mode != 0) {
            if (axis != 0) {
                outQuery->targetPos.y -= work->f18 / 2.0f;
            } else {
                outQuery->targetPos.x -= work->f18 / 2.0f;
            }
        }
        if (hit1 != 0) {
            work->hitObj = hit1;
        }
        if (hit2 != 0) {
            work->hitObj = hit2;
        }
        if (hit3 != 0) {
            work->hitObj = hit3;
        }
        return 1;
    }

    return 0;
}
