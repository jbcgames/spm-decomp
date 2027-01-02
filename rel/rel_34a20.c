#include <common.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <msl/string.h>

extern "C" {
extern u8 *lbl_80f657f8;
void func_80c79c90(s32 camId, void *param);
void func_80c79f28(s32 camId, void *param);

s32 func_80c7a31c(EvtEntry *evt, bool isFirstCall);
s32 func_80c7a3f4(EvtEntry *evt, bool isFirstCall);
s32 func_80c7a420(EvtEntry *evt, bool isFirstCall);
const char *func_80c7a58c(const char *name);

s32 func_80c7a31c(EvtEntry *evt, bool isFirstCall) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *npc = (u8 *)npcNameToPtr("dimain");
    u8 *p = lbl_80f657f8;
    (void)evt;
    (void)isFirstCall;

    if (p == NULL) {
        return 2;
    }
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), (Vec3 *)(npc + 0x2a0), (Vec3 *)(p + 4));
    PSVECScale((Vec3 *)(p + 4), (Vec3 *)(p + 4), 0.5f);
    *(f32 *)(p + 8) = 0.0f;
    *(f32 *)(p + 0x14) = 100.0f;
    *(f32 *)(p + 0x18) = 100.0f;
    *(f32 *)(p + 0xc) += 15.0f;
    *(f32 *)(p + 0x10) = 0.0f;
    *(s32 *)(p + 0) = 1;
    spsndSFXOn_3D("SFX_BS_DMN_FLAME_EXTEND1", (Vec3 *)(p + 4));
    return 2;
}

s32 func_80c7a3f4(EvtEntry *evt, bool isFirstCall) {
    u8 *p = lbl_80f657f8;
    (void)evt;
    (void)isFirstCall;

    if (p == NULL) {
        return 2;
    }
    return ((*(u32 *)p & 2) != 0) ? 2 : 0;
}

s32 func_80c7a420(EvtEntry *evt, bool isFirstCall) {
    u8 *p = lbl_80f657f8;

    if (p == NULL) {
        return 2;
    }
    if (isFirstCall) {
        *(s32 *)((u8 *)evt + 0x74) = 0;
    }
    switch (*(s32 *)((u8 *)evt + 0x74)) {
        case 0:
            *(s64 *)((u8 *)evt + 0x190) = *(s64 *)((u8 *)evt + 0);
            *(s32 *)((u8 *)evt + 0x74) += 1;
            break;
        case 1: {
            s32 ms = (s32)((u64)(s64)(s32)(*(s32 *)((u8 *)evt + 4) - *(s32 *)((u8 *)evt + 0x194)) /
                           (((*(u32 *)0x800000f8) >> 2) / 1000));
            if (ms < 1000) {
                *(f32 *)(p + 0x10) = intplGetValue(11, 0.0f, 1.0f, ms, 1000);
            } else {
                *(f32 *)(p + 0x10) = 1.0f;
                *(u32 *)p |= 2;
                *(s32 *)((u8 *)evt + 0x74) += 1;
            }
            break;
        }
    }
    dispEntry(5, 4, ((f32 (*)(Vec3 *))dispCalcZ)((Vec3 *)(p + 4)), func_80c79c90, p);
    if (*(u32 *)p & 2) {
        dispEntry(5, 10, ((f32 (*)(Vec3 *))dispCalcZ)((Vec3 *)(p + 4)), func_80c79f28, p);
    }
    return 0;
}

const char *func_80c7a58c(const char *name) {
    if (strcmp(name, "S_1") == 0) {
        return "S_4";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_12";
}
}
