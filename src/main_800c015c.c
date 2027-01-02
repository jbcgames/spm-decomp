#include <common.h>
#include <msl/math.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

extern const char * lbl_80409c90[][2];
extern const u8 lbl_80409cb0[];
extern const u8 lbl_805ae000[] __attribute__((section(".sdata")));

extern s32 func_8005fc64(const char *, const char *);
extern void func_8005f82c(s32, Mtx34, f32);

typedef struct {
    /* 0x00 */ u16 active;
    /* 0x02 */ s16 frame;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ f32 radius;
    /* 0x14 */ f32 velY;
    /* 0x18 */ f32 accelY;
    /* 0x1C */ f32 scale;
    /* 0x20 */ u8 unk_20[0x30];
} EffPart800c015c;

typedef struct {
    /* 0x000 */ s32 handles[4];
    /* 0x010 */ s16 type;
    /* 0x012 */ s16 spawnTimer;
    /* 0x014 */ s16 spawnedCount;
    /* 0x016 */ s16 maxFrame;
    /* 0x018 */ s16 animFrame;
    /* 0x01A */ u8 pad_1a[2];
    /* 0x01C */ Mtx34 baseMtx;
    /* 0x04C */ EffPart800c015c parts[30];
    /* 0x9AC */ u8 unk_9ac[0x1C];
    /* 0x9C8 */ u32 scissorX;
    /* 0x9CC */ u32 scissorY;
    /* 0x9D0 */ u32 scissorW;
    /* 0x9D4 */ u32 scissorH;
} EffWork800c015c;

EffEntry * func_800c015c(s32 type);
void func_800c02e8(EffEntry * entry);
void func_800c02f4(EffEntry * entry, u32 x, u32 y, u32 w, u32 h);
void func_800c030c(EffEntry * entry);
void func_800c0878(s32 cameraId, void * param);

EffEntry * func_800c015c(s32 type) {
    EffEntry * entry = effEntry();
    *(const char **)entry->unknown_0x14 = "pansy_kirakira";
    EffWork800c015c * wp = (EffWork800c015c *)__memAlloc(4, sizeof(EffWork800c015c));
    entry->userWork = wp;
    entry->mainFunc = func_800c030c;
    entry->flags |= 2;

    wp->type = (s16)type;
    wp->handles[0] = func_8005fc64(lbl_80409c90[type][0], lbl_80409c90[type][1]);
    if (type == 3) {
        wp->handles[1] = func_8005fc64(lbl_80409c90[type][0], "D2");
        wp->handles[2] = func_8005fc64(lbl_80409c90[type][0], "D3");
        wp->handles[3] = func_8005fc64(lbl_80409c90[type][0], "D4");
    }

    wp->animFrame = (s16)lbl_805ae000[type];
    wp->maxFrame = 30;
    for (s32 i = 0; i < 30; i++) {
        wp->parts[i].active = 0;
    }
    wp->spawnTimer = 0;
    wp->spawnedCount = 0;
    ((void (*)(void *))func_80063198)(wp->unk_9ac);
    ((void (*)(void *))func_800631ac)(wp->unk_9ac);
    wp->scissorX = 0;
    wp->scissorY = 0;
    wp->scissorW = 608;
    wp->scissorH = 480;
    return entry;
}

void func_800c02e8(EffEntry * entry) {
    EffWork800c015c * wp = (EffWork800c015c *)entry->userWork;
    ((void (*)(void *))func_800631ac)(wp->unk_9ac);
}

void func_800c02f4(EffEntry * entry, u32 x, u32 y, u32 w, u32 h) {
    EffWork800c015c * wp = (EffWork800c015c *)entry->userWork;
    wp->scissorX = x;
    wp->scissorY = y;
    wp->scissorW = w;
    wp->scissorH = h;
}

