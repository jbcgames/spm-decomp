#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x5c];
    Vec3 pos;
} Mario80211434;

typedef struct {
    u8 pad000[0x158];
    s32 is3d;
} Cam80211434;

typedef struct {
    Vec3 dir;
    f32 speed;
    Vec3 accel;
    f32 maxSpeed;
    u8 pad20[0x4];
    f32 waitTimer;
    f32 scale;
} Work80211434;

typedef struct {
    u8 pad000[0x24];
    char name[0x20];
    u8 pad044[0x70];
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    u8 pad0c0[0x50];
    u8 b110;
    u8 pad111[0x18f];
    Vec3 pos;
    u8 pad2ac[0x144];
    Vec3 vel;
    u8 pad3fc[0xc];
    s32 i408;
    s32 i40c;
    s32 i410;
    u8 pad414[0x30];
    f32 dt;
    u8 pad448[0xcc];
    void *eff;
    u8 pad518[0x10];
    Work80211434 *wp;
    s32 timer;
} Npc80211434;

typedef struct {
    u8 pad000[0x168];
    Npc80211434 *ownerNPC;
} EvtEntry80211434;

extern "C" {
Mario80211434 *marioGetPtr(void);
Cam80211434 *camGetPtr(s32 id);
u32 spsndSFXOn_3D(const char *name, Vec3 *pos);
void func_800987a4(s32 type, f32 x, f32 y, f32 z, f32 scale);
void *func_800a765c(s32 type, f32 x, f32 y, f32 z);
void func_800a779c(void *eff, s32 id, const char *name);
void PSVECSubtract(const Vec3 *a, const Vec3 *b, Vec3 *ab);
f32 PSVecMag(const Vec3 *v);
void PSVECNormalize(const Vec3 *src, Vec3 *unit);
void PSVECScale(const Vec3 *src, Vec3 *dst, f32 scale);
void func_8021190c(const Vec3 *a, const Vec3 *b, Vec3 *dst, f32 t);
f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);

s32 func_80211434(EvtEntry80211434 *evt);
}

s32 func_80211434(EvtEntry80211434 *evt) {
    Mario80211434 *mp;
    Npc80211434 *npc = evt->ownerNPC;
    mp = marioGetPtr();
    Work80211434 *wp = npc->wp;
    s32 hit = 0;

    if (npc->dt <= 0.0f) {
        return 0;
    }

    npc->timer -= (s32)(1000.0f * npc->dt);
    if (npc->timer <= 0) {
        hit = 1;
    }

    if (npc->i40c != 0 || npc->i408 != 0 || npc->i410 != 0 || hit != 0) {
        spsndSFXOn_3D("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\0SFX_BS_LRB_MISILE_BOMB1" + 0x81, &npc->pos);
        func_800987a4(2, npc->pos.x, npc->pos.y, npc->pos.z, 1.0f);
        return 2;
    }

    if (npc->eff == NULL) {
        void *eff = func_800a765c(1, npc->pos.x, npc->pos.y, npc->pos.z);
        func_800a779c(eff, -1, npc->name);
        npc->eff = eff;
    }

    if (wp->waitTimer > 0.0f) {
        wp->waitTimer -= npc->dt;
        if (wp->waitTimer < 0.0f) {
            wp->waitTimer = 0.0f;
        }
    }

    if (wp->waitTimer <= 0.0f) {
        Vec3 diff;
        diff.x = mp->pos.x;
        diff.y = mp->pos.y;
        diff.z = mp->pos.z;
        diff.y += 20.0f;
        PSVECSubtract(&diff, &npc->pos, &diff);
        if (PSVecMag(&diff) > 0.0f) {
            PSVECNormalize(&diff, &diff);
            func_8021190c(&wp->dir, &diff, &wp->dir, 0.5f * (90.0f * npc->dt * wp->scale));
        }

        if (PSVecMag(&wp->accel) > 0.0f) {
            f32 mag = PSVecMag(&wp->accel);
            PSVECNormalize(&wp->accel, &wp->accel);
            func_8021190c(&wp->accel, &diff, &wp->accel, 0.5f * (90.0f * npc->dt * wp->scale));
            PSVECScale(&wp->accel, &wp->accel, mag);
        }

        Vec3 tmp = wp->dir;
        PSVECScale(&tmp, &tmp, wp->speed);

        diff.x = mp->pos.x;
        diff.y = mp->pos.y;
        diff.z = mp->pos.z;
        diff.y += 20.0f;
        PSVECSubtract(&diff, &npc->pos, &diff);
        if (PSVecMag(&diff) > 0.0f) {
            PSVECNormalize(&diff, &diff);
            PSVECScale(&diff, &diff, 400.0f);
        }
        wp->accel.x = diff.x;
        wp->accel.y = diff.y;
        wp->accel.z = diff.z;
    }

    PSVECScale(&wp->dir, &wp->dir, wp->speed);
    wp->dir.x += wp->accel.x * npc->dt;
    wp->dir.y += wp->accel.y * npc->dt;
    wp->dir.z += wp->accel.z * npc->dt;

    wp->speed = PSVecMag(&wp->dir);
    if (wp->speed > wp->maxSpeed) {
        wp->speed = wp->maxSpeed;
    }
    PSVECNormalize(&wp->dir, &wp->dir);

    npc->vel.x += wp->scale * (npc->dt * (wp->dir.x * wp->speed));
    npc->vel.y += wp->scale * (npc->dt * (wp->dir.y * wp->speed));
    npc->vel.z += wp->scale * (npc->dt * (wp->dir.z * wp->speed));

    if (PSVecMag(&wp->accel) > 0.0f) {
        Vec3 v = wp->accel;
        PSVECNormalize(&v, &v);
        v.x += 3.0f * wp->dir.x;
        v.y += 3.0f * wp->dir.y;
        v.z += 3.0f * wp->dir.z;
        if (PSVecMag(&v) > 0.0f) {
            PSVECNormalize(&v, &v);
            npc->b110 = 1;
            npc->rotX = 0.0f;
            npc->rotZ = angleABf(0.0f, 0.0f, v.x, v.y) - 90.0f;
            if (camGetPtr(5)->is3d == 1) {
                npc->rotY = 0.0f;
            } else {
                npc->rotY = angleABf(0.0f, 0.0f, v.z, v.y);
            }
        }
    }

    return 0;
}
