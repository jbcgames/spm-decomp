#include <common.h>
#include <msl/math.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

extern s32 func_8005fc64(const char *, const char *);
extern s32 func_8005fe84(s32);
extern void func_8005f82c(s32, Mtx34, f32);

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 frame;
    /* 0x02 */ u8 pad_02[2];
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 rotZ;
    /* 0x14 */ Vec3 vel;
} EffPart800b9358;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 timer;
    /* 0x08 */ Vec3 pos;
    /* 0x14 */ f32 rotY;
    /* 0x18 */ f32 scale;
    /* 0x1C */ u8 softDeleted;
    /* 0x1D */ u8 pad_1d[3];
    /* 0x20 */ f32 dirX;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 dirZ;
    /* 0x2C */ f32 sideX;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 sideZ;
    /* 0x38 */ s32 handle;
    /* 0x3C */ s32 maxFrame;
    /* 0x40 */ s32 spawnTimer;
    /* 0x44 */ s32 partCount;
    /* 0x48 */ EffPart800b9358 parts[16];
} EffWork800b9358;

EffEntry * func_800b9358(s32 type, f32 x, f32 y, f32 z, f32 scale);
void func_800b9508(EffEntry * entry, f32 angle);
void func_800b95b0(EffEntry * entry);
void func_800b9888(s32 cameraId, void * param);

EffEntry * func_800b9358(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "pakflwr_poison";
    EffWork800b9358 * wp = (EffWork800b9358 *)__memAlloc(4, sizeof(EffWork800b9358));
    entry->userWork = wp;
    entry->mainFunc = func_800b95b0;
    entry->flags |= 2;

    wp->pos.x = x;
    wp->pos.y = y;
    wp->pos.z = z;
    wp->rotY = 0.0f;
    wp->type = type;
    wp->scale = scale;
    wp->timer = 0;
    wp->softDeleted = 0;
    func_800b9508(entry, 0.0f);

    wp->partCount = 16;
    for (s32 i = 0; i < wp->partCount; i++) {
        wp->parts[i].active = 0;
    }

    wp->handle = func_8005fc64("pakflwr_poison", "A");
    wp->maxFrame = func_8005fe84(wp->handle);
    wp->spawnTimer = 0;
    return entry;
}

void func_800b9508(EffEntry * entry, f32 angle) {
    EffWork800b9358 * wp = (EffWork800b9358 *)entry->userWork;
    f32 rad = 3.1415927f * (angle / 180.0f);
    wp->dirX = -(f32)cos(rad);
    wp->dirZ = (f32)sin(rad);
    wp->sideX = -(f32)sin(rad);
    wp->sideZ = (f32)cos(rad);
    wp->rotY = angle;
}

void func_800b95b0(EffEntry * entry) {
    EffWork800b9358 * wp = (EffWork800b9358 *)entry->userWork;
    s32 activeCount = 0;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        wp->softDeleted = 1;
    }

    if (!wp->softDeleted) {
        wp->spawnTimer--;
        if (wp->spawnTimer <= 0) {
            s32 found = 0;
            s32 idx;
            for (idx = 0; idx < wp->partCount; idx++) {
                if (wp->parts[idx].active == 0) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                f32 vx = frand(1.2f) - 0.6f;
                f32 vy = frand(1.2f) - 0.6f;
                f32 vz = frand(1.2f) - 0.6f;
                wp->parts[idx].active = 1;
                wp->parts[idx].vel.x = vx * wp->dirX + vz * wp->sideX;
                wp->parts[idx].vel.y = vy;
                wp->parts[idx].vel.z = vx * wp->dirZ + vz * wp->sideZ;
                wp->parts[idx].rotZ = (f32)irand(360);
                wp->parts[idx].pos.x = 10.0f * (wp->dirX + wp->dirX);
                wp->parts[idx].pos.y = 0.0f;
                wp->parts[idx].pos.z = 10.0f * (wp->dirZ + wp->dirZ);
                wp->parts[idx].frame = 0;
                wp->spawnTimer = irand(3) + 2;
            }
        }
    }

    for (s32 i = 0; i < wp->partCount; i++) {
        if (wp->parts[i].active != 0) {
            if (wp->parts[i].frame > wp->maxFrame) {
                wp->parts[i].active = 0;
            } else {
                activeCount++;
                wp->parts[i].vel.x *= 0.975f;
                wp->parts[i].vel.y *= 0.975f;
                wp->parts[i].vel.z *= 0.975f;
                wp->parts[i].pos.x += wp->parts[i].vel.x;
                wp->parts[i].pos.y += wp->parts[i].vel.y;
                wp->parts[i].pos.z += wp->parts[i].vel.z;
                wp->parts[i].frame++;
            }
        }
    }

    if (wp->softDeleted != 0 && activeCount == 0) {
        effDelete(entry);
        return;
    }

    wp->timer++;
    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->pos.x;
    pos.y = wp->pos.y;
    pos.z = wp->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800b9888, entry);
}

void func_800b9888(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffWork800b9358 * wp = (EffWork800b9358 *)entry->userWork;
    Mtx34 baseMtx;
    Mtx34 tmpMtx;
    Mtx34 partMtx;
    Mtx34 rotMtx;

    ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(rotMtx, 'y', 0.017453292f * wp->rotY);
    PSMTXTrans(baseMtx, wp->pos.x, wp->pos.y, wp->pos.z);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmpMtx, wp->scale, wp->scale, wp->scale);
    ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, tmpMtx, baseMtx);

    for (s32 i = 0; i < wp->partCount; i++) {
        if (wp->parts[i].active != 0) {
            PSMTXTrans(tmpMtx, wp->parts[i].pos.x, wp->parts[i].pos.y, wp->parts[i].pos.z);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(baseMtx, tmpMtx, partMtx);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(partMtx, rotMtx, partMtx);
            ((void (*)(Mtx34, u8, f32))PSMTXRotRad)(tmpMtx, 'z', 0.017453292f * wp->parts[i].rotZ);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(partMtx, tmpMtx, partMtx);
            func_8005f82c(wp->handle, partMtx, (f32)(wp->parts[i].frame - 1));
        }
    }
}

}
