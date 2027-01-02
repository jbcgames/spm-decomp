#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 r, g, b, a;
} GXColor800b4ebc;

typedef struct {
    s32 active;
    f32 x;
    f32 y;
    s32 timer;
} EffPartA800b4ebc;

typedef struct {
    s32 active;
    f32 x;
    f32 y;
    f32 rot;
    f32 rotSpeed;
    f32 vy;
    s32 timer;
} EffPartB800b4ebc;

typedef struct {
    u8 pad00[0xc];
    s32 frame;
    s32 stage;
    Vec3 pos;
    u8 pad20[0x4];
    f32 offsetY;
    f32 velY;
    f32 field_0x2c;
    f32 field_0x30;
    EffPartA800b4ebc a[6];
    EffPartB800b4ebc b[3];
    s32 duration;
} EffWork800b4ebc;

typedef struct {
    u16 flags;
    u8 pad02[0xa];
    EffWork800b4ebc *work;
} EffEntry800b4ebc;

extern "C" {
void mapGetBlend(GXColor800b4ebc *color);
void effDelete(EffEntry800b4ebc *entry);
f32 frand(f32 max);
s32 irand(s32 max);
f32 dispCalcZ(Vec3 *pos);
void func_800b54f4(s32 camId, void *param);
void func_800b583c(s32 camId, void *param);
void dispEntry(s32 camId, s32 renderMode, void (*cb)(s32, void *), void *param, f32 order);
s32 func_800633fc(void);

void func_800b4ebc(EffEntry800b4ebc *entry);
}

void func_800b4ebc(EffEntry800b4ebc *entry) {
    EffWork800b4ebc *w = entry->work;
    GXColor800b4ebc blend;
    mapGetBlend(&blend);
    if (blend.a == 0) {
        return;
    }

    if (entry->flags & 4) {
        entry->flags &= ~4;
        effDelete(entry);
        return;
    }

    if (w->frame > w->duration + 60) {
        effDelete(entry);
        return;
    }

    switch (w->stage) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (w->frame >= (w->stage + 1) * 5) {
                w->a[w->stage].active = 1;
                w->a[w->stage].x = 2.0f * (frand(1.4f) - 0.7f);
                w->a[w->stage].y = 1.0f + (w->pos.y + w->offsetY);
                w->stage++;
            }
            break;

        case 6:
        case 7:
        case 8:
            if (w->frame >= (w->stage - 6) * 5 + 45) {
                w->b[(u32)(w->stage - 6)].active = 1;
                w->b[(u32)(w->stage - 6)].x = 2.0f * (frand(1.4f) - 0.7f);
                w->b[(u32)(w->stage - 6)].y = (w->pos.y + w->offsetY - 1.5f) - 2.0f * frand(1.4f);
                w->b[(u32)(w->stage - 6)].vy = 2.0f * (-0.1f - frand(0.15f));
                w->b[(u32)(w->stage - 6)].rot = (f32)irand(360);
                w->b[(u32)(w->stage - 6)].rotSpeed = 4.0f + frand(2.0f);
                if (irand(1) != 0) {
                    w->b[(u32)(w->stage - 6)].rotSpeed *= -1.0f;
                }
                w->stage++;
            }
            break;
    }

    w->offsetY += w->velY;
    w->field_0x2c += w->field_0x30;

    for (s32 i = 0; i < 6; i++) {
        if (w->a[i].active != 0) {
            w->a[i].timer++;
        }
    }

    for (s32 i = 0; i < 3; i++) {
        if (w->b[i].active != 0) {
            w->b[i].timer++;
            w->b[i].y += w->b[i].vy;
            w->b[i].rot += w->b[i].rotSpeed;
        }
    }

    w->frame++;

    Vec3 pos2;
    Vec3 pos;
    pos.x = w->pos.x;
    pos.y = w->pos.y;
    pos.z = w->pos.z;
    pos2.x = pos.x;
    pos2.y = pos.y;
    pos2.z = pos.z;

    dispEntry(5, 13, func_800b54f4, entry, dispCalcZ(&pos2));
    if (func_800633fc() >= 0) {
        dispEntry(1, 13, func_800b583c, entry, dispCalcZ(&pos2));
    }
}
