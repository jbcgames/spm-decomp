#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s8 active;
    s8 mode;
    s8 timer;
    u8 alpha;
    f32 posY;
    f32 velY;
    f32 scale;
    f32 maxScale;
    f32 rot;
    f32 rotSpeed;
} EffFireParticle800d10fc;

typedef struct {
    u8 pad00[0x4];
    Vec3 pos;
    f32 scale;
    s32 spawnTimer;
    u8 ending;
    u8 pad19[0x3];
    s32 endStage;
    u8 pad20[0x4];
    EffFireParticle800d10fc particles[3];
    u8 pad78[0x4];
    s16 frame;
    u8 pad7e[0x2];
    f32 field_0x80;
    f32 field_0x84;
} EffFireWork800d10fc;

typedef struct {
    u16 flags;
    u8 pad02[0xa];
    EffFireWork800d10fc *work;
} EffEntry800d10fc;

extern "C" {
f32 frand(f32 max);
s32 irand(s32 max);
f64 cos(f64 x);
void effDelete(EffEntry800d10fc *entry);
f32 dispCalcZ(Vec3 *pos);
void func_800d15d8(s32 camId, void *param);
void dispEntry(s32 camId, s32 renderMode, void (*cb)(s32, void *), void *param, f32 order);

void func_800d10fc(EffEntry800d10fc *entry);
}

void func_800d10fc(EffEntry800d10fc *entry) {
    EffFireWork800d10fc *work = entry->work;
    s32 activeCount = 0;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        work->ending = 1;
        work->spawnTimer = 0;
    }

    work->spawnTimer--;
    if (work->spawnTimer < 0) {
        for (s32 i = 0; i < 3; i++) {
            if (work->particles[i].active == 0) {
                work->particles[i].active = 1;
                if (work->ending) {
                    if (work->endStage == 0) {
                        work->particles[i].mode = 1;
                        work->particles[i].rot = frand(360.0f);
                        work->particles[i].rotSpeed = 360.0f / 7.0f;
                        work->particles[i].posY = work->field_0x80;
                        work->particles[i].velY = 0.0f;
                        work->particles[i].maxScale = 7.0f;
                        work->particles[i].timer = 0;
                        work->particles[i].alpha = 255;
                    } else if (work->endStage == 1) {
                        work->particles[i].mode = 2;
                        work->particles[i].rot = frand(360.0f);
                        work->particles[i].rotSpeed = -18.0f;
                        work->particles[i].posY = work->field_0x80;
                        work->particles[i].velY = 0.0f;
                        work->particles[i].maxScale = 4.0f;
                        work->particles[i].timer = 0;
                        work->particles[i].alpha = 255;
                    }
                    work->endStage++;
                    if (work->endStage >= 2) {
                        work->spawnTimer = 100000;
                    }
                    break;
                } else {
                    work->particles[i].mode = 0;
                    work->particles[i].rot = frand(360.0f);
                    work->particles[i].rotSpeed = 5.0f + frand(10.0f);
                    if (irand(1) != 0) {
                        work->particles[i].rotSpeed *= -1.0f;
                    }
                    work->particles[i].posY = 0.0f;
                    work->particles[i].velY = 2.0f * ((10.0f + frand(5.0f)) / 20.0f);
                    work->particles[i].maxScale = 1.0f + frand(0.5f);
                    work->particles[i].timer = 0;
                    work->particles[i].alpha = 255;
                    work->spawnTimer = 8;
                    break;
                }
            }
        }
    }

    work->field_0x84 = (1.5f - 2.2f) * (f32)cos(1.5707963705062866f * (f32)work->frame / 5.0f) + 2.2f;
    work->field_0x80 = 10.0f;
    work->frame++;

    for (s32 i = 0; i < 3; i++) {
        if (work->particles[i].active != 0) {
            switch (work->particles[i].mode) {
                case 0:
                    if (work->particles[i].timer >= 20) {
                        work->particles[i].active = 0;
                        continue;
                    }
                    if (work->particles[i].timer < 5) {
                        work->particles[i].scale = 0.5f + (work->particles[i].maxScale - 0.5f) * (f32)work->particles[i].timer / 5.0f;
                    } else {
                        work->particles[i].scale = work->particles[i].maxScale * (1.0f - (f32)(work->particles[i].timer - 5) / 15.0f);
                    }
                    break;

                case 1:
                    if (work->particles[i].timer >= 7) {
                        work->particles[i].active = 0;
                        continue;
                    }
                    work->particles[i].scale = 1.0f + (work->particles[i].maxScale - 1.0f) * (f32)work->particles[i].timer / 7.0f;
                    work->particles[i].alpha = (u8)(s32)(255.0f - 255.0f * (f32)work->particles[i].timer / 7.0f);
                    break;

                case 2:
                    if (work->particles[i].timer >= 20) {
                        work->particles[i].active = 0;
                        continue;
                    }
                    if (work->particles[i].timer <= 1) {
                        work->particles[i].scale = (work->particles[i].maxScale - 1.0f) * (f32)work->particles[i].timer + 1.0f;
                    } else {
                        work->particles[i].scale = work->particles[i].maxScale * (1.0f - (f32)(work->particles[i].timer - 1) / 19.0f);
                    }
                    break;
            }
            activeCount++;
            work->particles[i].posY += work->particles[i].velY;
            work->particles[i].rot += work->particles[i].rotSpeed;
            work->particles[i].timer++;
        }
    }

    if (work->ending && activeCount == 0) {
        effDelete(entry);
        return;
    }

    if (work->scale > 0.0f) {
        dispEntry(5, 10, func_800d15d8, entry, dispCalcZ(&work->pos));
    }
}
