#include <common.h>
#include <spm/camdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/spmario.h>
#include <wii/mtx.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {
extern const char *lbl_80de31f8[];

s32 func_80c6c028(EvtEntry *evt, bool isFirstCall);
s32 func_80c6c118(void);

s32 func_80c6c028(EvtEntry *evt, bool isFirstCall) {
    s32 *args = evt->pCurData;
    const char *n1 = (const char *)evtGetValue(evt, args[0]);
    const char *n2 = (const char *)evtGetValue(evt, args[1]);
    (void)isFirstCall;

    ((void (*)(const char *, f32, f32, f32))func_8006f7cc)(n1, 0.0f, 5.0f * (f32)sin((f32)(*(u32 *)((u8 *)gp + 0x14)) / 10.0f), 0.0f);
    ((void (*)(const char *, f32, f32, f32))func_8006f7cc)(n2, 0.0f, 5.0f * (f32)sin((f32)(*(u32 *)((u8 *)gp + 0x14)) / 10.0f), 0.0f);
    return 2;
}

s32 func_80c6c118(void) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 i;
    if (*(HitObj **)(mp + 0x1c4) == NULL) {
        return 0;
    }
    for (i = 0; i < 6; i++) {
        if (strcmp(hitGetName(*(HitObj **)(mp + 0x1c4)), lbl_80de31f8[i]) == 0) {
            Vec3 v;
            Mtx34 mz, my, mx;
            hitObjGetPos(lbl_80de31f8[i], &v);
            PSVECSubtract((Vec3 *)(mp + 0x5c), &v, &v);
            PSVECNormalize(&v, &v);
            ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mx, 'x', 0.017453292f * *(f32 *)(mp + 0x23c));
            ((void (*)(Mtx34, char, f32))PSMTXRotRad)(my, 'y', 0.017453292f * *(f32 *)(mp + 0x240));
            ((void (*)(Mtx34, char, f32))PSMTXRotRad)(mz, 'z', 0.017453292f * *(f32 *)(mp + 0x244));
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mx, my, my);
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(my, mz, mz);
            ((void (*)(Mtx34, Vec3 *, Vec3 *))PSMTXMultVec)(mz, &v, &v);
            if (camCheck3d(5)) {
                *(f32 *)(mp + 0x134) += v.x;
                *(f32 *)(mp + 0x13c) += v.z;
            } else {
                *(f32 *)(mp + 0x134) += v.x;
            }
        }
    }
    return 0;
}
}
