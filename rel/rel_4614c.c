#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/spmario_snd.h>

extern "C" {

typedef struct {
    const char *name;
    u8 pad04[0x10];
    f32 f14;
    u8 pad18[0x24];
} Rel4614cAnimEntry; // size 0x3c

typedef struct {
    s32 id;         // 0x00
    u8 pad04[8];    // 0x04
    s32 f0c;        // 0x0c
    u8 pad10[8];    // 0x10
    s32 f18;        // 0x18
    s32 f1c;        // 0x1c
    s32 f20;        // 0x20
    Vec3 pos;       // 0x24
    u8 pad30[0xb4]; // 0x30
} Rel4614cObj;      // size 0xe4

extern u8 *lbl_80f65bac;
extern const f32 lbl_80cf17b8[];
extern const char lbl_80cf1448[];
extern Rel4614cAnimEntry lbl_80e56fc0[];
extern EvtScriptCode lbl_80e57268[];
extern EvtScriptCode lbl_80e577f0[];

void *func_800939e0(s32, f32, f32, f32, f32);
void func_80c8b758(s32, void *);
s32 func_80ca3b4c(void *);
void func_80ca3af0(void *);
void func_800c7944(s32, f32, f32, f32, f32);
void func_8024e7f4(s32, s32, f32, f32, f32);

s32 func_80c8ba48(EvtEntry *evt, s32 isFirstCall);

s32 func_80c8ba48(EvtEntry *evt, s32 isFirstCall) {
    EvtScriptCode *args = evt->pCurData;
    f32 x = evtGetFloat(evt, args[0]);
    f32 y = evtGetFloat(evt, args[1]);
    f32 z = evtGetFloat(evt, args[2]);
    s32 type = evtGetValue(evt, args[3]);
    u8 *w = lbl_80f65bac;

    if (w == NULL) {
        return 2;
    }

    if (isFirstCall) {
        evt->tempS[1] = 0;
        evt->tempS[2] = 0;
        evt->tempS[3] = 0;
        evt->tempS[4] = (s32)x;
        evt->tempS[5] = (s32)(lbl_80cf17b8[0xb4 / 4] + y);
        evt->tempS[6] = (s32)z;
        evt->tempS[7] = type;
    }

    switch (evt->tempS[1]) {
        case 0:
            evt->tempS[1]++;
            evt->tempS[3] = (s32)func_800939e0(
                5,
                (f32)evt->tempS[4],
                (f32)(evt->tempS[5] + 10),
                (f32)(evt->tempS[6] - 10),
                lbl_80cf17b8[0]
            );
            /* fallthrough */

        case 1:
            evt->tempS[2] += (s32)(lbl_80cf17b8[0x98 / 4] * *(f32 *)(lbl_80f65bac + 0x20));
            if ((f32)evt->tempS[2] >= lbl_80cf17b8[0xb8 / 4]) {
                evt->tempS[1]++;
                effSoftDelete((EffEntry *)evt->tempS[3]);
                evt->tempS[3] = 0;
            }
            dispEntry(5, 4, lbl_80cf17b8[0], func_80c8b758, evt);
            break;

        case 2:
            switch (evt->tempS[7]) {
                case 1:
                    if (func_80ca3b4c(w + 0x54) > 0) {
                        Rel4614cObj *obj = (Rel4614cObj *)(lbl_80f65bac + 0x3b78);
                        s32 i;
                        s32 sfxCount = 0;
                        for (i = 0; i < 500; i++, obj++) {
                            if (obj->id > 0 && obj->f18 != 0 && obj->f18 != 5 &&
                                obj->f20 != 5 && obj->f20 != 6 && !(obj->f0c & 0x22)) {
                                Rel4614cAnimEntry *ae = &lbl_80e56fc0[obj->f20];
                                EvtEntry *e;
                                obj->f18 = 4;
                                e = evtEntry(lbl_80e57268, 0, 0x20);
                                e->tempS[0] = obj->id;
                                if (obj->f1c != 0) {
                                    evtDeleteID(obj->f1c);
                                }
                                obj->f1c = e->id;
                                Vec3 pos = obj->pos;
                                pos.y += lbl_80cf17b8[0x24 / 4] * ae->f14;
                                func_800c7944(4, pos.x, pos.y, pos.z, lbl_80cf17b8[0x30 / 4]);
                                sfxCount++;
                                if (sfxCount <= 1) {
                                    spsndSFXOn(lbl_80cf1448 + 0x13d);
                                    spsndSFXOn(lbl_80cf1448 + 0x14f);
                                }
                            }
                        }
                    }
                    break;

                case 2:
                    if (func_80ca3b4c(w + 0x54) > 0 && *(s32 *)(lbl_80f65bac + 0x1f8d4) == 0) {
                        spsndSFXOn(lbl_80cf1448 + 0x15e);
                        *(f32 *)(w + 0x40) = lbl_80cf17b8[0x40 / 4];
                        evtEntry(lbl_80e577f0, 0, 0x20);
                    }
                    break;

                default:
                    if (func_80ca3b4c(w + 0x54) > 0) {
                        func_80ca3af0(w + 0x54);
                        spsndSFXOn(lbl_80cf1448 + 0x16f);
                        func_8024e7f4(0, 0xb, x, y, z);
                        spsndSFXOn(lbl_80cf1448 + 0x186);
                    }
                    break;
            }
            return 2;
    }

    return 0;
}

}
