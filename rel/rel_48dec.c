#include <common.h>
#include <msl/math.h>
#include <spm/evtmgr.h>
#include <spm/system.h>

extern "C" {

extern u8 *lbl_80f65bac;
extern const f32 lbl_80cf17b8[];
extern const f64 lbl_80cf18c8[];

typedef struct {
    u8 pad00[0x2c];
    EvtScriptCode *f2c;
    u8 pad30[0xc];
} Rel48decTbl; // size 0x3c

extern Rel48decTbl lbl_80e56fc0[];

typedef struct {
    s32 id;         // 0x00
    s32 f04;        // 0x04
    s32 f08;        // 0x08
    u32 flags;      // 0x0c
    u8 pad10[8];    // 0x10
    s32 f18;        // 0x18
    s32 f1c;        // 0x1c
    s32 f20;        // 0x20
    Vec3 pos;       // 0x24
    u8 pad30[0xc];  // 0x30
    s32 f3c;        // 0x3c
    f32 f40;        // 0x40
    u8 pad44[0x60]; // 0x44
    s32 fa4;        // 0xa4
    u8 pada8[0x1c]; // 0xa8
    s32 fc4;        // 0xc4
    u8 padc8[0x1c]; // 0xc8
} Rel48decObj;      // size 0xe4

s32 func_80c8e6e8(EvtEntry *e, s32 firstCall);
s32 func_80c8e8a0(EvtEntry *e, s32 firstCall);
s32 func_80c8eafc(EvtEntry *e, s32 firstCall);
s32 func_80c8eccc(EvtEntry *e, s32 firstCall);

static Rel48decObj *findObj(s32 id) {
    Rel48decObj *p = (Rel48decObj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    for (i = 0; i < 500; i++, p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

s32 func_80c8e6e8(EvtEntry *e, s32 firstCall) {
    Rel48decObj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    if (obj->f08 > 0) {
        Rel48decObj *other = findObj(obj->f08);
        if (other != NULL) {
            other->f04 = 0;
        }
        obj->f08 = 0;
    }
    return 2;
}

s32 func_80c8e8a0(EvtEntry *e, s32 firstCall) {
    Rel48decObj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    if (obj->f04 > 0) {
        Rel48decObj *other = findObj(obj->f04);
        if (other != NULL && other->f18 != 5) {
            Rel48decTbl *tbl = &lbl_80e56fc0[other->f20];
            EvtEntry *ne;
            other->f18 = 2;
            other->flags |= 2;
            ne = evtEntry(tbl->f2c, 0, 0x20);
            *(s32 *)((u8 *)ne + 0x74) = other->id;
            if (other->f1c != 0) {
                evtDeleteID(other->f1c);
            }
            other->f1c = ne->id;
            other->f3c = 0;
            other->f40 = lbl_80cf17b8[0];
        }
        obj->f04 = 0;
    }
    return 2;
}

s32 func_80c8eafc(EvtEntry *e, s32 firstCall) {
    Rel48decObj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    if (firstCall) {
        obj->fc4 = 0;
        if (obj->pos.y <= lbl_80cf17b8[0]) {
            obj->pos.y = lbl_80cf17b8[0];
            return 2;
        }
        *(f32 *)((u8 *)e + 0x8c) = obj->pos.y;
        *(f32 *)((u8 *)e + 0x84) = lbl_80cf17b8[0];
        *(f32 *)((u8 *)e + 0x88) = lbl_80cf17b8[9] * (lbl_80cf17b8[58] * obj->pos.y);
    }
    *(f32 *)((u8 *)e + 0x84) += *(f32 *)(lbl_80f65bac + 0x20);
    obj->pos.y = intplGetValue(2, *(f32 *)((u8 *)e + 0x8c), lbl_80cf17b8[0],
                               (s32)(lbl_80cf17b8[41] * *(f32 *)((u8 *)e + 0x84)),
                               (s32)(lbl_80cf17b8[41] * *(f32 *)((u8 *)e + 0x88)));
    if (obj->pos.y <= lbl_80cf17b8[0]) {
        obj->pos.y = lbl_80cf17b8[0];
        return 2;
    }
    return 0;
}

s32 func_80c8eccc(EvtEntry *e, s32 firstCall) {
    Rel48decObj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    if (firstCall) {
        if (obj->pos.x <= lbl_80cf17b8[0]) {
            *(f32 *)((u8 *)e + 0x84) = lbl_80cf17b8[6];
            obj->fa4 = -1;
        } else {
            *(f32 *)((u8 *)e + 0x84) = lbl_80cf17b8[12];
            obj->fa4 = 1;
        }
    }
    {
        f32 step = lbl_80cf17b8[50] * *(f32 *)(lbl_80f65bac + 0x20);
        obj->pos.x += step * *(f32 *)((u8 *)e + 0x84);
    }
    if (fabs(obj->pos.x) >= lbl_80cf18c8[7]) {
        return 2;
    }
    return 0;
}

}
