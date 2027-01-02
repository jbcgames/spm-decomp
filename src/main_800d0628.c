#include <common.h>

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s32 type;
    f32 x;
    f32 y;
    f32 z;
    f32 rot;
    f32 scaleX;
    f32 scaleY;
    s32 alpha;
    s32 timer;
    s32 wait;
} EffElem800d0628;

typedef struct {
    u16 flags;
    u8 pad02[0x6];
    s32 count;
    EffElem800d0628 *work;
} EffEntry800d0628;

extern "C" {
f32 frand(f32 max);
s32 irand(s32 max);
void effDelete(EffEntry800d0628 *entry);
f32 dispCalcZ(Vec3 *pos);
void func_800d0abc(s32 camId, void *param);
void dispEntry(s32 camId, s32 renderMode, void (*cb)(s32, void *), void *param, f32 order);

void func_800d0628(EffEntry800d0628 *entry);
}

void func_800d0628(EffEntry800d0628 *entry) {
    EffElem800d0628 *work = entry->work;
    Vec3 pos;
    pos.x = work->x;
    pos.y = work->y;
    pos.z = work->z;

    if (entry->flags & 4) {
        entry->flags &= ~4;
        work = entry->work;
        work->timer = 10;
        EffElem800d0628 *p = work + 1;
        for (s32 i = 1; i < entry->count; i++, p++) {
            p->type += 10;
            p->timer = 0;
            if (p->type == 11) {
                p->rot = frand(360.0f);
            }
        }
    }

    work = entry->work;
    if (work->timer != 0) {
        if (--work->timer == 0) {
            effDelete(entry);
            return;
        }
    }

    EffElem800d0628 *p = entry->work;
    p++;
    for (s32 i = 1; i < entry->count; i++, p++) {
        switch (p->type) {
            case 0:
                p->scaleX = p->scaleY = 0.8f - (0.4f * (f32)p->timer) / 9.0f;
                p->rot += 15.0f;
                if (++p->timer > 9) {
                    p->timer = 0;
                }
                break;
            case 1:
                if (p->wait != 0) {
                    p->wait--;
                } else {
                    p->scaleX = p->scaleY = 0.8f - (0.4f * (f32)p->timer) / 9.0f;
                    if (++p->timer > 9) {
                        p->timer = 0;
                        p->wait = irand(4);
                        p->rot = frand(360.0f);
                    }
                }
                break;
            case 2:
                if (p->wait != 0) {
                    p->wait--;
                } else {
                    p->scaleX = p->scaleY = 1.0f - (0.5f * (f32)p->timer) / 9.0f;
                    if (++p->timer > 9) {
                        p->timer = 0;
                        p->rot = frand(360.0f);
                    }
                }
                break;
            case 10:
                p->scaleX = p->scaleY = 1.5f - (1.5f * (f32)p->timer) / 7.0f;
                p->rot += 15.0f;
                if (++p->timer > 7) {
                    p->wait = 1000;
                }
                break;
            case 11:
                p->scaleX = 1.0f - (f32)p->timer / 8.0f;
                p->scaleY = 0.5f + (1.5f * (f32)p->timer) / 8.0f;
                p->scaleX *= 1.8f;
                p->scaleY *= 1.8f;
                if (++p->timer > 8) {
                    p->wait = 1000;
                }
                break;
            case 12:
                p->scaleX = p->scaleY = 1.0f + (2.0f * (f32)p->timer) / 5.0f;
                p->alpha = 255 - p->timer * 50;
                if (++p->timer > 5) {
                    p->wait = 1000;
                }
                break;
        }
    }

    dispEntry(5, 10, func_800d0abc, entry, dispCalcZ(&pos));
}
