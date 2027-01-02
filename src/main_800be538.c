#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 active;
    u8 life;
    u8 pad02[0x2];
    f32 x;
    f32 y;
    f32 z;
    f32 rot;
    f32 vx;
    f32 vy;
    f32 vz;
} EffPart800be538;

typedef struct {
    s32 type;
    s32 frame;
    s32 duration;
    Vec3 pos;
    f32 rotY;
    f32 scale;
    u8 stop;
    u8 pad21[0x3];
    Vec3 dir;
    Vec3 side;
    void *anim0;
    s32 maxLife0;
    s32 timer0;
    s32 count0;
    EffPart800be538 p0[32];
    void *anim1;
    s32 maxLife1;
    s32 timer1;
    s32 count1;
    EffPart800be538 p1[16];
    void *anim2;
    s32 maxLife2;
    s32 timer2;
    s32 count2;
    EffPart800be538 p2[16];
} EffWork800be538;

typedef struct EffEntry800be538 EffEntry800be538;
struct EffEntry800be538 {
    u16 flags;
    u8 pad02[0xa];
    EffWork800be538 *work;
    void (*mainFunc)(EffEntry800be538 *entry);
    const char *name;
};

extern "C" {
EffEntry800be538 *effEntry(void);
void *__memAlloc(s32 heap, u32 size);
void *func_8005fc64(const char *arc, const char *name);
s32 func_8005fe84(void *anim);

void func_800be490(EffEntry800be538 *entry, f32 rotY);
typedef f32 Mtx[3][4];
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void func_8005f82c(void *anim, Mtx mtx, f32 frame);
typedef struct { u8 pad00[0x180]; f32 rotY; } CamEntry800bec70;
CamEntry800bec70 *camGetPtr(s32 camId);
f32 frand(f32 max);
s32 irand(s32 max);
f64 sin(f64 x);
f64 cos(f64 x);
void effDelete(EffEntry800be538 *entry);
f32 dispCalcZ(Vec3 *pos);
void func_800bec70(s32 camId, void *param);
void dispEntry(s32 camId, s32 renderMode, void (*cb)(s32, void *), void *param, f32 order);


void func_800be538(EffEntry800be538 *entry);
}

static inline f32 sinf_deg(f32 deg) {
    return (f32)sin(0.017453292f * deg);
}

static inline f32 cosf_deg(f32 deg) {
    return (f32)cos(0.017453292f * deg);
}

extern "C" EffEntry800be538 *func_800be234(s32 type, f32 x, f32 y, f32 z, f32 scale);
EffEntry800be538 *func_800be234(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    EffEntry800be538 *entry = effEntry();
    entry->name = "shinigami_cannon_sub";
    EffWork800be538 *work = (EffWork800be538 *)__memAlloc(4, sizeof(EffWork800be538));
    entry->work = work;
    entry->mainFunc = func_800be538;
    entry->flags |= 2;

    work->pos.x = x;
    work->pos.y = y;
    work->pos.z = z;
    work->rotY = 0.0f;
    work->type = type;
    work->scale = scale;
    work->duration = 3;
    work->frame = 0;
    work->stop = 0;

    func_800be490(entry, 0.0f);

    work->count0 = 32;
    work->count1 = 16;
    work->count2 = 16;
    for (s32 i = 0; i < work->count0; i++) {
        work->p0[i].active = 0;
    }
    for (s32 i = 0; i < work->count1; i++) {
        work->p1[i].active = 0;
    }
    for (s32 i = 0; i < work->count2; i++) {
        work->p2[i].active = 0;
    }

    work->anim0 = func_8005fc64("sinigami_breath", "A");
    work->anim1 = func_8005fc64("sinigami_breath", "B");
    work->anim2 = func_8005fc64("sinigami_breath", "C");
    work->maxLife0 = func_8005fe84(work->anim0);
    work->maxLife1 = func_8005fe84(work->anim1);
    work->maxLife2 = func_8005fe84(work->anim2);
    work->timer0 = 0;
    work->timer1 = 0;
    work->timer2 = 0;

    return entry;
}

