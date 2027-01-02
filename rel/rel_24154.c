#include <common.h>
#include <msl/math.h>
#include <wii/mtx.h>

extern "C" {

s32 rand(void);

typedef struct Rel24154Item {
    f32 x;
    f32 y;
    f32 z;
    f32 tx;
    f32 ty;
    f32 tz;
    f32 speed;
    f32 angle;
    s32 timer;
    s32 animIdx;
    u64 startTime;
    s32 f30;
    u8 jumping;
    u8 pad_35[3];
    f32 grav;
    s16 jumpTimer;
    u8 pad_3e[2];
    f32 velY;
    u32 pad_44;
} Rel24154Item;

typedef struct Rel24154AnimInfo {
    u8 pad_00[0x20];
    f32 duration;
    s32 startFrame;
    s32 frameCount;
} Rel24154AnimInfo;

typedef struct Rel24154Work {
    s32 count;
    Rel24154Item * items;
    Rel24154AnimInfo anims[32];
    u8 pad_588[8];
    s32 poses[12];
} Rel24154Work;

typedef struct ExtPose {
    u32 flags;
    f32 rotY;
    u32 unk_08;
    Mtx34 * mtx;
    s32 frame;
    u8 pad_14[0x0c];
} ExtPose;

typedef struct SpMarioTime {
    u8 pad_00[0xf8];
    u64 time;
} SpMarioTime;

extern Rel24154Work * lbl_80dc6148;
extern const char * lbl_80dc6150[];
extern char lbl_80cd4ef4[];
extern const f32 lbl_80cd4fd0[];
extern SpMarioTime * gp;

void animPoseRelease(s32 id);
void __memFree(s32 heap, void * ptr);
void func_80c67ff0(void);
ExtPose * extGetPosePtr(void);
f32 frand(f32 max);
s32 irand(s32 max);
u32 * camGetPtr(s32 id);
void func_80c6814c(Rel24154Item * item, const char * anim, const char * name);
f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);

s32 func_80c69a50(void);
void func_80c69ac4(void);
void func_80c69fa4(void);

s32 func_80c69a50(void) {
    u32 i;
    for (i = 0; i < 0xc; i++) {
        animPoseRelease(lbl_80dc6148->poses[i]);
    }
    __memFree(1, lbl_80dc6148);
    return 2;
}

void func_80c69ac4(void) {
    s32 i;
    ExtPose * pose;
    Rel24154Item * item;
    s32 lane;
    s32 specialCount = 0;
    func_80c67ff0();
    pose = extGetPosePtr();
    item = lbl_80dc6148->items;

    for (i = 0; i < lbl_80dc6148->count; i++) {
        item->x = lbl_80cd4fd0[0x0c / 4] + frand(lbl_80cd4fd0[0x10 / 4]);
        item->y = lbl_80cd4fd0[0x00 / 4];
        item->z = lbl_80cd4fd0[0x14 / 4];
        item->timer = irand(0x3c);

        lane = i % 4;
        switch (lane) {
            case 0:
            case 1:
                item->tx = lbl_80cd4fd0[0x18 / 4] + frand(lbl_80cd4fd0[0x1c / 4]);
                item->ty = lbl_80cd4fd0[0x00 / 4];
                item->tz = lbl_80cd4fd0[0x10 / 4] + frand(lbl_80cd4fd0[0x20 / 4]);
                break;
            case 2: {
                f32 r = frand(lbl_80cd4fd0[0x24 / 4]);
                f32 a = frand(lbl_80cd4fd0[0x28 / 4]);
                item->tx = r * (f32)cos(a) + lbl_80cd4fd0[0x2c / 4];
                item->ty = lbl_80cd4fd0[0x10 / 4];
                item->tz = r * (f32)sin(a);
                break;
            }
            case 3: {
                f32 r = frand(lbl_80cd4fd0[0x24 / 4]);
                f32 a = frand(lbl_80cd4fd0[0x28 / 4]);
                item->tx = r * (f32)cos(a) + lbl_80cd4fd0[0x30 / 4];
                item->ty = lbl_80cd4fd0[0x10 / 4];
                item->tz = r * (f32)sin(a);
                break;
            }
        }

        if (i < 6) {
            pose->flags |= 6;
            if (i < 3) {
                f32 r = frand(lbl_80cd4fd0[0x24 / 4]);
                f32 a = frand(lbl_80cd4fd0[0x28 / 4]);
                item->tx = r * (f32)cos(a) + lbl_80cd4fd0[0x2c / 4];
                item->ty = lbl_80cd4fd0[0x10 / 4];
                item->tz = lbl_80cd4fd0[0x34 / 4] - lbl_80cd4fd0[0x38 / 4] * (f32)i;
            } else {
                f32 r = frand(lbl_80cd4fd0[0x24 / 4]);
                f32 a = frand(lbl_80cd4fd0[0x28 / 4]);
                item->tx = r * (f32)cos(a) + lbl_80cd4fd0[0x30 / 4];
                item->ty = lbl_80cd4fd0[0x10 / 4];
                item->tz = lbl_80cd4fd0[0x34 / 4] - lbl_80cd4fd0[0x38 / 4] * (f32)i;
            }
            if (i < 4) {
                item->f30 = 0;
            } else if (i < 5) {
                item->f30 = 1;
            } else {
                item->f30 = 2;
            }
        } else {
            pose->flags |= 7;
        }

        if (*camGetPtr(0xb) & 0x10000000) {
            item->tx *= lbl_80cd4fd0[0x3c / 4];
        }

        if (i >= 6 && specialCount < 6) {
            func_80c6814c(item, lbl_80dc6150[(rand() % 3) + 3], lbl_80cd4ef4 + 0x30);
            specialCount++;
            if (lane < 2) {
                item->tz = lbl_80cd4fd0[0x40 / 4] + frand(lbl_80cd4fd0[0x08 / 4]);
            } else {
                item->tz = lbl_80cd4fd0[0x24 / 4] + frand(lbl_80cd4fd0[0x08 / 4]);
            }
        } else {
            func_80c6814c(item, lbl_80dc6150[rand() % 3], lbl_80cd4ef4 + 0x30);
        }

        item->angle = angleABf(item->x, item->z, item->tx, item->tz);
        item->speed = lbl_80cd4fd0[0x08 / 4] + frand(lbl_80cd4fd0[0x44 / 4]);

        PSMTXIdentity(*pose->mtx);
        (*pose->mtx)[0][3] = item->x;
        (*pose->mtx)[1][3] = item->y;
        (*pose->mtx)[2][3] = item->z;
        pose->rotY = lbl_80cd4fd0[0x00 / 4];
        pose->frame = 0;
        item->jumping = 0;
        pose++;
        item++;
    }
}

