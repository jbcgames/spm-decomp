#include <common.h>
#include <msl/string.h>

extern "C" {

typedef struct Rel4e0e0Vec {
    f32 x;
    f32 y;
    f32 z;
} Rel4e0e0Vec;

typedef struct Rel4e0e0Obj {
    s32 id;
    u32 flags;
    s32 poseId;
    Rel4e0e0Vec pos;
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
} Rel4e0e0Obj;

typedef struct Rel4e0e0Def {
    u32 u00;
    const char * modelName;
    const char * animName;
    s32 score;
    u32 u10;
    f32 height;
    u32 u18;
    f32 f1c;
    f32 f20;
    f32 f24;
    u8 pad_28[0x10];
    u32 u38;
    u32 u3c;
} Rel4e0e0Def;

extern u8 * lbl_80f65bbc;
extern const f32 lbl_80cf2248[];
extern const char lbl_80cf1e34[];
extern Rel4e0e0Def lbl_80e58370[];

void func_80ca3dc4(void * p1, s32 score);
void getScreenPoint(const Rel4e0e0Vec * in, Rel4e0e0Vec * out);
void func_80ca6ca0(void * p1, Rel4e0e0Vec pos, s32 score);
void func_800c7944(s32 type, f32 x, f32 y, f32 z, f32 scale);
void spsndSFXOn_3D(const char * name, const Rel4e0e0Vec * pos);
s32 irand(s32 max);
s32 animPoseEntry(const char * name, s32 type);
const char * func_801bfc14(const char * name, s32 p2);
void animPoseSetAnim(s32 id, const char * anim, s32 force);
s32 func_800af9d8(s32 p1);
void func_800afaec(s32 id, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz);

void func_80c939dc(s32 arg0, s32 arg1, s32 arg2);

static inline void addPopup(Rel4e0e0Obj * obj, Rel4e0e0Def * def) {
    Rel4e0e0Vec scr;
    getScreenPoint(&obj->pos, &scr);
    scr.y += lbl_80cf2248[0x98 / 4];
    func_80ca6ca0(lbl_80f65bbc + 0x6958, scr, def->score);
}

void func_80c939dc(s32 arg0, s32 arg1, s32 arg2) {
    Rel4e0e0Def * def;
    s32 i;
    Rel4e0e0Obj * obj = (Rel4e0e0Obj *)(lbl_80f65bbc + 0x350);
    for (i = 0; i < 300; i++, obj++) {
        if (!(obj->flags & 1)) {
            continue;
        }
        if (obj->flags & 0x80000000) {
            continue;
        }

        s32 ok = 0;
        if (arg0 != 0) {
            ok = 1;
        } else {
            switch (obj->type) {
                case 0:
                case 1:
                case 2:
                case 3:
                    ok = 1;
                    break;
            }
        }
        if (!ok) {
            continue;
        }

        def = &lbl_80e58370[obj->type];
        Rel4e0e0Vec spawnPos;
        spawnPos.x = obj->pos.x;
        spawnPos.y = obj->pos.y;
        spawnPos.z = obj->pos.z;
        spawnPos.y = lbl_80cf2248[0x38 / 4] * def->height + spawnPos.y;
        f32 scale = obj->scale;

        if (arg2 != 0) {
            u8 * w = lbl_80f65bbc;
            s32 newScore = *(s32 *)(w + 0x90) + def->score;
            *(s32 *)(w + 0x90) = newScore;
            func_80ca3dc4(lbl_80f65bbc + 0x6864, newScore);

            addPopup(obj, def);
        }

        obj->flags |= 0x80000000;

        Rel4e0e0Vec effPos = obj->pos;
        effPos.y = lbl_80cf2248[0x38 / 4] * def->height + effPos.y;
        func_800c7944(4, effPos.x, effPos.y, effPos.z, lbl_80cf2248[0x08 / 4]);
        spsndSFXOn_3D(lbl_80cf1e34 + 0x193, &effPos);

        if (arg1 != 0) {
            s32 r = irand(89);
            s32 spawnType;
            if (r < 40) {
                spawnType = 4;
            } else {
                spawnType = (r < 70) ? 5 : 6;
            }

            Rel4e0e0Obj * slot = (Rel4e0e0Obj *)(lbl_80f65bbc + 0x350);
            s32 j;
            for (j = 0; j < 300; j++, slot++) {
                if (!(slot->flags & 1)) {
                    break;
                }
            }

            if (j < 300) {
                memset(slot, 0, sizeof(Rel4e0e0Obj));
                slot->flags = 1;
                slot->id = *(s32 *)(lbl_80f65bbc + 0x5c60);
                (*(s32 *)(lbl_80f65bbc + 0x5c60))++;
                if (*(s32 *)(lbl_80f65bbc + 0x5c60) > 100000) {
                    *(s32 *)(lbl_80f65bbc + 0x5c60) = 1;
                }
                slot->type = spawnType;
                Rel4e0e0Def * def2 = &lbl_80e58370[spawnType];
                slot->poseId = animPoseEntry(def2->modelName, 0);
                animPoseSetAnim(slot->poseId, func_801bfc14(def2->animName, 0), 1);
                slot->pos.x = spawnPos.x;
                slot->pos.y = spawnPos.y;
                slot->pos.z = spawnPos.z;
                slot->scale = scale;
                slot->f2c = def2->f1c;
                slot->f30 = def2->f20;
                slot->f34 = def2->f24;
                slot->u38 = def2->u38;
                slot->u3c = def2->u3c;
                slot->shadowId = func_800af9d8(0);
                func_800afaec(slot->shadowId, slot->pos.x, slot->pos.y, slot->pos.z,
                    lbl_80cf2248[0xe8 / 4], lbl_80cf2248[0xe8 / 4], lbl_80cf2248[0xe8 / 4]);
            }
        }
    }
}

}
