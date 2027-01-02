#include <common.h>
#include <msl/math.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

typedef struct Rel57794Obj {
    u8 pad_00[0x0c];
    Vec3 pos;
    u8 pad_18[0x28];
    u32 flags;
    u8 pad_44[0x04];
    Vec3 startPos;
    Vec3 endPos;
} Rel57794Obj;

extern s32 lbl_80f65bc0;
extern s32 lbl_80f65bc8;
extern u8 * lbl_80f65bcc;
extern const f32 lbl_80cf2810[];
extern const char lbl_80cf25bc[];

f32 intplGetValue(s32 mode, f32 start, f32 end, s32 cur, s32 max);
void func_8024e7f4(s32 a, s32 b, f32 x, f32 y, f32 z);
void func_800b7678(s32 a, f32 x, f32 y, f32 z);
void func_800a65c0(s32 a, f32 x, f32 y, f32 z, f32 w);
u32 spsndSFXOn(const char * name);
void func_80ca3af0(void * param1);
void func_80ca3dc4(void * param1, s32 score);
void getScreenPoint(const Vec3 * world, Vec3 * screen);
void func_80ca6ca0(void * param1, Vec3 screen, s32 pts);

s32 func_80c9d090(EvtEntry * entry, s32 firstCall);
s32 func_80c9d0c4(EvtEntry * entry, s32 firstCall);
s32 func_80c9d0f8(s32 x);
s32 func_80c9d150(EvtEntry * entry, s32 firstCall);
s32 func_80c9d404(EvtEntry * entry, s32 firstCall);

s32 func_80c9d090(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    evtSetValue(entry, entry->pCurData[0], lbl_80f65bc0);
    return 2;
}

s32 func_80c9d0c4(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    evtSetValue(entry, entry->pCurData[0], lbl_80f65bc8);
    return 2;
}

s32 func_80c9d0f8(s32 x) {
    if (x <= 6) return 0;
    if (x <= 8) return 1;
    if (x <= 10) return 2;
    if (x <= 12) return 3;
    if (x <= 14) return 4;
    return 5;
}

s32 func_80c9d150(EvtEntry * entry, s32 firstCall) {
    Rel57794Obj * obj = *(Rel57794Obj **)((u8 *)entry + 0x74);

    if (lbl_80f65bcc == NULL) {
        return 2;
    }

    if (firstCall) {
        *(f32 *)((u8 *)entry + 0x78) = lbl_80cf2810[0x10 / 4];
        *(f32 *)((u8 *)entry + 0x7c) = lbl_80cf2810[0x10 / 4];
        obj->pos.z = lbl_80cf2810[0x9c / 4];
        obj->startPos.x = obj->pos.x;
        obj->startPos.y = obj->pos.y;
        obj->startPos.z = lbl_80cf2810[0x9c / 4];
        obj->endPos.z = lbl_80cf2810[0x9c / 4];
        obj->endPos.x = lbl_80cf2810[0x10 / 4];
        obj->endPos.y = lbl_80cf2810[0x6c / 4];
    }

    if (*(f32 *)(lbl_80f65bcc + 0x28) <= lbl_80cf2810[0x10 / 4]) {
        return 0;
    }

    *(f32 *)((u8 *)entry + 0x7c) = *(f32 *)((u8 *)entry + 0x78);
    *(f32 *)((u8 *)entry + 0x78) += *(f32 *)(lbl_80f65bcc + 0x28);

    if (*(f32 *)((u8 *)entry + 0x78) < lbl_80cf2810[0x0c / 4]) {
        obj->pos.x = intplGetValue(
            0, obj->startPos.x, obj->endPos.x,
            (s32)(lbl_80cf2810[0x1c / 4] * *(f32 *)((u8 *)entry + 0x78)), 0x400
        );
        obj->pos.y = intplGetValue(
            0, obj->startPos.y, obj->endPos.y,
            (s32)(lbl_80cf2810[0x1c / 4] * *(f32 *)((u8 *)entry + 0x78)), 0x400
        );
        obj->pos.y += lbl_80cf2810[0xe8 / 4] * (f32)sin(
            lbl_80cf2810[0x94 / 4] * (lbl_80cf2810[0x34 / 4] * *(f32 *)((u8 *)entry + 0x78))
        );
    } else {
        obj->pos.x = obj->endPos.x;
        obj->pos.y = obj->endPos.y;
        obj->pos.z = obj->endPos.z;
    }

    if (*(f32 *)((u8 *)entry + 0x78) >= lbl_80cf2810[0x0c / 4] &&
        *(f32 *)((u8 *)entry + 0x7c) < lbl_80cf2810[0x0c / 4]) {
        func_8024e7f4(0, 5, obj->pos.x, obj->pos.y, obj->pos.z - lbl_80cf2810[0xec / 4]);
        spsndSFXOn(lbl_80cf25bc + 0x226);
        func_80ca3af0(lbl_80f65bcc + 0x910);
        *(s32 *)(lbl_80f65bcc + 0xb38) += 3000;
        func_80ca3dc4(lbl_80f65bcc + 0xc34, *(s32 *)(lbl_80f65bcc + 0xb38));
        {
            Vec3 p = obj->pos;
            p.y += lbl_80cf2810[0xf0 / 4];
            getScreenPoint(&p, &p);
            func_80ca6ca0(lbl_80f65bcc + 0xc60, p, 3000);
        }
    }

    if (*(f32 *)((u8 *)entry + 0x78) >= lbl_80cf2810[0x4c / 4]) {
        obj->flags &= ~1u;
        return 2;
    }
    return 0;
}

