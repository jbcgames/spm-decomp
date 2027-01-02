#include <common.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

typedef struct Rel487d0Obj {
    s32 id;
    u8 pad_04[0x1c];
    s32 type;
    Vec3 pos;
    u8 pad_30[0x6c];
    s32 subIdx;
    u8 pad_a0[0x08];
    f32 scale;
    u8 pad_ac[0x38];
} Rel487d0Obj;

typedef struct Rel487d0Sub {
    u8 pad_00[0x44];
    s32 score;
    u8 pad_48[0x200];
} Rel487d0Sub;

typedef struct Rel487d0SubFull {
    u8 pad_00[0x44];
    s32 score;
    u8 pad_48[0x234];
    s32 combo;
} Rel487d0SubFull;

typedef struct Rel487d0TypeInfo {
    u8 pad_00[0x0c];
    s32 score;
    f32 width;
    f32 height;
    u8 pad_18[0x24];
} Rel487d0TypeInfo;

extern u8 * lbl_80f65bac;
extern const f32 lbl_80cf17b8[];
extern const f64 lbl_80cf18c8[];
extern char lbl_80cf1448[];
extern Rel487d0TypeInfo lbl_80e56fc0[];

void func_80ca3dc4(void * param1, s32 score);
void getScreenPoint(const Vec3 * world, Vec3 * screen);
void func_80ca6ca0(void * param1, Vec3 screen, s32 pts);
u32 spsndSFXOn_3D(const char * name, const Vec3 * pos);
void func_80c9d7e0(s32 bonus, f32 a, f32 b, f32 c, f32 d);

s32 func_80c8e0cc(EvtEntry * entry, s32 firstCall);

static inline Rel487d0Obj * findObj(s32 id) {
    Rel487d0Obj * p = (Rel487d0Obj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    for (i = 0; i < 500; i++, p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

static inline void getObjBounds(Rel487d0Obj * obj, Vec3 * outMin, Vec3 * outMax) {
    Vec3 center = obj->pos;
    f32 w = lbl_80e56fc0[obj->type].width;
    f32 h = lbl_80e56fc0[obj->type].height;
    center.y += lbl_80cf17b8[0x24 / 4] * h;
    *outMin = center;
    *outMax = center;
    outMin->x -= lbl_80cf17b8[0x24 / 4] * w * obj->scale + lbl_80cf17b8[0x30 / 4];
    outMax->x += lbl_80cf17b8[0x24 / 4] * w * obj->scale + lbl_80cf17b8[0x30 / 4];
    outMin->y -= lbl_80cf17b8[0x24 / 4] * h * obj->scale + lbl_80cf17b8[0x30 / 4];
    outMax->y += lbl_80cf17b8[0x24 / 4] * h * obj->scale + lbl_80cf17b8[0x30 / 4];
}

s32 func_80c8e0cc(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    Rel487d0Obj * obj = findObj(*(s32 *)((u8 *)entry + 0x74));
    u8 * subBase = lbl_80f65bac + obj->subIdx * 0x248;
    s32 pts = lbl_80e56fc0[obj->type].score;
    s32 bonus = -1;
    s32 combo = *(s32 *)(subBase + 0x27c);

    if (combo >= 2) {
        f64 mul;
        switch (combo) {
            case 2:
                bonus = 0;
                mul = lbl_80cf18c8[0x18 / 8];
                break;
            case 3:
                bonus = 1;
                mul = lbl_80cf18c8[0x20 / 8];
                break;
            case 4:
                bonus = 2;
                mul = lbl_80cf18c8[0x28 / 8];
                break;
            case 5:
                bonus = 3;
                mul = lbl_80cf18c8[0x30 / 8];
                break;
            default:
                bonus = 4;
                mul = lbl_80cf18c8[0];
                break;
        }
        pts = (s32)((f64)pts * mul);
    }

    *(s32 *)(subBase + 0x44) += pts;
    if (*(s32 *)(subBase + 0x44) < 0) {
        *(s32 *)(subBase + 0x44) = 0;
    }
    func_80ca3dc4(lbl_80f65bac + 0x1f8ec, *(s32 *)(subBase + 0x44));
    *(s32 *)(lbl_80f65bac + 0x1f8d0) += pts;

    {
        Vec3 popup;
        Vec3 minVec;
        Vec3 maxVec;
        Vec3 scrMin;
        Vec3 scrMax;

        getObjBounds(obj, &minVec, &maxVec);
        getScreenPoint(&minVec, &scrMin);
        getScreenPoint(&maxVec, &scrMax);

        popup.z = scrMin.z;
        popup.x = lbl_80cf17b8[0x24 / 4] * (scrMin.x + scrMax.x);
        popup.y = scrMin.y + lbl_80cf17b8[0xd8 / 4];
        func_80ca6ca0(lbl_80f65bac + 0x1fa8c, popup, pts);
    }

    if (pts < 0) {
        spsndSFXOn_3D(lbl_80cf1448 + 0x1c8, &obj->pos);
    }
    if (bonus >= 0) {
        func_80c9d7e0(
            bonus,
            lbl_80cf17b8[0xdc / 4],
            lbl_80cf17b8[0xe0 / 4],
            lbl_80cf17b8[0x68 / 4],
            lbl_80cf17b8[0x2c / 4]
        );
    }

    return 2;
}

}
