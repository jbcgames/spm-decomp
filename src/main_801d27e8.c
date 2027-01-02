#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad000[0x2a0];
    Vec3 pos;
    u8 pad2ac[0x34];
    Vec3 homePos;
    s32 is3d;
    u8 pad2f0[0x220];
    s32 xMin;
    s32 xMax;
    s32 yMax;
    s32 yMin;
    s32 zMin;
    s32 zMax;
    f32 angleTheta;
    f32 anglePhi;
    f32 angleOut;
    f32 dir;
    u8 pad538[0x30];
    s32 state568;
} Npc801d27e8;

typedef struct {
    u8 pad000[0x14];
    s32 *pCurData;
    u8 pad018[0x150];
    Npc801d27e8 *ownerNPC;
} EvtEntry801d27e8;

extern "C" {
void *marioGetPtr(void);
s32 irand(s32 max);
f32 reviseAngle(f32 angle);
f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
void func_801e4540(Vec3 *pos, Vec3 *home, f32 *phi, f32 *theta);
f64 sin(f64 x);
f64 cos(f64 x);
void evtSetValue(EvtEntry801d27e8 *evt, s32 arg, s32 val);

s32 func_801d27e8(EvtEntry801d27e8 *evt);
}

static inline f32 sin_f(f32 x) { return (f32)sin(x); }
static inline f32 cos_f(f32 x) { return (f32)cos(x); }
s32 func_801d27e8(EvtEntry801d27e8 *evt) {
    s32 *args = evt->pCurData;
    Npc801d27e8 *npc = evt->ownerNPC;
    marioGetPtr();

    Vec3 delta;
    Vec3 home;
    f32 theta;
    f32 phi;
    f32 dist;
    f32 tmp;

    home.x = npc->homePos.x;
    home.y = npc->homePos.y;
    home.z = npc->homePos.z;

    f32 xMin = (f32)npc->xMin;
    f32 xMax = (f32)npc->xMax;
    f32 yMax = (f32)npc->yMax;
    f32 yMin = (f32)npc->yMin;
    f32 zMin = (f32)npc->zMin;
    f32 zMax = (f32)npc->zMax;

    s32 out;
    if (npc->pos.x < xMin) {
        out = 1;
    } else if (npc->pos.x > xMax) {
        out = 1;
    } else if (npc->pos.y > yMax) {
        out = 1;
    } else if (npc->pos.y < yMin) {
        out = 1;
    } else if (npc->pos.z < zMin) {
        out = 1;
    } else {
        out = (npc->pos.z > zMax);
    }

    if (npc->is3d == 0) {
        if (npc->state568 == 1 || npc->state568 == 2) {
            theta = (180.0f + npc->angleTheta) + (f32)(irand(10) - 5);
            npc->angleTheta = reviseAngle(theta);
            npc->dir *= -1.0f;
        } else if (out) {
            theta = angleABf(npc->pos.x, npc->pos.y, home.x, home.y);
            npc->angleTheta = reviseAngle(theta);
            npc->dir *= -1.0f;
        } else {
            theta = npc->angleTheta;
            theta = npc->angleTheta + npc->dir * (f32)(irand(50) + 40);
            theta = reviseAngle(theta);
            npc->angleTheta = theta;
        }
        tmp = 25.0f;
        delta.x = tmp * sin_f(0.0174532924f * theta);
        delta.y = tmp * -cos_f(0.0174532924f * theta);
        delta.z = 0.0f;
        npc->angleOut = npc->angleTheta;
    } else {
        if (npc->state568 == 1 || npc->state568 == 2) {
            theta = (180.0f + npc->angleTheta) + (f32)(irand(10) - 5);
            npc->angleTheta = reviseAngle(theta);
            phi = (180.0f + npc->anglePhi) + (f32)(irand(10) - 5);
            npc->anglePhi = reviseAngle(phi);
            npc->dir *= -1.0f;
        } else if (out) {
            func_801e4540(&npc->pos, &home, &phi, &theta);
            npc->angleTheta = theta;
            npc->anglePhi = phi;
        } else {
            theta = npc->angleTheta;
            theta = npc->angleTheta + npc->dir * (f32)(irand(50) + 40);
            theta = reviseAngle(theta);
            npc->angleTheta = theta;
            phi = npc->anglePhi;
            phi = npc->anglePhi + npc->dir * (f32)(irand(50) + 40);
            phi = reviseAngle(phi);
            npc->anglePhi = phi;
        }
        dist = 25.0f;
        tmp = (f32)sin(0.0174532924f * theta);
        f32 r1 = dist * (f32)sin(0.0174532924f * phi);
        delta.x = r1 * tmp;
        tmp = (f32)cos(0.0174532924f * theta);
        f32 r2 = dist * (f32)sin(0.0174532924f * phi);
        delta.y = r2 * -tmp;
        delta.z = dist * (f32)cos(0.0174532924f * phi);
        npc->angleOut = angleABf(0.0f, 0.0f, -delta.z, delta.y);
    }

    evtSetValue(evt, args[0], (s32)(npc->pos.x + delta.x));
    evtSetValue(evt, args[1], (s32)(npc->pos.y + delta.y));
    evtSetValue(evt, args[2], (s32)(npc->pos.z + delta.z));
    evtSetValue(evt, args[3], 0x1b1);
    return 2;
}
