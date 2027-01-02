#include <common.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>

extern "C" {

extern u8 *lbl_80f65bac;
extern const f32 lbl_80cf17b8[];

void *func_8024e630(s32, f32, f32, f32);
void func_8024e708(void *, f32, f32, f32);

typedef struct {
    s32 id;         // 0x00
    u8 pad04[8];    // 0x04
    u32 flags;      // 0x0c
    u8 pad10[0xd4]; // 0x10
} Rel4659cObj;      // size 0xe4

s32 func_80c8be98(EvtEntry *e, s32 firstCall);
s32 func_80c8bf44(EvtEntry *e, s32 firstCall);

static Rel4659cObj *findObj(s32 id) {
    Rel4659cObj *p = (Rel4659cObj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    for (i = 0; i < 500; i++, p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

s32 func_80c8be98(EvtEntry *e, s32 firstCall) {
    if (lbl_80f65bac == NULL) {
        return 2;
    }
    if (firstCall) {
        *(void **)((u8 *)e + 0x74) = func_8024e630(0, lbl_80cf17b8[0], lbl_80cf17b8[26], lbl_80cf17b8[0]);
    }
    if (*(f32 *)(lbl_80f65bac + 0x40) > lbl_80cf17b8[0]) {
        func_8024e708(*(void **)((u8 *)e + 0x74),
                      *(f32 *)(lbl_80f65bac + 0x48),
                      *(f32 *)(lbl_80f65bac + 0x4c),
                      *(f32 *)(lbl_80f65bac + 0x50));
        return 0;
    }
    effSoftDelete(*(EffEntry **)((u8 *)e + 0x74));
    return 2;
}

s32 func_80c8bf44(EvtEntry *e, s32 firstCall) {
    Rel4659cObj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    obj->flags |= 0x10;
    return 2;
}

}