void func_800be490(EffEntry800be538 *entry, f32 rotY) {
    EffWork800be538 *work = entry->work;
    f32 rad = 3.1415927f * (rotY / 180.0f);
    work->dir.x = -(f32)cos(rad);
    work->dir.z = (f32)sin(rad);
    work->side.x = -(f32)sin(rad);
    work->side.z = (f32)cos(rad);
    work->rotY = rotY;
}

void func_800be538(EffEntry800be538 *entry) {
    EffWork800be538 *work = entry->work;
    s32 activeCount = 0;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        work->stop = 1;
    }

    if (work->duration < 1000 && work->frame > work->duration) {
        work->stop = 1;
    }

    if (!work->stop) {
        work->timer0--;
        if (work->timer0 <= 0) {
            s32 found = 0;
            s32 i;
            for (i = 0; i < work->count0; i++) {
                if (!work->p0[i].active) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                f32 fwd = 6.4f - frand(3.0f);
                f32 side = frand(3.0f) - 1.5f;
                f32 vy = frand(4.0f) - 2.0f;
                f32 y = frand(10.0f) - 5.0f;
                work->p0[i].active = 1;
                work->p0[i].vx = fwd * work->dir.x + side * work->side.x;
                work->p0[i].vy = vy;
                work->p0[i].vz = fwd * work->dir.z + side * work->side.z;
                work->p0[i].rot = (f32)irand(360);
                work->p0[i].x = 8.0f * work->p0[i].vx;
                work->p0[i].y = y;
                work->p0[i].z = 8.0f * work->p0[i].vz;
                work->p0[i].life = 0;
                work->timer0 = 0;
            }
        }

        work->timer1--;
        if (work->timer1 <= 0) {
            s32 found = 0;
            s32 i;
            for (i = 0; i < work->count1; i++) {
                if (!work->p1[i].active) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                f32 ang = (270.0f + (f32)irand(60)) - 30.0f;
                f32 spd = 0.2f * (f32)(irand(30) + 30);
                f32 fwd = spd * -sinf_deg(ang);
                f32 vy = spd * cosf_deg(ang);
                f32 side = frand(6.0f) - 3.0f;
                work->p1[i].active = 1;
                work->p1[i].vx = fwd * work->dir.x + side * work->side.x;
                work->p1[i].vy = vy;
                work->p1[i].vz = fwd * work->dir.z + side * work->side.z;
                work->p1[i].rot = (f32)irand(360);
                work->p1[i].x = 6.0f * work->p1[i].vx;
                work->p1[i].y = 0.0f;
                work->p1[i].z = 6.0f * work->p1[i].vz;
                work->p1[i].life = 0;
                work->timer1 = 0;
            }
        }

        work->timer2--;
        if (work->timer2 <= 0) {
            s32 found = 0;
            s32 i;
            for (i = 0; i < work->count2; i++) {
                if (!work->p2[i].active) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                f32 ang = (270.0f + (f32)irand(60)) - 30.0f;
                f32 spd = 0.2f * (f32)(irand(30) + 30);
                f32 fwd = spd * -sinf_deg(ang);
                f32 vy = spd * cosf_deg(ang);
                f32 side = frand(6.0f) - 3.0f;
                work->p2[i].active = 1;
                work->p2[i].vx = fwd * work->dir.x + side * work->side.x;
                work->p2[i].vy = vy;
                work->p2[i].vz = fwd * work->dir.z + side * work->side.z;
                work->p2[i].rot = (f32)irand(360);
                work->p2[i].x = 6.0f * work->p2[i].vx;
                work->p2[i].y = 0.0f;
                work->p2[i].z = 6.0f * work->p2[i].vz;
                work->p2[i].life = 0;
                work->timer2 = 0;
            }
        }
    }

    for (s32 i = 0; i < work->count0; i++) {
        if (work->p0[i].active) {
            if (work->p0[i].life > work->maxLife0) {
                work->p0[i].active = 0;
            } else {
                activeCount++;
                work->p0[i].vx *= 0.975f;
                work->p0[i].vy *= 0.975f;
                work->p0[i].vz *= 0.975f;
                work->p0[i].x += work->p0[i].vx;
                work->p0[i].y += work->p0[i].vy;
                work->p0[i].z += work->p0[i].vz;
                work->p0[i].life++;
            }
        }
    }

    for (s32 i = 0; i < work->count1; i++) {
        if (work->p1[i].active) {
            if (work->p1[i].life > work->maxLife1) {
                work->p1[i].active = 0;
            } else {
                activeCount++;
                work->p1[i].vx *= 0.9f;
                work->p1[i].vy *= 0.9f;
                work->p1[i].vz *= 0.9f;
                work->p1[i].x += work->p1[i].vx;
                work->p1[i].y += work->p1[i].vy;
                work->p1[i].z += work->p1[i].vz;
                work->p1[i].life++;
            }
        }
    }

    for (s32 i = 0; i < work->count2; i++) {
        if (work->p2[i].active) {
            if (work->p2[i].life > work->maxLife2) {
                work->p2[i].active = 0;
            } else {
                activeCount++;
                work->p2[i].vx *= 0.9f;
                work->p2[i].vy *= 0.9f;
                work->p2[i].vz *= 0.9f;
                work->p2[i].vy += 0.01f;
                work->p2[i].x += work->p2[i].vx;
                work->p2[i].y += work->p2[i].vy;
                work->p2[i].z += work->p2[i].vz;
                work->p2[i].life++;
            }
        }
    }

    if (work->stop && activeCount == 0) {
        effDelete(entry);
    } else {
        work->frame++;
        Vec3 pos2;
        Vec3 pos;
        pos.x = work->pos.x;
        pos.y = work->pos.y;
        pos.z = work->pos.z;
        pos2.x = pos.x;
        pos2.y = pos.y;
        pos2.z = pos.z;
        dispEntry(5, 13, func_800bec70, entry, dispCalcZ(&pos2));
    }
}

