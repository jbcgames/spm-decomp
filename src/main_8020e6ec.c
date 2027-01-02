#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x5c];
    Vec3 pos;
} MarioWork8020e6ec;

typedef struct {
    u8 pad000[0x158];
    s32 is3d;
} Cam8020e6ec;

typedef struct {
    u8 pad000[0xb8];
    f32 rotY;
    u8 pad0bc[0x1e4];
    Vec3 pos;
    u8 pad2ac[0x144];
    Vec3 vel;
    u8 pad3fc[0xc];
    s32 field_0x408;
    u8 pad40c[0x38];
    f32 deltaTime;
    u8 pad448[0xc0];
    s32 dir;
    u8 pad50c[0x4];
    s32 parentId;
    s32 field_0x514;
} Npc8020e6ec;

typedef struct {
    u8 pad00[0xd];
    s8 state;
    u8 pad0e[0x66];
    f32 timer;
    f32 rotSpeed;
    u8 pad7c[0xec];
    Npc8020e6ec *ownerNpc;
} EvtEntry8020e6ec;

extern "C" {
MarioWork8020e6ec *marioGetPtr(void);
Npc8020e6ec *npcIdToPtr(s32 id);
s32 marioCheck3d(void);
void spsndSFXOn_3D(const char *name, Vec3 *pos);
f32 reviseAngle(f32 angle);
f64 cos(f64 x);
f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
void *npcGetPartById(Npc8020e6ec *npc, s32 id);
void *func_801c2480(Npc8020e6ec *npc, s32 is3d);
void func_801b4fcc(void *part, Vec3 *out);
void PSVECSubtract(const Vec3 *a, const Vec3 *b, Vec3 *ab);
f32 PSVecMag(const Vec3 *v);
Cam8020e6ec *camGetPtr(s32 id);

s32 func_8020e6ec(EvtEntry8020e6ec *evt, bool isFirstCall);
}

static inline f32 cos_deg(f32 deg) {
    return (f32)cos(0.01745329238474369f * reviseAngle(deg));
}

s32 func_8020e6ec(EvtEntry8020e6ec *evt, bool isFirstCall) {
    Npc8020e6ec *npc = evt->ownerNpc;
    MarioWork8020e6ec *mario = marioGetPtr();
    if (isFirstCall) {
        evt->state = 10;
    }

    Npc8020e6ec *parent = npcIdToPtr(npc->parentId);
    s32 is3D = 1;
    if (!marioCheck3d()) {
        is3D = 0;
    }

    switch (evt->state) {
        case 10:
            evt->timer = 0.0f;
            evt->rotSpeed = 1440.0f;
            evt->state = 11;
            // fallthrough
        case 11: {
            f32 prevT = evt->timer;
            evt->timer += npc->deltaTime;
            if (evt->timer >= 1.2f && prevT < 1.2f && evt->timer < 2.8f) {
                spsndSFXOn_3D(("xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\0SFX_BS_SLRB_H_CUTTER_RETURN1" + 201), &npc->pos);
            }

            f32 vx;
            if (evt->timer < 1.2f) {
                vx = 375.0f * ((f32)npc->dir * npc->deltaTime) * cos_deg(90.0f * evt->timer / 1.2f);
            } else if (evt->timer < 2.8f) {
                vx = 300.0f * ((f32)npc->dir * npc->deltaTime) * cos_deg(90.0f + 90.0f * (evt->timer - 1.2f) / 1.6f);
            } else {
                vx = -1.0f * (300.0f * ((f32)npc->dir * npc->deltaTime));
            }

            f32 vy;
            if (evt->timer < 1.4f) {
                vy = (-150.0f * npc->deltaTime) * cos_deg(360.0f * evt->timer / 2.8f);
            } else if (evt->timer < 2.8f) {
                vy = (0.75f * (-150.0f * npc->deltaTime)) * cos_deg(360.0f * evt->timer / 2.8f);
            } else {
                vy = 0.75f * (-150.0f * npc->deltaTime);
            }

            f32 vz;
            if (evt->timer < 1.4f) {
                vz = (150.0f * npc->deltaTime) * cos_deg(360.0f * evt->timer / 2.8f);
            } else if (evt->timer < 2.8f) {
                vz = (0.75f * (150.0f * npc->deltaTime)) * cos_deg(360.0f * evt->timer / 2.8f);
            } else {
                vz = 0.75f * (150.0f * npc->deltaTime);
            }

            f32 rotStep = npc->deltaTime * evt->rotSpeed;
            if (evt->rotSpeed > 540.0f) {
                evt->rotSpeed -= 720.0f * npc->deltaTime;
                if (evt->rotSpeed < 540.0f) {
                    evt->rotSpeed = 540.0f;
                }
            }

            npc->vel.x += vx;
            npc->vel.y += vy;
            npc->vel.z += vz;
            npc->rotY += 0.5f * rotStep;
            npc->field_0x514 = (s32)reviseAngle(angleABf(0.0f, 0.0f, vx, vz));
            break;
        }
        default:
            return 2;
    }

    if (npc->field_0x408 != 0) {
        return 2;
    }

    if (evt->timer > 0.5f) {
        if (parent != NULL) {
            Vec3 p2;
            Vec3 p1;
            Vec3 diff;
            func_801b4fcc(npcGetPartById(parent, 3), &p1);
            func_801b4fcc(func_801c2480(npc, is3D), &p2);
            PSVECSubtract(&p2, &p1, &diff);
            if (PSVecMag(&diff) < 50.0f) {
                spsndSFXOn_3D("SFX_BS_SLRB_H_CUTTER_RETURN2", &npc->pos);
                return 2;
            }
        }
        if (__fabsf(mario->pos.x - npc->pos.x) > 400.0f) {
            if (camGetPtr(5)->is3d == 1 || !(npc->pos.x - mario->pos.x > 0.0f)) {
                return 2;
            }
        }
    }

    return 0;
}
