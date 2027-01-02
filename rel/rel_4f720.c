#include <common.h>
#include <msl/string.h>

extern "C" {

typedef struct Rel4f720Vec {
    f32 x;
    f32 y;
    f32 z;
} Rel4f720Vec;

typedef struct Rel4f720Wave {
    f32 time;
    s32 type;
    f32 speed;
} Rel4f720Wave;

typedef struct Rel4f720Obj {
    s32 id;
    u32 flags;
    s32 poseId;
    Rel4f720Vec pos;
    s32 type;
    f32 scale;
    u8 pad_20[0x0c];
    f32 f2c;
    f32 f30;
    f32 f34;
    u32 u38;
    u32 u3c;
    u8 pad_40[0x08];
    s32 shadowId;
} Rel4f720Obj;

typedef struct Rel4f720Def {
    u32 u00;
    const char * modelName;
    const char * animName;
    s32 score;
    f32 width;
    f32 height;
    u32 u18;
    f32 f1c;
    f32 f20;
    f32 f24;
    u8 pad_28[0x10];
    u32 u38;
    u32 u3c;
} Rel4f720Def;

extern u8 * lbl_80f65bbc;
extern const f32 lbl_80cf2248[];
extern Rel4f720Def lbl_80e58370[];
extern Rel4f720Vec lbl_80cf1df8;
extern Rel4f720Vec lbl_80cf1e04;

f32 frand(f32 max);
s32 animPoseEntry(const char * name, s32 type);
const char * func_801bfc14(const char * name, s32 p2);
void animPoseSetAnim(s32 id, const char * anim, s32 force);
s32 func_800af9d8(s32 p1);
void func_800afaec(s32 id, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz);
void func_80c94268(s32 waveIdx);

void func_80c9501c(void);

void func_80c9501c(void) {
    s32 placed;
    Rel4f720Obj * slot;
    Rel4f720Wave * wave;
    s32 i;
    s32 allDone = 1;
    u8 * w0 = lbl_80f65bbc;
    wave = (Rel4f720Wave *)(w0 + 0x5c64);
    if (*(s32 *)(w0 + 0x7230) == 0) {
        return;
    }
    for (i = 0; i < 256; i++, wave++) {
        if (wave->time <= lbl_80cf2248[0x0c / 4]) {
            continue;
        }
        allDone = 0;
        u8 * w = lbl_80f65bbc;
        if (*(f32 *)(w + 0x0c) < wave->time) {
            continue;
        }

        s32 k;
        s32 canSpawn = 1;
        if (lbl_80e58370[wave->type].u00 & 2) {
            Rel4f720Obj * o = (Rel4f720Obj *)(w + 0x350);
            for (k = 0; k < 300; k++, o++) {
                if ((o->flags & 1) && (lbl_80e58370[o->type].u00 & 2)) {
                    canSpawn = 0;
                    break;
                }
            }
        }
        if (!canSpawn) {
            continue;
        }

        slot = (Rel4f720Obj *)(w + 0x350);
        placed = 0;
        s32 j;
        for (j = 0; j < 300; j++, slot++) {
            if (slot->flags & 1) {
                continue;
            }
            memset(slot, 0, sizeof(Rel4f720Obj));
            s32 tries = 100;
            Rel4f720Vec pos;
            do {
                tries--;
                if (lbl_80e58370[wave->type].u00 & 1) {
                    Rel4f720Vec v = lbl_80cf1df8;
                    v.x = frand(lbl_80cf2248[0x124 / 4]) - lbl_80cf2248[0x128 / 4];
                    pos.x = v.x;
                    pos.y = v.y;
                    pos.z = v.z;
                } else {
                    Rel4f720Vec v = lbl_80cf1e04;
                    v.x = frand(lbl_80cf2248[0x60 / 4]) - lbl_80cf2248[0x40 / 4];
                    pos.x = v.x;
                    pos.y = v.y;
                    pos.z = v.z;
                }

                s32 overlap = 0;
                s32 m;
                Rel4f720Obj * o2 = (Rel4f720Obj *)(lbl_80f65bbc + 0x350);
                for (m = 0; m < 300; m++, o2++) {
                    if (!(o2->flags & 1)) {
                        continue;
                    }
                    if (__fabsf(pos.y - o2->pos.y) < lbl_80cf2248[0x38 / 4] * (lbl_80e58370[wave->type].height + lbl_80e58370[o2->type].height) + lbl_80cf2248[0xfc / 4]) {
                        overlap = 1;
                        break;
                    }
                    if (__fabsf(pos.x - o2->pos.x) < lbl_80cf2248[0x38 / 4] * (lbl_80e58370[wave->type].width + lbl_80e58370[o2->type].width) + lbl_80cf2248[0xfc / 4]) {
                        overlap = 1;
                        break;
                    }
                }
                if (!overlap) {
                    placed = 1;
                    break;
                }
            } while (tries > 0);

            if (!placed) {
                break;
            }

            wave->time = lbl_80cf2248[0x0c / 4];
            if (*(f32 *)(lbl_80f65bbc + 0x713c) > lbl_80cf2248[0x0c / 4] && !(lbl_80e58370[wave->type].u00 & 1)) {
                break;
            }

            slot->flags = 1;
            slot->id = *(s32 *)(lbl_80f65bbc + 0x5c60);
            (*(s32 *)(lbl_80f65bbc + 0x5c60))++;
            if (*(s32 *)(lbl_80f65bbc + 0x5c60) > 100000) {
                *(s32 *)(lbl_80f65bbc + 0x5c60) = 1;
            }
            slot->type = wave->type;
            Rel4f720Def * def = &lbl_80e58370[slot->type];
            slot->poseId = animPoseEntry(def->modelName, 0);
            animPoseSetAnim(slot->poseId, func_801bfc14(def->animName, 0), 1);
            slot->pos.x = pos.x;
            slot->pos.y = pos.y;
            slot->pos.z = pos.z;
            slot->scale = wave->speed;
            slot->f2c = def->f1c;
            slot->f30 = def->f20;
            slot->f34 = def->f24;
            slot->u38 = def->u38;
            slot->u3c = def->u3c;
            if (lbl_80e58370[slot->type].u00 & 1) {
                slot->shadowId = func_800af9d8(0);
                func_800afaec(slot->shadowId, slot->pos.x, slot->pos.y, slot->pos.z,
                    lbl_80cf2248[0xe8 / 4], lbl_80cf2248[0xe8 / 4], lbl_80cf2248[0xe8 / 4]);
            }
            break;
        }
    }

    if (allDone) {
        func_80c94268((*(s32 *)(lbl_80f65bbc + 0x7180))++);
    }
}

}
