#include <common.h>
#include <spm/animdrv.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <spm/memory.h>

extern "C" {

typedef struct {
    f32 f00;
    u8 pad04[0xc];
    s32 f10;
    s32 f14;
    s32 f18;
} Rel435ccSlot; // size 0x1c

typedef struct {
    s32 id;         // 0x00
    u8 pad04[8];    // 0x04
    s32 f0c;        // 0x0c
    s32 f10;        // 0x10
    u8 pad14[8];    // 0x14
    s32 f1c;        // 0x1c
    u8 pad20[0xc4]; // 0x20
} Rel435ccObj;      // size 0xe4

extern u8 *lbl_80f65bac;
extern s32 lbl_80f65ba0;
extern const f32 lbl_80cf17b8[];

void func_80ca6c14(void *);
void func_80ca8080(void *);

s32 func_80c88ec8(f32 val, s32 a, s32 b, s32 c);
s32 func_80c88f2c(EvtEntry *evt, s32 isFirstCall);

s32 func_80c88ec8(f32 val, s32 a, s32 b, s32 c) {
    Rel435ccSlot *p = (Rel435ccSlot *)(lbl_80f65bac + 0x4c8);
    s32 i;
    if (val <= lbl_80cf17b8[0]) {
        return 0;
    }
    for (i = 0; i < 500; i++, p++) {
        if (p->f00 > lbl_80cf17b8[0]) {
            continue;
        }
        p->f00 = val;
        p->f10 = a;
        p->f14 = b;
        p->f18 = c;
        return 1;
    }
    return 0;
}

s32 func_80c88f2c(EvtEntry *evt, s32 isFirstCall) {
    Rel435ccObj *p;
    s32 i;
    (void)evt;
    (void)isFirstCall;

    marioGetPtr();
    lbl_80f65ba0 = *(s32 *)(lbl_80f65bac + 0x1f8ec);

    p = (Rel435ccObj *)(lbl_80f65bac + 0x3b78);
    for (i = 0; i < 500; i++, p++) {
        if (p->id > 0) {
            p->f0c = 0;
            if (p->f10 != -1) {
                animPoseRelease(p->f10);
                p->f10 = -1;
            }
            if (p->f1c != 0) {
                evtDeleteID(p->f1c);
                p->f1c = 0;
            }
            p->id = 0;
        }
    }

    if (*(s32 *)(lbl_80f65bac + 0x202c4) != -1) {
        animPoseRelease(*(s32 *)(lbl_80f65bac + 0x202c4));
        *(s32 *)(lbl_80f65bac + 0x202c4) = -1;
    }
    if (*(s32 *)(lbl_80f65bac + 0x202c8) != -1) {
        animPoseRelease(*(s32 *)(lbl_80f65bac + 0x202c8));
        *(s32 *)(lbl_80f65bac + 0x202c8) = -1;
    }

    func_80ca6c14(lbl_80f65bac + 0x1fa8c);
    func_80ca8080(lbl_80f65bac + 0x2025c);
    __memFree(1, lbl_80f65bac);
    lbl_80f65bac = NULL;
    return 2;
}

}
