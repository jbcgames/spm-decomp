#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

extern u8 *lbl_80f65bac;

typedef struct {
    u8 pad00[0x14];
    f32 f14;
    u8 pad18[0x10];
    EvtScriptCode *f28;
    EvtScriptCode *f2c;
    EvtScriptCode *f30;
    EvtScriptCode *f34;
    u8 pad38[4];
} Rel47fb4Tbl; // size 0x3c

extern Rel47fb4Tbl lbl_80e56fc0[];

void func_800c7944(s32, f32, f32, f32, f32);
void func_8024e630(s32, f32, f32, f32);
void func_80ca7048(s32);

s32 func_80c8d8b0(EvtEntry *e, s32 firstCall);
s32 func_80c8dab8(EvtEntry *e, s32 firstCall);
s32 func_80c8dbf8(EvtEntry *e, s32 firstCall);
s32 func_80c8dd20(EvtEntry *e, s32 firstCall);
s32 func_80c8dd50(EvtEntry *e, s32 firstCall);
s32 func_80c8def0(EvtEntry *e, s32 firstCall);
s32 func_80c8dfd0(EvtEntry *e, s32 firstCall);

typedef struct {
    s32 id;         // 0x00
    u8 pad04[8];    // 0x04
    u32 flags;      // 0x0c
    u8 pad10[4];    // 0x10
    s32 f14;        // 0x14
    s32 f18;        // 0x18
    s32 f1c;        // 0x1c
    s32 f20;        // 0x20
    Vec3 pos;       // 0x24
    u8 pad30[0xc];  // 0x30
    s32 f3c;        // 0x3c
    f32 f40;        // 0x40
    f32 f44;        // 0x44
    u8 pad48[0x54]; // 0x48
    s32 f9c;        // 0x9c
    u8 pada0[0x44]; // 0xa0
} Rel47fb4Obj;      // size 0xe4

typedef struct {
    u8 pad00[0x40];
    f32 f40;
    u8 pad44[4];
    f32 f48;
    f32 f4c;
    f32 f50;
    u8 pad54[0x1f4];
} Rel47fb4Sub; // size 0x248

extern const f32 lbl_80cf17b8[];

static Rel47fb4Obj *findObj(s32 id) {
    Rel47fb4Obj *p = (Rel47fb4Obj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    for (i = 0; i < 500; i++, p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

s32 func_80c8d8b0(EvtEntry *e, s32 firstCall) {
    Rel47fb4Obj *self = findObj(*(s32 *)((u8 *)e + 0x74));
    Rel47fb4Obj *p = (Rel47fb4Obj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    (void)firstCall;
    for (i = 0; i < 500; i++, p++) {
        if (p->id > 0 && p->f18 != 0 && p->f18 != 5) {
            s32 type = p->f20;
            if (type != 5 && type != 6 && p != self && !(p->flags & 0x22)) {
                Rel47fb4Tbl *tbl;
                EvtEntry *ne;
                Vec3 pos;
                p->f18 = 5;
                p->f9c = self->f9c;
                tbl = &lbl_80e56fc0[type];
                ne = evtEntry(tbl->f34, 0, 0x20);
                *(s32 *)((u8 *)ne + 0x74) = p->id;
                if (p->f1c != 0) {
                    evtDeleteID(p->f1c);
                }
                p->f1c = ne->id;
                pos = p->pos;
                pos.y += 0.5f * tbl->f14;
                func_800c7944(4, pos.x, pos.y, pos.z, 1.0f);
            }
        }
    }
    return 2;
}

s32 func_80c8dab8(EvtEntry *e, s32 firstCall) {
    Rel47fb4Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    Rel47fb4Sub *sub = (Rel47fb4Sub *)lbl_80f65bac + obj->f9c;
    (void)firstCall;
    sub->f40 = 10.0f;
    func_8024e630(0, sub->f48, sub->f4c, sub->f50);
    return 2;
}

s32 func_80c8dbf8(EvtEntry *e, s32 firstCall) {
    s32 val = evtGetValue(e, *(s32 *)e->pCurData);
    Rel47fb4Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    obj->f18 = val;
    if (val == 4) {
        obj->f3c = 0;
        obj->f44 = lbl_80cf17b8[0];
        obj->f40 = lbl_80cf17b8[0];
    }
    return 2;
}

s32 func_80c8dd20(EvtEntry *e, s32 firstCall) {
    (void)firstCall;
    func_80ca7048(evtGetValue(e, *(s32 *)e->pCurData));
    return 2;
}

s32 func_80c8dd50(EvtEntry *e, s32 firstCall) {
    s32 val = evtGetValue(e, *(s32 *)e->pCurData);
    Rel47fb4Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    Rel47fb4Tbl *tbl = &lbl_80e56fc0[obj->f20];
    EvtScriptCode *script;
    EvtEntry *ne;
    (void)firstCall;
    obj->f18 = val;
    switch (val) {
        case 1:
            script = tbl->f28;
            break;
        case 4:
            script = tbl->f30;
            break;
        case 5:
            script = tbl->f34;
            break;
        case 3:
        default:
            script = tbl->f2c;
            break;
    }
    ne = evtEntry(script, 0, 0x20);
    *(s32 *)((u8 *)ne + 0x74) = obj->id;
    obj->f1c = ne->id;
    return 2;
}

s32 func_80c8def0(EvtEntry *e, s32 firstCall) {
    Rel47fb4Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    obj->flags |= 0x8000;
    return 2;
}

s32 func_80c8dfd0(EvtEntry *e, s32 firstCall) {
    s32 var = *(s32 *)e->pCurData;
    Rel47fb4Obj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    evtSetValue(e, var, obj->f14);
    return 2;
}

}
