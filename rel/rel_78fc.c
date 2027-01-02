#define npcFinishFlipInstant npcFinishFlipInstant_unused
#define func_80070790 func_80070790_unused
#define shadowEntry shadowEntry_unused
#define shadowSetType shadowSetType_unused
#define shadowSetCollision shadowSetCollision_unused
#define shadowFlagOff shadowFlagOff_unused
#include <common.h>
#include <evt_cmd.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mobjdrv.h>
#include <spm/npcdrv.h>
#include <spm/shadowdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#undef npcFinishFlipInstant
#undef func_80070790
#undef shadowEntry
#undef shadowSetType
#undef shadowSetCollision
#undef shadowFlagOff

extern "C" {

extern s32 lbl_80f644d0;
extern s32 *lbl_80d41048;

void func_800caf74(s32, f32, f32, f32);
f32 func_801318bc(void);
f32 func_801318f8(void);
f32 func_801317a0(void);
void func_800b6738(void);
void *func_8009738c(s32, f32, f32, f32, f32);
void func_800974f0(void *, s32, const char *);
void func_800974fc(void *);
void func_80250358(s32, f32, f32, f32);
void func_80070790(void *, Vec3 *, Vec3 *);
void func_800531a0(void);
void func_800547a0(void);
void *func_80130e80(s32);
void *shadowEntry(f32, f32, f32, f32);
void shadowSetType(void *, s32);
void shadowSetCollision(void *, s32);
void shadowFlagOff(void *, s32);
void npcFinishFlipInstant(NPCEntry *);

s32 func_80c4d1f8(EvtEntry *evt, bool isFirstCall);
s32 func_80c4d268(EvtEntry *evt, bool isFirstCall);
s32 func_80c4d28c(EvtEntry *evt, bool isFirstCall);
s32 func_80c4d2d8(EvtEntry *evt, bool isFirstCall);

s32 func_80c4d1f8(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 val = evtGetValue(evt, evt->pCurData[0]);
    MarioWork *mp = marioGetPtr();
    if (val == 0) {
        *(f32 *)((u8 *)mp + 0xa8) = func_801318bc() * 0.5f;
    } else {
        *(f32 *)((u8 *)mp + 0xa8) = 0.0f;
    }
    return 2;
}

s32 func_80c4d268(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    func_800b6738();
    return 2;
}

s32 func_80c4d28c(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    *(f32 *)((u8 *)npcNameToPtr("son") + 0x3c8) = 0.0f;
    return 2;
}

s32 func_80c4d2d8(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    s32 flag = evtGetValue(evt, evt->pCurData[0]);
    void *eff = func_8009738c(0, 0.0f, 0.0f, 0.0f, 1.0f);
    func_800974f0(eff, -1, "mura_5");
    if (flag != 0) {
        func_800974fc(eff);
    }
    return 2;
}

}
