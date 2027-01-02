#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 active;
    u8 alpha;
    s8 drx;
    s8 dry;
    s8 drz;
    u8 pad05;
    s16 age;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    s16 rx;
    s16 ry;
    s16 rz;
    u8 pad22[2];
} Particle800b43f0;

typedef struct {
    s32 type;
    s32 timer;
    s32 duration;
    u8 done;
    u8 pad0d[3];
    Vec3 pos;
    s32 spawnTimer;
    u8 pad20[4];
    s16 s24;
    s16 count;
    Particle800b43f0 p[1];
} Work800b43f0;

typedef struct {
    u16 flags;
    u8 pad02[0xa];
    Work800b43f0 *wp;
} EffEntry800b43f0;

extern "C" {
s32 irand(s32 max);
f32 frand(f32 max);
void effDelete(EffEntry800b43f0 *eff);
f32 dispCalcZ(Vec3 *pos);
void func_800b47e8(void);
void dispEntry(s32 camId, s32 renderMode, void (*cb)(void), void *param, f32 z);

void func_800b43f0(EffEntry800b43f0 *eff);
}

void func_800b43f0(EffEntry800b43f0 *eff) {
    Work800b43f0 *wp = eff->wp;
    s32 activeCount = 0;

    if (eff->flags & 4) {
        eff->flags &= ~4;
        wp->done = 1;
    }

    if (wp->timer > wp->duration) {
        wp->done = 1;
    }

    wp->spawnTimer--;
    while (wp->done == 0 && wp->spawnTimer <= 0) {
        s32 i;
        s32 found = 0;
        s32 nextTimer;
        for (i = 0; i < wp->count; i++) {
            if (wp->p[i].active == 0) {
                wp->p[i].active = 1;
                switch (wp->type) {
                    case 0:
                        wp->p[i].x = 0.0f;
                        wp->p[i].y = 0.0f;
                        wp->p[i].z = 0.0f;
                        wp->p[i].rx = (s16)irand(360);
                        wp->p[i].ry = (s16)irand(360);
                        wp->p[i].rz = (s16)irand(360);
                        wp->p[i].vx = 0.3f * (frand(10.0f) - 5.0f);
                        wp->p[i].vy = 0.0f;
                        wp->p[i].drx = (s8)(irand(20) - 10);
                        wp->p[i].dry = (s8)(irand(20) - 10);
                        wp->p[i].drz = (s8)(irand(20) - 10);
                        wp->p[i].age = 0;
                        wp->p[i].alpha = 0xff;
                        nextTimer = irand(2) + 1;
                        break;
            case 1:
case 2:
default:
                        wp->p[i].x = 0.0f;
                        wp->p[i].y = 0.0f;
                        wp->p[i].z = 0.0f;
                        wp->p[i].rx = (s16)irand(360);
                        wp->p[i].ry = (s16)irand(360);
                        wp->p[i].rz = (s16)irand(360);
                        wp->p[i].vx = 0.4f * (frand(10.0f) - 5.0f);
                        wp->p[i].vy = 0.4f * (frand(10.0f) - 5.0f);
                        wp->p[i].drx = (s8)(irand(20) - 10);
                        wp->p[i].dry = (s8)(irand(20) - 10);
                        wp->p[i].drz = (s8)(irand(20) - 10);
                        wp->p[i].age = 0;
                        wp->p[i].alpha = 0xff;
                        nextTimer = 0;
                        break;
                }
                found = 1;
                break;
            }
        }
        if (!found) {
            break;
        }
        wp->spawnTimer = nextTimer;
    }

    for (s32 i = 0; i < wp->count; i++) {
        if (wp->p[i].active == 0) {
            continue;
        }
        if (wp->p[i].age > wp->s24) {
            wp->p[i].active = 0;
            continue;
        }
        wp->p[i].x += wp->p[i].vx;
        wp->p[i].y += wp->p[i].vy;
        switch (wp->type) {
            case 0:
                wp->p[i].vx *= 0.994f;
                wp->p[i].vy *= 0.99f;
                wp->p[i].vy -= 0.04f;
                break;
            case 1:
case 2:
default:
                wp->p[i].vx *= 0.99f;
                wp->p[i].vy *= 0.99f;
                wp->p[i].vy -= 0.01f;
                break;
        }
        wp->p[i].rx += wp->p[i].drx;
        wp->p[i].ry += wp->p[i].dry;
        wp->p[i].rz += wp->p[i].drz;
        if (wp->s24 - wp->p[i].age < 32) {
            wp->p[i].alpha = (u8)((wp->s24 - wp->p[i].age) * 8);
        }
        activeCount++;
        wp->p[i].age++;
    }

    if (wp->done != 0 && activeCount == 0) {
        effDelete(eff);
    } else {
        wp->timer++;
        dispEntry(5, 0xd, func_800b47e8, eff, dispCalcZ(&wp->pos));
    }
}
