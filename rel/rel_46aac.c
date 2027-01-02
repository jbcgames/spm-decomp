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
    u8 pada8[0x2c]; // 0xa8
    f32 fd4;        // 0xd4
    f32 fd8;        // 0xd8
    f32 fdc;        // 0xdc
    u8 pade0[4];    // 0xe0
} Rel46aacObj;      // size 0xe4

s32 func_80c8c3a8(EvtEntry *e, s32 firstCall);

static Rel46aacObj *findObj(s32 id) {
    Rel46aacObj *p = (Rel46aacObj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    for (i = 0; i < 500; i++, p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

s32 func_80c8c3a8(EvtEntry *e, s32 firstCall) {
    Rel46aacObj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    obj->pos.x += obj->fd4 * *(f32 *)(lbl_80f65bac + 0x20);
    obj->pos.y += obj->fd8 * *(f32 *)(lbl_80f65bac + 0x20);
    if (obj->pos.x < lbl_80cf17b8[48] && obj->fd4 < lbl_80cf17b8[0]) {
        return 2;
    }
    if (obj->pos.x > lbl_80cf17b8[22] && obj->fd4 > lbl_80cf17b8[0]) {
        return 2;
    }
    if (obj->fd4 < lbl_80cf17b8[0] && obj->fa4 > 0) {
        obj->fa4 = (s32)((f32)obj->fa4 * lbl_80cf17b8[6]);
    }
    if (obj->fd4 > lbl_80cf17b8[0] && obj->fa4 < 0) {
        obj->fa4 = (s32)((f32)obj->fa4 * lbl_80cf17b8[6]);
    }
    return 0;
}

}
