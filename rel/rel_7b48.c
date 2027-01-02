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

s32 func_80c4d444(EvtEntry *evt, bool isFirstCall);
void func_80c4d664(const char *name, Vec3 *minOut, Vec3 *maxOut);
s32 func_80c4d81c(EvtEntry *evt, bool isFirstCall);
s32 func_80c4d948(EvtEntry *evt, bool isFirstCall);

s32 func_80c4d444(EvtEntry *evt, bool isFirstCall) {
    (void)isFirstCall;
    EvtScriptCode *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 dir = evtGetValue(evt, args[1]);
    f32 t = evtGetFloat(evt, args[2]);
    MarioWork *mp = marioGetPtr();
    NPCEntry *npc = npcNameToPtr(name);

    f32 y0 = 0.0f;
    f32 y1 = 20.0f + func_801318f8();
    f32 r0 = 1.5f * (1.5f * func_801317a0());
    f32 r1 = func_801317a0();
    f32 y = y0 * (1.0f - t) + y1 * t;
    f32 r = r0 * (1.0f - t) + r1 * t;
    f32 angle = (10.0f * (3.1415927f * (2.0f * t))) * (f32)dir;

    if (strcmp((const char *)gp + 0x44, "mac_19") == 0) {
        *(f32 *)((u8 *)npc + 0x2a0) = *(f32 *)((u8 *)mp + 0x5c) - r * (f32)cos(angle);
        *(f32 *)((u8 *)npc + 0x2a4) = *(f32 *)((u8 *)mp + 0x60) + y;
        *(f32 *)((u8 *)npc + 0x2a8) = *(f32 *)((u8 *)mp + 0x64) + r * (f32)sin(angle);
    } else {
        *(f32 *)((u8 *)npc + 0x2a0) = *(f32 *)((u8 *)mp + 0x5c) + r * (f32)sin(angle);
        *(f32 *)((u8 *)npc + 0x2a4) = *(f32 *)((u8 *)mp + 0x60) + y;
        *(f32 *)((u8 *)npc + 0x2a8) = *(f32 *)((u8 *)mp + 0x64) + r * (f32)cos(angle);
    }

    lbl_80f644d0++;
    if ((lbl_80f644d0 % 8) == 0) {
        func_80250358(0, *(f32 *)((u8 *)npc + 0x2a0), *(f32 *)((u8 *)npc + 0x2a4), *(f32 *)((u8 *)npc + 0x2a8));
    }
    return 2;
}

void func_80c4d664(const char *name, Vec3 *minOut, Vec3 *maxOut) {
    MobjEntry *mobj = mobjNameToPtrNoAssert(name);
    Vec3 initMin = {1000.0f, 1000.0f, 1000.0f};
    *minOut = initMin;
    Vec3 initMax = {-1000.0f, -1000.0f, -1000.0f};
    *maxOut = initMax;
    if (mobj == NULL) {
        Vec3 z1 = {0.0f, 0.0f, 0.0f};
        Vec3 z2 = {0.0f, 0.0f, 0.0f};
        *minOut = z1;
        *maxOut = z2;
        return;
    }
    u8 *p = (u8 *)mobj;
    for (s32 i = 0; i < 3; i++, p += 0x88) {
        HitObj *hit = *(HitObj **)(p + 0x5c);
        if (hit != NULL && (hitGetAttr(hit) & 0x40000000) == 0) {
            Vec3 bmin, bmax;
            func_80070790(p + 0x60, &bmin, &bmax);
            if (bmin.x < minOut->x) minOut->x = bmin.x;
            if (bmin.y < minOut->y) minOut->y = bmin.y;
            if (bmin.z < minOut->z) minOut->z = bmin.z;
            if (bmax.x > maxOut->x) maxOut->x = bmax.x;
            if (bmax.y > maxOut->y) maxOut->y = bmax.y;
            if (bmax.z > maxOut->z) maxOut->z = bmax.z;
        }
    }
}

s32 func_80c4d81c(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    MobjEntry *box = mobjNameToPtrNoAssert("box");
    MobjEntry *b01 = mobjNameToPtrNoAssert("b_01");
    if (box == NULL || b01 == NULL) {
        return 2;
    }
    Vec3 boxMin, boxMax, b01Min, b01Max;
    func_80c4d664("box", &boxMin, &boxMax);
    func_80c4d664("b_01", &b01Min, &b01Max);
    if (boxMin.x <= b01Min.x && boxMin.z <= b01Min.z &&
        boxMax.x >= b01Max.x && boxMax.y >= b01Max.y && boxMax.z >= b01Max.z) {
        Vec3 pos = {260.0f, 0.0f, 0.0f};
        *(Vec3 *)((u8 *)b01 + 0x18) = pos;
        *(u32 *)b01 |= 4;
    }
    return 0;
}

s32 func_80c4d948(EvtEntry *evt, bool isFirstCall) {
    (void)evt;
    (void)isFirstCall;
    MobjEntry *b00 = mobjNameToPtrNoAssert("b_00");
    MobjEntry *b01 = mobjNameToPtrNoAssert("b_01");
    if (b00 != NULL && b01 != NULL) {
        if (camCheck3d(5)) {
            if (fabsf(*(f32 *)((u8 *)b00 + 0x18) - *(f32 *)((u8 *)b01 + 0x18)) < 25.0f &&
                fabsf(*(f32 *)((u8 *)b00 + 0x1c) - *(f32 *)((u8 *)b01 + 0x1c)) < 25.0f &&
                fabsf(*(f32 *)((u8 *)b00 + 0x20) - *(f32 *)((u8 *)b01 + 0x20)) < 12.5f) {
                *(u32 *)b00 |= 8;
            }
        } else {
            if (fabsf(*(f32 *)((u8 *)b00 + 0x18) - *(f32 *)((u8 *)b01 + 0x18)) < 25.0f &&
                fabsf(*(f32 *)((u8 *)b00 + 0x1c) - *(f32 *)((u8 *)b01 + 0x1c)) < 25.0f) {
                *(u32 *)b00 |= 8;
            }
        }
    }
    return 0;
}

}