void func_800bec70(s32 camId, void *param) {
    EffEntry800be538 *entry = (EffEntry800be538 *)param;
    EffWork800be538 *work = entry->work;
    Mtx mtxBase;
    Mtx mtxTmp;
    Mtx mtxCur;
    Mtx mtxCam;
    CamEntry800bec70 *cam = camGetPtr(camId);

    PSMTXRotRad(mtxCam, 'y', 0.017453292f * -cam->rotY);
    PSMTXTrans(mtxBase, work->pos.x, work->pos.y, work->pos.z);
    PSMTXScale(mtxTmp, work->scale, work->scale, work->scale);
    PSMTXConcat(mtxBase, mtxTmp, mtxBase);

    for (s32 i = 0; i < work->count0; i++) {
        if (work->p0[i].active) {
            PSMTXTrans(mtxTmp, work->p0[i].x, work->p0[i].y, work->p0[i].z);
            PSMTXConcat(mtxBase, mtxTmp, mtxCur);
            PSMTXConcat(mtxCur, mtxCam, mtxCur);
            PSMTXRotRad(mtxTmp, 'z', 0.017453292f * work->p0[i].rot);
            PSMTXConcat(mtxCur, mtxTmp, mtxCur);
            func_8005f82c(work->anim0, mtxCur, (f32)(work->p0[i].life - 1));
        }
    }

    for (s32 i = 0; i < work->count1; i++) {
        if (work->p1[i].active) {
            PSMTXTrans(mtxTmp, work->p1[i].x, work->p1[i].y, work->p1[i].z);
            PSMTXConcat(mtxBase, mtxTmp, mtxCur);
            PSMTXConcat(mtxCur, mtxCam, mtxCur);
            PSMTXRotRad(mtxTmp, 'z', 0.017453292f * work->p1[i].rot);
            PSMTXConcat(mtxCur, mtxTmp, mtxCur);
            func_8005f82c(work->anim1, mtxCur, (f32)(work->p1[i].life - 1));
        }
    }

    for (s32 i = 0; i < work->count2; i++) {
        if (work->p2[i].active) {
            PSMTXTrans(mtxTmp, work->p2[i].x, work->p2[i].y, work->p2[i].z);
            PSMTXConcat(mtxBase, mtxTmp, mtxCur);
            PSMTXConcat(mtxCur, mtxCam, mtxCur);
            PSMTXRotRad(mtxTmp, 'z', 0.017453292f * work->p2[i].rot);
            PSMTXConcat(mtxCur, mtxTmp, mtxCur);
            func_8005f82c(work->anim2, mtxCur, (f32)(work->p2[i].life - 1));
        }
    }
}
