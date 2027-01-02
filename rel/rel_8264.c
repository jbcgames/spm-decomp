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

s32 func_80c4db60(EvtEntry *evt, bool isFirstCall);
s32 func_80c4dc94(EvtEntry *evt, bool isFirstCall);

s32 func_80c4db60(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    const char *name1 = (const char *)evtGetValue(evt, args[0]);
    const char *name2 = (const char *)evtGetValue(evt, args[1]);
    f32 dx = evtGetFloat(evt, args[2]);
    evtGetFloat(evt, args[3]);
    f32 dz = evtGetFloat(evt, args[4]);

    u8 *p = (u8 *)func_80130e80(0);
    if (p == NULL) {
        return 2;
    }
    HitObj *hit = *(HitObj **)(p + 0x30);
    if (hit == NULL) {
        return 2;
    }
    if (strcmp(name1, hitGetName(hit)) != 0 && strcmp(name2, hitGetName(*(HitObj **)(p + 0x30))) != 0) {
        return 2;
    }
    *(f32 *)(p + 0x34) += dx;
    *(f32 *)(p + 0x3c) += dz;
    return 2;
}

s32 func_80c4dc94(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    Vec3 pos;
    mapObjGetPos("idou_yuka5", &pos);
    shadowSetType(shadowEntry(pos.x, 0.0f, pos.z, 50.0f), 1);
    mapObjGetPos("idou_yuka6", &pos);
    shadowSetType(shadowEntry(pos.x, 0.0f, pos.z, 50.0f), 1);
    mapObjGetPos("idou_yuka7", &pos);
    shadowSetType(shadowEntry(pos.x, 0.0f, pos.z, 50.0f), 1);
    return 0;
}

}
