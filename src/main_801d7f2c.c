#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x3c];
    Vec3 v3c;
} NpcPart801d7f2c;

typedef struct {
    u8 pad000[0x8];
    u32 flag08;
    u8 pad00c[0xd8];
    f32 scaleX;
    f32 scaleY;
    u8 pad0ec[0x13];
    u8 alpha;
    u8 pad100[0x1ec];
    s32 is3d;
    u8 pad2f0[0x8];
    s32 i2f8;
    u8 pad2fc[0xbc];
    f32 speed;
    u8 pad3bc[0x34];
    Vec3 vel;
    u8 pad3fc[0x48];
    f32 dt;
    u8 pad448[0x4];
    f32 f44c;
    u8 pad450[0xc];
    f32 f45c;
    u8 pad460[0x34];
    f32 f494;
    u8 pad498[0x7c];
    s32 state;
    f32 f518;
    f32 f51c;
    f32 f520;
    f32 f524;
    f32 f528;
} Npc801d7f2c;

typedef struct {
    u8 pad000[0x98];
    s32 lw0;
    u8 pad09c[0x24];
    f32 lf0;
    f32 lf1;
    f32 lf2;
    u8 pad0cc[0x9c];
    Npc801d7f2c *ownerNPC;
} EvtEntry801d7f2c;

extern "C" {
NpcPart801d7f2c *npcGetPartById(Npc801d7f2c *npc, s32 id);
f32 intplGetValue(s32 mode, s32 step, s32 maxStep, f32 start, f32 end);
f32 PSVECDistance(const Vec3 *a, const Vec3 *b);
f32 reviseAngle(f32 angle);
f64 sin(f64 x);
f64 cos(f64 x);

s32 func_801d7f2c(EvtEntry801d7f2c *evt);
}

static inline f32 sin_f(f32 x) {
    return (f32)sin(x);
}

static inline f32 cos_f(f32 x) {
    return (f32)cos(x);
}

s32 func_801d7f2c(EvtEntry801d7f2c *evt) {
    Npc801d7f2c *npc = evt->ownerNPC;
    NpcPart801d7f2c *part = npcGetPartById(npc, 1);

    if (evt->lw0 == 0) {
        npc->f45c = 0.5f;
        npc->f44c = 0.0f;
        npc->speed = npc->f520;
        evt->lf0 = 0.0f;
        evt->lf1 = 0.0f;
        evt->lf2 = 0.0f;
        evt->lw0 = 1;
    }

    if (npc->state == 0) {
        npc->scaleX = npc->scaleY = intplGetValue(0, (s32)(1000.0f * npc->f44c), (s32)(1000.0f * npc->f45c), 0.2f, 1.0f);
        part->v3c.x = npc->f524 * npc->scaleX;
        part->v3c.y = npc->f528 * npc->scaleY;

        if (npc->is3d == 0) {
            npc->f494 = 0.0f;
            npc->vel.x = npc->speed * npc->dt * sin_f(0.0174532924f * npc->f518);
            npc->vel.y = npc->speed * npc->dt * -cos_f(0.0174532924f * npc->f518);
            npc->vel.z = 0.0f;
        } else {
            npc->f494 = 0.0f;
            npc->vel.x = npc->speed * npc->dt * sin_f(0.0174532924f * npc->f518) * sin_f(0.0174532924f * npc->f51c);
            npc->vel.y = npc->speed * npc->dt * sin_f(0.0174532924f * npc->f518) * -cos_f(0.0174532924f * npc->f51c);
            npc->vel.z = npc->speed * npc->dt * cos_f(0.0174532924f * npc->f518);
        }

        evt->lf0 += npc->vel.x;
        evt->lf1 += npc->vel.y;
        evt->lf2 += npc->vel.z;
    }

    s32 fade;
    s32 kill;
    s32 step;
    s32 maxStep;
    switch (npc->state) {
        case 0: {
            Vec3 zero;
            Vec3 pos;
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            pos.x = evt->lf0;
            pos.y = evt->lf1;
            pos.z = evt->lf2;
            f32 d = PSVECDistance(&zero, &pos);
            fade = (d >= 400.0f);
            kill = (d >= 450.0f);
            maxStep = 50;
            step = (s32)(d - 400.0f);
            if (step >= 50) {
                step = 50;
            }
            break;
        }
        case 1:
            npc->f45c = 0.5f;
            npc->f44c = 0.0f;
            npc->state++;
        case 2:
            fade = 1;
            step = (s32)(1000.0f * npc->f44c);
            maxStep = (s32)(1000.0f * npc->f45c);
            if (npc->f44c >= npc->f45c) {
                kill = 1;
            } else {
                kill = 0;
            }
            break;
        case 10:
            fade = 0;
            kill = 0;
            evt->lf0 = 0.0f;
            evt->lf1 = 0.0f;
            evt->lf2 = 0.0f;
            npc->f518 = reviseAngle(180.0f + npc->f518);
            npc->state = 0;
            npc->i2f8 = 12;
            break;
    }

    if (fade != 0) {
        npc->alpha = (u8)intplGetValue(0, step, maxStep, 255.0f, 0.0f);
    }
    if (kill != 0) {
        npc->flag08 |= 0x80000000;
    }
    return 2;
}
