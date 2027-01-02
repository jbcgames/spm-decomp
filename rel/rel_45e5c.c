#define PSMTXConcat _unused_PSMTXConcat
#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/animdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/icondrv.h>

extern "C" {
#undef PSMTXConcat
void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);

extern u8 *lbl_80f65bac;
extern const f32 lbl_80cf17b8[];
extern const GXColor lbl_80cf1438;

typedef struct {
    s32 id;         // 0x00
    u8 pad04[0xdc]; // 0x04
    s32 fe0;        // 0xe0
} Rel45e5cObj;      // size 0xe4

void func_80c8b758(s32 camId, void *param);
s32 func_80c8b94c(EvtEntry *e, s32 firstCall);

static Rel45e5cObj *findObj(s32 id) {
    Rel45e5cObj *p = (Rel45e5cObj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    for (i = 0; i < 500; i++, p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

void func_80c8b758(s32 camId, void *param) {
    s32 *p = (s32 *)param;
    Mtx34 mt;
    Mtx34 ms;
    (void)camId;
    PSMTXTrans(mt, (f32)p[0x21], (f32)p[0x22], (f32)p[0x23]);
    PSMTXScale(ms, lbl_80cf17b8[9], lbl_80cf17b8[9], lbl_80cf17b8[12]);
    switch (p[0x24]) {
        case 2:
            PSMTXConcat(mt, ms, mt);
            animPoseDrawMtx(*(s32 *)(lbl_80f65bac + 0x202c4), mt, 1, lbl_80cf17b8[0], lbl_80cf17b8[31]);
            animPoseDrawMtx(*(s32 *)(lbl_80f65bac + 0x202c4), mt, 2, lbl_80cf17b8[0], lbl_80cf17b8[31]);
            animPoseDrawMtx(*(s32 *)(lbl_80f65bac + 0x202c4), mt, 3, lbl_80cf17b8[0], lbl_80cf17b8[31]);
            break;
        case 1:
            PSMTXConcat(mt, ms, mt);
            animPoseDrawMtx(*(s32 *)(lbl_80f65bac + 0x202c8), mt, 1, lbl_80cf17b8[0], lbl_80cf17b8[31]);
            animPoseDrawMtx(*(s32 *)(lbl_80f65bac + 0x202c8), mt, 2, lbl_80cf17b8[0], lbl_80cf17b8[31]);
            animPoseDrawMtx(*(s32 *)(lbl_80f65bac + 0x202c8), mt, 3, lbl_80cf17b8[0], lbl_80cf17b8[31]);
            break;
        default: {
            GXColor col = lbl_80cf1438;
            iconDispGxCol(mt, 0, 100, col);
            break;
        }
    }
}

s32 func_80c8b94c(EvtEntry *e, s32 firstCall) {
    s32 var = *(s32 *)e->pCurData;
    Rel45e5cObj *obj = findObj(*(s32 *)((u8 *)e + 0x74));
    (void)firstCall;
    evtSetValue(e, var, obj->fe0);
    return 2;
}

}