void func_80c69fa4(void) {
    s32 i;
    ExtPose * pose;
    Rel24154Item * item;
    pose = extGetPosePtr();
    item = lbl_80dc6148->items;

    for (i = 0; i < lbl_80dc6148->count; i++) {
        if (item->timer != 0) {
            item->timer--;
        } else {
            if (distABf(item->x, item->z, item->tx, item->tz) > item->speed) {
                item->x += item->speed * (f32)sin(lbl_80cd4fd0[0x48 / 4] * item->angle);
                item->z += item->speed * -(f32)cos(lbl_80cd4fd0[0x48 / 4] * item->angle);
                func_80c6814c(item, (const char *)&lbl_80dc6148->anims[item->animIdx], lbl_80cd4ef4 + 0x30);
            } else if (!item->jumping) {
                if (irand(1000) < 50) {
                    item->jumpTimer = 20;
                    item->grav = lbl_80cd4fd0[0x4c / 4] + frand(lbl_80cd4fd0[0x50 / 4]);
                    item->velY = lbl_80cd4fd0[0x54 / 4] * (item->grav * (f32)item->jumpTimer);
                    item->jumping = 1;
                } else {
                    item->x = item->tx;
                    item->y = item->ty;
                    item->z = item->tz;
                    pose->rotY = angleABf(lbl_80cd4fd0[0x00 / 4], lbl_80cd4fd0[0x00 / 4], item->x, item->z);
                    func_80c6814c(item, (const char *)&lbl_80dc6148->anims[item->animIdx], lbl_80cd4ef4 + 0x44);
                }
            } else {
                item->y += item->velY;
                item->velY -= item->grav;
                item->jumpTimer--;
                if (item->jumpTimer < 0) {
                    item->y = item->ty;
                    item->jumping = 0;
                }
            }

            PSMTXIdentity(*pose->mtx);
            (*pose->mtx)[0][3] = item->x;
            (*pose->mtx)[1][3] = item->y;
            (*pose->mtx)[2][3] = item->z;
        }
        pose++;
        item++;
    }

    pose = extGetPosePtr();
    for (i = 0; i < lbl_80dc6148->count; i++) {
        Rel24154Item * it = &lbl_80dc6148->items[i];
        Rel24154AnimInfo * anim = &lbl_80dc6148->anims[it->animIdx];
        u64 now = gp->time;
        f32 t = lbl_80cd4fd0[0x58 / 4] * (f32)((now - it->startTime) / (*(u32 *)0x800000f8 / 4 / 1000)) / lbl_80cd4fd0[0x5c / 4] / anim->duration;
        if (t >= lbl_80cd4fd0[0x60 / 4]) {
            it->startTime = now;
            t = lbl_80cd4fd0[0x00 / 4];
        }
        pose->frame = anim->startFrame + (s32)((f32)(anim->frameCount - 1) * t);
        pose++;
    }
}

}
