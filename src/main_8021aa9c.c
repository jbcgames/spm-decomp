#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x10];
    f32 angle;
    f32 width;
    f32 height;
    u8 pad1c[0x5c];
    s32 i78;
    u8 pad7c[0xc];
    void *hitObj;
} Work8021aa9c;

typedef struct {
    u8 pad000[0x2a0];
    Vec3 pos;
    u8 pad2ac[0x40];
    s32 is3d;
    u8 pad2f0[0x218];
    s32 axisMovementUnit;
    u8 pad50c[0x4];
    Work8021aa9c *wp;
} Npc8021aa9c;

typedef struct {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    Vec3 start;
    Vec3 dir;
    Vec3 hitPos;
    Vec3 hitNorm;
    f32 dist;
    Npc8021aa9c *user;
} HitCheck8021aa9c;

extern "C" {
void *hitCheckVecFilter(HitCheck8021aa9c *chk, void *filter);
s32 func_80218af8(void *a, void *b);

s32 func_8021aa9c(Npc8021aa9c *npc, HitCheck8021aa9c *out);
}

extern "C" const u8 _rodata_pad_8021aa9c[0x90] = {0};

s32 func_8021aa9c(Npc8021aa9c *npc, HitCheck8021aa9c *out) {
    HitCheck8021aa9c chk;
    Vec3 pos = npc->pos;
    s32 vert;
    Work8021aa9c *wp = npc->wp;
    f32 dist;
    void *hitObj;
    s32 res;

    if (npc->is3d == 1 && (wp->angle == 90.0f || wp->angle == 270.0f)) {
        vert = 0;
    } else {
        vert = 1;
    }

    if (npc->is3d == 0) {
        wp->i78 = 5;
    } else {
        wp->i78 = 6;
    }

    dist = wp->width / 2.0f + 5.0f;
    chk.start.x = pos.x;
    chk.start.y = pos.y;
    chk.start.z = pos.z;

    if (vert == 0) {
        chk.start.x = pos.x - wp->height / 2.0f;
    }

    if (vert != 0) {
        chk.start.y += 5.0f + wp->height;
    } else {
        chk.start.x += 5.0f + wp->height;
    }

    chk.user = npc;

    if (npc->axisMovementUnit == 1) {
        chk.dist = dist;
        if (npc->is3d == 0) {
            Vec3 d = {1.0f, 0.0f, 0.0f};
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        } else {
            Vec3 d = {0.0f, 0.0f, 1.0f};
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        }
        hitObj = hitCheckVecFilter(&chk, (void *)func_80218af8);
        if (hitObj != NULL) {
            res = 2;
            goto hit;
        }
        chk.dist = dist;
        if (npc->is3d == 0) {
            Vec3 d = {-1.0f, 0.0f, 0.0f};
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        } else {
            Vec3 d = {0.0f, 0.0f, -1.0f};
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        }
        hitObj = hitCheckVecFilter(&chk, (void *)func_80218af8);
        if (hitObj != NULL) {
            res = 1;
            goto hit;
        }
    } else {
        chk.dist = dist;
        if (npc->is3d == 0) {
            Vec3 d = {-1.0f, 0.0f, 0.0f};
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        } else {
            Vec3 d = {0.0f, 0.0f, -1.0f};
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        }
        hitObj = hitCheckVecFilter(&chk, (void *)func_80218af8);
        if (hitObj != NULL) {
            res = 1;
            goto hit;
        }
        chk.dist = dist;
        if (npc->is3d == 0) {
            Vec3 d = {1.0f, 0.0f, 0.0f};
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        } else {
            Vec3 d = {0.0f, 0.0f, 1.0f};
            chk.dir.x = d.x;
            chk.dir.y = d.y;
            chk.dir.z = d.z;
        }
        hitObj = hitCheckVecFilter(&chk, (void *)func_80218af8);
        if (hitObj != NULL) {
            res = 2;
            goto hit;
        }
    }
    return 0;

hit:
    chk.hitPos.x -= 0.5f * wp->width * chk.dir.x;
    chk.hitPos.z -= 0.5f * wp->width * chk.dir.z;
    chk.hitPos.y -= wp->height;

    *out = chk;
    wp->hitObj = hitObj;
    return res;
}