void func_800c030c(EffEntry * entry) {
    EffWork800c015c * wp = (EffWork800c015c *)entry->userWork;
    s32 activeCount = 0;
    s32 i;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    ((void (*)(void *, s32, Mtx34, s32, s32, f32, f32, f32, f32, f32, f32))func_800623f8)(wp->unk_9ac, 0, wp->baseMtx, 0, 0, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    wp->spawnTimer--;
    if (wp->spawnedCount < 30 && wp->spawnTimer <= 0) {
        s32 found = 0;
        for (i = 0; i < 30; i++) {
            if (wp->parts[i].active == 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            f32 px, py, pz, sx, sy, sp1c, sp18;
            ((s32 (*)(void *, s32, f32 *, f32 *, f32 *, s32, f32 *, f32 *, s32, f32 *, f32 *, f32, f32))func_80061eb8)(wp->unk_9ac, 0, &px, &py, &pz, 0, &sx, &sy, 0, &sp1c, &sp18, 0.0f, 0.0f);
            f32 width = 20.0f * sx + 40.0f;
            f32 height = 39.0f * sy;
            if (wp->type == 2) {
                width *= 2.0f;
                height *= 1.5f;
            }
            s32 idx = wp->spawnedCount;
            f32 angleBase = 12.413793563842773f * (f32)idx;
            f32 rndAngle = (f32)irand(359);
            f32 angle2 = 10.0f * angleBase - 90.0f;
            f32 angle1 = angleBase + rndAngle;
            f32 s1 = (f32)sin(0.017453292f * angle1);
            (void)cos(0.017453292f * angle1);
            f32 s2 = (f32)sin(0.017453292f * angle2);

            wp->parts[idx].active = 1;
            wp->parts[idx].frame = 0;
            wp->parts[idx].pos.x = 0.0f;
            wp->parts[idx].pos.y = (height / 29.0f) * ((f32)idx - 1.0f);
            wp->parts[idx].pos.z = 0.0f;
            f32 rad = 0.4f * width - 0.1f * width * s2;
            wp->parts[idx].velY = 0.03f * (f32)(-irand(9));
            wp->parts[idx].radius = s1 * rad;
            wp->parts[idx].accelY = 0.04f * (f32)irand(9) + 0.01f;
            wp->parts[idx].scale = 1.0f;
            wp->spawnTimer = 0;
            wp->spawnedCount++;
        }
    }

    for (i = 0; i < 30; i++) {
        if (wp->parts[i].active != 0) {
            s32 frame = wp->parts[i].frame;
            if (frame > wp->maxFrame) {
                wp->parts[i].active = 0;
            } else {
                if (frame < 14) {
                    wp->parts[i].scale = 0.01f * (f32)lbl_80409cb0[frame];
                } else {
                    wp->parts[i].scale += 0.1f * (0.1f - wp->parts[i].scale);
                    wp->parts[i].velY += wp->parts[i].accelY;
                    wp->parts[i].pos.y += wp->parts[i].velY;
                }
                s32 deg = frame * 12;
                wp->parts[i].pos.x = wp->parts[i].radius * (f32)sin(0.017453292f * (f32)deg);
                wp->parts[i].pos.z = wp->parts[i].radius * (f32)cos(0.017453292f * (f32)deg);
                activeCount++;
                wp->parts[i].velY *= 0.96f;
                wp->parts[i].frame++;
            }
        }
    }

    if (activeCount == 0 && wp->spawnedCount >= 30) {
        effDelete(entry);
        return;
    }

    Vec3 pos2;
    Vec3 pos;
    pos.x = wp->baseMtx[0][3];
    pos.y = wp->baseMtx[1][3];
    pos.z = wp->baseMtx[2][3];
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;
    dispEntry(5, 13, ((f32 (*)(Vec3 *))dispCalcZ)(&pos2), func_800c0878, entry);
}

void func_800c0878(s32 cameraId, void * param) {
    (void)cameraId;
    EffEntry * entry = (EffEntry *)param;
    EffWork800c015c * wp = (EffWork800c015c *)entry->userWork;
    Mtx34 tmpMtx;
    Mtx34 partMtx;
    u32 oldX = 0;
    u32 oldY = 0;
    u32 oldW = 608;
    u32 oldH = 480;
    s32 i;
    s32 handle;
    s32 scissorChanged = 0;
    handle = wp->handles[0];

    if (wp->scissorX != 0 || wp->scissorY != 0 || wp->scissorW != 608 || wp->scissorH != 480) {
        scissorChanged = 1;
        ((void (*)(u32 *, u32 *, u32 *, u32 *))GXGetScissor)(&oldX, &oldY, &oldW, &oldH);
        ((void (*)(u32, u32, u32, u32))GXSetScissor)(wp->scissorX, wp->scissorY, wp->scissorW, wp->scissorH);
    }

    for (i = 0; i < 30; i++) {
        if (wp->parts[i].active != 0) {
            PSMTXTrans(tmpMtx, wp->parts[i].pos.x, wp->parts[i].pos.y, wp->parts[i].pos.z);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(wp->baseMtx, tmpMtx, partMtx);
            ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmpMtx, wp->parts[i].scale, wp->parts[i].scale, wp->parts[i].scale);
            ((void (*)(Mtx34, Mtx34, Mtx34))PSMTXConcat)(partMtx, tmpMtx, partMtx);
            if (wp->type == 3) {
                handle = wp->handles[i & 3];
            }
            func_8005f82c(handle, partMtx, (f32)wp->animFrame);
        }
    }

    if (scissorChanged) {
        ((void (*)(u32, u32, u32, u32))GXSetScissor)(oldX, oldY, oldW, oldH);
    }
}

}
