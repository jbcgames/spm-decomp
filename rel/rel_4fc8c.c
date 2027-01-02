#include <common.h>
#include <wii/mtx.h>

extern "C" {

typedef struct Rel4fc8cEntry {
    u32 flags;
    u8 pad_04[0x0c];
    f32 f10;
    f32 f14;
    u8 pad_18[0x10];
    f32 f28;
    f32 f2c;
    u8 pad_30[0x10];
} Rel4fc8cEntry;

typedef struct Rel4fc8cObj {
    u32 f00;
    u32 flags;
    u32 f08;
    Vec3 pos;
    s32 type;
    u8 pad_1c[0x20];
    void (*cb)(struct Rel4fc8cObj *);
    u8 pad_40[0x0c];
} Rel4fc8cObj;

extern u8 * lbl_80f65bbc;
extern const Rel4fc8cEntry lbl_80e58370[];
extern const f32 lbl_80cf2248[];

s32 func_80ca3b4c(void * param1);
f32 intplGetValue(s32 mode, f32 start, f32 end, s32 cur, s32 max);
u32 wpadGetButtonsPressed(s32 chan);
void spsndBGMOff_f_d_alt(s32 idx, s32 fade);
void dispEntry(s32 camId, s32 renderMode, f32 order, void * cb, void * param);
void func_80c95a5c(s32 camId, void * param);

void func_80c95588(Rel4fc8cObj * obj, Vec3 * outMin, Vec3 * outMax);
void func_80c95668(void);
s32 func_80c95804(void);

void func_80c95588(Rel4fc8cObj * obj, Vec3 * outMin, Vec3 * outMax) {
    const Rel4fc8cEntry * entry = &lbl_80e58370[obj->type];
    f32 scale;
    Vec3 center;
    Vec3 minV;
    Vec3 maxV;

    if (entry->flags & 1) {
        scale = lbl_80cf2248[0xa8 / 4];
    } else {
        scale = lbl_80cf2248[0x54 / 4];
    }

    center = obj->pos;
    center.y += entry->f2c;
    center.x += entry->f28;
    center.y -= lbl_80cf2248[0x84 / 4] * entry->f14;

    maxV = center;
    minV = center;

    minV.x -= scale * (lbl_80cf2248[0x38 / 4] * entry->f10);
    maxV.x += scale * (lbl_80cf2248[0x38 / 4] * entry->f10);
    maxV.y += entry->f14 * scale;

    *outMin = minV;
    *outMax = maxV;
}

void func_80c95668(void) {
    u8 * w = lbl_80f65bbc;

    if (*(s32 *)(w + 0x8c) == 1) {
        Vec3 center;
        Vec3 pMin;
        Vec3 pMax;
        Vec3 boxMin;
        Vec3 boxMax;
        s32 i;
        Rel4fc8cObj * obj;

        center.x = *(f32 *)(w + 0x4c);
        center.y = *(f32 *)(w + 0x50) + lbl_80cf2248[0x38 / 4] * *(f32 *)(w + 0xbc);
        center.z = *(f32 *)(w + 0x54);
        center.y += lbl_80cf2248[0x12c / 4] * *(f32 *)(w + 0xbc);

        pMin = center;
        pMax = center;
        pMin.x -= lbl_80cf2248[0x54 / 4] * (lbl_80cf2248[0x38 / 4] * *(f32 *)(w + 0xb8));
        pMax.x += lbl_80cf2248[0x54 / 4] * (lbl_80cf2248[0x38 / 4] * *(f32 *)(w + 0xb8));
        pMin.y -= lbl_80cf2248[0x54 / 4] * (lbl_80cf2248[0x38 / 4] * *(f32 *)(w + 0xbc));
        pMax.y += lbl_80cf2248[0x54 / 4] * (lbl_80cf2248[0x38 / 4] * *(f32 *)(w + 0xbc));

        boxMin = pMin;
        boxMax = pMax;

        obj = (Rel4fc8cObj *)(w + 0x350);
        for (i = 0; i < 300; i++, obj++) {
            if ((obj->flags & 1) && !(obj->flags & 0x80000000u)) {
                Vec3 oMin;
                Vec3 oMax;
                s32 type = obj->type;

                func_80c95588(obj, &oMin, &oMax);
                if (boxMin.x <= oMax.x && boxMax.x >= oMin.x &&
                    boxMin.y <= oMax.y && boxMax.y >= oMin.y) {
                    if (*(f32 *)(w + 0xa0) <= lbl_80cf2248[0x0c / 4] ||
                        (lbl_80e58370[type].flags & 1)) {
                        if (obj->cb != NULL) {
                            obj->cb(obj);
                            return;
                        }
                    }
                }
            }
        }
    }
}

s32 func_80c95804(void) {
    u8 * w = lbl_80f65bbc;

    switch (*(s32 *)(w + 0x00)) {
        case 0x10000000:
            (*(s32 *)(w + 0x00))++;
            *(s32 *)(w + 0x94) = ((s32)(lbl_80cf2248[0x6c / 4] * *(f32 *)(lbl_80f65bbc + 0x14)) / 10) * 10;
            *(s32 *)(w + 0x98) = func_80ca3b4c(w + 0xc4) * 100;
            *(s32 *)(w + 0x9c) = *(s32 *)(w + 0x90);
            *(f32 *)(lbl_80f65bbc + 0x7138) = lbl_80cf2248[0x94 / 4];
            *(f32 *)(lbl_80f65bbc + 0x08) = lbl_80cf2248[0x0c / 4];
        case 0x10000001:
            *(f32 *)(lbl_80f65bbc + 0x08) += *(f32 *)(lbl_80f65bbc + 0x30);
            if (*(f32 *)(lbl_80f65bbc + 0x08) < lbl_80cf2248[0x38 / 4]) {
                *(f32 *)(lbl_80f65bbc + 0x7138) = intplGetValue(
                    5, lbl_80cf2248[0x94 / 4], lbl_80cf2248[0x0c / 4],
                    (s32)(lbl_80cf2248[0x4c / 4] * *(f32 *)(lbl_80f65bbc + 0x08)), 0x200
                );
            } else {
                *(f32 *)(lbl_80f65bbc + 0x7138) = lbl_80cf2248[0x0c / 4];
                (*(s32 *)(lbl_80f65bbc + 0x00))++;
            }
            break;
        case 0x10000002:
            if (wpadGetButtonsPressed(0) & 0xd00) {
                (*(s32 *)(lbl_80f65bbc + 0x00))++;
                *(f32 *)(lbl_80f65bbc + 0x7138) = lbl_80cf2248[0x0c / 4];
                *(f32 *)(lbl_80f65bbc + 0x08) = lbl_80cf2248[0x0c / 4];
                spsndBGMOff_f_d_alt(1, 1000);
            }
            break;
        case 0x10000003:
            *(f32 *)(w + 0x08) += *(f32 *)(w + 0x30);
            if (*(f32 *)(lbl_80f65bbc + 0x08) < lbl_80cf2248[0x38 / 4]) {
                *(f32 *)(lbl_80f65bbc + 0x7138) = intplGetValue(
                    2, lbl_80cf2248[0x0c / 4], lbl_80cf2248[0x9c / 4],
                    (s32)(lbl_80cf2248[0x4c / 4] * *(f32 *)(lbl_80f65bbc + 0x08)), 0x200
                );
            } else {
                *(f32 *)(lbl_80f65bbc + 0x7138) = lbl_80cf2248[0x9c / 4];
                return 0;
            }
            break;
    }

    dispEntry(0xb, 5, lbl_80cf2248[0xf8 / 4], (void *)func_80c95a5c, NULL);
    return 1;
}

}