s32 func_80c9d404(EvtEntry * entry, s32 firstCall) {
    Rel57794Obj * obj = *(Rel57794Obj **)((u8 *)entry + 0x74);

    if (lbl_80f65bcc == NULL) {
        return 2;
    }

    if (firstCall) {
        *(f32 *)((u8 *)entry + 0x78) = lbl_80cf2810[0x10 / 4];
        *(f32 *)((u8 *)entry + 0x7c) = lbl_80cf2810[0x10 / 4];
        obj->pos.z = lbl_80cf2810[0xf4 / 4];
        obj->startPos.x = obj->pos.x;
        obj->startPos.y = obj->pos.y;
        obj->startPos.z = lbl_80cf2810[0xf4 / 4];
        obj->endPos.z = lbl_80cf2810[0xf4 / 4];
        obj->endPos.x = lbl_80cf2810[0x10 / 4];
        obj->endPos.y = lbl_80cf2810[0x6c / 4];
    }

    if (*(f32 *)(lbl_80f65bcc + 0x28) <= lbl_80cf2810[0x10 / 4]) {
        return 0;
    }

    *(f32 *)((u8 *)entry + 0x7c) = *(f32 *)((u8 *)entry + 0x78);
    *(f32 *)((u8 *)entry + 0x78) += *(f32 *)(lbl_80f65bcc + 0x28);

    if (*(f32 *)((u8 *)entry + 0x78) < lbl_80cf2810[0x0c / 4]) {
        obj->pos.x = intplGetValue(
            0, obj->startPos.x, obj->endPos.x,
            (s32)(lbl_80cf2810[0x1c / 4] * *(f32 *)((u8 *)entry + 0x78)), 0x400
        );
        obj->pos.y = intplGetValue(
            0, obj->startPos.y, obj->endPos.y,
            (s32)(lbl_80cf2810[0x1c / 4] * *(f32 *)((u8 *)entry + 0x78)), 0x400
        );
        obj->pos.y += lbl_80cf2810[0xe8 / 4] * (f32)sin(
            lbl_80cf2810[0x94 / 4] * (lbl_80cf2810[0x34 / 4] * *(f32 *)((u8 *)entry + 0x78))
        );
    } else {
        obj->pos.x = obj->endPos.x;
        obj->pos.y = obj->endPos.y;
        obj->pos.z = obj->endPos.z;
    }

    if (*(f32 *)((u8 *)entry + 0x78) >= lbl_80cf2810[0x0c / 4] &&
        *(f32 *)((u8 *)entry + 0x7c) < lbl_80cf2810[0x0c / 4]) {
        func_800b7678(0x66, obj->pos.x, obj->pos.y, obj->pos.z - lbl_80cf2810[0x6c / 4]);
        func_800a65c0(0x40, obj->pos.x, obj->pos.y, obj->pos.z - lbl_80cf2810[0x6c / 4], lbl_80cf2810[0x0c / 4]);
        spsndSFXOn(lbl_80cf25bc + 0x23e);
        *(s32 *)(lbl_80f65bcc + 0xb38) += 3000;
        func_80ca3dc4(lbl_80f65bcc + 0xc34, *(s32 *)(lbl_80f65bcc + 0xb38));
        {
            Vec3 p = obj->pos;
            p.y += lbl_80cf2810[0xf0 / 4];
            getScreenPoint(&p, &p);
            func_80ca6ca0(lbl_80f65bcc + 0xc60, p, 3000);
        }
    }

    if (*(f32 *)((u8 *)entry + 0x78) >= lbl_80cf2810[0x4c / 4]) {
        *(s32 *)(lbl_80f65bcc + 0x1514) = 1;
        obj->flags &= ~1u;
        return 2;
    }
    return 0;
}

}
