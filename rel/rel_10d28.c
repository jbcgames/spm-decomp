#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <msl/string.h>

extern "C" {
u8 *func_80130e80(s32);
s32 func_80c56624(EvtEntry *evt, bool isFirstCall);

s32 func_80c56624(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 *args = (s32 *)evt->pCurData;
    const char *name1 = (const char *)evtGetValue(evt, args[0]);
    const char *name2 = (const char *)evtGetValue(evt, args[1]);
    f32 dx = evtGetFloat(evt, args[2]);
    evtGetFloat(evt, args[3]);
    f32 dz = evtGetFloat(evt, args[4]);

    u8 *p = func_80130e80(0);
    if (p == NULL) {
        return 2;
    }
    if (*(HitObj **)(p + 0x30) == NULL) {
        return 2;
    }
    if (strcmp(name1, hitGetName(*(HitObj **)(p + 0x30))) != 0 &&
        strcmp(name2, hitGetName(*(HitObj **)(p + 0x30))) != 0) {
        return 2;
    }
    *(f32 *)(p + 0x34) += dx;
    *(f32 *)(p + 0x3c) += dz;
    return 2;
}
}
