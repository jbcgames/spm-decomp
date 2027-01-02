#include <common.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    s32 flags;
    s32 idx;
    s32 iconId;
    f32 f0c;
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
} Item34;

typedef struct {
    s32 type;
    s32 f04;
    s32 count;
    Item34 items[10];
    Vec3 pos;
    const char * sfxName;
} Struct224;

extern const f32 lbl_80cf49c0[];

void func_800bd378(s32 a, f32 x, f32 y, f32 z);
s32 spsndSFXOn(const char * name);
f32 intplGetValue(s32 mode, f32 min, f32 max, s32 progress, s32 maxProgress);
void func_8024f30c(s32 a, f32 x, f32 y, f32 z, f32 scale, s32 b);

void func_80ca35c8(Struct224 * s, Item34 * item, f32 dt);

void func_80ca35c8(Struct224 * s, Item34 * item, f32 dt) {
    switch (item->flags) {
        case 0x0:
            break;
        case 0x100: {
            item->flags++;
            item->f0c = lbl_80cf49c0[1];
            Vec3 z = { 0.0f, 0.0f, 0.0f };
            item->scale = z;
        }
        case 0x101:
            item->f0c += dt;
            if (item->f0c > lbl_80cf49c0[6] + lbl_80cf49c0[7] * (f32)item->idx) {
                item->flags++;
                item->f0c = lbl_80cf49c0[1];
                Vec3 p = item->pos;
                p.x += s->pos.x;
                p.y += s->pos.y;
                p.z += s->pos.z;
                func_800bd378(1, p.x, p.y, p.z);
                if (s->sfxName != NULL) {
                    spsndSFXOn(s->sfxName);
                }
            }
            break;
        case 0x102:
            item->f0c += dt;
            if (item->f0c >= lbl_80cf49c0[8]) {
                item->f0c = lbl_80cf49c0[8];
            }
            if (item->f0c <= lbl_80cf49c0[5]) {
                item->scale.x = lbl_80cf49c0[1];
            } else {
                item->scale.x = intplGetValue(5, lbl_80cf49c0[1], lbl_80cf49c0[9],
                    (s32)(lbl_80cf49c0[10] * (item->f0c - lbl_80cf49c0[5])), 0x300);
            }
            item->scale.z = item->scale.x;
            item->scale.y = item->scale.x;
            if (item->f0c >= lbl_80cf49c0[8]) {
                item->flags = 0x200;
            }
            break;
        case 0x200:
            break;
        case 0x300:
            item->flags++;
            item->f0c = lbl_80cf49c0[1];
            func_8024f30c(1, item->pos.x + s->pos.x, item->pos.y + s->pos.y,
                item->pos.z + s->pos.z, lbl_80cf49c0[9], 0xb);
        case 0x301:
            item->f0c += dt;
            if (item->f0c >= lbl_80cf49c0[11]) {
                item->f0c = lbl_80cf49c0[11];
            }
            item->scale.x = intplGetValue(5, lbl_80cf49c0[9], lbl_80cf49c0[1],
                (s32)(lbl_80cf49c0[10] * item->f0c), 0x300);
            item->scale.z = item->scale.x;
            item->scale.y = item->scale.x;
            if (item->f0c >= lbl_80cf49c0[11]) {
                item->flags = 0;
            }
            break;
        case 0x400: {
            item->flags++;
            item->f0c = lbl_80cf49c0[1];
            Vec3 z = { 0.0f, 0.0f, 0.0f };
            item->scale = z;
            break;
        }
        case 0x401:
            break;
        case 0x500:
            item->flags++;
            item->f0c = lbl_80cf49c0[1];
        case 0x501:
            item->f0c += dt;
            if (item->f0c >= lbl_80cf49c0[11]) {
                item->f0c = lbl_80cf49c0[11];
            }
            item->scale.x = intplGetValue(5, lbl_80cf49c0[1], lbl_80cf49c0[9],
                (s32)(lbl_80cf49c0[10] * item->f0c), 0x300);
            item->scale.z = item->scale.x;
            item->scale.y = item->scale.x;
            if (item->f0c >= lbl_80cf49c0[11]) {
                item->flags = 0x200;
            }
            break;
    }
}

}
