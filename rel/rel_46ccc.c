#include <common.h>
#include <spm/evtmgr.h>

extern "C" {

extern u8 *lbl_80f65bac;
extern const f32 lbl_80cf17b8[];

typedef struct {
    s32 id;         // 0x00
    u8 pad04[0x20]; // 0x04
    Vec3 pos;       // 0x24
    u8 pad30[0x74]; // 0x30
    s32 fa4;        // 0xa4
    f32 fa8;        // 0xa8
    f32 fac;        // 0xac
    f32 fb0;        // 0xb0
    f32 fb4;        // 0xb4
    f32 fb8;        // 0xb8
    f32 fbc;        // 0xbc
    f32 fc0;        // 0xc0
    u8 padc4[0x10]; // 0xc4
    f32 fd4;        // 0xd4
    f32 fd8;        // 0xd8
    f32 fdc;        // 0xdc
    u8 pade0[4];    // 0xe0
} Rel46cccObj;      // size 0xe4

s32 func_80c8c5c8(EvtEntry *e, s32 firstCall);

static Rel46cccObj *findObj(s32 id) {
    Rel46cccObj *p = (Rel46cccObj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    for (i = 0; i < 500; i++, p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

s32 func_80c8c5c8(EvtEntry *e, s32 firstCall) {
    Rel46cccObj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    if (firstCall) {
        obj->fc0 = lbl_80cf17b8[0x40 / 4];
        obj->fbc = obj->fa8 - lbl_80cf17b8[0x30 / 4];
        obj->fbc *= obj->fc0;
        if (obj->fbc >= lbl_80cf17b8[0x40 / 4]) {
            return 2;
        }
    }

    obj->pos.x += obj->fd4 * *(f32 *)(lbl_80f65bac + 0x20);
    obj->pos.y += obj->fd8 * *(f32 *)(lbl_80f65bac + 0x20);

    if (obj->pos.x < lbl_80cf17b8[0xc4 / 4] && obj->fd4 < lbl_80cf17b8[0]) {
        obj->fd4 *= lbl_80cf17b8[0x18 / 4];
    }
    if (obj->pos.x > lbl_80cf17b8[0xc8 / 4] && obj->fd4 > lbl_80cf17b8[0]) {
        obj->fd4 *= lbl_80cf17b8[0x18 / 4];
    }
    if (obj->pos.y < lbl_80cf17b8[0] && obj->fd8 < lbl_80cf17b8[0]) {
        obj->fd8 *= lbl_80cf17b8[0x18 / 4];
    }
    if (obj->pos.y > lbl_80cf17b8[0xc8 / 4] && obj->fd8 > lbl_80cf17b8[0]) {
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
        f32 v = lbl_80cf17b8[0x30 / 4] + (obj->fbc / obj->fc0);
        obj->fb0 = v;
        obj->fac = v;
        obj->fa8 = v;
    } else {
        obj->fb4 = obj->fb8;
        obj->fac = obj->fa8;
        obj->fb0 = lbl_80cf17b8[0x30 / 4] + (obj->fbc / obj->fc0);
    }

    if (obj->fbc >= obj->fc0) {
        return 2;
    }
    return 0;
}

}
