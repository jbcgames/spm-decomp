#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    Vec3 targetPos;
    Vec3 targetDir;
    Vec3 hitPos;
    Vec3 hitNormal;
    f32 dist;
    void *userData;
} HitCheckQuery8021ba18;

typedef struct {
    u8 pad_00[0x10];
    f32 savedAngle;
    f32 f14;
    f32 f18;
    u8 pad_1c[0x68];
    void *hitObj;
} Work8021ba18;

typedef struct {
    u8 pad_00[0x2A0];
    Vec3 pos;
    u8 pad_2ac[0x40];
    s32 unk_2ec;
    u8 pad_2f0[0x220];
    Work8021ba18 *work;
} Npc8021ba18;

extern "C" {
void *hitCheckVecFilter(HitCheckQuery8021ba18 *query, void *filter);
void func_80218af8(void);
s32 func_8021ba18(Npc8021ba18 *npc, HitCheckQuery8021ba18 *outQuery, s32 mode);
}

extern "C" const u8 _rodata_pad_8021ba18[0x198] = {0};

s32 func_8021ba18(Npc8021ba18 *npc, HitCheckQuery8021ba18 *outQuery, s32 mode) {
    HitCheckQuery8021ba18 query;
    Vec3 pos = npc->pos;
    s32 axis;
    Work8021ba18 *work = npc->work;
    f32 maxDist;
    s32 hitFound;
    void *hit1;
    void *hit2;
    void *hit3;

    if (npc->unk_2ec == 1 && (90.0f == work->savedAngle || 270.0f == work->savedAngle)) {
        axis = 0;
    } else {
        axis = 1;
    }

    work->hitObj = 0;
    maxDist = 7.0f;
    if (mode != 0) {
        maxDist = work->f14 / 2.0f + 2.0f;
    }

    hitFound = 0;

    query.targetPos.x = pos.x;
    query.targetPos.y = pos.y;
    query.targetPos.z = pos.z;
    if (axis != 0) {
        query.targetPos.y += 1.0f;
    } else {
        query.targetPos.x += 1.0f;
    }
    if (mode == 0) {
        if (npc->unk_2ec == 0) {
            query.targetPos.x += work->f14 / 2.0f - 2.0f;
        } else {
            query.targetPos.z += work->f14 / 2.0f - 2.0f;
        }
    }

    query.dist = maxDist;
    if (npc->unk_2ec == 0) {
        Vec3 dir = {1.0f, 0.0f, 0.0f};
        query.targetDir.x = dir.x;
        query.targetDir.y = dir.y;
        query.targetDir.z = dir.z;
    } else {
        Vec3 dir = {0.0f, 0.0f, 1.0f};
        query.targetDir.x = dir.x;
        query.targetDir.y = dir.y;
        query.targetDir.z = dir.z;
    }
    query.userData = npc;

    hit1 = hitCheckVecFilter(&query, (void *)func_80218af8);
    if (hit1 != 0 && maxDist > query.dist) {
        hitFound = 1;
        *outQuery = query;
    }

    query.targetPos.x = pos.x;
    query.targetPos.y = pos.y;
    query.targetPos.z = pos.z;
    if (axis != 0) {
        query.targetPos.y += work->f18 / 2.0f;
    } else {
        query.targetPos.x += work->f18 / 2.0f;
    }
    if (mode == 0) {
        if (npc->unk_2ec == 0) {
            query.targetPos.x += work->f14 / 2.0f - 2.0f;
        } else {
            query.targetPos.z += work->f14 / 2.0f - 2.0f;
        }
    }

    query.dist = maxDist;
    if (npc->unk_2ec == 0) {
        Vec3 dir = {1.0f, 0.0f, 0.0f};
        query.targetDir.x = dir.x;
        query.targetDir.y = dir.y;
        query.targetDir.z = dir.z;
    } else {
        Vec3 dir = {0.0f, 0.0f, 1.0f};
        query.targetDir.x = dir.x;
        query.targetDir.y = dir.y;
        query.targetDir.z = dir.z;
    }

    hit2 = hitCheckVecFilter(&query, (void *)func_80218af8);
    if (hit2 != 0 && maxDist > query.dist) {
        hitFound = 1;
        *outQuery = query;
    }

    query.targetPos.x = pos.x;
    query.targetPos.y = pos.y;
    query.targetPos.z = pos.z;
    if (axis != 0) {
        query.targetPos.y += work->f18 - 1.0f;
    } else {
        query.targetPos.x += work->f18 - 1.0f;
    }
    if (mode == 0) {
        if (npc->unk_2ec == 0) {
            query.targetPos.x += work->f14 / 2.0f - 2.0f;
        } else {
            query.targetPos.z += work->f14 / 2.0f - 2.0f;
        }
    }

    query.dist = maxDist;
    if (npc->unk_2ec == 0) {
        Vec3 dir = {1.0f, 0.0f, 0.0f};
        query.targetDir.x = dir.x;
        query.targetDir.y = dir.y;
        query.targetDir.z = dir.z;
    } else {
        Vec3 dir = {0.0f, 0.0f, 1.0f};
        query.targetDir.x = dir.x;
        query.targetDir.y = dir.y;
        query.targetDir.z = dir.z;
    }

    hit3 = hitCheckVecFilter(&query, (void *)func_80218af8);
    if (hit3 != 0 && maxDist > query.dist) {
        hitFound = 1;
        *outQuery = query;
    }

    if (hitFound != 0) {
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
