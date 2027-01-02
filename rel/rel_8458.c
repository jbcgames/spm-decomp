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

s32 func_80c4dd54(EvtEntry *evt, bool isFirstCall);
s32 func_80c4ddec(EvtEntry *evt, bool isFirstCall);

s32 func_80c4dd54(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    MarioWork *mp = marioGetPtr();
    GXColor col;
    col.a = 255;
    col.b = 255;
    col.g = 255;
    col.r = 255;
    if (*(f32 *)((u8 *)mp + 0x5c) > 600.0f) {
        CamEntry *cam = camGetPtr(5);
        col.a = (u8)(255.0f - 96.0f * *(f32 *)((u8 *)cam + 0xe8));
    }
    GXColor c2 = col;
    mapGrpSetColor("yuka_02", &c2);
    return 0;
}

s32 func_80c4ddec(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    const char *name1 = (const char *)evtGetValue(evt, args[0]);
    const char *name2 = (const char *)evtGetValue(evt, args[1]);
    MarioWork *mp = marioGetPtr();
    u16 st = *(u16 *)((u8 *)mp + 0x2c);
    if (st == 0x47 || st == 0x48 || st == 0x49) {
        return 0;
    }
    if (st == 0x2c || st == 0x2d || st == 0x23) {
        return 0;
    }
    if (marioKeyOffChk() || marioCtrlOffChk()) {
        return 0;
    }
    if (*(u16 *)((u8 *)mp + 0x2c) == 0x19) {
        evtSetValue(evt, args[2], 0);
        return 2;
    }
    u32 flags = *(u32 *)((u8 *)mp + 4);
    if (flags & 0x4000) {
        evtSetValue(evt, args[2], 0);
        return 2;
    }
    if (flags & 0x800000) {
        evtSetValue(evt, args[2], 0);
        return 2;
    }
    struct MarioHits { u8 pad[0x3ec]; HitObj *hits[24]; };
    s32 i;
    for (i = 0; i < *(s32 *)((u8 *)mp + 0x44c); i++) {
        if (((struct MarioHits *)mp)->hits[i] != NULL) {
            if (strcmp(name1, hitGetName(((struct MarioHits *)mp)->hits[i])) == 0 ||
                strcmp(name2, hitGetName(((struct MarioHits *)mp)->hits[i])) == 0) {
                break;
            }
        }
    }
    if (i < *(s32 *)((u8 *)mp + 0x44c)) {
        evtSetValue(evt, args[2], 1);
        return 2;
    }
    evtSetValue(evt, args[2], 0);
    return 2;
}

}
