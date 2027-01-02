#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

typedef struct Rel46728Obj {
    s32 id;
    u8 pad_04[0x20];
    f32 f24;
    f32 f28;
    u8 pad_2c[0x78];
    s32 fa4;
    f32 fa8;
    f32 fac;
    f32 fb0;
    f32 fb4;
    f32 fb8;
    f32 fbc;
    f32 fc0;
    u8 pad_c4[0x10];
    f32 fd4;
    f32 fd8;
    u8 pad_dc[0x08];
} Rel46728Obj;

extern u8 * lbl_80f65bac;
extern const f32 lbl_80cf17b8[];

s32 func_80c8c024(EvtEntry * entry, s32 firstCall);

static inline Rel46728Obj * findObj(s32 id) {
    Rel46728Obj * p = (Rel46728Obj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    for (i = 0; i < 500; i++, p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

s32 func_80c8c024(EvtEntry * entry, s32 firstCall) {
    Rel46728Obj * obj = findObj(*(s32 *)((u8 *)entry + 0x74));

    if (firstCall) {
        f32 t = obj->fa8 - lbl_80cf17b8[0x30 / 4];
        obj->fbc = t * obj->fc0;
        if (obj->fbc >= obj->fc0) {
            return 2;
        }
    }

    obj->f24 += obj->fd4 * *(f32 *)(lbl_80f65bac + 0x20);
    obj->f28 += obj->fd8 * *(f32 *)(lbl_80f65bac + 0x20);

    if (obj->f24 < lbl_80cf17b8[0xbc / 4] && obj->fd4 < lbl_80cf17b8[0]) {
        obj->fd4 *= lbl_80cf17b8[0x18 / 4];
    }
    if (obj->f24 > lbl_80cf17b8[0x60 / 4] && obj->fd4 > lbl_80cf17b8[0]) {
        obj->fd4 *= lbl_80cf17b8[0x18 / 4];
    }
    if (obj->f28 < lbl_80cf17b8[0] && obj->fd8 < lbl_80cf17b8[0]) {
        obj->fd8 *= lbl_80cf17b8[0x18 / 4];
    }
    if (obj->f28 > lbl_80cf17b8[0x60 / 4] && obj->fd8 > lbl_80cf17b8[0]) {
        obj->fd8 *= lbl_80cf17b8[0x18 / 4];
    }
    if (obj->fd4 < lbl_80cf17b8[0] && obj->fa4 > 0) {
        obj->fa4 = (s32)((f32)obj->fa4 * lbl_80cf17b8[0x18 / 4]);
    }
    if (obj->fd4 > lbl_80cf17b8[0] && obj->fa4 < 0) {
        obj->fa4 = (s32)((f32)obj->fa4 * lbl_80cf17b8[0x18 / 4]);
    }

    obj->fbc += *(f32 *)(lbl_80f65bac + 0x20);
    if (obj->fbc >= obj->fc0) {
        obj->fbc = obj->fc0;
    }

    if (obj->fb4 <= lbl_80cf17b8[0]) {
        obj->fa8 = obj->fac = obj->fb0 = lbl_80cf17b8[0x30 / 4] + obj->fbc / obj->fc0;
    } else {
        obj->fb4 = obj->fb8;
        obj->fac = obj->fa8;
        obj->fb0 = lbl_80cf17b8[0x30 / 4] + obj->fbc / obj->fc0;
    }

    if (obj->fbc >= obj->fc0) {
        return 2;
    }
    return 0;
}

}
