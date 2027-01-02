#include <common.h>
#include <spm/evtmgr.h>
#include <spm/mario.h>
#include <spm/spmario_snd.h>
#include <msl/string.h>

extern "C" {
void func_800bfc34(s32, f32, f32, f32);

const char *func_80c6c294(void *unused, const char *name);
const char *func_80c6c30c(void *unused, const char *name);
s32 func_80c6c384(EvtEntry *evt, bool isFirstCall);

const char *func_80c6c294(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_4";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_4";
}

const char *func_80c6c30c(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_5";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_5";
}

s32 func_80c6c384(EvtEntry *evt, bool isFirstCall) {
    u8 *mp = (u8 *)marioGetPtr();
    if (isFirstCall) {
        func_800bfc34(0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64));
        spsndSFXOn_3D("SFX_EVT_7_BABARA_MAGIC1", (Vec3 *)(mp + 0x5c));
        spsndSFXOn_3D("SFX_EVT_7_BABARA_MAGIC2", (Vec3 *)(mp + 0x5c));
        *(s32 *)((u8 *)evt + 0x74) = 150;
    }
    *(s32 *)((u8 *)evt + 0x74) -= 1;
    if (*(s32 *)((u8 *)evt + 0x74) != 0) {
        return 0;
    }
    return 2;
}
}
