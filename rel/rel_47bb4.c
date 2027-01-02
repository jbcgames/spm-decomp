#include <common.h>
#include <spm/evtmgr.h>

extern "C" {

extern u8 *lbl_80f65bac;

s32 func_80c8d4b0(EvtEntry *e, s32 firstCall);
s32 func_80c8d5bc(EvtEntry *e, s32 firstCall);
s32 func_80c8d6c8(EvtEntry *e, s32 firstCall);
s32 func_80c8d7c8(EvtEntry *e, s32 firstCall);

typedef struct {
    s32 id;         // 0x00
    u8 pad04[8];    // 0x04
    u32 flags;      // 0x0c
    u8 pad10[8];    // 0x10
    s32 f18;        // 0x18
    u8 pad1c[0x20]; // 0x1c
    s32 f3c;        // 0x3c
    u8 pad40[0xa4]; // 0x40
} Rel47bb4Obj;      // size 0xe4

static Rel47bb4Obj *findObj(s32 id) {
    Rel47bb4Obj *p = (Rel47bb4Obj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    for (i = 0; i < 500; i++, p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

s32 func_80c8d4b0(EvtEntry *e, s32 firstCall) {
    Rel47bb4Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    if (firstCall) {
        obj->f18 = 3;
        return 0;
    }
    if (obj->f3c != 0) {
        return 0;
    }
    obj->flags |= 0x8000;
    return 2;
}

s32 func_80c8d5bc(EvtEntry *e, s32 firstCall) {
    Rel47bb4Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    if (firstCall) {
        obj->f18 = 3;
        obj->flags |= 2;
        return 0;
    }
    if (obj->f3c != 0) {
        return 0;
    }
    return 2;
}

s32 func_80c8d6c8(EvtEntry *e, s32 firstCall) {
    Rel47bb4Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    if (obj->flags & 4) {
        obj->flags &= ~4;
        (*(s32 *)(lbl_80f65bac + 0x1f8dc))--;
    }
    return 2;
}

s32 func_80c8d7c8(EvtEntry *e, s32 firstCall) {
    u32 mask = *(u32 *)e->pCurData;
    Rel47bb4Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    obj->flags |= mask;
    return 2;
}

}
