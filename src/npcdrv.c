extern "C" { void effSoftDelete(void *); void effDelete(void *); }
#define PSVECDistance _orig_PSVECDistance
#define PSMTXMultVecSR _orig_PSMTXMultVecSR
#include <common.h>
extern u8 *gp;
#define PSVECScale _orig_PSVECScale
#define PSMTXRotRad _orig_PSMTXRotRad
#define PSMTXTrans _orig_PSMTXTrans
#define PSMTXConcat _orig_PSMTXConcat
#define PSMTXMultVec _orig_PSMTXMultVec
#define PSMTXScale _orig_PSMTXScale
#define PSMTXIdentity _orig_PSMTXIdentity
#define PSVECAdd _orig_PSVECAdd
#define PSVECSubtract _orig_PSVECSubtract
#include <wii/mtx.h>
#undef PSVECScale
#undef PSMTXRotRad
#undef PSMTXTrans
#undef PSMTXConcat
#undef PSMTXMultVec
#undef PSMTXScale
#undef PSMTXIdentity
extern "C" void PSMTXMultVec(const Mtx34 m, const Vec3 *src, Vec3 *dst);
extern "C" void PSMTXScale(Mtx34 m, f32 x, f32 y, f32 z);
extern "C" void PSMTXIdentity(Mtx34 m);
#undef PSVECSubtract
#undef PSVECAdd

#ifdef __cplusplus
extern "C" {
#endif

extern void * memset(void * ptr, s32 val, u32 size);
extern s32 strcmp(const char * a, const char * b);
extern void __memFree(s32 heap, void * ptr);
extern void sysWaitDrawSync(void);
extern void GXClearBoundingBox(void);
extern void GXReadBoundingBox(u16 * left, u16 * right, u16 * top, u16 * bottom);
extern void offscreenAddBoundingBox(s32 id, u16 left, u16 right, u16 top, u16 bottom);
extern s32 offscreenNameToId(const char * name);
extern s32 spsndSFXOn_3D(const char * name, Vec3 * pos);
extern void spsndSFXOff(s32 sfxId);
extern void effSoftDelete(void *);
extern void effDelete(void *);
extern void spsndSFX_flagOn(s32 sfxId, u32 flag);
extern u32 animPoseGetFlagF0(s32 id);
extern void animPoseRelease(s32 id);
extern f32 animPoseGetLoopTimes(s32 id);
extern void func_80043ca4(s32 id);
extern void * marioGetPtr(void);
extern s32 marioCheck3d(void);
extern s32 marioGetGravity(void);
extern s32 func_80149680(void);
extern void * camGetPtr(s32 id);
extern s32 evtCheckID(s32 id);
extern f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);

extern void PSVECAdd(const void *a, const void *b, void *ab);
extern void PSVECSubtract(const void *a, const void *b, void *ab);
extern void func_801c4afc(u8 *npc, Vec3 *minOut, Vec3 *maxOut);
extern s32 func_801b0ed4(s32 mode, u8 *pa, u8 *pb);
extern s32 func_8021dddc(void);
extern s32 func_8012a354(void);
extern void func_801be9c4(u8 *npc, u8 *mp);
extern void func_801beed4(u8 *npc, u8 *mp);
#undef PSMTXMultVecSR
#undef PSVECDistance
extern f32 PSVECDistance(const Vec3 *, const Vec3 *);
extern void PSMTXMultVecSR(const Mtx34, const Vec3 *, Vec3 *);
extern s32 func_8012b498(void);
extern s32 func_80176a10(void);
extern f32 fabsf(f32 x);
extern void *func_801cf16c(u8 *npc, Vec3 *pos, Vec3 *vel, f32 *outSpd, f32 gravAng);
void func_801b0d10(s32 mode, u8 *npcA, u8 *npcB, void **outA, void **outB);
void func_801b33a0(u8 *req);
void func_801ceeac(u8 *npc, s32 *outA, s32 *outB);
void func_801be7c8(u8 *npc, u8 *mp);
s32 func_801b0264(u8 *npc);
s32 func_801b2640(u8 *npc);
void func_801cd95c(u8 *npc);

typedef struct NpcAnim {
    /* 0x00 */ s32 animPoseId;
    /* 0x04 */ u8 unk_04[0x40];
    /* 0x44 */ u32 flag;
    /* 0x48 */ u8 unk_48[0x58];
    /* 0xa0 */ Vec3 scale;
    /* 0xac */ u8 unk_ac[0x14];
    /* 0xc0 */ f32 unk_c0;
    /* 0xc4 */ s32 unk_c4;
    /* 0xc8 */ u8 unk_c8[0x05];
    /* 0xcd */ u8 unk_cd;
    /* 0xce */ u8 unk_ce[0x4a];
} NpcAnim;

typedef struct NpcSub16c {
    /* 0x00 */ u16 flag;
    /* 0x02 */ u8 unk_02[0x0a];
    /* 0x0c */ s32 animPoseId;
    /* 0x10 */ u8 unk_10[0x38];
} NpcSub16c;

typedef struct NpcEntry NpcEntry;
typedef struct NpcPart NpcPart;

struct NpcPart {
    /* 0x000 */ u16 id;
    /* 0x002 */ u8 unk_002[0x06];
    /* 0x008 */ Vec3 pos;
    /* 0x014 */ Vec3 prevPos;
    /* 0x020 */ Vec3 offset;
    /* 0x02c */ u32 flag2c;
    /* 0x030 */ u8 unk_030[0x0c];
    /* 0x03c */ f32 unk_3c;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ f32 unk_44;
    /* 0x048 */ s32 unk_48;
    /* 0x04c */ u8 unk_04c[0x08];
    /* 0x054 */ NpcAnim anim;
    /* 0x16c */ u8 unk_16c[0x218];
    /* 0x384 */ void (*unk_384)(NpcPart *, s32);
    /* 0x388 */ NpcEntry * owner;
    /* 0x38c */ NpcPart * prev;
    /* 0x390 */ NpcPart * next;
};

struct NpcEntry {
    /* 0x000 */ s32 id;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ u32 flag8;
    /* 0x00c */ u32 flagC;
    /* 0x010 */ u8 unk_010[0x04];
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ u8 unk_018[0x0c];
    /* 0x024 */ char name[0x20];
    /* 0x044 */ NpcAnim anim;
    /* 0x15c */ s32 unk_15c;
    /* 0x160 */ u8 unk_160[0x0c];
    /* 0x16c */ NpcSub16c sub16c[3];
    /* 0x244 */ u8 unk_244[0x58];
    /* 0x29c */ s32 offscreenId;
    /* 0x2a0 */ Vec3 pos;
    /* 0x2ac */ u8 unk_2ac[0x40];
    /* 0x2ec */ s32 flipped;
    /* 0x2f0 */ u8 unk_2f0[0x08];
    /* 0x2f8 */ s32 unk_2f8;
    /* 0x2fc */ u8 unk_2fc[0x10];
    /* 0x30c */ s32 unk_30c;
    /* 0x310 */ void * unk_310;
    /* 0x314 */ u8 unk_314[0x38];
    /* 0x34c */ void * script_34c;
    /* 0x350 */ void * script_350;
    /* 0x354 */ void * script_354;
    /* 0x358 */ void * script_358;
    /* 0x35c */ u32 flag35c;
    /* 0x360 */ void * script_360;
    /* 0x364 */ void * script_364;
    /* 0x368 */ void * script_368;
    /* 0x36c */ void * script_36c;
    /* 0x370 */ void * script_370;
    /* 0x374 */ void * script_374;
    /* 0x378 */ void * script_378;
    /* 0x37c */ void * script_37c;
    /* 0x380 */ u8 unk_380[0x10];
    /* 0x390 */ s32 onSpawnEvtId;
    /* 0x394 */ u8 unk_394[0x04];
    /* 0x398 */ u32 flag398;
    /* 0x39c */ f32 unk_39c;
    /* 0x3a0 */ f32 unk_3a0;
    /* 0x3a4 */ f32 unk_3a4;
    /* 0x3a8 */ u8 unk_3a8[0x1c];
    /* 0x3c4 */ f32 flipAngle;
    /* 0x3c8 */ u8 unk_3c8[0x04];
    /* 0x3cc */ s32 flipTimer;
    /* 0x3d0 */ u8 unk_3d0[0x38];
    /* 0x408 */ u32 unk_408;
    /* 0x40c */ s32 unk_40c;
    /* 0x410 */ u8 unk_410[0x08];
    /* 0x418 */ s32 unk_418;
    /* 0x41c */ s32 unk_41c;
    /* 0x420 */ f32 unk_420;
    /* 0x424 */ u8 unk_424[0x0c];
    /* 0x430 */ s32 unk_430;
    /* 0x434 */ s32 unk_434;
    /* 0x438 */ u8 unk_438[0x0c];
    /* 0x444 */ f32 unk_444;
    /* 0x448 */ u8 unk_448[0x24];
    /* 0x46c */ u32 flag46c;
    /* 0x470 */ u8 unk_470[0x28];
    /* 0x498 */ f32 unk_498;
    /* 0x49c */ s32 tribeId;
    /* 0x4a0 */ u8 unk_4a0[0x1c];
    /* 0x4bc */ f32 unk_4bc;
    /* 0x4c0 */ u8 unk_4c0[0x14];
    /* 0x4d4 */ s32 unk_4d4;
    /* 0x4d8 */ f32 unk_4d8;
    /* 0x4dc */ f32 unk_4dc;
    /* 0x4e0 */ f32 unk_4e0;
    /* 0x4e4 */ f32 unk_4e4;
    /* 0x4e8 */ u8 unk_4e8[0x20];
    /* 0x508 */ s32 facingLeft;
    /* 0x50c */ u8 unk_50c[0x7c];
    /* 0x588 */ f32 unk_588;
    /* 0x58c */ s32 unk_58c;
    /* 0x590 */ u8 unk_590[0x0c];
    /* 0x59c */ s32 unk_59c;
    /* 0x5a0 */ u8 unk_5a0[0x58];
    /* 0x5f8 */ s32 unk_5f8;
    /* 0x5fc */ u8 unk_5fc[0x18];
    /* 0x614 */ f32 unk_614;
    /* 0x618 */ f32 unk_618;
    /* 0x61c */ u8 unk_61c[0x10];
    /* 0x62c */ s32 unk_62c;
    /* 0x630 */ u8 unk_630[0x38];
    /* 0x668 */ f32 unk_668;
    /* 0x66c */ u8 unk_66c[0x14];
    /* 0x680 */ f32 unk_680;
    /* 0x684 */ u8 unk_684[0x14];
    /* 0x698 */ f32 unk_698;
    /* 0x69c */ u8 unk_69c[0x10];
    /* 0x6ac */ void (*unk_6ac)(NpcEntry *);
    /* 0x6b0 */ u8 unk_6b0[0x0c];
    /* 0x6bc */ s32 (*unk_6bc)(NpcEntry *, void *, void *, void *);
    /* 0x6c0 */ s32 (*unk_6c0)(NpcEntry *);
    /* 0x6c4 */ u8 unk_6c4[0x50];
    /* 0x714 */ NpcPart * parts;
    /* 0x718 */ void * unk_718;
    /* 0x71c */ u8 unk_71c[0x2c];
};

typedef struct NpcWork {
    /* 0x000 */ u32 flag;
    /* 0x004 */ s32 num;
    /* 0x008 */ NpcEntry * entries;
    /* 0x00c */ u8 unk_00c[0x08];
    /* 0x014 */ s32 nextTemplateNpcId;
    /* 0x018 */ u8 unk_018[0x10];
    /* 0x028 */ s32 unk_28;
    /* 0x02c */ u8 unk_02c[0x08];
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ s32 unk_38;
    /* 0x03c */ s32 unk_3c;
    /* 0x040 */ s32 unk_40;
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ u8 unk_048[0x6e8];
    /* 0x730 */ u32 unk_730[16];
} NpcWork;

typedef struct NpcTribe {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s16 killXp;
    /* 0x3a */ s16 unk_3a;
    /* 0x3c */ u8 unk_3c[0x2c];
} NpcTribe;

typedef struct NpcAnimDef {
    s32 id;
    const char * name;
} NpcAnimDef;

typedef struct NpcSfxWork {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22[0x02];
    /* 0x24 */ s32 sfxId;
    /* 0x28 */ s32 unk_28;
    /* 0x2c */ s32 unk_2c;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3c */ s32 unk_3c;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ f32 unk_44;
} NpcSfxWork;

extern NpcWork * lbl_805ae188;
extern NpcTribe lbl_8043bf30[];

extern void npcDispSub(s32 camId, NpcEntry * npc, NpcPart * part, NpcAnim * anim, s32 facingLeft, Vec3 * pos, Vec3 * basePos, s32 isXlu);
extern void func_801b5214(s32 camId, NpcEntry * npc, NpcAnim * anim);
extern s32 npcSetAnimSub(NpcEntry * npc, NpcAnim * anim, s32 animId, s32 force, s32 arg4);
extern s32 _npcSetAnim(NpcEntry * npc, NpcAnim * anim, s32 animId, s32 force);
extern s32 func_801c65e8(s32 arg0, NpcPart * part, s32 a2, s32 a3, s32 a4, s32 a5);
extern void func_801cc8d0(NpcEntry * npc);
extern void func_801d1580(NpcEntry * npc, Vec3 * newPos, Vec3 * oldPos);
extern void func_801d23dc(s32 arg0);
extern void func_801d2498(s32 arg0);

/* Forward prototypes */
s32 npcSfxOn(NpcEntry * npc, const char * name, Vec3 * pos);
s32 func_801a96a4(void);
void npcFlag2On(void);
f32 func_801b2460(void);
void func_801b3860(void * unused, Vec3 * minPos, Vec3 * maxPos);
void npcDisp(s32 camId, NpcEntry * npc);
void npcPartDisp(s32 camId, NpcPart * part);
void npcDisp_xlu(s32 camId, NpcEntry * npc);
void npcPartDisp_xlu(s32 camId, NpcPart * part);
void npcDisp_general(s32 camId, NpcEntry * npc);
void npcPartDisp_general(s32 camId, NpcPart * part);
void npcDisp_offscreen(s32 camId, NpcEntry * npc);
void npcDisp_offscreen_xlu(s32 camId, NpcEntry * npc);
NpcEntry * npcIdToPtr(s32 id);
NpcEntry * npcNameToPtr_NoAssert(const char * name);
void func_801bcc00(NpcEntry * npc, s32 arg1);
NpcEntry * func_801bd7dc(s32 arg0, u32 arg1);
s32 func_801be14c(void * unused, NpcEntry * npc);
s32 npcAreOnSpawnEvtsDone(void);
void func_801bf554(s32 arg0);
void func_801bf5cc(void);
void func_801bf60c(void);
s32 npcGetNextTemplateNpcId(void);
const char * func_801bfc14(NpcAnimDef * defs, s32 id);
const char * npcSearchAnimDefs(NpcAnimDef * defs, s32 id);
void npcSetAnim(NpcEntry * npc, s32 animId, s32 force);
void func_801c018c(NpcPart * part, s32 animId, s32 force);
void func_801c01a8(NpcPart * part, s32 animId, s32 force);
void func_801c01c0(NpcEntry * npc, s32 animId, s32 force, s32 arg4);
s32 func_801c01dc(NpcEntry * npc, NpcPart * part, u32 flag);
void * func_801c0454(NpcEntry * npc);
NpcEntry * npcGetEntries(void);
s32 npcGetMaxEntries(void);
s32 func_801c213c(void);
void func_801c23b0(NpcEntry * npc, s32 partId);
NpcPart * npcGetPartById(NpcEntry * npc, s32 partId);
NpcPart * func_801c2480(NpcEntry * npc, s32 arg1);
void func_801c24cc(NpcEntry * npc, s32 arg1);
void func_801c2558(NpcPart * part);
void * func_801c35fc(NpcEntry * npc, void * val);
void func_801c3694(const char * npcName, const char * offscreenName);
void func_801c37e4(const char * offscreenName);
void func_801c3848(const char * offscreenName);
f32 func_801c38a4(NpcEntry * npc);
f32 func_801c38b4(NpcEntry * npc);
f32 func_801c38c4(NpcEntry * npc);
s32 func_801c38d4(NpcEntry * npc);
f32 func_801c3930(NpcEntry * npc, u16 partId);
f32 func_801c3a74(NpcPart * part);
void func_801c3b6c(NpcPart * part, f32 val);
void func_801c3b80(NpcPart * part, f32 val);
void func_801c3b94(NpcPart * part, f32 val);
f32 func_801c3ba8(NpcEntry * npc);
s32 func_801c3bb8(void);
void func_801c7f68(s32 arg0, NpcEntry * npc, s32 a2, s32 a3, s32 a4, s32 a5);
void func_801c7fe0(NpcEntry * npc);
void func_801c7ff0(NpcEntry * npc);
s32 func_801c85e4(void);
void func_801c8b44(NpcEntry * npc);
void func_801c8b7c(NpcEntry * npc);
void func_801c8d48(NpcEntry * npc);
void func_801c8d54(NpcEntry * npc);
s32 npcCheckFlipFinished(NpcEntry * npc);
s32 func_801c9874(NpcEntry * npc);
s32 func_801c98f0(NpcEntry * npc, NpcPart * part);
void npcFinishFlipInstant(NpcEntry * npc);
f32 func_801c99b0(NpcEntry * npc);
f32 func_801c9a24(NpcEntry * npc, s32 mode);
NpcTribe * npcGetTribe(s32 id);
NpcWork * npcGetWorkPtr(void);
NpcEntry * func_801ca150(s32 id);
void func_801ca198(NpcEntry * npc);
void func_801ca1a4(NpcEntry * npc, NpcAnim * anim);
void func_801ca238(NpcEntry * npc, NpcAnim * anim);
void func_801ca2d8(NpcEntry * npc);
void func_801ca300(NpcEntry * npc);
void func_801ca3b8(NpcEntry * npc);
void func_801ca3e0(NpcEntry * npc);
void func_801ca748(void * unused, NpcSfxWork * work, u8 val);
void func_801caab4(void * unused, NpcSfxWork * work);
void func_801cab08(NpcSfxWork * work, s32 a1, s32 a2, f32 f1, f32 f2, f32 f3);
void func_801cab20(NpcSfxWork * work, s32 a1, s32 a2);
void func_801cb268(void * ptr);
void func_801cbf84(NpcEntry * npc);
void func_801cbf9c(NpcEntry * npc);
void func_801cc0a0(NpcEntry * npc, u32 flag);
s32 npcGetKillXp(NpcEntry * npc);
s32 func_801cc134(NpcEntry * npc);
void func_801ccb40(NpcEntry * npc);
void func_801cccdc(NpcEntry * npc);
void func_801ccf4c(NpcEntry * npc);
void func_801cd394(NpcEntry * npc);
void func_801cd3bc(NpcEntry * npc, void * unused, s32 flag);
void func_801cd3dc(NpcEntry * npc);
void func_801cd804(NpcEntry * npc);
void func_801cd82c(NpcEntry * npc, f32 val);
s32 func_801d0278(NpcEntry * npc, void * a1, void ** a2, void ** a3);
s32 func_801d029c(void * a0, void * a1, void ** a2, void ** a3);
s32 func_801d0610(NpcPart * part);
s32 func_801d0624(NpcEntry * npc);
void func_801d1058(NpcEntry * npc);
void func_801d1064(void);
void func_801d1074(void);
void func_801d1084(void);
void func_801d1094(void);
void func_801d10a4(void);
void func_801d1b9c(NpcEntry * npc, Vec3 * newPos);
s32 func_801d2304(void);
void npcFreezeAll(void);
void func_801d2384(void);
void func_801d23cc(void);
void func_801d23d4(void);
void func_801d2554(NpcEntry * npc);
s32 func_801d25b8(NpcEntry * npc, s32 arg1);

s32 npcSfxOn(NpcEntry * npc, const char * name, Vec3 * pos) {
    s32 sfxId = spsndSFXOn_3D(name, pos);
    if (npc->anim.animPoseId != -1) {
        if (!(animPoseGetFlagF0(npc->anim.animPoseId) & 0x20000000)) {
            spsndSFX_flagOn(sfxId, 0x400);
        }
    }
    return sfxId;
}

s32 func_801a96a4(void) {
    u8 * mp = (u8 *)marioGetPtr();
    if (!func_80149680()) {
        return 0;
    }
    return *(s32 *)(mp + 0x1344) == 0xa;
}

void npcFlag2On(void) {
    lbl_805ae188->flag |= 2;
}

f32 func_801b2460(void) {
    switch (marioGetGravity()) {
        case 2:
            return 270.0f;
        case 3:
            return 90.0f;
        case 1:
            return 180.0f;
        default:
            return 0.0f;
    }
}

void func_801b3860(void * unused, Vec3 * minPos, Vec3 * maxPos) {
    (void)unused;
    minPos->x -= 5.0f;
    maxPos->x += 5.0f;
    minPos->y -= 5.0f;
    maxPos->y += 5.0f;
    minPos->z -= 5.0f;
    maxPos->z += 5.0f;
}

void npcDisp(s32 camId, NpcEntry * npc) {
    npcDispSub(camId, npc, NULL, &npc->anim, npc->facingLeft, &npc->pos, &npc->pos, 0);
}

void npcPartDisp(s32 camId, NpcPart * part) {
    NpcEntry * owner = part->owner;
    npcDispSub(camId, owner, part, &part->anim, part->unk_48, &part->pos, &owner->pos, 0);
}

void npcDisp_xlu(s32 camId, NpcEntry * npc) {
    npcDispSub(camId, npc, NULL, &npc->anim, npc->facingLeft, &npc->pos, &npc->pos, 1);
}

void npcPartDisp_xlu(s32 camId, NpcPart * part) {
    NpcEntry * owner = part->owner;
    npcDispSub(camId, owner, part, &part->anim, part->unk_48, &part->pos, &owner->pos, 1);
}

void npcDisp_general(s32 camId, NpcEntry * npc) {
    NpcEntry *entry = npc;
    NpcAnim *anim = &entry->anim;
    if (camId == 1) {
        if (entry->offscreenId == -1) {
            return;
        }
        sysWaitDrawSync();
        GXClearBoundingBox();
    }
    func_801b5214(camId, entry, anim);
    if (camId == 1) {
        u16 left, right, top, bottom;
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &right, &top, &bottom);
        offscreenAddBoundingBox(entry->offscreenId, left, right, top, bottom);
    }
}

void npcPartDisp_general(s32 camId, NpcPart * part) {
    NpcEntry * owner = part->owner;
    NpcAnim * anim = &part->anim;
    if (camId == 1) {
        if (owner->offscreenId == -1) {
            return;
        }
        sysWaitDrawSync();
        GXClearBoundingBox();
    }
    func_801b5214(camId, owner, anim);
    if (camId == 1) {
        u16 left, right, top, bottom;
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &right, &top, &bottom);
        offscreenAddBoundingBox(owner->offscreenId, left, right, top, bottom);
    }
}

void npcDisp_offscreen(s32 camId, NpcEntry * npc) {
    u16 left, right, top, bottom;
    if (npc->offscreenId == -1) {
        return;
    }
    sysWaitDrawSync();
    GXClearBoundingBox();
    npcDispSub(camId, npc, NULL, &npc->anim, npc->facingLeft, &npc->pos, &npc->pos, 0);
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &right, &top, &bottom);
    offscreenAddBoundingBox(npc->offscreenId, left, right, top, bottom);
}

void npcDisp_offscreen_xlu(s32 camId, NpcEntry * npc) {
    u16 left, right, top, bottom;
    if (npc->offscreenId == -1) {
        return;
    }
    sysWaitDrawSync();
    GXClearBoundingBox();
    npcDispSub(camId, npc, NULL, &npc->anim, npc->facingLeft, &npc->pos, &npc->pos, 1);
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &right, &top, &bottom);
    offscreenAddBoundingBox(npc->offscreenId, left, right, top, bottom);
}

NpcEntry * npcIdToPtr(s32 id) {
    NpcWork * wp = lbl_805ae188;
    s32 i;
    NpcEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++) {
        if ((entry->flag8 & 1) && entry->id == id) {
            return entry;
        }
    }
    return NULL;
}

NpcEntry * npcNameToPtr_NoAssert(const char * name) {
    NpcWork * wp = lbl_805ae188;
    s32 num;
    NpcEntry * entry = wp->entries;
    num = wp->num;
    s32 i;
    for (i = 0; i < num; i++, entry++) {
        if ((entry->flag8 & 1) && strcmp(entry->name, name) == 0) {
            return entry;
        }
    }
    return NULL;
}

void func_801bcc00(NpcEntry * npc, s32 arg1) {
    u8 * cam = (u8 *)camGetPtr(5);
    if (npc->flipped == 0 && *(s32 *)(cam + 0x158) == 1) {
        npc->unk_2f8 = 7;
        npc->unk_14 = arg1;
        npc->flag398 = 0x80000000;
    } else {
        npc->unk_2f8 = 6;
        npc->flag398 |= 0x80000000;
    }
    npc->flagC |= 0x1000000;
}

NpcEntry * func_801bd7dc(s32 arg0, u32 arg1) {
    NpcWork * wp = lbl_805ae188;
    s32 i;
    NpcEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++) {
        if ((entry->flag8 & 1) && entry->unk_2f8 == 3 && entry->unk_408 == arg1) {
            if (entry->unk_30c == 0) {
                if (arg0 == *(s32 *)((u8 *)entry->unk_310 + 0x18)) {
                    return entry;
                }
            } else if (entry->unk_30c == 1) {
                if (arg0 == 0) {
                    return entry;
                }
            }
            return NULL;
        }
    }
    return NULL;
}

s32 func_801be14c(void * unused, NpcEntry * npc) {
    (void)unused;
    if (npc->flag8 & 0x80000) {
        return marioCheck3d() != 0;
    }
    return npc->flipped != 0;
}

s32 npcAreOnSpawnEvtsDone(void) {
    NpcEntry * entry = lbl_805ae188->entries;
    s32 i;
    for (i = 0; i < lbl_805ae188->num; i++, entry++) {
        if ((entry->flag8 & 1) && entry->onSpawnEvtId != 0) {
            if (evtCheckID(entry->onSpawnEvtId)) {
                return 0;
            }
            entry->onSpawnEvtId = 0;
        }
    }
    return 1;
}

void func_801bf554(s32 arg0) {
    NpcEntry * entry = lbl_805ae188->entries;
    s32 i;
    for (i = 0; i < lbl_805ae188->num; i++, entry++) {
        if (entry->flag8 & 1) {
            func_801be7c8((u8 *)(entry), (u8 *)(arg0));
        }
    }
}

void func_801bf5cc(void) {
    NpcEntry * entry = lbl_805ae188->entries;
    s32 i;
    for (i = 0; i < lbl_805ae188->num; i++, entry++) {
        if (entry->flag8 & 1) {
            entry->unk_58c = 0;
        }
    }
}

void func_801bf60c(void) {
    NpcEntry * entry = lbl_805ae188->entries;
    s32 i;
    for (i = 0; i < lbl_805ae188->num; i++, entry++) {
        if (entry->flag8 & 1) {
            if (entry->unk_58c != 0) {
                if (entry->unk_588 > 0.5f) {
                    entry->unk_588 -= entry->unk_444 * 0.5f;
                    if (entry->unk_588 < 0.5f) {
                        entry->unk_588 = 0.5f;
                    }
                }
            } else {
                if (entry->unk_588 < 1.0f) {
                    entry->unk_588 += entry->unk_444;
                    if (entry->unk_588 > 1.0f) {
                        entry->unk_588 = 1.0f;
                    }
                }
            }
        }
    }
}

s32 npcGetNextTemplateNpcId(void) {
    return lbl_805ae188->nextTemplateNpcId;
}

const char * func_801bfc14(NpcAnimDef * defs, s32 id) {
    if (defs == NULL) {
        return NULL;
    }
    while (defs->id != -1) {
        if (defs->id == id) {
            break;
        }
        defs++;
    }
    return defs->name;
}

const char * npcSearchAnimDefs(NpcAnimDef * defs, s32 id) {
    if (defs == NULL) {
        return NULL;
    }
    while (defs->id != -1) {
        if (defs->id == id) {
            return defs->name;
        }
        defs++;
    }
    return NULL;
}

void npcSetAnim(NpcEntry * npc, s32 animId, s32 force) {
    npcSetAnimSub(npc, &npc->anim, animId, force, 0);
}

void func_801c018c(NpcPart * part, s32 animId, s32 force) {
    npcSetAnimSub(part->owner, &part->anim, animId, force, 0);
}

void func_801c01a8(NpcPart * part, s32 animId, s32 force) {
    _npcSetAnim(part->owner, &part->anim, animId, force);
}

void func_801c01c0(NpcEntry * npc, s32 animId, s32 force, s32 arg4) {
    npcSetAnimSub(npc, NULL, animId, force, arg4);
}

s32 func_801c01dc(NpcEntry * npc, NpcPart * part, u32 flag) {
    NpcAnim * anim = &npc->anim;
    f32 target;
    if (part != NULL) {
        anim = &part->anim;
    }
    target = 1.0f;
    if (flag & 2) {
        target = (s32)(animPoseGetLoopTimes(anim->animPoseId) + 0.99f);
    }
    if (animPoseGetLoopTimes(anim->animPoseId) < target) {
        return 0;
    }
    return 1;
}

void * func_801c0454(NpcEntry * npc) {
    return npc->script_364;
}

NpcEntry * npcGetEntries(void) {
    return lbl_805ae188->entries;
}

s32 npcGetMaxEntries(void) {
    return lbl_805ae188->num;
}

s32 func_801c213c(void) {
    return lbl_805ae188->unk_34;
}

NpcPart * npcGetPartById(NpcEntry * npc, s32 partId);
void func_801c23b0(NpcEntry * npc, s32 partId) {
    NpcPart * part;
    NpcPart * prev;
    NpcPart * next;
    if (npc->parts == NULL) {
        return;
    }
    part = npcGetPartById(npc, partId);
    if (part == NULL) {
        return;
    }
    prev = part->prev;
    next = part->next;
    if (prev != NULL) {
        prev->next = next;
    } else {
        npc->parts = next;
    }
    if (next != NULL) {
        next->prev = prev;
    }
    if (part->anim.animPoseId != -1) {
        animPoseRelease(part->anim.animPoseId);
        part->anim.animPoseId = -1;
    }
    __memFree(1, part);
}

NpcPart * npcGetPartById(NpcEntry * npc, s32 partId) {
    NpcPart * part = npc->parts;
    while (part != NULL) {
        if ((s32)part->id == (s32)partId) {
            return part;
        }
        part = part->next;
    }
    return NULL;
}

#pragma dont_inline on
NpcPart * func_801c2480(NpcEntry * npc, s32 arg1) {
    NpcPart * part = npc->parts;
    u32 mask;
    if (arg1 == 0) {
        mask = 2U;
    } else {
        mask = 4U;
    }
    while (part != NULL) {
        if (!(part->flag2c & 1) && (part->flag2c & 0x100000) && !(part->flag2c & mask)) {
            return part;
        }
        part = part->next;
    }
    return NULL;
}
#pragma dont_inline off


void func_801c24cc(NpcEntry * npc, s32 arg1) {
    NpcPart * part = npc->parts;
    while (part != NULL) {
        if (!(part->flag2c & 1)) {
            if (arg1 == 0) {
                part->prevPos.x = part->pos.x;
                part->prevPos.y = part->pos.y;
                part->prevPos.z = part->pos.z;
            }
            if (part->unk_384 != NULL) {
                part->unk_384(part, arg1);
            }
        }
        part = part->next;
    }
}

void func_801c2558(NpcPart * part) {
    s32 dir = part->unk_48;
    NpcEntry * owner;
    if (part->flag2c & 0x200000) {
        dir = part->owner->facingLeft;
    }
    owner = part->owner;
    part->pos.x = owner->pos.x;
    part->pos.y = owner->pos.y;
    part->pos.x = owner->pos.x + part->offset.x * (f32)dir;
    part->pos.y = owner->pos.y + part->offset.y;
    part->pos.z = owner->pos.z + part->offset.z;
}

void * func_801c35fc(NpcEntry * npc, void * val) {
    void * prev = npc->unk_718;
    npc->unk_718 = val;
    return prev;
}

static inline NpcEntry * _findNpc_c3694(const char * npcName) {
    NpcWork *wp = lbl_805ae188;
    s32 num;
    NpcEntry * entry = wp->entries;
    s32 i;
    num = wp->num;
    for (i = 0; i < num; i++, entry++) {
        if ((entry->flag8 & 1) && strcmp(entry->name, npcName) == 0) {
            return entry;
        }
    }
    return NULL;
}

void func_801c3694(const char * npcName, const char * offscreenName) {
    NpcEntry * entry = _findNpc_c3694(npcName);
    s32 offId = offscreenNameToId(offscreenName);
    if (entry != NULL) {
        entry->offscreenId = offId;
    }
}

void func_801c37e4(const char * offscreenName) {
    s32 offId = offscreenNameToId(offscreenName);
    s32 i;
    NpcEntry * entry = lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, entry++) {
        if ((entry->flag8 & 1) && !(entry->anim.flag & 0x80)) {
            entry->offscreenId = offId;
        }
    }
}

void func_801c3848(const char * offscreenName) {
    s32 i;
    NpcEntry * entry;
    offscreenNameToId(offscreenName);
    entry = lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, entry++) {
        if (entry->flag8 & 1) {
            entry->offscreenId = -1;
        }
    }
}

f32 func_801c38a4(NpcEntry * npc) {
    return npc->unk_3a0 * npc->anim.scale.x;
}

f32 func_801c38b4(NpcEntry * npc) {
    return npc->unk_39c * npc->anim.scale.y;
}

f32 func_801c38c4(NpcEntry * npc) {
    return npc->unk_3a4 * npc->anim.scale.z;
}

s32 func_801c38d4(NpcEntry * npc) {
    f32 v = npc->unk_618;
    if (v == 0.0f) {
        return 0;
    }
    if (v == 180.0f) {
        return 1;
    }
    if (v == 90.0f) {
        return 3;
    }
    if (v == 270.0f) {
        return 2;
    }
    return 0;
}

static inline NpcPart * _findPart_c3930(NpcEntry * npc, u16 partId) {
    NpcPart * part = npc->parts;
    while (part != NULL) {
        if ((s32)part->id == partId) {
            return part;
        }
        part = part->next;
    }
    return NULL;
}

f32 func_801c3930(NpcEntry * npc, u16 partId) {
    NpcPart * part = _findPart_c3930(npc, partId);
    return part->unk_3c * part->anim.scale.x;
}

f32 func_801c3a74(NpcPart * part) {
    return part->unk_3c * part->anim.scale.x;
}

void func_801c3b6c(NpcPart * part, f32 val) {
    part->unk_3c = val;
    part->owner->unk_5f8 = 0;
}

void func_801c3b80(NpcPart * part, f32 val) {
    part->unk_40 = val;
    part->owner->unk_5f8 = 0;
}

void func_801c3b94(NpcPart * part, f32 val) {
    part->unk_44 = val;
    part->owner->unk_5f8 = 0;
}

f32 func_801c3ba8(NpcEntry * npc) {
    return npc->unk_4bc * npc->anim.scale.y;
}

s32 func_801c3bb8(void) {
    return lbl_805ae188->unk_28;
}

void func_801c7f68(s32 arg0, NpcEntry * npc, s32 a2, s32 a3, s32 a4, s32 a5) {
    func_801c65e8(0, func_801c2480(npc, arg0), a2, a3, a4, a5);
}

void func_801c7fe0(NpcEntry * npc) {
    npc->flag46c |= 4;
}

void func_801c7ff0(NpcEntry * npc) {
    npc->flag46c &= ~4U;
}

s32 func_801c85e4(void) {
    return 1;
}

void func_801c8b44(NpcEntry * npc) {
    if (npc->unk_2f8 == 6 || npc->unk_2f8 == 7) {
        return;
    }
    npc->unk_4d8 = 0.5f;
    if (npc->flag8 & 0x40000) {
        npc->flagC |= 0x40000;
    }
}

void func_801c8b7c(NpcEntry * npc) {
    npc->unk_4d4 = 0;
    npc->unk_4e4 = 0.0f;
    npc->unk_4dc = 0.0f;
    npc->unk_4e0 = 0.0f;
}

void func_801c8d48(NpcEntry * npc) {
    npc->unk_498 = 1.0f;
}

void func_801c8d54(NpcEntry * npc) {
    npc->unk_418 = npc->unk_430;
    npc->unk_41c = npc->unk_434;
    npc->unk_420 = npc->unk_444;
}

s32 npcCheckFlipFinished(NpcEntry * npc) {
    if (npc->flipped == 0 && npc->flipAngle != 0.0f) {
        return 0;
    }
    if (npc->flipped == 1 && npc->flipAngle != 270.0f) {
        return 0;
    }
    if (npc->flipTimer != 0) {
        return 0;
    }
    return 1;
}

s32 func_801c9874(NpcEntry * npc) {
    if (npc->anim.flag & 0x1000000) {
        return 1;
    }
    if (!(npc->anim.flag & 0x20)) {
        return 1;
    }
    if (npc->facingLeft > 0) {
        if (npc->anim.unk_c0 != 180.0f) {
            return 0;
        }
    } else {
        if (npc->anim.unk_c0 != 0.0f) {
            return 0;
        }
    }
    if (npc->anim.unk_c4 != npc->facingLeft) {
        return 0;
    }
    return 1;
}

s32 func_801c98f0(NpcEntry * npc, NpcPart * part) {
    s32 facing;
    f32 angle;
    s32 curFacing;
    if (part->anim.flag & 0x1000000) {
        return 1;
    }
    if (!(part->anim.flag & 0x20)) {
        return 1;
    }
    if (part->flag2c & 0x200000) {
        facing = npc->facingLeft;
        angle = npc->anim.unk_c0;
        curFacing = npc->anim.unk_c4;
    } else {
        facing = part->unk_48;
        angle = part->anim.unk_c0;
        curFacing = part->anim.unk_c4;
    }
    if (facing > 0) {
        if (angle != 180.0f) {
            return 0;
        }
    } else {
        if (angle != 0.0f) {
            return 0;
        }
    }
    if (curFacing != facing) {
        return 0;
    }
    return 1;
}

void npcFinishFlipInstant(NpcEntry * npc) {
    if (npc->flipped == 0) {
        npc->flipAngle = 0.0f;
    } else {
        npc->flipAngle = 270.0f;
    }
    npc->flipTimer = 0;
}

f32 func_801c99b0(NpcEntry * npc) {
    f32 dist = 1000.0f;
    u8 * mp = (u8 *)marioGetPtr();
    if (mp == NULL) {
        return dist;
    }
    if (!(*(u32 *)mp & 1U)) {
        return dist;
    }
    dist = (f32)__fabs(*(f32 *)(mp + 0x5c) - npc->pos.x);
    return dist;
}

f32 func_801c9a24(NpcEntry * npc, s32 mode) {
    f32 dist = 1000.0f;
    u8 * mp = (u8 *)marioGetPtr();
    if (mp != NULL) {
        if (*(u32 *)mp & 1U) {
            dist = (mode == 0)
                ? (f32)__fabs(*(f32 *)(mp + 0x5c) - npc->pos.x)
                : distABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64), npc->pos.x, npc->pos.z);
        }
    }
    return dist;
}

NpcTribe * npcGetTribe(s32 id) {
    return &lbl_8043bf30[id];
}

NpcWork * npcGetWorkPtr(void) {
    return lbl_805ae188;
}

NpcEntry * func_801ca150(s32 id) {
    NpcWork * wp = lbl_805ae188;
    s32 i;
    NpcEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++) {
        if ((entry->flag8 & 1) && entry->id == id) {
            return entry;
        }
    }
    return NULL;
}

void func_801ca198(NpcEntry * npc) {
    npc->unk_59c = 0;
}

void func_801ca1a4(NpcEntry * npc, NpcAnim * anim) {
    NpcAnim * pa;
    NpcPart * part;
    if (anim == NULL) {
        return;
    }
    if (anim->animPoseId != -1) {
        anim->flag |= 0x10000000;
        if (anim->unk_cd == 0) {
            return;
        }
    }
    pa = &npc->anim;
    if (pa != NULL && (pa->unk_cd & anim->unk_cd)) {
        pa->flag |= 0x10000000;
    }
    part = npc->parts;
    while (part != NULL) {
        pa = &part->anim;
        if (pa != NULL && pa != anim && (pa->unk_cd & anim->unk_cd)) {
            pa->flag |= 0x10000000;
        }
        part = part->next;
    }
}

void func_801ca238(NpcEntry * npc, NpcAnim * anim) {
    NpcAnim * partAnim;
    NpcPart * part;
    if (anim == NULL) {
        return;
    }
    if (anim->animPoseId != -1) {
        anim->flag &= ~0x10000000U;
        if (anim->unk_cd == 0) {
            return;
        }
    }
    if (npc->anim.animPoseId != -1 && (npc->anim.unk_cd & anim->unk_cd)) {
        npc->anim.flag &= ~0x10000000U;
    }
    part = npc->parts;
    while (part != NULL) {
        partAnim = &part->anim;
        if (partAnim->animPoseId != -1 && partAnim != anim && (partAnim->unk_cd & anim->unk_cd)) {
            partAnim->flag &= ~0x10000000U;
        }
        part = part->next;
    }
}

void func_801ca2d8(NpcEntry * npc) {
    s32 facing = npc->facingLeft;
    npc->anim.unk_c4 = facing;
    if (facing > 0) {
        npc->anim.unk_c0 = 180.0f;
    } else {
        npc->anim.unk_c0 = 0.0f;
    }
}

void func_801ca300(NpcEntry * npc) {
    memset(npc->sub16c, 0, sizeof(npc->sub16c));
}

void func_801ca3b8(NpcEntry * npc) {
    npc->sub16c[0].flag |= 2;
    npc->sub16c[1].flag |= 2;
    npc->sub16c[2].flag |= 2;
}

void func_801ca3e0(NpcEntry * npc) {
    NpcSub16c * sub = npc->sub16c;
    s32 i;
    npc->unk_15c = 0;
    for (i = 0; i < 3; i++, sub++) {
        if (sub->flag & 1) {
            sub->flag = (u16)(sub->flag & ~1);
            animPoseRelease(sub->animPoseId);
        }
    }
}

void func_801ca748(void * unused, NpcSfxWork * work, u8 val) {
    (void)unused;
    work->unk_20 = val;
    work->unk_21 = 0;
    work->unk_44 = 0.0f;
    work->sfxId = -1;
}

void func_801caab4(void * unused, NpcSfxWork * work) {
    (void)unused;
    work->unk_20 = 0;
    work->unk_44 = 0.0f;
    if ((u32)work->sfxId != 0xffffffffU) {
        spsndSFXOff(work->sfxId);
        work->sfxId = -1;
    }
}

void func_801cab08(NpcSfxWork * work, s32 a1, s32 a2, f32 f1, f32 f2, f32 f3) {
    work->unk_28 = a1;
    work->unk_2c = a2;
    work->unk_30 = f1;
    work->unk_34 = f2;
    work->unk_38 = f3;
}

void func_801cab20(NpcSfxWork * work, s32 a1, s32 a2) {
    work->unk_3c = a1;
    work->unk_40 = a2;
}

void func_801cb268(void * ptr) {
    memset(ptr, 0, 0x400);
}

void func_801cbf84(NpcEntry * npc) {
    if (npc->unk_6ac != NULL) {
        npc->unk_6ac(npc);
    }
}

void func_801cbf9c(NpcEntry * npc) {
    s32 id = npc->unk_04;
    if (id >= 1) {
        lbl_805ae188->unk_730[id / 32] |= (1U << (id % 32));
    }
}

void func_801cc0a0(NpcEntry * npc, u32 flag) {
    if (npc->script_34c != NULL) {
        npc->flag398 |= 0x40;
        npc->flag35c |= flag | 1;
    }
}

s32 npcGetKillXp(NpcEntry * npc) {
    return lbl_8043bf30[npc->tribeId].killXp;
}

s32 func_801cc134(NpcEntry * npc) {
    return lbl_8043bf30[npc->tribeId].unk_3a;
}

void func_801ccb40(NpcEntry * npc) {
    npc->unk_668 -= npc->unk_444;
    if (npc->unk_668 <= 0.0f) {
        npc->unk_668 = 0.0f;
    }
}

void func_801cccdc(NpcEntry * npc) {
    func_801cc8d0(npc);
}

void func_801ccf4c(NpcEntry * npc) {
    npc->unk_668 -= npc->unk_444;
    if (npc->unk_668 <= 0.0f) {
        npc->unk_668 = 0.0f;
    }
}

void func_801cd394(NpcEntry * npc) {
    npc->unk_680 -= npc->unk_444;
    if (npc->unk_680 <= 0.0f) {
        npc->unk_680 = 0.0f;
    }
}

void func_801cd3bc(NpcEntry * npc, void * unused, s32 flag) {
    (void)unused;
    if (flag != 0) {
        npc->unk_680 = 0.35f;
        npc->flag398 |= 0x200;
    }
}

void func_801cd3dc(NpcEntry * npc) {
    npc->unk_680 -= npc->unk_444;
    if (npc->unk_680 <= 0.0f) {
        npc->unk_680 = 0.0f;
    }
}

void func_801cd804(NpcEntry * npc) {
    npc->unk_698 -= npc->unk_444;
    if (npc->unk_698 <= 0.0f) {
        npc->unk_698 = 0.0f;
    }
}

void func_801cd82c(NpcEntry * npc, f32 val) {
    npc->unk_614 = val;
}

s32 func_801d0278(NpcEntry * npc, void * a1, void ** a2, void ** a3) {
    if (npc->unk_6bc != NULL) {
        return npc->unk_6bc(npc, a1, a2, a3);
    }
    *a2 = npc;
    *a3 = a1;
    return 2;
}

s32 func_801d029c(void * a0, void * a1, void ** a2, void ** a3) {
    *a2 = a0;
    *a3 = a1;
    return 2;
}

s32 func_801d0610(NpcPart * part) {
    return (part->flag2c & 0x2000) == 0;
}

s32 func_801d0624(NpcEntry * npc) {
    if (npc->unk_6c0 != NULL) {
        return npc->unk_6c0(npc);
    }
    return 1;
}

void func_801d1058(NpcEntry * npc) {
    npc->unk_62c = 0x20;
}

void func_801d1064(void) {
    lbl_805ae188->unk_38 = 1;
}

void func_801d1074(void) {
    lbl_805ae188->unk_3c = 1;
}

void func_801d1084(void) {
    lbl_805ae188->unk_40 = 1;
}

void func_801d1094(void) {
    lbl_805ae188->unk_44 = 1;
}

void func_801d10a4(void) {
    lbl_805ae188->unk_38 = 0;
    lbl_805ae188->unk_3c = 0;
    lbl_805ae188->unk_40 = 0;
    lbl_805ae188->unk_44 = 0;
}

void func_801d1b9c(NpcEntry * npc, Vec3 * newPos) {
    Vec3 oldPos = npc->pos;
    npc->pos.x = newPos->x;
    npc->pos.y = newPos->y;
    npc->pos.z = newPos->z;
    func_801d1580(npc, &npc->pos, &oldPos);
}

s32 func_801d2304(void) {
    NpcWork * wp = lbl_805ae188;
    s32 count = 0;
    s32 i;
    NpcEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++) {
        if (!(entry->flag8 & 1)) {
            count++;
        }
    }
    return count;
}

void npcFreezeAll(void) {
    NpcWork * wp = lbl_805ae188;
    NpcEntry * entry = wp->entries;
    s32 i;
    for (i = 0; i < wp->num; i++, entry++) {
        if ((entry->flag8 & 1) && !(entry->flag8 & 0x400000)) {
            entry->flag46c |= 0x80000000;
        }
    }
}

void func_801d2384(void) {
    NpcWork * wp = lbl_805ae188;
    NpcEntry * entry = wp->entries;
    s32 i;
    for (i = 0; i < wp->num; i++, entry++) {
        if ((entry->flag8 & 1) && !(entry->flag8 & 0x400000)) {
            entry->flag46c &= ~0x80000000U;
        }
    }
}

void func_801d23cc(void) {
    func_801d23dc(-1);
}

void func_801d23d4(void) {
    func_801d2498(-1);
}

void func_801d2554(NpcEntry * npc) {
    NpcPart * part;
    if (npc == NULL) {
        return;
    }
    if (npc->anim.animPoseId != -1) {
        func_80043ca4(npc->anim.animPoseId);
    }
    part = npc->parts;
    while (part != NULL) {
        if (part->anim.animPoseId != -1) {
            func_80043ca4(part->anim.animPoseId);
        }
        part = part->next;
    }
}

s32 func_801d25b8(NpcEntry * npc, s32 arg1) {
    if (arg1 != 0) {
        return 1;
    }
    if (npc->unk_40c == 0) {
        return 0;
    }
    if (!(npc->flag8 & 8)) {
        return 0;
    }
    return 1;
}


/* === Added clean functions batch === */
extern void* __memAlloc(s32 heap, u32 size);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 compAngle(f32 a, f32 b);
extern f32 reviseAngle(f32 a);
extern void func_80043b90(s32 id);
extern s32 func_801b20dc(NpcEntry* npc);
extern s32 camCheck3d(s32 camId);
extern s32 func_801b4514(NpcEntry* owner, NpcPart* part, NpcAnim* anim, s32 dir, Vec3* pos1, Vec3* pos2, s32 unk);
extern s32 func_801bce2c(NpcPart* part, f32* x, f32* z, void* col, f32 dx, f32 dz);
extern s32 pouchCountUseItems(void);
extern u8* pouchGetPtr(void);
extern void pouchRemoveItem(s32 id);
extern s32 pouchGetCoin(void);
extern void pouchSetCoin(s32 coins);
extern void* func_801c3d94(void* a, NpcPart* part, void* b, void* c);

void npcInit(void);
void npcReset(void);
void func_801aabe4(NpcEntry* npc);
s32 func_801b24c0(NpcEntry* npc);
s32 func_801b2574(NpcEntry* npc);
s32 func_801b285c(NpcEntry* npc);
void func_801b4fcc(NpcPart* part, Vec3* outPos);
void func_801bd4ac(NpcEntry* unused, NpcPart* part);
NpcPart* func_801c3cb4(void* a, NpcEntry* npc, void* b, void* c);
s32 func_801c8000(void* unused, NpcEntry* npc);
void func_801ca310(NpcEntry* npc);
void func_801cbfe8(NpcEntry* npc, s32 flip, f32 t, f32 dur);
s32 func_801cf0a0(u8* a, u8* b);
void func_801d23dc(s32 group);
void func_801d2498(s32 group);

extern void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
extern void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
extern char *strstr(const char *haystack, const char *needle);
extern s32 marioGetPaneForPos(Vec3 *pos);
extern void func_800d109c(void *ptr, f32 x, f32 y, f32 z);
extern void *func_8002e980(void);
extern f32 func_8002e9bc(void *obj);
extern f32 func_8002ea0c(void *obj);
extern f32 PSVecMag(const Vec3 *v);
extern void func_801b0480(void);
extern void func_801af4fc(void);
extern void func_801afefc(void);
extern void func_801b0154(void);
extern void func_801b000c(void);
extern void func_801aefd0(void);
extern void func_801b19e4(void);
extern void func_801ad058(void);
extern void func_801bd86c(u8 *npc, u8 *part);
extern void func_801c25d8(s32 idx, u8 *npc);
extern void func_801ceb08(u8 *npc);
extern void func_801c85ec(u8 *npc);
extern void func_801c8760(u8 *npc);
extern void func_801c8b98(u8 *npc);
extern void func_801c8d70(void);
extern void npcHitMain(void);
extern void npcDispMain(void);
extern void npcTimerMain(void);
extern void npcDelete(const char *name);
extern void spsndSetSfxPlayerPos(s32 sfxId, void *pos);
extern double sin(double x);
extern double cos(double x);
extern double sqrt(double x);
extern double fabs(double x);
extern const char lbl_80339c04[];
extern void __assert2(const char *file, s32 line, const char *cond, const char *msg, ...);

static inline s32 npcMain_getTblVal(s32 *tbl, s32 key) {
    s32 i;
    if (tbl == NULL) {
        return 0;
    }
    for (i = 0; i < 100; i++) {
        if (tbl[0] <= 0) {
            return 0;
        }
        if (tbl[0] == key) {
            return tbl[1];
        }
        tbl += 2;
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return 0;
}

static inline u8 *npcMain_findPartById(u8 *first, s32 id) {
    u8 *p;
    for (p = first; p != NULL; p = *(u8 **)(p + 0x390)) {
        if (*(u16 *)p == id) {
            return p;
        }
    }
    return NULL;
}

void npcMain(void);
void npcMain(void) {
    u8 *mp;
    u8 *wp;
    u8 *npc;
    u8 *part;
    s32 i;
    u8 *obj;

    mp = (u8 *)marioGetPtr();
    wp = (u8 *)lbl_805ae188;
    if (*(u32 *)(wp + 0x10) < 1000U) {
        *(u32 *)(wp + 0x10) = *(u32 *)(wp + 0x10) + 1;
    }

    wp = (u8 *)lbl_805ae188;
    for (i = 0, npc = *(u8 **)(wp + 8); i < *(s32 *)(wp + 4); i++, npc += 0x748) {
        if (*(u32 *)(npc + 8) & 1U) {
            s32 pane = marioGetPaneForPos((Vec3 *)(npc + 0x2a0));
            if (pane != *(s32 *)(mp + 0x1550) && *(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1) {
                *(u32 *)(npc + 0x46c) |= 0x20000U;
            } else {
                *(u32 *)(npc + 0x46c) &= ~0x20000U;
            }
            if (pane != *(s32 *)(mp + 0x1550)) {
                *(u32 *)(npc + 0x46c) |= 0x40000U;
            } else {
                *(u32 *)(npc + 0x46c) &= ~0x40000U;
            }
            if (*(u32 *)(npc + 0xc) & 0x01000000U) {
                *(u32 *)(npc + 0x46c) &= ~0x20000U;
            }
        }
    }

    for (i = 0, npc = *(u8 **)((u8 *)lbl_805ae188 + 8); i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        u32 f8 = *(u32 *)(npc + 8);
        if ((f8 & 1U) && (f8 & 0x80000000U)) {
            npcDelete((const char *)(npc + 0x24));
        }
    }

    {
        const char *mapName = (const char *)(gp + 0x44);
        wp = (u8 *)lbl_805ae188;
        if (strstr(mapName, lbl_80339c04) != NULL && strcmp(mapName, lbl_80339c04 + 4) != 0) {
            if (strstr(mapName, lbl_80339c04 + 0xb) == NULL) {
                *(u32 *)wp &= ~8U;
                *(u32 *)lbl_805ae188 &= ~0x10U;
            } else {
                *(u32 *)wp |= 8U;
                *(u32 *)lbl_805ae188 |= 0x10U;
            }
        } else {
            *(u32 *)wp &= ~8U;
            *(u32 *)lbl_805ae188 &= ~0x10U;
        }
    }

    *(s32 *)((u8 *)lbl_805ae188 + 0xc) = 0;
    if (*(s32 *)((u8 *)camGetPtr(5) + 0x158) != 1) {
        *(s32 *)((u8 *)lbl_805ae188 + 0xc) = 1;
    }

    wp = (u8 *)lbl_805ae188;
    *(s64 *)(wp + 0xb30) = *(s64 *)(gp + 0xf8) - *(s64 *)(wp + 0xb28);
    *(s64 *)(wp + 0xb28) = *(s64 *)(gp + 0xf8);
    if (*(u32 *)wp & 4U) {
        if (*(f32 *)(wp + 0xb38) > 0.0f) {
            if (*(u32 *)wp & 2U) {
                *(f32 *)(wp + 0xb38) -= 1.0e-6f * (f32)((*(s64 *)(wp + 0xb30) * 8000) / (s64)((*(u32 *)0x800000f8 >> 2) / 125000U));
                wp = (u8 *)lbl_805ae188;
                if (*(f32 *)(wp + 0xb38) <= 0.0f) {
                    *(u32 *)wp &= ~6U;
                }
            }
        } else {
            *(u32 *)wp &= ~6U;
        }
    }

    func_801af4fc();
    func_801afefc();

    for (i = 0, npc = *(u8 **)((u8 *)lbl_805ae188 + 8); i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        u32 f8 = *(u32 *)(npc + 8);
        if ((f8 & 1U) && !(f8 & 0x40000000U) && !(*(u32 *)(npc + 0xc) & 0x20U) && !(*(u32 *)(npc + 0x46c) & 0x40000U)) {
            func_801c25d8(0, npc);
            *(u32 *)(npc + 0x10) &= ~0x10000000U;
            for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
                if (!(*(u32 *)(part + 0x2c) & 1U) && part != NULL && (*(u32 *)(part + 0x34) & 0x10000000U)) {
                    *(u32 *)(npc + 0x10) |= 0x10000000U;
                    break;
                }
            }
            if (*(s32 *)(npc + 0x338) != -1 && !(*(u32 *)(npc + 0x10) & (0x10000000U << *(s32 *)(npc + 0x338)))) {
                *(s32 *)(npc + 0x338) = -1;
            }
            if (!(*(u32 *)(npc + 0x10) & 0x10000000U)) {
                *(s32 *)(npc + 0x70c) = 0;
            }
        }
    }

    func_801b0154();
    func_801b0480();
    func_801aefd0();
    npcHitMain();

    for (i = 0, npc = *(u8 **)((u8 *)lbl_805ae188 + 8); i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        f32 moveSigned = 0.0f;
        f32 moveAbs = 0.0f;
        u32 f8 = *(u32 *)(npc + 8);
        if (!(f8 & 1U) || (f8 & 0x40000000U) || (*(u32 *)(npc + 0xc) & 0x20U)) {
            continue;
        }
        if ((*(u32 *)(npc + 0x46c) & 0x40000U) || (*(u32 *)(npc + 0x46c) & 0x80000000U)) {
            continue;
        }
        switch (*(s32 *)(npc + 0x2f8)) {
            case 2:
            case 3:
            case 5:
            case 6:
            case 7:
            case 10:
                if (*(s32 *)(npc + 0x2f8) != 2 || *(s32 *)(npc + 0x1c) == 6 || *(s32 *)(npc + 0x1c) == 10) {
                    if (*(f32 *)(npc + 0x3b8) != 0.0f) {
                        Vec3 ofs;
                        Mtx34 mRes, mTmp;
                        ofs.x = *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * (f32)sin((f64)(0.017453292f * *(f32 *)(npc + 0x3b4))));
                        ofs.y = 0.0f;
                        ofs.z = *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * -(f32)cos((f64)(0.017453292f * *(f32 *)(npc + 0x3b4))));
                        PSMTXIdentity(mRes);
                        PSMTXTrans(mTmp, ofs.x, 0.0f, ofs.z);
                        PSMTXConcat(mTmp, mRes, mRes);
                        PSMTXRotRad(mTmp, 'z', 0.017453292f * *(f32 *)(npc + 0x618));
                        PSMTXConcat(mTmp, mRes, mRes);
                        *(f32 *)(npc + 0x3f0) += mRes[0][3];
                        *(f32 *)(npc + 0x3f4) += mRes[1][3];
                        *(f32 *)(npc + 0x3f8) += mRes[2][3];
                    }
                }
                break;
            default:
                break;
        }
        func_801ceb08(npc);
        if (*(u32 *)(npc + 0x46c) & 0x00010000U) {
            switch (*(s32 *)(npc + 0x2f8)) {
                case 0:
                case 4:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                    break;
                case 2:
                    if (*(s32 *)(npc + 0x1c) != 0x25) {
                        break;
                    }
                    /* fallthrough */
                case 1:
                case 3:
                case 5:
                case 11:
                case 12:
                case 13: {
                    s32 dirFlag;
                    marioGetPtr();
                    if (*(u32 *)(npc + 8) & 0x00080000U) {
                        if (marioCheck3d()) {
                            dirFlag = 1;
                        } else {
                            dirFlag = 0;
                        }
                    } else {
                        dirFlag = *(s32 *)(npc + 0x2ec) != 0 ? 1 : 0;
                    }
                    func_801c65e8(0, func_801c2480((NpcEntry *)npc, dirFlag), 0x27, 0, 0, 0);
                    break;
                }
            }
        }
        {
            u8 *link = *(u8 **)(npc + 0x720);
            if (link != NULL && !(*(u32 *)(link + 8) & 1U)) {
                *(u8 **)(npc + 0x720) = NULL;
            }
        }
        if (*(void **)(npc + 0x318) != NULL) {
            func_800d109c(*(void **)(npc + 0x318), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
        }
        for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
            u32 pf = *(u32 *)(part + 0x2c);
            if (!(pf & 1U) && (pf & 0x01000000U)) {
                func_801bd4ac((NpcEntry *)npc, (NpcPart *)part);
                if (*(s32 *)(part + 0x368) != 0) {
                    f32 period = (f32)*(s32 *)(part + 0x370) / 1000.0f;
                    f32 prev = *(f32 *)(part + 0x36c) * (f32)sin((f64)(0.017453292f * ((360.0f * *(f32 *)(part + 0x374)) / period)));
                    *(f32 *)(part + 0x374) += *(f32 *)(part + 0x318);
                    if (*(f32 *)(part + 0x374) > period) {
                        *(f32 *)(part + 0x374) -= period;
                    }
                    *(f32 *)(part + 0x330) += *(f32 *)(part + 0x36c) * (f32)sin((f64)(0.017453292f * ((360.0f * *(f32 *)(part + 0x374)) / period))) - prev;
                }
                func_801bd86c(npc, part);
            }
        }
        for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
            if (!(*(u32 *)(part + 0x2c) & 1U)) {
                void (*cb)(u8 *, s32);
                *(f32 *)(part + 0x14) = *(f32 *)(part + 0x8);
                *(f32 *)(part + 0x18) = *(f32 *)(part + 0xc);
                *(f32 *)(part + 0x1c) = *(f32 *)(part + 0x10);
                cb = *(void (**)(u8 *, s32))(part + 0x384);
                if (cb != NULL) {
                    cb(part, 0);
                }
            }
        }
        if (*(s32 *)(npc + 0x2f8) == 1 && *(f32 *)(npc + 0x444) > 0.0f) {
            Vec3 diff;
            f32 spd;
            s32 flip;
            PSVECSubtract((Vec3 *)(npc + 0x2d4), (Vec3 *)(npc + 0x2bc), &diff);
            if (*(u32 *)(npc + 8) & 0x40U) {
                spd = PSVecMag(&diff) / *(f32 *)(npc + 0x444);
            } else {
                spd = (f32)sqrt((f64)(diff.x * diff.x + diff.z * diff.z)) / *(f32 *)(npc + 0x444);
            }
            if (!(*(u32 *)(npc + 0x88) & 0x50000000U)) {
                if (spd < 0.1f) {
                    if (npcSetAnimSub((NpcEntry *)npc, (NpcAnim *)(npc + 0x44), 0, 0, 0) != 0) {
                        for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
                            if (!(*(u32 *)(part + 0x2c) & 1U)) {
                                void (*cb)(u8 *, s32) = *(void (**)(u8 *, s32))(part + 0x384);
                                if (cb != NULL) {
                                    cb(part, 1);
                                }
                            }
                        }
                    }
                } else if (spd < *(f32 *)(npc + 0x640)) {
                    if (npcSetAnimSub((NpcEntry *)npc, (NpcAnim *)(npc + 0x44), 1, 0, 0) != 0) {
                        for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
                            if (!(*(u32 *)(part + 0x2c) & 1U)) {
                                void (*cb)(u8 *, s32) = *(void (**)(u8 *, s32))(part + 0x384);
                                if (cb != NULL) {
                                    cb(part, 1);
                                }
                            }
                        }
                    }
                } else {
                    if (npcSetAnimSub((NpcEntry *)npc, (NpcAnim *)(npc + 0x44), 2, 0, 0) != 0) {
                        for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
                            if (!(*(u32 *)(part + 0x2c) & 1U)) {
                                void (*cb)(u8 *, s32) = *(void (**)(u8 *, s32))(part + 0x384);
                                if (cb != NULL) {
                                    cb(part, 1);
                                }
                            }
                        }
                    }
                }
            }
            flip = 0;
            if (*(s32 *)(npc + 0x2ec) == 1 && !(*(u32 *)(npc + 8) & 0x00080000U)) {
                flip = 1;
            }
            if (!camCheck3d(5)) {
                if (__fabs(compAngle(*(f32 *)((u8 *)camGetPtr(5) + 0x180), 90.0f)) < 45.0f) {
                    if (flip) {
                        flip = 0;
                    } else {
                        flip = 1;
                    }
                }
            } else {
                if (__fabs(compAngle(*(f32 *)((u8 *)camGetPtr(5) + 0x180), 180.0f)) < 45.0f ||
                    __fabs(compAngle(*(f32 *)((u8 *)camGetPtr(5) + 0x180), 0.0f)) < 45.0f) {
                    flip = !flip;
                }
            }
            if (*(f32 *)(npc + 0x618) != 0.0f) {
                if (flip) {
                    Mtx34 m;
                    Vec3 r;
                    PSMTXRotRad(m, 'z', 0.017453292f * -*(f32 *)(npc + 0x618));
                    PSMTXMultVecSR(m, &diff, &r);
                    moveSigned = r.z;
                    moveAbs = (f32)__fabs((f32)sqrt((f64)(r.x * r.x + r.z * r.z)));
                } else {
                    Mtx34 m;
                    Vec3 r;
                    PSMTXRotRad(m, 'z', 0.017453292f * -*(f32 *)(npc + 0x618));
                    PSMTXMultVecSR(m, &diff, &r);
                    moveSigned = r.x;
                    moveAbs = (f32)__fabs(moveSigned);
                }
            } else {
                if (flip) {
                    moveSigned = diff.z;
                    moveAbs = (f32)__fabs((f32)sqrt((f64)(diff.x * diff.x + diff.z * diff.z)));
                } else {
                    moveSigned = diff.x;
                    moveAbs = (f32)__fabs(moveSigned);
                }
            }
        }
        for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
            if (!(*(u32 *)(part + 0x2c) & 1U) && !(*(u32 *)(part + 0x98) & 0x50000000U) && *(s32 *)(part + 0x54) != -1) {
                Vec3 pDiff;
                PSVECSubtract((Vec3 *)(part + 8), (Vec3 *)(part + 0x14), &pDiff);
                if (*(f32 *)(npc + 0x444) > 0.0f) {
                    f32 pSpd = PSVecMag(&pDiff) / *(f32 *)(npc + 0x444);
                    if (pSpd < 0.1f) {
                        npcSetAnimSub(*(NpcEntry **)(part + 0x388), (NpcAnim *)(part + 0x54), 0, 0, 0);
                    } else if (pSpd < *(f32 *)(npc + 0x640)) {
                        npcSetAnimSub(*(NpcEntry **)(part + 0x388), (NpcAnim *)(part + 0x54), 1, 0, 0);
                    } else {
                        npcSetAnimSub(*(NpcEntry **)(part + 0x388), (NpcAnim *)(part + 0x54), 2, 0, 0);
                    }
                }
            }
        }
        if (*(f32 *)(npc + 0x444) > 0.0f && *(s32 *)(npc + 0x408) != 0) {
            switch (*(s32 *)(npc + 0x2f8)) {
                case 3:
                case 5: {
                    s32 sfx;
                    *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
                    if (*(s32 *)(npc + 0x2f8) == 5) {
                        *(f32 *)(npc + 0x3b8) *= 0.3f;
                    }
                    if (*(s32 *)(npc + 0x2f8) == 5) {
                        sfx = spsndSFXOn_3D(lbl_80339c04 + 0xf, (Vec3 *)(npc + 0x2a0));
                        if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                            spsndSFX_flagOn(sfx, 0x400);
                        }
                    } else {
                        sfx = spsndSFXOn_3D(lbl_80339c04 + 0x1f, (Vec3 *)(npc + 0x2a0));
                        if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                            spsndSFX_flagOn(sfx, 0x400);
                        }
                    }
                    if (*(s32 *)(npc + 0x2f8) == 3) {
                        void (*cb)(u8 *) = (void (*)(u8 *))npcMain_getTblVal(*(s32 **)(npc + 0x718), 4);
                        if (cb != NULL) {
                            cb(npc);
                        }
                    }
                    break;
                }
                default:
                    break;
            }
        }
        if (*(u8 **)((u8 *)lbl_805ae188 + 0x28) != npc && !(*(u32 *)(npc + 8) & 0x20000000U) &&
            !(*(u32 *)(npc + 0x88) & 0x02000000U) && *(s32 *)(npc + 0x2f8) != 3 && moveAbs > 0.1f) {
            if (moveSigned > 0.0f) {
                *(f32 *)(npc + 0x500) = 180.0f;
                *(s32 *)(npc + 0x508) = 1;
            } else {
                *(f32 *)(npc + 0x500) = 0.0f;
                *(s32 *)(npc + 0x508) = -1;
            }
        }
        for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
            u32 pf = *(u32 *)(part + 0x2c);
            if (!(pf & 1U) && (pf & 0x00200000U)) {
                *(s32 *)(part + 0x48) = *(s32 *)(npc + 0x508);
            }
        }
    }

    func_801b19e4();

    obj = (u8 *)func_8002e980();
    if (obj != NULL) {
        Vec3 objPos;
        objPos.x = *(f32 *)(obj + 0x18);
        objPos.y = *(f32 *)(obj + 0x1c);
        objPos.z = *(f32 *)(obj + 0x20);
        f32 ow = func_8002e9bc(obj);
        f32 oh = func_8002ea0c(obj);
        f32 oz = func_8002e9bc(obj);
        for (i = 0, npc = *(u8 **)((u8 *)lbl_805ae188 + 8); i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
            u8 *best = NULL;
            u32 f8 = *(u32 *)(npc + 8);
            if (!(f8 & 1U) || (f8 & 0x40000000U) || (*(u32 *)(npc + 0xc) & 0x20U) || (*(u32 *)(npc + 0x46c) & 0x40000U)) {
                continue;
            }
            {
                s32 state = *(s32 *)(npc + 0x2f8);
                if (state != 1 && state != 3 && state != 5) {
                    continue;
                }
            }
            for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
                u32 pf = *(u32 *)(part + 0x2c);
                Vec3 pPos;
                s32 dir;
                u8 *owner;
                Vec3 minB, maxB;
                u16 pid;
                u8 *p1, *p2, *p3;
                f32 sx, sy, sz;
                s32 hDef;
                f32 h;
                if (pf & 1U) {
                    continue;
                }
                pPos = *(Vec3 *)(part + 8);
                owner = *(u8 **)(part + 0x388);
                if (pf & 0x00200000U) {
                    dir = *(s32 *)(owner + 0x508);
                } else {
                    dir = *(s32 *)(part + 0x48);
                }
                if (pf & 0x01000000U) {
                    func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)(part + 0x54), dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
                } else {
                    func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)(part + 0x54), dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
                }
                minB = *(Vec3 *)(part + 0x18c);
                maxB = minB;
                pid = *(u16 *)part;
                p1 = npcMain_findPartById(*(u8 **)(npc + 0x714), pid);
                sx = *(f32 *)(p1 + 0x3c) * *(f32 *)(p1 + 0xf4);
                p2 = npcMain_findPartById(*(u8 **)(npc + 0x714), pid);
                hDef = npcMain_getTblVal(*(s32 **)(p2 + 0x50), 3);
                h = *(f32 *)(p2 + 0x40);
                if ((*(u32 *)(*(u8 **)(p2 + 0x388) + 0x10) & 2U) && __fabs((f32)hDef) > 1.0) {
                    h = (f32)hDef;
                }
                sy = h * *(f32 *)(p2 + 0xf8);
                p3 = npcMain_findPartById(*(u8 **)(npc + 0x714), pid);
                sz = *(f32 *)(p3 + 0x44) * *(f32 *)(p3 + 0xfc);
                if (__fabs(objPos.x - maxB.x) <= 0.5f * ow + 0.5f * sx &&
                    __fabs(objPos.y - maxB.y) <= 0.5f * oh + 0.5f * sy &&
                    (!camCheck3d(5) || __fabs(objPos.z - maxB.z) <= 0.5f * oz + 0.5f * sz)) {
                    if (best == NULL || *(s32 *)(part + 4) > *(s32 *)(best + 4)) {
                        best = part;
                    }
                }
            }
            if (best != NULL) {
                u8 *bOwner;
                s32 sfx;
                func_801c65e8(0, (NpcPart *)best, 4, 1, 0, 0);
                bOwner = *(u8 **)(best + 0x388);
                sfx = spsndSFXOn_3D(lbl_80339c04 + 0x64, (Vec3 *)(bOwner + 0x2a0));
                if (*(s32 *)(bOwner + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(bOwner + 0x44)) & 0x20000000U)) {
                    spsndSFX_flagOn(sfx, 0x400);
                }
            }
        }
    }

    for (i = 0, npc = *(u8 **)((u8 *)lbl_805ae188 + 8); i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        u32 f8 = *(u32 *)(npc + 8);
        if ((f8 & 1U) && !(f8 & 0x40000000U) && !(*(u32 *)(npc + 0xc) & 0x20U) && !(*(u32 *)(npc + 0x46c) & 0x40000U)) {
            func_801c85ec(npc);
            func_801c8760(npc);
            func_801c8b98(npc);
        }
    }

    func_801b000c();
    func_801ad058();

    for (i = 0, npc = *(u8 **)((u8 *)lbl_805ae188 + 8); i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1U) && (*(s32 *)(mp + 0x1c4) != 0 || *(u16 *)(mp + 0x2c) == 13)) {
            *(s32 *)(npc + 0x32c) = 0;
        }
    }

    for (i = 0, npc = *(u8 **)((u8 *)lbl_805ae188 + 8); i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        if (*(u32 *)(npc + 8) & 1U) {
            s32 j;
            u8 *p = npc;
            for (j = 0; j < 4; j++, p += 4) {
                s32 sfx = *(s32 *)(p + 0x5ac);
                if (sfx != -1 && (*(u32 *)(p + 0x5bc) & 2U)) {
                    spsndSetSfxPlayerPos(sfx, (Vec3 *)(npc + 0x2a0));
                }
            }
        }
    }

    npcDispMain();
    npcTimerMain();
    func_801c8d70();
}

void npcInit(void) {
    memset(lbl_805ae188, 0, 0xb48);
    lbl_805ae188->num = 0x50;
    lbl_805ae188->entries = (NpcEntry*)__memAlloc(0, (u32)(lbl_805ae188->num * 0x748));
    *(s32*)((u8*)lbl_805ae188 + 0x10) = 0;
    *(s32*)((u8*)lbl_805ae188 + 0x14) = 1;
    *(s32*)((u8*)lbl_805ae188 + 0x30) = 0;
    *(s32*)((u8*)lbl_805ae188 + 0x34) = 0;
    *(f32*)((u8*)lbl_805ae188 + 0xb38) = 0.6f;
    *(u32*)lbl_805ae188 &= ~2U;
    *(u32*)lbl_805ae188 |= 4U;
    memset((u8*)lbl_805ae188 + 0x728, 0, 0x400);
}

void npcReset(void) {
    memset(lbl_805ae188->entries, 0, (u32)(lbl_805ae188->num * 0x748));
    *(u32*)lbl_805ae188 = 0;
    *(s32*)((u8*)lbl_805ae188 + 0x10) = 0;
    *(s32*)((u8*)lbl_805ae188 + 0x14) = 1;
    memset((u8*)lbl_805ae188 + 0x48, 0, 0x6e0);
    *(s32*)((u8*)lbl_805ae188 + 0x30) = 0;
    *(s32*)((u8*)lbl_805ae188 + 0x34) = 0;
    *(f32*)((u8*)lbl_805ae188 + 0xb38) = 0.3f;
    *(u32*)lbl_805ae188 &= ~2U;
    *(u32*)lbl_805ae188 |= 4U;
}

void func_801aabe4(NpcEntry* npc) {
    if (npc->unk_2f8 == 1 && !(*(u32*)lbl_805ae188 & 4U)) {
        if (*(s32*)((u8*)npc + 0x38c) != 1) {
            if (npc->script_378 != 0) {
                s32 (*cb)(NpcEntry*) = *(s32 (**)(NpcEntry*))((u8*)npc + 0x6a4);
                if (cb != 0 && cb(npc) != 0) {
                    u8* mp = (u8*)marioGetPtr();
                    *(u32*)((u8*)npc + 0x388) = *(u32*)(mp + 0x18);
                    npc->flag398 |= 0x10000U;
                }
            }
        } else if (*(s32*)((u8*)npc + 0x38c) == 1) {
            s32 (*cb)(NpcEntry*) = *(s32 (**)(NpcEntry*))((u8*)npc + 0x6a8);
            if (cb != 0 && cb(npc) != 0) {
                npc->flag398 |= 0x20000U;
            }
        }
    }
}

s32 func_801b24c0(NpcEntry* npc) {
    u8* mp = (u8*)marioGetPtr();
    f32 ang;
    f32 diff;
    s32 ret;
    if (npc->flipped == 0) {
        ang = angleABf(npc->pos.x, npc->pos.y, *(f32*)(mp + 0x5c), *(f32*)(mp + 0x60));
    } else {
        ang = angleABf(npc->pos.z, npc->pos.y, *(f32*)(mp + 0x64), *(f32*)(mp + 0x60));
    }
    diff = __fabsf(compAngle(90.0f + *(f32*)((u8*)npc + 0x618), ang));
    ret = 0;
    if (*(s32*)((u8*)npc + 0x508) == 1) {
        if (90.0f < diff) {
            ret = 1;
        }
    } else {
        if (90.0f >= diff) {
            ret = 1;
        }
    }
    return ret;
}

s32 func_801b2574(NpcEntry* npc) {
    if (func_801b24c0(npc) != 0) {
        return 0;
    }
    return func_801b20dc(npc);
}

s32 func_801b285c(NpcEntry* npc) {
    if (func_801b24c0(npc) != 0) {
        return 1;
    }
    return func_801b2640((u8 *)(npc));
}

void func_801b4fcc(NpcPart* part, Vec3* outPos) {
    NpcAnim* anim = &part->anim;
    u32 flags = part->flag2c;
    Vec3 tmp = part->pos;
    NpcEntry* owner = part->owner;
    s32 dir;
    if (flags & 0x00200000U) {
        dir = *(s32*)((u8*)owner + 0x508);
    } else {
        dir = part->unk_48;
    }
    if (flags & 0x01000000U) {
        func_801b4514(owner, part, anim, dir, &part->pos, &owner->pos, 0);
    } else {
        func_801b4514(owner, part, anim, dir, &owner->pos, &owner->pos, 0);
    }
    tmp.x = *(f32*)((u8*)anim + 0x138);
    tmp.y = *(f32*)((u8*)anim + 0x13c);
    tmp.z = *(f32*)((u8*)anim + 0x140);
    outPos->x = tmp.x;
    outPos->y = tmp.y;
    outPos->z = tmp.z;
}

void func_801bd4ac(NpcEntry* unused, NpcPart* part) {
    f32 px = part->pos.x;
    f32 pz = part->pos.z;
    f32 vx = *(f32*)((u8*)part + 0x32c);
    f32 vz = *(f32*)((u8*)part + 0x334);
    (void)unused;
    part->prevPos.x = px;
    part->prevPos.z = pz;
    if (part->flag2c & 0x04000000U) {
        part->pos.x = px + vx;
        part->pos.z = pz + vz;
    } else {
        f32 nx = px;
        f32 nz = part->pos.z;
        s32 hit = func_801bce2c(part, &nx, &nz, (u8*)part + 0x320, vx, vz);
        *(s32*)((u8*)part + 0x360) = hit;
        if (hit != 0) {
            func_801bce2c(part, &part->pos.x, &part->pos.z, (u8*)part + 0x320, nx - part->pos.x, nz - part->pos.z);
        } else {
            part->pos.x = nx;
            part->pos.z = nz;
            *(f32*)((u8*)part + 0x32c) = 0.0f;
            *(f32*)((u8*)part + 0x334) = 0.0f;
        }
    }
}

NpcPart* func_801c3cb4(void* a, NpcEntry* npc, void* b, void* c) {
    u32 f8 = npc->flag8;
    NpcPart* part;
    NpcPart* bestPart;
    s32 best;
    best = -1;
    bestPart = 0;
    if (!(f8 & 0x00400000U) && npc->unk_2f8 != 1) {
        return 0;
    }
    if (!(f8 & 0x00080000U)) {
        if (marioCheck3d() == 0) {
            if (npc->flipped != 0) {
                return 0;
            }
        } else {
            if (npc->flipped != 1) {
                return 0;
            }
        }
    }
    for (part = *(NpcPart**)((u8*)npc + 0x714); part != 0; part = part->next) {
        s32 prio = *(s32*)((u8*)part + 4);
        if (prio > best && func_801c3d94(a, part, b, c) != 0) {
            best = *(s32*)((u8*)part + 4);
            bestPart = part;
        }
    }
    return bestPart;
}

s32 func_801c8000(void* unused, NpcEntry* npc) {
    (void)unused;
    if (*(s32*)((u8*)npc + 0x570) != 0) {
        return 0;
    }
    if ((*(u32*)((u8*)npc + 0x10) & 0x2000U) && pouchCountUseItems() > 0) {
        s32 i;
        s32 item = 0;
        for (i = 0; i < 10; i++) {
            item = *(u16*)(pouchGetPtr() + 0x60 + i * 2);
            if (item != 0) {
                break;
            }
        }
        if (item != 0) {
            pouchRemoveItem(item);
            *(s32*)((u8*)npc + 0x570) = item;
            return 1;
        }
    }
    if (*(u32*)((u8*)npc + 0x10) & 0x1000U) {
        s32 steal = 10;
        s32 coins = pouchGetCoin();
        if (coins < 10) {
            steal = coins;
        }
        if (steal > 0) {
            *(s32*)((u8*)npc + 0x56c) = steal;
            pouchSetCoin(coins - steal);
            return 1;
        }
    }
    return 0;
}

void func_801ca310(NpcEntry* npc) {
    s32 i;
    NpcSub16c* sub = npc->sub16c;
    f32 v = 0.1f;
    *(f32*)((u8*)npc + 0x164) = v;
    npc->unk_15c = 1;
    *(f32*)((u8*)npc + 0x168) = 2.0f * v;
    for (i = 0; i < 3; i++, sub++) {
        if ((sub->flag & 1) && sub->animPoseId != -1) {
            animPoseRelease(sub->animPoseId);
            sub->animPoseId = -1;
        }
    }
    memset(npc->sub16c, 0, 3 * sizeof(NpcSub16c));
}

void func_801cbfe8(NpcEntry* npc, s32 flip, f32 t, f32 dur) {
    if (npc->flag8 & 0x00080000U) {
        return;
    }
    *(s32*)((u8*)npc + 0x3cc) = 10;
    if (t <= 0.0f) {
        *(s32*)((u8*)npc + 0x3cc) = 0;
        npc->flipped = flip;
        *(s32*)((u8*)npc + 0x4ac) = flip;
        if (flip == 0) {
            *(f32*)((u8*)npc + 0x3c4) = 0.0f;
        } else {
            *(f32*)((u8*)npc + 0x3c4) = 270.0f;
        }
    } else if (flip == 0) {
        *(f32*)((u8*)npc + 0x3c4) = reviseAngle(270.0f + (450.0f * t) / dur);
    } else {
        *(f32*)((u8*)npc + 0x3c4) = reviseAngle(-((450.0f * t) / dur));
    }
}

s32 func_801cf0a0(u8* a, u8* b) {
    NpcEntry* npc = *(NpcEntry**)(a + 0x40);
    u32 flags = *(u32*)(b + 4);
    s32 is3d;
    if (npc == 0) {
        return 0;
    }
    if (npc->flag8 & 0x00100000U) {
        u8* mp = (u8*)marioGetPtr();
        if (camCheck3d(*(s32*)(mp + 0x120)) == 0) {
            is3d = 0;
        } else {
            is3d = 1;
        }
    } else if (npc->flipped == 0) {
        is3d = 0;
        if (npc->flag8 & 0x02000000U) {
            is3d = 1;
        }
    } else {
        is3d = 1;
    }
    if (is3d == 0) {
        if (flags & 0x20000000U) {
            return 0;
        }
    } else {
        if (flags & 0x40000000U) {
            return 0;
        }
    }
    if (!(flags & 0x200U)) {
        return 0;
    }
    return 1;
}

void func_801d23dc(s32 group) {
    s32 i;
    NpcEntry* e = lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, e++) {
        if ((e->flag8 & 1) && (group == -1 || *(s32*)((u8*)e + 0x4a0) == group)) {
            NpcPart* part;
            if (e->anim.animPoseId != -1) {
                func_80043b90(e->anim.animPoseId);
            }
            for (part = *(NpcPart**)((u8*)e + 0x714); part != 0; part = part->next) {
                if (part->anim.animPoseId != -1) {
                    func_80043b90(part->anim.animPoseId);
                }
            }
        }
    }
}

void func_801d2498(s32 group) {
    s32 i;
    NpcEntry* e = lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, e++) {
        if ((e->flag8 & 1) && (group == -1 || *(s32*)((u8*)e + 0x4a0) == group)) {
            NpcPart* part;
            if (e->anim.animPoseId != -1) {
                func_80043ca4(e->anim.animPoseId);
            }
            for (part = *(NpcPart**)((u8*)e + 0x714); part != 0; part = part->next) {
                if (part->anim.animPoseId != -1) {
                    func_80043ca4(part->anim.animPoseId);
                }
            }
        }
    }
}


extern void PSVECScale(const Vec3* src, Vec3* dst, f32 scale);
extern void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
extern void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
extern void func_801c498c(s32, void *, Vec3 *, void *, Vec3 *);
extern f32 func_801318bc(void);
extern void* func_80137974(Vec3* pos, f32* a, f32* b, f32 c);
extern f32 func_801318f8(void);
extern void animPoseSetMaterialEvtColor(s32 id, u8* col);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseDrawMtx(s32 id, void* mtx, s32 mode, f32 a, f32 b);
extern void* evtEntry(void* script, s32 prio, s32 flags);
extern const char* hitGetName(void* hit);
extern void func_800c9f60(s32 a, s32 b, s32 c, f32 x, f32 y, f32 z);
extern void func_800d17c8(s32 a, s32 xp, s32 mult, f32 x, f32 y, f32 z);
extern void func_801496cc(void* p);

void npcSetStayPose(const char* name);
void npcSetTalkPose(const char* name);
void func_801cd124(u8* npc);
void func_801cd5e8(u8* npc);
void* func_801c3bc4(u8* mp, void* a, void* b);
f32 func_801aada8(f32 a, f32 b);
void func_801b5118(s32 camId, u8* p);
void func_801be6cc(void);
void func_801bf6a4(void* h1, void* h2);
s32 func_801d2208(u8* npc, s32* outA, s32* outB);
void func_801aaca4(u8* npc);
void func_801cd834(u8* npc, u8* part, u8* anim);
void func_801ccce0(u8* npc, u8* part, void* arg);
void func_801cd6d4(u8* npc, u8* part, void* arg);
void func_801cce10(u8* npc, u8* part, void* arg);
f32 func_801adda4(u8* p, f32 x1, f32 z1, f32 x2, f32 z2);
s32 npcHandleHitXp(u8* npc, u8* target, s32 baseXp, u32 combo);
void func_801cc9dc(u8* npc, u8* part, void* arg);

static inline u8* npcFindByNameInline(const char* name) {
    u8* wp = (u8*)lbl_805ae188;
    s32 max;
    u8* npc;
    s32 i;
    npc = *(u8**)(wp + 8);
    max = *(s32*)(wp + 4);
    for (i = 0; i < max; i++, npc += 0x748) {
        if ((*(u32*)(npc + 8) & 1U) && strcmp((const char*)(npc + 0x24), name) == 0) {
            return npc;
        }
    }
    return 0;
}

void npcSetStayPose(const char* name) {
    u8* npc = npcFindByNameInline(name);
    if (npc != 0) {
        u8* part = *(u8**)(npc + 0x714);
        if (!(*(u32*)(npc + 0x88) & 0x20000000U)) {
            npcSetAnimSub((NpcEntry*)npc, (NpcAnim*)(npc + 0x44), 0, 0, 0);
        }
        while (part != 0) {
            npcSetAnimSub(*(NpcEntry**)(part + 0x388), (NpcAnim*)(part + 0x54), 0, 0, 0);
            part = *(u8**)(part + 0x390);
        }
    }
}

void npcSetTalkPose(const char* name) {
    u8* npc = npcFindByNameInline(name);
    if (npc != 0) {
        u8* part = *(u8**)(npc + 0x714);
        if (!(*(u32*)(npc + 0x88) & 0x20000000U)) {
            npcSetAnimSub((NpcEntry*)npc, (NpcAnim*)(npc + 0x44), 3, 0, 0);
        }
        while (part != 0) {
            npcSetAnimSub(*(NpcEntry**)(part + 0x388), (NpcAnim*)(part + 0x54), 3, 0, 0);
            part = *(u8**)(part + 0x390);
        }
    }
}

void func_801cd124(u8* npc) {
    Vec3 v = { 0.0f, 0.0f, 0.0f };
    f32 t0 = *(f32*)(npc + 0x680);
    f32 t1 = t0 - *(f32*)(npc + 0x444);
    f32 u0, u1, d0, d1;
    *(f32*)(npc + 0x680) = t1;
    if (t1 <= 0.0f) {
        *(f32*)(npc + 0x680) = 0.0f;
    }
    u0 = (0.35f - t0) / 0.35f;
    u1 = (0.35f - *(f32*)(npc + 0x680)) / 0.35f;
    v = *(Vec3*)(npc + 0x674);
    d1 = 75.0f - ((1.0f - u1) * (1.0f - u1)) * 75.0f;
    d0 = 75.0f - ((1.0f - u0) * (1.0f - u0)) * 75.0f;
    PSVECScale(&v, &v, d1 - d0);
    *(f32*)(npc + 0x3fc) += v.x;
    *(f32*)(npc + 0x400) += v.y;
    *(f32*)(npc + 0x404) += v.z;
}

void func_801cd5e8(u8* npc) {
    Vec3 v = { 0.0f, 0.0f, 0.0f };
    f32 t0 = *(f32*)(npc + 0x698);
    f32 t1 = t0 - *(f32*)(npc + 0x444);
    f32 u0, u1, d0, d1;
    *(f32*)(npc + 0x698) = t1;
    if (t1 <= 0.0f) {
        *(f32*)(npc + 0x698) = 0.0f;
    }
    u0 = (0.35f - t0) / 0.35f;
    u1 = (0.35f - *(f32*)(npc + 0x698)) / 0.35f;
    v = *(Vec3*)(npc + 0x68c);
    d1 = 75.0f - ((1.0f - u1) * (1.0f - u1)) * 75.0f;
    d0 = 75.0f - ((1.0f - u0) * (1.0f - u0)) * 75.0f;
    PSVECScale(&v, &v, d1 - d0);
    *(f32*)(npc + 0x3fc) += v.x;
    *(f32*)(npc + 0x400) += v.y;
    *(f32*)(npc + 0x404) += v.z;
}

void* func_801c3bc4(u8* mp, void* a, void* b) {
    f32 bestY = -10000.0f;
    u8* npc;
    s32 i;
    void* best = 0;
    if (*(u32*)(mp + 0) & 0x02000000U) {
        return 0;
    }
    npc = *(u8**)((u8*)lbl_805ae188 + 8);
    for (i = 0; i < *(s32*)((u8*)lbl_805ae188 + 4); i++, npc += 0x748) {
        if (*(u32*)(npc + 8) & 1U) {
            void* hit = func_801c3cb4(mp, (NpcEntry*)npc, a, b);
            if (hit != 0) {
                Vec3 out;
                func_801c498c(marioCheck3d(), mp, (Vec3*)(mp + 0x5c), hit, &out);
                if (best == 0 || out.y > bestY) {
                    best = hit;
                    bestY = out.y;
                }
            }
        }
    }
    return best;
}

s32 npcSetAnimSub(NpcEntry* npc_e, NpcAnim* anim_a, s32 id, s32 flag, s32 mask) {
    s32 ret = 0;
    u8* part;
    s32 m;
    if (anim_a != 0) {
        if (*(s32*)anim_a != -1) {
            ret = _npcSetAnim(npc_e, anim_a, id, flag);
        }
        m = *((u8*)anim_a + 0xcd);
    } else {
        m = mask;
    }
    if (m == 0) {
        return ret;
    }
    {
        NpcAnim* a = (NpcAnim*)((u8*)npc_e + 0x44);
        if (*(s32*)a != -1 && a != anim_a && (*((u8*)a + 0xcd) & m) && *(s32*)a != -1) {
            _npcSetAnim(npc_e, a, id, flag);
        }
    }
    for (part = *(u8**)((u8*)npc_e + 0x714); part != 0; part = *(u8**)(part + 0x390)) {
        NpcAnim* a = (NpcAnim*)(part + 0x54);
        if (*(s32*)a != -1 && a != anim_a && (*((u8*)a + 0xcd) & m) && *(s32*)a != -1) {
            _npcSetAnim(npc_e, a, id, flag);
        }
    }
    return ret;
}

f32 func_801aada8(f32 a, f32 b) {
    u8* mp = (u8*)marioGetPtr();
    Vec3 pos;
    f32 r, outVal;
    f32 extra;
    void* hit;
    pos = *(Vec3*)(mp + 0x5c);
    r = func_801318bc();
    extra = (*(u32*)(mp + 0) & 0x00010000U) ? *(f32*)(mp + 0xce0) : 0.0f;
    hit = func_80137974(&pos, &r, &outVal, extra + (b - a));
    *(void**)(mp + 0x1d4) = hit;
    if (hit != 0) {
        switch (marioGetGravity()) {
        case 2:
        case 3:
            b = pos.x;
            break;
        case 0:
        case 1:
        default:
            b = pos.y;
            break;
        }
        if (outVal != -10000.0f) {
            b -= outVal;
        } else {
            b -= func_801318f8();
        }
    }
    return b;
}

extern void PSVECCrossProduct(const Vec3 *a, const Vec3 *b, Vec3 *axb);
extern void PSVECNormalize(const Vec3 *src, Vec3 *unit);
extern void effSmallStar(s32 a, s32 b, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz);
extern void func_80143064(Vec3 *dir, f32 scale, f32 y, s32 flag, u8 *npc);
extern void *func_8015ae08(s32 *outCount);
extern void func_8015ae94(void *obj);
extern void marioChgMot(s32 mot);
extern void marioSetFallPara(void);
extern void spsndSFXOn(const char *name);
extern s32 func_8016bba4(void);
extern s32 func_80158930(void);
extern s32 func_80115970(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 pouchGetLevel(void);
extern s32 irand(s32 max);
extern s32 marioCalcDamageToEnemy(s32 attackType, s32 npcAttr);
extern void npcGetDefense(u8 *def, s32 type, s32 *outDef, u32 *outAttr);
extern void func_801326c8(s32 idx, Vec3 *out);
extern void func_80094020(s32 a, s32 b, f32 x, f32 y, f32 z);
extern void func_80058700(s32 a, s32 b, f32 c, f32 d, f32 e);
extern void func_802500b0(s32 arg0, f32 x, f32 y, f32 z);
extern s32 func_80171e10(void);
extern u16 func_801d1240(void *arg0, u8 *npc, void *arg2, void *arg3, s32 flag);
extern s32 func_801d10cc(s32 unused, u8 *npc);
extern s32 func_801d1424(s32 unused, u8 *npc);
extern s32 func_801b73cc(void *, u8 *, void *, void *, s32 *, Vec3 *, s32 *);
extern s32 func_801b7a20(void *arg0, NpcEntry *npcArg, void *arg2, s32 *outArg3, s32 *outDmg, Vec3 *outPos);
extern s32 func_801b8064(u8 *mp, u8 *npc, s32 unused, s32 *outArg3, s32 *outDmg);
extern s32 func_801b84d4(u8 *mp, u8 *hitObj, u8 *npc, u32 attr, s32 *outHitType, s32 *outMode, u32 *outFlags, s32 *outDmg);
extern s32 func_801bb6fc(u8 *mp, u8 *hitObj, u8 *npc, s32 u1, s32 u2, u32 *outFlag, u32 *out2);

static inline void npcHitMain_getPartDef(u8 *npc, s32 partId, s32 type, s32 *outDef, u32 *outAttr) {
    u8 *part;
    *outDef = 0;
    *outAttr = 0;
    part = *(u8 **)(npc + 0x714);
    if (part == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    part = npcMain_findPartById(part, partId);
    if (part == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    if (*(u8 **)(part + 0x4c) == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24, partId);
        return;
    }
    npcGetDefense(*(u8 **)(part + 0x4c), type, outDef, outAttr);
}

static inline void npcHitMain_getPartWorldPos(u8 *part, Vec3 *out) {
    u32 flags = *(u32 *)(part + 0x2c);
    u8 *anim = part + 0x54;
    Vec3 tmp = *(Vec3 *)(part + 8);
    u8 *owner = *(u8 **)(part + 0x388);
    s32 dir = (flags & 0x00200000U) ? *(s32 *)(owner + 0x508) : *(s32 *)(part + 0x48);
    if (flags & 0x01000000U) {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
    } else {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
    }
    tmp = *(Vec3 *)(anim + 0x138);
    *out = tmp;
}

static inline f32 npcHitMain_getPartHeight(u8 *npc, s32 partId) {
    u8 *part = npcMain_findPartById(*(u8 **)(npc + 0x714), partId);
    f32 hDef = (f32)npcMain_getTblVal(*(s32 **)(part + 0x50), 3);
    f32 h = *(f32 *)(part + 0x40);
    u8 *owner = *(u8 **)(part + 0x388);
    if ((*(u32 *)(owner + 0x10) & 3U) && fabs(hDef) > 1.0) {
        h = hDef;
    }
    return h * *(f32 *)(part + 0xf8);
}

static inline s32 npcHitMain_getDirFlag(u8 *npc) {
    if (*(u32 *)(npc + 8) & 0x00080000U) {
        if (marioCheck3d()) {
            return 1;
        }
        return 0;
    }
    return *(s32 *)(npc + 0x2ec) != 0;
}

static inline s32 npcHitMain_chkPeachGuard(void) {
    u8 *mp2 = (u8 *)marioGetPtr();
    if (func_80149680() == 0) {
        return 0;
    }
    return *(s32 *)(mp2 + 0x1344) < 10;
}

static inline void npcHitMain_playSfx3D(u8 *npc, const char *name, Vec3 *pos) {
    s32 sfx = spsndSFXOn_3D(name, pos);
    s32 animId = *(s32 *)(npc + 0x44);
    if (animId != -1 && !(animPoseGetFlagF0(animId) & 0x20000000U)) {
        spsndSFX_flagOn(sfx, 0x400);
    }
}

static const Vec3 npcHitMain_downVec = {0.0f, -1.0f, 0.0f};

void npcHitMain(void) {
    u8 *mp;
    u8 *npc;
    u8 *tribe;
    s32 i;
    f32 bestY;
    s32 didHit;
    s32 hitType;
    u32 hitFlags;
    s32 dmg;
    s32 mode;
    Vec3 knockVec;
    f32 knockScale;
    f32 knockY;
    s32 knockFlag;
    u8 *knockNpc;

    knockScale = 0.0f;
    hitFlags = 0;
    knockY = 0.0f;
    knockFlag = 0;
    knockNpc = NULL;
    *(u32 *)&knockVec.x = 0;
    *(u32 *)&knockVec.y = 0;
    *(u32 *)&knockVec.z = 0;

    mp = (u8 *)marioGetPtr();
    if (mp == NULL) {
        return;
    }
    switch (marioGetGravity()) {
        case 2:
            bestY = -10000.0f;
            break;
        case 3:
            bestY = 10000.0f;
            break;
        case 1:
            bestY = 10000.0f;
            break;
        default:
            bestY = -10000.0f;
            break;
    }
    didHit = 0;
    hitType = 0;

    if (!(*(u32 *)(mp + 0) & 1U)) {
        return;
    }
    {
        u16 mot = *(u16 *)(mp + 0x2c);
        if (mot == 0x14 || mot == 0x18 || mot == 0x1e || mot == 0x1b || mot == 0x19 || mot == 0x23) {
            return;
        }
    }
    if (marioKeyOffChk() != 0) {
        return;
    }
    if (marioCtrlOffChk() != 0) {
        return;
    }

    for (i = 0, npc = (u8 *)lbl_805ae188->entries, tribe = (u8 *)lbl_8043bf30;
         i < lbl_805ae188->num;
         i++, npc += 0x748, tribe += 0x68) {
        u32 f8 = *(u32 *)(npc + 8);
        if (!(f8 & 1U) || (f8 & 0x40000000U)) {
            continue;
        }
        if (*(u32 *)(npc + 0xc) & 0x20U) {
            continue;
        }
        if (*(u32 *)(npc + 0x46c) & 0x00020000U) {
            continue;
        }
        {
            s32 st = *(s32 *)(npc + 0x2f8);
            if (st == 7 || st == 6 || st == 0) {
                continue;
            }
        }
        if (*(f32 *)(npc + 0x444) <= 0.0f) {
            continue;
        }
        *(u32 *)(npc + 0x46c) &= ~0x00080000U;

        if ((func_8016bba4() != 0 || func_80158930() != 0) && *(f32 *)(npc + 0x680) <= 0.0f) {
            s32 partId = func_801d1240(mp, npc, &hitFlags, &dmg, func_8016bba4() == 0);
            if (partId != 0) {
                u8 *part = npcMain_findPartById(*(u8 **)(npc + 0x714), partId);
                Vec3 pos;
                npcHitMain_getPartWorldPos(part, &pos);
                if (*(void **)(npc + 0x684) != NULL) {
                    *(s32 *)(npc + 0x70c) = 1;
                    (*(void (**)(u8 *, u8 *, Vec3 *))(npc + 0x684))(npc, part, &pos);
                    spsndSFXOn(lbl_80339c04 + 0x71);
                    func_802500b0(0, pos.x, pos.y, pos.z);
                    continue;
                }
            }
        }

        if (*(f32 *)(mp + 0x48) != 0.0f && npcHitMain_chkPeachGuard()) {
                s32 partId = ((s32 (*)(u8 *, u8 *, u32 *, s32 *))func_801d10cc)(mp, npc, &hitFlags, &dmg);
                if (partId != 0) {
                    u8 *part = npcMain_findPartById(*(u8 **)(npc + 0x714), partId);
                    Vec3 pos;
                    npcHitMain_getPartWorldPos(part, &pos);
                    void (*cb)(u8 *, u8 *, Vec3 *) = *(void (**)(u8 *, u8 *, Vec3 *))(npc + 0x66c);
                    if (cb != NULL) {
                        cb(npc, part, &pos);
                        npcHitMain_playSfx3D(npc, lbl_80339c04 + 0x88, &pos);
                        continue;
                    }
                }
        }

        if (*(f32 *)(mp + 0x48) != 0.0f && (*(u32 *)(mp + 0x10) & 0x80U) &&
            *(f32 *)(npc + 0x634) <= 0.0f && *(f32 *)(npc + 0x698) <= 0.0f &&
            *(s32 *)(npc + 0x620) != 0x2b) {
            s32 partId = ((s32 (*)(u8 *, u8 *, u32 *, s32 *))func_801d1424)(mp, npc, &hitFlags, &dmg);
            if (partId != 0) {
                u8 *part = npcMain_findPartById(*(u8 **)(npc + 0x714), partId);
                s32 doHit = 0;
                s32 defVal;
                u32 defAttr;
                *(f32 *)(npc + 0x634) = 1.0f;
                if (hitFlags & 0x04000000U) {
                    defVal = 0;
                    defAttr = 0;
                } else {
                    npcHitMain_getPartDef(npc, partId, 0x2b, &defVal, &defAttr);
                }
                if (!(defAttr & 5U)) {
                    defVal += (pouchGetLevel() - *(s32 *)(npc + 0x61c)) * 3;
                    if (irand(99) < defVal) {
                        doHit = 1;
                    }
                }
                if (doHit) {
                    Vec3 pos;
                    npcHitMain_getPartWorldPos(part, &pos);
                    void (*cb)(u8 *, u8 *, Vec3 *) = *(void (**)(u8 *, u8 *, Vec3 *))(npc + 0x69c);
                    if (cb != NULL) {
                        cb(npc, part, &pos);
                    }
                    func_801c65e8(0, func_801c2480((NpcEntry *)npc, npcHitMain_getDirFlag(npc)), 0x1e, 0, 0x20, 0);
                    continue;
                }
            }
        }

        if (!(*(u32 *)(mp + 0) & 0x02000000U) && func_80115970() != 0) {
            Vec3 hitPos;
            s32 subType;
            s32 partId = ((s32 (*)(u8 *, u8 *, s32, u32 *, s32 *, Vec3 *, s32 *))func_801b73cc)(
                mp, npc, 3, &hitFlags, &dmg, &hitPos, &subType);
            if (partId != 0) {
                npcHitMain_playSfx3D(npc, lbl_80339c04 + 0x101, &hitPos);
                if (subType == 1) {
                    func_801c65e8((s32)mp, (NpcPart *)npcMain_findPartById(*(u8 **)(npc + 0x714), partId), 0x20, dmg, (s32)hitFlags, 0);
                } else {
                    func_801c65e8((s32)mp, (NpcPart *)npcMain_findPartById(*(u8 **)(npc + 0x714), partId), 0x1f, dmg, (s32)hitFlags, 0);
                }
                if (dmg > 0 && *(s32 *)(npc + 0x4f0) > 0) {
                    void (*cb)(u8 *, u8 *, s32, Vec3 *, s32) = *(void (**)(u8 *, u8 *, s32, Vec3 *, s32))(npc + 0x6b0);
                    if (cb != NULL) {
                        cb(npc, npcMain_findPartById(*(u8 **)(npc + 0x714), partId), 1, (Vec3 *)(npc + 0x2a0), 0);
                    }
                }
            }
        }

        if (!(*(u32 *)(mp + 0) & 0x02000000U)) {
            Vec3 hitPos;
            s32 partId = ((s32 (*)(u8 *, u8 *, s32, u32 *, s32 *, Vec3 *))func_801b7a20)(
                mp, npc, 3, &hitFlags, &dmg, &hitPos);
            if (partId != 0) {
                func_801c65e8((s32)mp, (NpcPart *)npcMain_findPartById(*(u8 **)(npc + 0x714), partId), 0xa, dmg, (s32)hitFlags, 0);
                *(f32 *)(npc + 0x63c) = 1.0f;
                func_80094020(1, 0, hitPos.x, hitPos.y, hitPos.z);
            }
        }

        if (!(*(u32 *)(mp + 0) & 0x02000000U)) {
            s32 partId = ((s32 (*)(u8 *, u8 *, s32, u32 *, s32 *))func_801b8064)(
                mp, npc, 3, &hitFlags, &dmg);
            if (partId != 0) {
                if (func_801c65e8((s32)mp, (NpcPart *)npcMain_findPartById(*(u8 **)(npc + 0x714), partId), 1, dmg, (s32)hitFlags, 0) == 2) {
                    void (*cb)(u8 *, u8 *, s32, Vec3 *, s32) = *(void (**)(u8 *, u8 *, s32, Vec3 *, s32))(npc + 0x6b0);
                    if (cb != NULL && dmg > 0) {
                        cb(npc, npcMain_findPartById(*(u8 **)(npc + 0x714), partId), 2, (Vec3 *)(npc + 0x2a0), 0);
                    }
                }
            }
        }

        if (!(*(u32 *)(mp + 0) & 0x02000000U)) {
            s32 partId = func_801bb6fc(mp, NULL, npc, 0, (s32)&hitType, &hitFlags, (u32 *)&dmg);
            if (partId != 0) {
                u8 *part = npcMain_findPartById(*(u8 **)(npc + 0x714), partId);
                Vec3 pos;
                f32 h;
                npcHitMain_getPartWorldPos(part, &pos);
                h = npcHitMain_getPartHeight(npc, *(u16 *)part);
                (void)(pos.y - 0.5f * h - func_801318bc());
                if (!(hitFlags & 0x01000000U)) {
                    s32 defVal;
                    u32 defAttr;
                    dmg = marioCalcDamageToEnemy(3, *(s32 *)(npc + 0x4a0));
                    npcHitMain_getPartDef(npc, *(u16 *)part, 0x16, &defVal, &defAttr);
                    if (!(defAttr & 4U)) {
                        func_801c65e8((s32)mp, (NpcPart *)npcMain_findPartById(*(u8 **)(npc + 0x714), partId), 0x16, dmg, (s32)hitFlags, 0);
                    }
                } else {
                    s32 defVal;
                    u32 defAttr;
                    npcHitMain_getPartDef(npc, *(u16 *)part, 0x8, &defVal, &defAttr);
                    if (!(defAttr & 4U)) {
                        func_801c65e8((s32)mp, (NpcPart *)npcMain_findPartById(*(u8 **)(npc + 0x714), partId), 0x8, dmg, (s32)hitFlags, 0);
                    }
                }
                marioChgMot(10);
                marioSetFallPara();
            }
        }

        if (!(*(u32 *)(mp + 0) & 0x02000000U) && *(f32 *)(npc + 0x6fc) <= 0.0f) {
            s32 oldHitType = hitType;
            s32 partId = func_801b84d4(mp, NULL, npc, 0xc, &hitType, &mode, &hitFlags, &dmg);
            if (partId != 0) {
                *(s32 *)(npc + 0x300) = 4;
                if (!(hitFlags & 0x01000000U)) {
                    if (*(u16 *)(mp + 0x2c) == 0xe) {
                        dmg = marioCalcDamageToEnemy(0xf, *(s32 *)(npc + 0x4a0));
                    } else if (mode != 3) {
                        if (func_80171e10() == 4) {
                            dmg = marioCalcDamageToEnemy(5, *(s32 *)(npc + 0x4a0));
                        } else {
                            dmg = marioCalcDamageToEnemy(0, *(s32 *)(npc + 0x4a0));
                        }
                    }
                }
                if (mode == 3) {
                    s32 defVal;
                    u32 defAttr;
                    npcHitMain_getPartDef(npc, partId, 3, &defVal, &defAttr);
                    if (!(defAttr & 4U)) {
                        *(f32 *)(npc + 0x638) = 1.0f;
                    }
                }
                knockNpc = npc;
                *(u8 *)(npc + 0x704) = (u8)(*(u8 *)(npc + 0x704) + 1);
                *(f32 *)(npc + 0x700) = 0.0f;
                if (*(u8 *)(npc + 0x704) >= 10) {
                    *(f32 *)(npc + 0x6fc) = 1.0f;
                }
                switch (func_801c65e8((s32)mp, (NpcPart *)npcMain_findPartById(*(u8 **)(npc + 0x714), partId), mode, dmg, (s32)hitFlags, 0)) {
                    case 0:
                    case 1:
                        if (!(*(u32 *)(npc + 0x10) & 0x01000000U) && hitType == 1) {
                            hitType = 2;
                        }
                        break;
                    case 3:
                        hitType = oldHitType;
                        partId = 0;
                        break;
                    default:
                        if (mode == 3) {
                            Vec3 pos;
                            func_801326c8(0, &pos);
                            func_80094020(0, 0, pos.x, pos.y, pos.z);
                        } else {
                            if (*(u32 *)(npcMain_findPartById(*(u8 **)(npc + 0x714), partId) + 0x2c) & 0x8000U) {
                                hitType = 6;
                            }
                        }
                        *(f32 *)(npc + 0x3b8) = 0.0f;
                        break;
                }
                if (partId != 0) {
                    didHit = 1;
                    switch (marioGetGravity()) {
                        case 2:
                            bestY = -10000.0f;
                            break;
                        case 3:
                            bestY = 10000.0f;
                            break;
                        case 1:
                            bestY = 10000.0f;
                            break;
                        default:
                            bestY = -10000.0f;
                            break;
                    }
                    {
                        void (*cb)(u8 *, u8 *, s32, Vec3 *, s32) = *(void (**)(u8 *, u8 *, s32, Vec3 *, s32))(npc + 0x6b0);
                        if (cb != NULL) {
                            cb(npc, npcMain_findPartById(*(u8 **)(npc + 0x714), partId), 5, (Vec3 *)(npc + 0x2a0), hitType);
                        }
                    }
                    if (hitType == 1 || hitType == 3 || hitType == 5 || hitType == 2) {
                        u8 *part = npcMain_findPartById(*(u8 **)(npc + 0x714), partId);
                        Vec3 pos;
                        npcHitMain_getPartWorldPos(part, &pos);
                        if (!(*(u32 *)(npcMain_findPartById(*(u8 **)(npc + 0x714), partId) + 0x2c) & 0x00040000U)) {
                            f32 y;
                            switch (marioGetGravity()) {
                                case 2:
                                    y = pos.x + 0.5f * npcHitMain_getPartHeight(npc, partId);
                                    if (y > bestY) {
                                        bestY = y;
                                    }
                                    break;
                                case 3:
                                    y = pos.x - 0.5f * npcHitMain_getPartHeight(npc, partId);
                                    if (y < bestY) {
                                        bestY = y;
                                    }
                                    break;
                                case 1:
                                    y = pos.y - 0.5f * npcHitMain_getPartHeight(npc, partId);
                                    if (y < bestY) {
                                        bestY = y;
                                    }
                                    break;
                                default:
                                    y = pos.y + 0.5f * npcHitMain_getPartHeight(npc, partId);
                                    if (y > bestY) {
                                        bestY = y;
                                    }
                                    break;
                            }
                            {
                                u8 *p2 = npcMain_findPartById(*(u8 **)(npc + 0x714), partId);
                                if (!(*(u32 *)(p2 + 0x2c) & 0x00004000U)) {
                                    Vec3 ppos;
                                    npcHitMain_getPartWorldPos(p2, &ppos);
                                    f32 k;
                                    knockFlag = 1;
                                    PSVECSubtract(mp + 0x5c, &ppos, &knockVec);
                                    if (*(u32 *)(mp + 4) & 0x00400000U) {
                                        knockVec.y = (f32)fabs(knockVec.y);
                                        k = 1.0f;
                                    } else if (marioCheck3d() == 0) {
                                        u8 *p3 = npcMain_findPartById(*(u8 **)(npc + 0x714), partId);
                                        f32 r = *(f32 *)(p3 + 0x3c) * *(f32 *)(p3 + 0xf4);
                                        Vec3 v = knockVec;
                                        Vec3 down = npcHitMain_downVec;
                                        Vec3 camDir;
                                        Vec3 right;
                                        (void)v;
                                        camDir = *(Vec3 *)((u8 *)camGetPtr(5) + 0x74);
                                        PSVECCrossProduct(&camDir, &down, &right);
                                        PSVECNormalize(&right, &right);
                                        knockVec.x *= (f32)fabs(right.x);
                                        knockVec.y *= (f32)fabs(right.y);
                                        knockVec.z *= (f32)fabs(right.z);
                                        k = PSVecMag(&knockVec) / r;
                                        if (k < *(f32 *)(tribe + 0x60)) {
                                            k = *(f32 *)(tribe + 0x60);
                                        }
                                        if (k > 1.0f) {
                                            k = 1.0f;
                                        }
                                    } else {
                                        u8 *p3 = npcMain_findPartById(*(u8 **)(npc + 0x714), partId);
                                        f32 r1 = *(f32 *)(p3 + 0x3c) * *(f32 *)(p3 + 0xf4);
                                        f32 r2 = *(f32 *)(p3 + 0x44) * *(f32 *)(p3 + 0xfc);
                                        f32 r = distABf(0.0f, 0.0f, r1, r2);
                                        Vec3 xz;
                                        if (r < 1.0f) {
                                            r = 1.0f;
                                        }
                                        xz.x = knockVec.x;
                                        xz.y = 0.0f;
                                        xz.z = knockVec.z;
                                        k = PSVecMag(&xz) / r;
                                        if (k < *(f32 *)(tribe + 0x60)) {
                                            k = *(f32 *)(tribe + 0x60);
                                        }
                                        if (k > 1.0f) {
                                            k = 1.0f;
                                        }
                                        knockVec.y = 0.0f;
                                    }
                                    k *= *(f32 *)(p2 + 0x37c);
                                    if (k > knockScale) {
                                        knockScale = k;
                                    }
                                    if (*(f32 *)(p2 + 0x380) > knockY) {
                                        knockY = *(f32 *)(p2 + 0x380);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        {
            s32 count;
            u8 *obj = (u8 *)func_8015ae08(&count);
            s32 j;
            for (j = 0; j < count; j++, obj += 0xb8) {
                u32 flags = *(u32 *)obj;
                if ((flags & 1U) && !(flags & 4U)) {
                    s32 subFlag = 0;
                    s32 partId = func_801b84d4(mp, obj, npc, 0xc, &subFlag, &mode, &hitFlags, &dmg);
                    if (partId != 0) {
                        dmg = marioCalcDamageToEnemy(0x11, *(s32 *)(npc + 0x4a0));
                        *(s32 *)(npc + 0x300) = 4;
                        *(f32 *)(npc + 0x3b8) = 0.0f;
                        func_801c65e8(0, (NpcPart *)npcMain_findPartById(*(u8 **)(npc + 0x714), partId), 2, dmg, (s32)hitFlags, 0);
                        if (subFlag == 1) {
                            u8 *part = npcMain_findPartById(*(u8 **)(npc + 0x714), partId);
                            f32 y = *(f32 *)(part + 0xc) + npcHitMain_getPartHeight(npc, partId);
                            if (y > *(f32 *)(obj + 0x18)) {
                                *(f32 *)(obj + 0x18) = y;
                            }
                            if (hitType != 2) {
                                npcHitMain_playSfx3D(npc, lbl_80339c04 + 0x119, (Vec3 *)(obj + 0x14));
                            }
                            func_8015ae94(obj);
                        }
                    }
                }
            }
        }

        if (*(u32 *)(npc + 0x10) & 0x100U) {
            u8 *dirPart = (u8 *)func_801c2480((NpcEntry *)npc, npcHitMain_getDirFlag(npc));
            s32 defVal;
            u32 defAttr;
            *(u32 *)(npc + 0x10) &= ~0x100U;
            npcHitMain_getPartDef(npc, *(u16 *)dirPart, 7, &defVal, &defAttr);
            if ((hitFlags & 0x01000000U) || ((*(u32 *)(mp + 0) & 0x40000000U) && *(f32 *)(mp + 0x48) > 0.0f)) {
                if (!(defAttr & 4U)) {
                    hitFlags |= 0x01000000U;
                    func_801c65e8(0, func_801c2480((NpcEntry *)npc, npcHitMain_getDirFlag(npc)), 8, dmg, (s32)hitFlags, 0);
                }
            } else if (*(u32 *)(dirPart + 0x30) & 1U) {
                u32 f10 = *(u32 *)(npc + 0x10);
                *(f32 *)(npc + 0x3bc) = 250.0f;
                *(u32 *)(npc + 0x10) = f10 & ~0x100U;
                *(s32 *)(npc + 0x14) = 7;
                *(s32 *)(npc + 0x300) = 4;
                *(f32 *)(npc + 0x3b8) = 0.0f;
                *(u32 *)(npc + 0x398) |= 2U;
                if (f10 & 2U) {
                    func_801c65e8(0, func_801c2480((NpcEntry *)npc, npcHitMain_getDirFlag(npc)), 7, 0, 1, 0);
                } else {
                    func_801c65e8(0, func_801c2480((NpcEntry *)npc, npcHitMain_getDirFlag(npc)), 7, 0, 2, 0);
                    npcHitMain_playSfx3D(npc, lbl_80339c04 + 0x1f, (Vec3 *)(npc + 0x2a0));
                }
            } else {
                s32 dirFlag = npcHitMain_getDirFlag(npc);
                s32 d = marioCalcDamageToEnemy(6, *(s32 *)(npc + 0x4a0));
                func_801c65e8(0, func_801c2480((NpcEntry *)npc, dirFlag), 7, d, 0, 0);
            }
        }
    }

    switch (marioGetGravity()) {
        case 2:
            if (bestY > -10000.0f) {
                *(f32 *)(mp + 0x5c) = func_801aada8(*(f32 *)(mp + 0x5c), bestY);
            }
            break;
        case 3:
            if (bestY < 10000.0f) {
                *(f32 *)(mp + 0x5c) = func_801aada8(*(f32 *)(mp + 0x5c), bestY);
            }
            break;
        case 1:
            if (bestY < 10000.0f) {
                *(f32 *)(mp + 0x60) = func_801aada8(*(f32 *)(mp + 0x60), bestY);
            }
            break;
        default:
            if (bestY > -10000.0f) {
                *(f32 *)(mp + 0x60) = func_801aada8(*(f32 *)(mp + 0x60), bestY);
            }
            break;
    }

    switch (hitType) {
        case 1:
            func_80143064(&knockVec, knockScale, knockY, knockFlag, knockNpc);
            func_80094020(0, 0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64));
            func_80058700(5, 80, 0.3f, 0.3f, 0.0f);
            break;
        case 2:
            func_80143064(&knockVec, knockScale, knockY, knockFlag, knockNpc);
            effSmallStar(2, 2, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64), 0.0f, -1.0f, 0.0f);
            break;
        case 3:
            func_80143064(&knockVec, knockScale, knockY, knockFlag, knockNpc);
            break;
        case 4:
            func_80094020(0, 0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64));
            break;
        case 5:
            func_80143064(&knockVec, knockScale, knockY, knockFlag, knockNpc);
            func_80058700(5, 80, 0.3f, 0.3f, 0.0f);
            func_80143064(&knockVec, knockScale, knockY, knockFlag, knockNpc);
            break;
        case 6:
            marioChgMot(0);
            break;
    }

    if (!didHit) {
        if (*(s32 *)(mp + 0x1c4) != 0 || (*(u32 *)(mp + 4) & 0x100U) ||
            (*(u32 *)(mp + 4) & 0x00400000U) || *(u16 *)(mp + 0x2c) == 0xd) {
            *(s32 *)(mp + 0x133c) = 0;
            *(s32 *)(mp + 0x1340) = 0;
            *(s32 *)(mp + 0x1344) = 0;
        }
    }
}

void func_801b5118(s32 camId, u8* p) {
    u8 col[4];
    u8 col2[4];
    void (*cb)(u8*, u8*);
    camGetPtr(camId);
    cb = *(void (**)(u8*, u8*))(p + 0x44);
    if (cb == 0) {
        col[0] = *(u8*)(p + 0x10);
        col[1] = *(u8*)(p + 0x11);
        col[2] = *(u8*)(p + 0x12);
        col[3] = *(u8*)(p + 0x13);
        col[3] = (u8)(128.0f - (128.0f * *(f32*)(p + 4)) / *(f32*)(p + 8));
    } else {
        cb(p, col);
    }
    *(u32*)col2 = *(u32*)col;
    animPoseSetMaterialEvtColor(*(s32*)(p + 0xc), col2);
    animPoseSetFlagF0On(*(s32*)(p + 0xc), 0x2000);
    animPoseDrawMtx(*(s32*)(p + 0xc), p + 0x14, 1, 0.0f, 2.0f);
    animPoseDrawMtx(*(s32*)(p + 0xc), p + 0x14, 2, 0.0f, 2.0f);
    animPoseDrawMtx(*(s32*)(p + 0xc), p + 0x14, 3, 0.0f, 2.0f);
}

void func_801be6cc(void) {
    u8* npc = *(u8**)((u8*)lbl_805ae188 + 8);
    s32 i;
    for (i = 0; i < *(s32*)((u8*)lbl_805ae188 + 4); i++, npc += 0x748) {
        if ((*(u32*)(npc + 8) & 1U) && !evtCheckID(*(s32*)(npc + 0x394))) {
            u8* ev = 0;
            if (*(void**)(npc + 0x348) != 0) {
                ev = (u8*)evtEntry(*(void**)(npc + 0x348), 0, 0);
                *(u32*)(npc + 0x10) |= 0x02000000U;
            } else if (*(void**)(npc + 0x360) != 0) {
                ev = (u8*)evtEntry(*(void**)(npc + 0x360), 0, 0);
                *(u32*)(npc + 0x10) &= ~0x02000000U;
            }
            if (ev != 0) {
                *(void**)(ev + 0x168) = npc;
                *(s32*)(npc + 0x394) = *(s32*)(ev + 0x158);
                *(s32*)(npc + 0x2f8) = 1;
                *(s32*)(npc + 0x38c) = 0;
            }
        }
    }
}

void func_801bf6a4(void* h1, void* h2) {
    const char* n1 = hitGetName(h1);
    const char* n2 = hitGetName(h2);
    u8* npc = *(u8**)((u8*)lbl_805ae188 + 8);
    const char* nh;
    s32 i;
    for (i = 0; i < *(s32*)((u8*)lbl_805ae188 + 4); i++, npc += 0x748) {
        if ((*(u32*)(npc + 8) & 1U) && *(void**)(npc + 0x40c) != 0) {
            nh = hitGetName(*(void**)(npc + 0x40c));
            if (nh != 0) {
                s32 match = 0;
                if (marioCheck3d() != 0 && n1 != 0 && strcmp(nh, n1) == 0) {
                    match = 1;
                }
                if (marioCheck3d() == 0 && n2 != 0 && strcmp(nh, n2) == 0) {
                    match = 1;
                }
                if (match != 0) {
                    *(u32*)(npc + 0x10) |= 0x100U;
                }
            }
        }
    }
}

s32 func_801d2208(u8* npc, s32* outA, s32* outB) {
    u32 f8;
    *outB = 0;
    f8 = *(u32*)(npc + 8) & 8U;
    if (f8 != 0 && *(s32*)(npc + 0x2f8) != 4 && *(s32*)(npc + 0x2f8) != 9) {
        *outA = 1;
    } else if (f8 == 0 && (*(s32*)(npc + 0x2f8) == 5 || *(s32*)(npc + 0x2f8) == 2)) {
        if (!(*(u32*)(npc + 0xc) & 0x00200000U) || *(s32*)(npc + 0x2f8) == 5) {
            *outA = 1;
        } else {
            *outA = 0;
        }
    } else {
        *outA = 0;
    }
    func_801ceeac((u8 *)(npc), outA, outB);
    if (*(s32*)(npc + 0x2f8) == 2 && (*(u32*)(npc + 0x4fc) & 0x00400000U)) {
        *outA = 0;
        *outB = 0;
    }
    return *outA;
}

void func_801aaca4(u8* npc) {
    *(u32*)(npc + 8) |= 0x80000000U;
    if (*(u8**)(npc + 0x71c) != 0) {
        *(void**)(*(u8**)(npc + 0x71c) + 0x720) = 0;
        *(void**)(npc + 0x71c) = 0;
    }
    if (*(u8**)(npc + 0x720) != 0) {
        u8* next = *(u8**)(npc + 0x720);
        void (*cb)(u8*) = *(void (**)(u8*))(next + 0x6ac);
        if (cb != 0) {
            cb(next);
        }
        func_801aaca4(*(u8**)(npc + 0x720));
    }
}

void func_801cc8d0(NpcEntry* npc_e) {
    u8* npc = (u8*)npc_e;
    Vec3 v = { 0.0f, 0.0f, 0.0f };
    f32 t0 = *(f32*)(npc + 0x668);
    f32 t1 = t0 - *(f32*)(npc + 0x444);
    *(f32*)(npc + 0x668) = t1;
    if (t1 <= 0.0f) {
        *(f32*)(npc + 0x668) = 0.0f;
    }
    v = *(Vec3*)(npc + 0x65c);
    PSVECScale(&v, &v, 60.0f * *(f32*)(npc + 0x444));
    if (*(s32*)(npc + 0x2f8) == 2 && *(s32*)(npc + 0x1c) == 0x1c && t0 < 0.3f) {
        if (*(void**)(npc + 0x40c) == 0) {
            *(f32*)(npc + 0x668) = 0.3f;
        } else {
            *(f32*)(npc + 0x668) = 0.0f;
        }
    }
    *(f32*)(npc + 0x3fc) += v.x;
    *(f32*)(npc + 0x400) += v.y;
    *(f32*)(npc + 0x404) += v.z;
}

void func_801cd834(u8* npc, u8* part, u8* anim) {
    s32 dir;
    f32 step;
    if (*(f32*)(npc + 0x614) <= 0.0f) {
        return;
    }
    dir = *(s32*)(npc + 0x508);
    if (part != 0 && !(*(u32*)(part + 0x2c) & 0x00200000U)) {
        dir = *(s32*)(part + 0x48);
    }
    step = 180.0f / *(f32*)(npc + 0x614);
    step *= *(f32*)(npc + 0x444);
    if (!(*(u32*)(anim + 0x44) & 0x20U)) {
        return;
    }
    if (*(s32*)(anim + 0xc4) != dir) {
        *(s32*)(anim + 0xc4) = dir;
    }
    if (*(s32*)(anim + 0xc4) > 0) {
        if (*(f32*)(anim + 0xc0) != 180.0f) {
            if (__fabs(compAngle(*(f32*)(anim + 0xc0), 180.0f)) <= step) {
                *(f32*)(anim + 0xc0) = 180.0f;
            } else {
                *(f32*)(anim + 0xc0) = reviseAngle(*(f32*)(anim + 0xc0) + step);
            }
        }
    } else {
        if (*(f32*)(anim + 0xc0) != 0.0f) {
            if (__fabs(compAngle(*(f32*)(anim + 0xc0), 0.0f)) <= step) {
                *(f32*)(anim + 0xc0) = 0.0f;
            } else {
                *(f32*)(anim + 0xc0) = reviseAngle(*(f32*)(anim + 0xc0) - step);
            }
        }
    }
}

typedef struct { u32 x, y, z; } _NpcVec3Raw;

void func_801ccce0(u8* npc, u8* part, void* arg) {
    u8* mp = (u8*)marioGetPtr();
    if (arg != 0) {
        u32 f = *(u32*)(part + 0x2c);
        u8* anim = part + 0x54;
        Vec3 p2, pos;
        u8* owner = *(u8**)(part + 0x388);
        s32 dir;
        *(_NpcVec3Raw*)&pos = *(_NpcVec3Raw*)(part + 8);
        dir = (f & 0x00200000U) ? *(s32*)(owner + 0x508) : *(s32*)(part + 0x48);
        if (f & 0x01000000U) {
            func_801b4514((NpcEntry*)owner, (NpcPart*)part, (NpcAnim*)anim, dir, (Vec3*)(part + 8), (Vec3*)(owner + 0x2a0), 0);
        } else {
            func_801b4514((NpcEntry*)owner, (NpcPart*)part, (NpcAnim*)anim, dir, (Vec3*)(owner + 0x2a0), (Vec3*)(owner + 0x2a0), 0);
        }
        pos.x = *(f32*)(anim + 0x138);
        pos.y = *(f32*)(anim + 0x13c);
        pos.z = *(f32*)(anim + 0x140);
        p2 = pos;
        func_800c9f60(0, 0, 0,
            (p2.x + *(f32*)(mp + 0x5c)) / 2.0f,
            (p2.y + *(f32*)(mp + 0x60)) / 2.0f,
            (p2.z + *(f32*)(mp + 0x64)) / 2.0f);
        *(f32*)(npc + 0x668) = 0.25f;
    }
}

void func_801cd6d4(u8* npc, u8* part, void* arg) {
    u8* mp = (u8*)marioGetPtr();
    if (arg != 0) {
        u32 f = *(u32*)(part + 0x2c);
        u8* anim = part + 0x54;
        Vec3 p2, pos;
        u8* owner = *(u8**)(part + 0x388);
        s32 dir;
        *(_NpcVec3Raw*)&pos = *(_NpcVec3Raw*)(part + 8);
        dir = (f & 0x00200000U) ? *(s32*)(owner + 0x508) : *(s32*)(part + 0x48);
        if (f & 0x01000000U) {
            func_801b4514((NpcEntry*)owner, (NpcPart*)part, (NpcAnim*)anim, dir, (Vec3*)(part + 8), (Vec3*)(owner + 0x2a0), 0);
        } else {
            func_801b4514((NpcEntry*)owner, (NpcPart*)part, (NpcAnim*)anim, dir, (Vec3*)(owner + 0x2a0), (Vec3*)(owner + 0x2a0), 0);
        }
        pos.x = *(f32*)(anim + 0x138);
        pos.y = *(f32*)(anim + 0x13c);
        pos.z = *(f32*)(anim + 0x140);
        p2 = pos;
        func_800c9f60(0, 0, 0,
            (p2.x + *(f32*)(mp + 0x5c)) / 2.0f,
            (p2.y + *(f32*)(mp + 0x60)) / 2.0f,
            (p2.z + *(f32*)(mp + 0x64)) / 2.0f);
        *(f32*)(npc + 0x698) = 0.35f;
    }
}

void func_801cce10(u8* npc, u8* part, void* arg) {
    u8* mp = (u8*)marioGetPtr();
    if (arg != 0) {
        u32 f = *(u32*)(part + 0x2c);
        u8* anim = part + 0x54;
        Vec3 p2, pos;
        u8* owner = *(u8**)(part + 0x388);
        s32 dir;
        *(_NpcVec3Raw*)&pos = *(_NpcVec3Raw*)(part + 8);
        dir = (f & 0x00200000U) ? *(s32*)(owner + 0x508) : *(s32*)(part + 0x48);
        if (f & 0x01000000U) {
            func_801b4514((NpcEntry*)owner, (NpcPart*)part, (NpcAnim*)anim, dir, (Vec3*)(part + 8), (Vec3*)(owner + 0x2a0), 0);
        } else {
            func_801b4514((NpcEntry*)owner, (NpcPart*)part, (NpcAnim*)anim, dir, (Vec3*)(owner + 0x2a0), (Vec3*)(owner + 0x2a0), 0);
        }
        pos.x = *(f32*)(anim + 0x138);
        pos.y = *(f32*)(anim + 0x13c);
        pos.z = *(f32*)(anim + 0x140);
        p2 = pos;
        func_800c9f60(0, 0, 0,
            (p2.x + *(f32*)(mp + 0x5c)) / 2.0f,
            (p2.y + *(f32*)(mp + 0x60)) / 2.0f,
            (p2.z + *(f32*)(mp + 0x64)) / 2.0f);
        *(f32*)(npc + 0x668) = 0.25f;
        *(u32*)(npc + 0x398) |= 0x100U;
    }
}

f32 func_801adda4(u8* p, f32 x1, f32 z1, f32 x2, f32 z2) {
    f32 ang = angleABf(*(f32*)(p + 0x15c), *(f32*)(p + 0x164), *(f32*)(p + 0x168), *(f32*)(p + 0x170));
    Vec3 v = { 0.0f, 0.0f, 0.0f };
    Mtx34 m3, m2, m1;
    v.x = x2 - x1;
    v.z = z2 - z1;
    PSMTXRotRad(m2, 'y', 0.017453292f * reviseAngle(-ang));
    PSMTXRotRad(m1, 'y', 0.017453292f * ang);
    PSMTXTrans(m3, v.x, v.y, v.z);
    PSMTXConcat(m2, m3, m3);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = m3[2][3];
    PSMTXTrans(m3, 0.0f, 0.0f, v.z);
    PSMTXConcat(m1, m3, m3);
    v.x = m3[0][3];
    v.y = m3[1][3];
    v.z = m3[2][3];
    return distABf(0.0f, 0.0f, v.x, v.z);
}

s32 npcHandleHitXp(u8* npc, u8* target, s32 baseXp, u32 combo) {
    s32 xp;
    s32 mult = 1;
    Vec3 pos;
    f32 h;
    switch (combo) {
        case 0: xp = baseXp; break;
        case 1: xp = 100; break;
        case 2: xp = 200; break;
        case 3: xp = 400; break;
        case 4: xp = 800; break;
        case 5: xp = 1000; break;
        case 6: xp = 2000; break;
        case 7: xp = 4000; break;
        case 8: xp = 8000; break;
        default: xp = -1; break;
    }
    if (xp >= 0 && xp < baseXp) {
        xp = baseXp;
    }
    if (*(u32*)(npc + 0x10) & 0xc00U) {
        mult = 3;
    }
    pos = *(Vec3*)(target + 0x2a0);
    if (*(s32*)(target + 0x49c) >= 0x152 && *(s32*)(target + 0x49c) <= 0x1b5) {
        h = *(f32*)(target + 0x39c) * *(f32*)(target + 0xe8);
        pos.y += 10.0f + h / *(f32*)(target + 0xe8);
    } else {
        h = *(f32*)(target + 0x39c) * *(f32*)(target + 0xe8);
        pos.y += 10.0f + h;
    }
    if (xp == 0) {
        return 0;
    }
    func_800d17c8(1, xp, mult, pos.x, pos.y, pos.z);
    return xp * mult;
}

void func_801cc9dc(u8* npc, u8* part, void* arg) {
    u8* mp = (u8*)marioGetPtr();
    if (arg != 0) {
        u32 f = *(u32*)(part + 0x2c);
        u8* anim = part + 0x54;
        Vec3 p2, pos;
        u8* owner = *(u8**)(part + 0x388);
        s32 dir;
        *(_NpcVec3Raw*)&pos = *(_NpcVec3Raw*)(part + 8);
        dir = (f & 0x00200000U) ? *(s32*)(owner + 0x508) : *(s32*)(part + 0x48);
        if (f & 0x01000000U) {
            func_801b4514((NpcEntry*)owner, (NpcPart*)part, (NpcAnim*)anim, dir, (Vec3*)(part + 8), (Vec3*)(owner + 0x2a0), 0);
        } else {
            func_801b4514((NpcEntry*)owner, (NpcPart*)part, (NpcAnim*)anim, dir, (Vec3*)(owner + 0x2a0), (Vec3*)(owner + 0x2a0), 0);
        }
        pos.x = *(f32*)(anim + 0x138);
        pos.y = *(f32*)(anim + 0x13c);
        pos.z = *(f32*)(anim + 0x140);
        p2 = pos;
        func_800c9f60(0, 0, 0,
            (p2.x + *(f32*)(mp + 0x5c)) / 2.0f,
            (p2.y + *(f32*)(mp + 0x60)) / 2.0f,
            (p2.z + *(f32*)(mp + 0x64)) / 2.0f);
        *(f32*)(npc + 0x668) = 0.3f;
    }
    func_801c65e8(0, (NpcPart*)part, 0x1c, 0, 0, 0);
    if ((s32)*(u8*)(mp + 0x38) == 1 && arg != 0) {
        func_801496cc(arg);
        *(s32*)(mp + 0x1344) += 1;
    }
}



extern s32 func_80146e00(void);
extern s32 func_8012b090(void);
extern s32 func_80171dc4(void);
extern s32 func_801c3050(s32, void *, void *);
extern s32 func_801cc150(u8 *npc, u8 *part, Vec3 *pos, s32 dmg, s32 attr, u32 flags);
extern s32 marioCalcDamageToEnemy(s32, s32);
extern void npcGetDefense(u8 *def, s32 type, s32 *outDef, u32 *outAttr);
extern void pouchAddXp(s32);
void func_801ba124(const Vec3 *p0, const Vec3 *p1, u8 *part, const Vec3 *p2, const Vec3 *p3, f32 *outDist, f32 t);
extern s32 func_801522c8(void);
extern void func_8015ad8c(u8 *arg);
extern s32 func_80171e10(void);
extern s32 marioChkSts(u32 mask);

static inline void npc_801b84d4_calcPartPos(u8 *part, Vec3 *outPos) {
    u32 pf = *(u32 *)(part + 0x2c);
    u8 *anim = part + 0x54;
    volatile u32 tmp0 = *(u32 *)(part + 8);
    volatile u32 tmp1 = *(u32 *)(part + 0xc);
    volatile u32 tmp2 = *(u32 *)(part + 0x10);
    u8 *owner = *(u8 **)(part + 0x388);
    s32 dir;
    if (pf & 0x00200000U) {
        dir = *(s32 *)(owner + 0x508);
    } else {
        dir = *(s32 *)(part + 0x48);
    }
    if (pf & 0x01000000U) {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
    } else {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
    }
    outPos->x = *(f32 *)(anim + 0x138);
    outPos->y = *(f32 *)(anim + 0x13c);
    outPos->z = *(f32 *)(anim + 0x140);
}

static inline void npc_801b84d4_partMtx(u8 *part) {
    Vec3 halfSize;
    s32 hDef;
    u8 *owner;
    f32 h;
    Mtx34 mRot, mTrans;

    halfSize.x = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
    owner = *(u8 **)(part + 0x388);
    hDef = npcMain_getTblVal(*(s32 **)(part + 0x50), 3);
    h = *(f32 *)(part + 0x40);
    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs((f32)hDef) > 1.0) {
        h = (f32)hDef;
    }
    halfSize.y = h * *(f32 *)(part + 0xf8);
    halfSize.z = 0.0f;
    if (0.0f != *(f32 *)(owner + 0x618)) {
        PSMTXRotRad(mRot, 'z', 0.017453292f * *(f32 *)(owner + 0x618));
        PSMTXTrans(mTrans, halfSize.x, halfSize.y, halfSize.z);
        PSMTXConcat(mRot, mTrans, mTrans);
    }
}

static inline void npc_801b84d4_getDef(u8 *npc, s32 partId, s32 *outDef, u32 *outAttr) {
    u8 *p;
    *outDef = 0;
    *outAttr = 0;
    p = *(u8 **)(npc + 0x714);
    if (p == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    p = npcMain_findPartById(p, partId);
    if (p == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    {
        u8 *def = *(u8 **)(p + 0x4c);
        if (def == NULL) {
            __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24, partId);
            return;
        }
        npcGetDefense(def, 2, outDef, outAttr);
    }
}

s32 func_801b84d4(u8 *mp, u8 *hitObj, u8 *npc, u32 attr, s32 *outHitType, s32 *outMode, u32 *outFlags, s32 *outDmg);
s32 func_801b84d4(u8 *mp, u8 *hitObj, u8 *npc, u32 attr, s32 *outHitType, s32 *outMode, u32 *outFlags, s32 *outDmg) {
    s32 isRising = 0;
    u8 *part;
    s32 bestPartId;
    s32 bestPrio;
    s32 bestHit;
    s32 dmg;
    u8 *bestPart;
    s32 outDef;
    u32 outAttr;
    s32 isSpiky;
    s32 isDefUp;
    s32 flag5;
    s32 isFire;
    s32 isHitAttr;
    s32 canBounce;
    s32 calcDmg;

    *outFlags = 0;
    *outDmg = 0;
    *outMode = 2;

    if (hitObj == NULL) {
        u32 mpFlags = *(u32 *)mp;
        if (mpFlags & 2U) {
            return 0;
        }
        if (mpFlags & 0x02000000U) {
            return 0;
        }
        if (*(u16 *)(mp + 0x2c) == 0x15) {
            return 0;
        }
        if (func_80176a10() != 0) {
            return 0;
        }
        if ((u16)(*(u16 *)(mp + 0x2c) - 0x47) <= 2) {
            return 0;
        }
    }

    if (!(*(u32 *)(npc + 0xc) & 0x00008000U)) {
        switch (*(s32 *)(npc + 0x2f8)) {
        case 2:
            if (*(s32 *)(npc + 0x4f0) <= 0) {
                return 0;
            }
            if (*(s32 *)(npc + 0x1c) == 0x27) {
                return 0;
            }
            break;
        case 1:
        case 3:
            break;
        default:
            if (!(*(u32 *)(npc + 8) & 0x00400000U)) {
                return 0;
            }
            break;
        }
    }

    switch (*(s32 *)(npc + 0x304)) {
    case 0:
        if (*(u8 **)(npc + 0x310) == mp && hitObj == NULL) {
            if (!(*(u32 *)(npc + 0x10) & (0x10000000U << *(u32 *)(mp + 0x18)))) {
                *(s32 *)(npc + 0x304) = -1;
            } else if (*(f32 *)(npc + 0x308) <= 0.0f) {
                *(s32 *)(npc + 0x304) = -1;
            }
        }
        break;
    case 1:
        if (hitObj != NULL && *(u8 **)(npc + 0x310) == hitObj) {
            s32 dirFlag;
            if (*(u32 *)(npc + 8) & 0x00080000U) {
                dirFlag = marioCheck3d() ? 1 : 0;
            } else {
                dirFlag = *(s32 *)(npc + 0x2ec) != 0;
            }
            if (func_801c3050(*(s32 *)(mp + 0x18), hitObj, func_801c2480((NpcEntry *)npc, dirFlag)) == 0) {
                *(s32 *)(npc + 0x304) = -1;
            } else if (*(f32 *)(npc + 0x308) <= 0.0f) {
                *(s32 *)(npc + 0x304) = -1;
            }
        }
        break;
    }

    if (*(s32 *)(npc + 0x300) != 0) {
        return 0;
    }

    switch (*(s32 *)(npc + 0x304)) {
    case 0:
        if (hitObj == NULL && *(u8 **)(npc + 0x310) == mp) {
            return 0;
        }
        break;
    case 1:
        if (hitObj != NULL && *(u8 **)(npc + 0x310) == hitObj) {
            return 0;
        }
        break;
    }

    bestPartId = 0;
    bestPrio = -1;
    for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
        s32 hit;
        s32 hasPrev;
        if (*(u32 *)(part + 0x2c) & 1U) {
            continue;
        }
        if (hitObj == NULL) {
            if (!(*(u32 *)(part + 0x34) & (0x10000000U << *(u32 *)(mp + 0x18)))) {
                continue;
            }
        } else {
            if (func_801c3050(*(s32 *)(mp + 0x18), hitObj, part) == 0) {
                continue;
            }
        }

        if (*(u32 *)(npc + 0xc) & 0x00008000U) {
            if (*(u32 *)(part + 0x30) & 0x00040000U) {
                if (*(s32 *)(npc + 0x2f8) >= 6 && *(s32 *)(npc + 0x2f8) < 8) {
                    continue;
                }
            } else {
                switch (*(s32 *)(npc + 0x2f8)) {
                case 2:
                    if (*(s32 *)(npc + 0x4f0) <= 0) {
                        continue;
                    }
                    if (*(s32 *)(npc + 0x1c) == 0x27) {
                        continue;
                    }
                    break;
                case 1:
                case 3:
                    break;
                default:
                    if (!(*(u32 *)(npc + 8) & 0x00400000U)) {
                        continue;
                    }
                    break;
                }
            }
        }

        hit = 1;
        hasPrev = 0;
        npc_801b84d4_partMtx(part);

        if (hitObj == NULL) {
            if (*(s32 *)(mp + 0x1c4) != 0) {
                hasPrev = 1;
            }
            if (hasPrev) {
                Vec3 pos;
                f32 dist;
                npc_801b84d4_calcPartPos(part, &pos);
                func_801ba124((Vec3 *)(mp + 0xec), (Vec3 *)(mp + 0xe0), part, (Vec3 *)(part + 0x1a4), &pos, &dist, 0.25f);
                if (dist <= 0.0f) {
                    hit = 0;
                }
            }
        } else {
            if (*(s32 *)(hitObj + 0x50) != 0) {
                hasPrev = 1;
            }
            if (hasPrev) {
                Vec3 pos;
                f32 dist;
                npc_801b84d4_calcPartPos(part, &pos);
                func_801ba124((Vec3 *)(hitObj + 0x38), (Vec3 *)(hitObj + 0x44), part, (Vec3 *)(part + 0x1a4), &pos, &dist, 0.25f);
                if (dist <= 0.0f) {
                    hit = 0;
                }
            }
        }

        if (*(f32 *)(mp + 0x48) > 0.0f && (*(u32 *)(part + 0x30) & 0x00000100U) && !(*(u32 *)mp & 0x40000000U)) {
            continue;
        }
        if (!hasPrev && *(f32 *)(mp + 0x48) > 0.0f && (*(u32 *)(part + 0x30) & 0x00000004U) && !(*(u32 *)mp & 0x40000000U)) {
            continue;
        }

        if (*(s32 *)(part + 4) > bestPrio) {
            bestPartId = *(u16 *)part;
            bestPrio = *(s32 *)(part + 4);
            bestHit = hit;
        }
    }

    if (bestPartId == 0) {
        return 0;
    }

    if (hitObj == NULL && (*(u32 *)mp & 0x40000000U) && *(f32 *)(mp + 0x48) > 0.0f) {
        *outDmg = marioCalcDamageToEnemy(0xb, *(s32 *)(npc + 0x4a0));
        *outFlags |= 0x01000000U;
        *outMode = 8;
        return bestPartId;
    }

    if (hitObj == NULL && func_80171e10() == 1) {
        if (*(f32 *)(npc + 0x638) > 0.0f) {
            return 0;
        }
        *outDmg = marioCalcDamageToEnemy(4, *(s32 *)(npc + 0x4a0));
        *outMode = 3;
        return bestPartId;
    }

    dmg = marioCalcDamageToEnemy(0, *(s32 *)(npc + 0x4a0));
    if (dmg < 0) {
        dmg = 0;
    }

    bestPart = npcMain_findPartById(*(u8 **)(npc + 0x714), bestPartId);
    npc_801b84d4_getDef(npc, bestPartId, &outDef, &outAttr);
    npc_801b84d4_partMtx(bestPart);

    if (bestHit) {
        if (outAttr & 4U) {
            bestHit = 0;
        } else if (*(u32 *)(bestPart + 0x30) & 0x00004000U) {
            bestHit = 0;
        } else if (hitObj == NULL) {
            isRising = 0;
            if (*(u16 *)(mp + 0x2c) == 0xe && func_80171dc4() == 0) {
                switch (marioGetGravity()) {
                case 2:
                    if (*(f32 *)(mp + 0x5c) < *(f32 *)(mp + 0xec)) {
                        isRising = 1;
                    }
                    break;
                case 3:
                    if (*(f32 *)(mp + 0x5c) > *(f32 *)(mp + 0xec)) {
                        isRising = 1;
                    }
                    break;
                case 1:
                    if (*(f32 *)(mp + 0x60) > *(f32 *)(mp + 0xf0)) {
                        isRising = 1;
                    }
                    break;
                default:
                    if (*(f32 *)(mp + 0x60) < *(f32 *)(mp + 0xf0)) {
                        isRising = 1;
                    }
                    break;
                }
            }

            if (!isRising && (*(u32 *)(mp + 4) & 0x00000100U) && !(*(u32 *)(mp + 4) & 0x00800000U)) {
                bestHit = 0;
            } else if (!isRising && (*(u32 *)(mp + 4) & 0x00400000U) && !(*(u32 *)(mp + 4) & 0x00800000U)) {
                bestHit = 0;
            } else {
                u8 *mp2 = (u8 *)marioGetPtr();
                s32 ok;
                if ((*(u32 *)(mp2 + 8) & 0x01000000U) && !(*(u32 *)mp2 & 0x00100000U)) {
                    ok = 0;
                } else {
                    u16 motion = *(u16 *)(mp2 + 0x2c);
                    if ((u16)(motion - 0x27) <= 1) {
                        ok = 0;
                    } else if ((u16)(motion - 0x2c) <= 1) {
                        ok = 0;
                    } else {
                        ok = (motion != 0x25);
                    }
                }
                if (!ok) {
                    bestHit = 0;
                } else {
                    Vec3 diff;
                    f32 gravDiff;
                    Vec3 pos;
                    diff.x = (*(f32 *)(mp + 0x5c) - *(f32 *)(mp + 0xec)) - (*(f32 *)(bestPart + 0x18c) - *(f32 *)(bestPart + 0x1a4));
                    diff.y = (*(f32 *)(mp + 0x60) - *(f32 *)(mp + 0xf0)) - (*(f32 *)(bestPart + 0x190) - *(f32 *)(bestPart + 0x1a8));
                    diff.z = (*(f32 *)(mp + 0x64) - *(f32 *)(mp + 0xf4)) - (*(f32 *)(bestPart + 0x194) - *(f32 *)(bestPart + 0x1ac));
                    switch (marioGetGravity()) {
                    case 2:
                        gravDiff = diff.x;
                        break;
                    case 3:
                        gravDiff = -diff.x;
                        break;
                    case 1:
                        gravDiff = -diff.y;
                        break;
                    default:
                        gravDiff = diff.y;
                        break;
                    }
                    npc_801b84d4_calcPartPos(bestPart, &pos);
                    if (isRising || ((*(u32 *)(npc + 0xc) & 0x00001000U) || (*(u32 *)(bestPart + 0x2c) & 0x00020000U)) && gravDiff > 0.0f) {
                        /* keep bestHit */
                    } else if (marioChkSts(2) != 0) {
                        f32 dist;
                        func_801ba124((Vec3 *)(mp + 0xec), (Vec3 *)(mp + 0x5c), bestPart, (Vec3 *)(bestPart + 0x1a4), &pos, &dist, 0.0f);
                        if (dist < 0.0f) {
                            bestHit = 0;
                        }
                    } else if ((*(u32 *)(npc + 0x10) & 0x04000000U) && *(s32 *)(mp + 0x1c4) != 0) {
                        bestHit = 0;
                    } else {
                        f32 dist;
                        func_801ba124((Vec3 *)(mp + 0xec), (Vec3 *)(mp + 0x5c), bestPart, (Vec3 *)(bestPart + 0x1a4), &pos, &dist, 0.3f);
                        if (dist < 0.0f) {
                            bestHit = 0;
                        }
                    }
                    if (marioChkSts(2) == 0) {
                        u8 *ride = *(u8 **)(mp + 0x3c0);
                        if (ride != NULL) {
                            if (*(u8 **)(ride + 0x388) != npc) {
                                if (*(u32 *)(bestPart + 0x34) & (0x01000000U << *(u32 *)(mp + 0x18))) {
                                    bestHit = 0;
                                }
                            }
                        } else if (*(u32 *)(bestPart + 0x34) & (0x01000000U << *(u32 *)(mp + 0x18))) {
                            bestHit = 0;
                        }
                    }
                }
            }
        } else {
            Vec3 pos;
            npc_801b84d4_calcPartPos(bestPart, &pos);
            if (!(*(u32 *)hitObj & 0x00000020U) && *(f32 *)(hitObj + 0x18) < pos.y) {
                bestHit = 0;
            }
        }
    }

    {
        u32 pf30 = *(u32 *)(bestPart + 0x30);
        isSpiky = 0;
        isDefUp = 0;
        flag5 = 0;
        isFire = 0;
        isHitAttr = 0;
        if (pf30 & 0x00000008U) {
            isDefUp = 1;
        }
        if ((pf30 & 0x00000004U) && !(*(u32 *)(npc + 0x10) & 2U)) {
            isSpiky = 1;
        }
        if (*(u32 *)(mp + 4) & 0x00800000U) {
            isFire = 1;
        }
        if (hitObj == NULL && *(f32 *)(mp + 0x48) > 0.0f) {
            isHitAttr = 1;
        }
        if (attr & 1U) {
            isFire = 1;
        }
        if (attr & 2U) {
            isHitAttr = 1;
        }
        if ((*(u32 *)(npc + 0x10) & 3U) && *(s32 *)(npc + 0x2f8) == 3 && *(s32 *)(npc + 0x314) == 5) {
            flag5 = 1;
        }

        if ((*(u32 *)(npc + 0x10) & 3U) && *(s32 *)(npc + 0x2f8) != 3) {
            canBounce = 1;
            if (bestHit) {
                s32 d = dmg - outDef;
                if ((outAttr & 2U) && d > 0) {
                    d = 1;
                }
                if (outAttr & 1U) {
                    d = 0;
                }
                if (outAttr & 0x10U) {
                    if (d > 0) {
                        d = d - d * 2;
                    } else {
                        d = 0;
                    }
                } else if (d < 0) {
                    d = 0;
                }
                calcDmg = d;
            } else {
                calcDmg = 0;
            }
            if (calcDmg <= 0) {
                if (bestHit) {
                    if (isSpiky && !isFire) {
                        canBounce = 0;
                    }
                } else {
                    if (isDefUp && !isHitAttr) {
                        canBounce = 0;
                    }
                }
                if (canBounce) {
                    s32 xp = 0;
                    s32 gained = 0;
                    if (*(u16 *)(mp + 0x2c) == 0x1a) {
                        return 0;
                    }
                    *(u32 *)(npc + 0x14) = 0;
                    if (hitObj == NULL) {
                        *(s32 *)(npc + 0x304) = 0;
                        *(f32 *)(npc + 0x308) = 1.0f;
                        *(s32 *)(npc + 0x30c) = 0;
                        *(u8 **)(npc + 0x310) = mp;
                        *(u32 *)(npc + 0x330) = 0;
                        if (*(void **)(mp + 0x3b0) == NULL) {
                            *(u32 *)(npc + 0x330) = *(u32 *)(mp + 0x1340);
                        }
                    } else {
                        *(s32 *)(npc + 0x304) = 1;
                        *(f32 *)(npc + 0x308) = 1.0f;
                        *(s32 *)(npc + 0x30c) = 1;
                        *(u8 **)(npc + 0x310) = hitObj;
                    }
                    *(s32 *)(npc + 0x314) = 4;
                    *(u32 *)(npc + 0x398) |= 0x20U;
                    *(s32 *)(npc + 0x300) = 4;
                    *outHitType = 4;
                    if (*(s32 *)(npc + 0x370) == 0 || *(s32 *)(npc + 0x32c) < 2) {
                        xp = npcHandleHitXp(mp, npc, lbl_8043bf30[*(s32 *)(npc + 0x49c)].killXp, 0);
                        gained = 1;
                    }
                    if (xp != 0) {
                        pouchAddXp(xp);
                        if (gained) {
                            *(s32 *)(npc + 0x710) += 1;
                        }
                    }
                    return 0;
                } else {
                    Vec3 pos;
                    npc_801b84d4_calcPartPos(bestPart, &pos);
                    if (hitObj == NULL) {
                        func_801cc150(npc, bestPart, &pos, 0, *(s32 *)(bestPart + 0x378), 5);
                    } else {
                        func_8015ad8c(hitObj);
                    }
                    return 0;
                }
            }
        }

        if (hitObj == NULL) {
            if (!bestHit) {
                void *ride = *(void **)(mp + 0x3b0);
                if (ride != NULL) {
                    if (*(u8 **)((u8 *)ride + 0x388) == npc) {
                        return 0;
                    }
                    {
                        s32 a = func_801522c8();
                        s32 b = func_80146e00();
                        if (func_801c3cb4(mp, (NpcEntry *)npc, (void *)b, (void *)a) != NULL) {
                            return 0;
                        }
                    }
                }
                if (*(u32 *)(npc + 0x10) & 0x00080000U) {
                    return 0;
                }
                if (*(u32 *)(bestPart + 0x30) & 0xA0000000U) {
                    return 0;
                }
                if (*(u32 *)(npc + 0xc) & 0x00020000U) {
                    return 0;
                }
                if (func_8012b090() != 0 && *(f32 *)(npc + 0x668) <= 0.0f && *(f32 *)(npc + 0x680) <= 0.0f && *(f32 *)(npc + 0x698) <= 0.0f) {
                    s32 canTouch = 0;
                    s32 type;
                    if ((*(u32 *)(npc + 0xc) & 0x00008000U) && (*(u32 *)(bestPart + 0x30) & 0x00040000U)) {
                        type = *(s32 *)(npc + 0x2f8);
                        if (type < 6 || type >= 8) {
                            canTouch = 1;
                        }
                    } else {
                        type = *(s32 *)(npc + 0x2f8);
                        if (type == 1 || type == 3 || (type == 2 && *(s32 *)(npc + 0x18) == 0x24) || (type == 2 && *(s32 *)(npc + 0x620) == 0x2d)) {
                            canTouch = 1;
                        }
                    }
                    if (canTouch) {
                        if (*(u32 *)(npc + 0x10) & 0x00003000U) {
                            if (func_801c8000((void *)*(s32 *)(mp + 0x18), (NpcEntry *)npc) != 0) {
                                spsndSFXOn_3D(lbl_80339c04 + 0x3bd, (Vec3 *)(npc + 0x2a0));
                            }
                            return 0;
                        } else {
                            void (*cb)(u8 *, u8 *) = (void (*)(u8 *, u8 *))npcMain_getTblVal(*(s32 **)(npc + 0x718), 0xd);
                            if (cb != NULL) {
                                cb(npc, bestPart);
                            } else {
                                Vec3 pos;
                                npc_801b84d4_calcPartPos(bestPart, &pos);
                                func_801cc150(npc, bestPart, &pos, 0, *(s32 *)(bestPart + 0x378), 0);
                                if (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x620) == 0x2d && *(s32 *)(npc + 0x4f0) > 0) {
                                    s32 tribe = *(s32 *)(npc + 0x49c);
                                    if (tribe != 0x144 && tribe != 0x145 && tribe != 0x146) {
                                        *(f32 *)(npc + 0x624) = 0.001f;
                                        *(u32 *)(npc + 0x398) |= 1U;
                                    }
                                }
                                cb = (void (*)(u8 *, u8 *))npcMain_getTblVal(*(s32 **)(npc + 0x718), 0xc);
                                if (cb != NULL) {
                                    cb(npc, bestPart);
                                }
                            }
                            return 0;
                        }
                    } else if (isDefUp && !isHitAttr && type != 6 && type != 7) {
                        Vec3 pos;
                        npc_801b84d4_calcPartPos(bestPart, &pos);
                        func_801cc150(npc, bestPart, &pos, 0, *(s32 *)(bestPart + 0x378), 0);
                        if (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x620) == 0x2d && *(s32 *)(npc + 0x4f0) > 0) {
                            s32 tribe = *(s32 *)(npc + 0x49c);
                            if (tribe != 0x144 && tribe != 0x145 && tribe != 0x146) {
                                *(f32 *)(npc + 0x624) = 0.001f;
                                *(u32 *)(npc + 0x398) |= 1U;
                            }
                        }
                        return 0;
                    }
                    return 0;
                }
                return 0;
            } else {
                if ((pf30 & 0x00000400U) && !isRising) {
                    return 0;
                }
            }
        } else {
            if (!bestHit) {
                s32 type = *(s32 *)(npc + 0x2f8);
                if (type == 1 || type == 3 || (type == 2 && *(s32 *)(npc + 0x18) == 0x24) || (type == 2 && *(s32 *)(npc + 0x620) == 0x2d)) {
                    func_801c65e8(0, (NpcPart *)bestPart, 0x21, marioCalcDamageToEnemy(0x10, *(s32 *)(npc + 0x4a0)), 0, 0);
                    func_8015ad8c(hitObj);
                }
                return 0;
            }
        }

        if (isSpiky && !isFire && (u32)(*(s32 *)(npc + 0x2f8) - 1) <= 2U) {
            if (hitObj == NULL) {
                if (func_8012b090() != 0) {
                    Vec3 pos;
                    npc_801b84d4_calcPartPos(bestPart, &pos);
                    func_801cc150(npc, bestPart, &pos, 0x10000000, *(s32 *)(bestPart + 0x378), 0);
                }
                return 0;
            } else {
                func_8015ad8c(hitObj);
                return 0;
            }
        }

        if (pf30 & 0x20000000U) {
            return 0;
        }

        if (flag5) {
            if (hitObj == NULL) {
                if (func_8012b090() != 0) {
                    Vec3 pos;
                    npc_801b84d4_calcPartPos(bestPart, &pos);
                    func_801cc150(npc, bestPart, &pos, 0, *(s32 *)(bestPart + 0x378), 7);
                }
            } else {
                func_8015ad8c(hitObj);
            }
            return 0;
        }

        if ((pf30 & 0x00000300U) && !((pf30 & 0x00020000U) && (*(u32 *)(mp + 4) & 0x00800000U))) {
            if (hitObj == NULL) {
                if (func_8012b090() != 0) {
                    Vec3 pos;
                    *(u32 *)(npc + 0x46c) |= 0x00080000U;
                    npc_801b84d4_calcPartPos(bestPart, &pos);
                    func_801cc150(npc, bestPart, &pos, 0, *(s32 *)(bestPart + 0x378), 0);
                    return 0;
                }
            } else {
                func_8015ad8c(hitObj);
                return 0;
            }
        }

        if (pf30 & 0x00000200U) {
            return 0;
        }

        if (hitObj == NULL && func_80146e00() != 0 && func_801522c8() != 0) {
            return 0;
        }

        *outDmg = dmg;
        if ((attr & 4U) && (*(u32 *)(bestPart + 0x30) & 1U)) {
            *outFlags |= 1U;
        }
        if ((attr & 8U) && (*(u32 *)(npc + 8) & 0x00000040U)) {
            *outFlags |= 4U;
        }

        if (*(s32 *)(npc + 0x2f8) == 3) {
            *(s32 *)(npc + 0x328) = 0;
            if (marioCheck3d() == 0) {
                *(s32 *)(npc + 0x2ec) = 0;
            } else {
                *(s32 *)(npc + 0x2ec) = 1;
            }
            if (*(s32 *)(npc + 0x2ec) == 0) {
                *(f32 *)(npc + 0x3c4) = 0.0f;
            } else {
                *(f32 *)(npc + 0x3c4) = 270.0f;
            }
            *(s32 *)(npc + 0x3cc) = 0;
        }

        switch (*(s32 *)(npc + 0x2f8)) {
        case 1:
        case 2:
            if ((*(u32 *)(npc + 0x10) & 3U) && *outHitType == 0) {
                *outHitType = 4;
                return 0;
            }
            if (*outHitType == 0) {
                *outHitType = 1;
            }
            return bestPartId;
        case 3:
            if (*outHitType == 0) {
                *outHitType = 1;
            }
            return bestPartId;
        default:
            if (*(u32 *)(npc + 8) & 0x00400000U) {
                if (*outHitType == 0) {
                    *outHitType = 5;
                }
                return bestPartId;
            }
            return 0;
        }
    }
}

extern f32 func_801317a0(void);
extern f32 func_801318bc(void);
static inline f32 npc_getPartHeight_801ba124(u8 *part) {
    f32 val = (f32)npcMain_getTblVal(*(s32 **)(part + 0x50), 3);
    f32 h = *(f32 *)(part + 0x40);
    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3) != 0 && __fabs(val) > 1.0) {
        h = val;
    }
    return h;
}

void func_801ba124(const Vec3 *p0, const Vec3 *p1, u8 *part, const Vec3 *p2, const Vec3 *p3, f32 *outDist, f32 t);
void func_801ba124(const Vec3 *p0, const Vec3 *p1, u8 *part, const Vec3 *p2, const Vec3 *p3, f32 *outDist, f32 t) {
    u8 *npc;
    s32 is3d;
    s32 dir;
    s32 minDim;
    s32 steps;
    s32 calcSteps;
    Vec3 d01, d23;
    Vec3 v0, v1, v2, v3;
    f32 mag01, mag23;
    s32 i;
    f32 base;
    f32 edge;
    f32 offset;

    marioGetPtr();
    npc = *(u8 **)(part + 0x388);
    is3d = 1;
    if (__fabsf(compAngle(*(f32 *)(npc + 0x618), 180.0f)) < 45.0f) {
        dir = 1;
    } else if (__fabsf(compAngle(*(f32 *)(npc + 0x618), 270.0f)) < 45.0f) {
        dir = 2;
    } else if (__fabsf(compAngle(*(f32 *)(npc + 0x618), 90.0f)) < 45.0f) {
        dir = 3;
    } else {
        dir = 0;
    }

    if (marioCheck3d() == 0) {
        is3d = 0;
    }

    v0.x = p0->x;
    v0.y = p0->y;
    v0.z = p0->z;
    v1.x = p1->x;
    v1.y = p1->y;
    v1.z = p1->z;
    v2.x = p2->x;
    v2.y = p2->y;
    v2.z = p2->z;
    v3.x = p3->x;
    v3.y = p3->y;
    v3.z = p3->z;
    minDim = 4;
    steps = 1;
    PSVECSubtract(&v1, &v0, &d01);
    PSVECSubtract(&v3, &v2, &d23);
    mag01 = PSVecMag(&d01);
    mag23 = PSVecMag(&d23);

    if ((f32)minDim > 0.5f * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8))) {
        minDim = (s32)(0.5f * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8)));
    }
    if ((f32)minDim > 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4))) {
        minDim = (s32)(0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4)));
    }
    if ((f32)minDim > 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc))) {
        minDim = (s32)(0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc)));
    }
    if (minDim <= 0) {
        minDim = 1;
    }
    calcSteps = (s32)(mag01 + mag23) / minDim + 1;
    if (calcSteps > 1) {
        steps = calcSteps;
    }

    if (steps > 1) {
        steps += 2;
        if (steps >= 20) {
            steps = 20;
        }

        for (i = 1; i < steps; i++) {
            Vec3 curM, curN;
            Vec3 mMin, mMax;
            Vec3 nMin, nMax;

            curM.x = v0.x + (f32)i * (v1.x - v0.x) / (f32)steps;
            curM.y = v0.y + (f32)i * (v1.y - v0.y) / (f32)steps;
            curM.z = v0.z + (f32)i * (v1.z - v0.z) / (f32)steps;
            curN.x = v2.x + (f32)i * (v3.x - v2.x) / (f32)steps;
            curN.y = v2.y + (f32)i * (v3.y - v2.y) / (f32)steps;
            curN.z = v2.z + (f32)i * (v3.z - v2.z) / (f32)steps;

            if (camCheck3d(*(s32 *)((u8 *)marioGetPtr() + 0x120)) == 0) {
                switch (marioGetGravity()) {
                case 2:
                    mMax.x = curM.x + func_801318bc();
                    mMin.x = curM.x;
                    mMax.z = curM.z + 0.5f * func_801317a0();
                    mMin.z = curM.z - 0.5f * func_801317a0();
                    mMax.y = curM.y + 0.5f * func_801317a0();
                    mMin.y = curM.y - 0.5f * func_801317a0();
                    break;
                case 3:
                    mMax.x = curM.x;
                    mMin.x = curM.x - func_801318bc();
                    mMax.z = curM.z + 0.5f * func_801317a0();
                    mMin.z = curM.z - 0.5f * func_801317a0();
                    mMax.y = curM.y + 0.5f * func_801317a0();
                    mMin.y = curM.y - 0.5f * func_801317a0();
                    break;
                case 1:
                    mMax.x = curM.x + 0.5f * func_801317a0();
                    mMin.x = curM.x - 0.5f * func_801317a0();
                    mMax.z = curM.z + 0.5f * func_801317a0();
                    mMin.z = curM.z - 0.5f * func_801317a0();
                    mMax.y = curM.y;
                    mMin.y = curM.y - func_801318bc();
                    break;
                default:
                    mMax.x = curM.x + 0.5f * func_801317a0();
                    mMin.x = curM.x - 0.5f * func_801317a0();
                    mMax.z = curM.z + 0.5f * func_801317a0();
                    mMin.z = curM.z - 0.5f * func_801317a0();
                    mMax.y = curM.y + func_801318bc();
                    mMin.y = curM.y;
                    break;
                }
            } else {
                switch (marioGetGravity()) {
                case 2:
                    mMax.x = curM.x + 0.5f * func_801317a0();
                    mMin.x = curM.x - 0.5f * func_801317a0();
                    mMax.z = curM.z;
                    mMin.z = curM.z - func_801318bc();
                    mMax.y = curM.y + 0.5f * func_801317a0();
                    mMin.y = curM.y - 0.5f * func_801317a0();
                    break;
                case 3:
                    mMax.x = curM.x + 0.5f * func_801317a0();
                    mMin.x = curM.x - 0.5f * func_801317a0();
                    mMax.z = curM.z + func_801318bc();
                    mMin.z = curM.z;
                    mMax.y = curM.y + 0.5f * func_801317a0();
                    mMin.y = curM.y - 0.5f * func_801317a0();
                    break;
                case 1:
                    mMax.x = curM.x + 0.5f * func_801317a0();
                    mMin.x = curM.x - 0.5f * func_801317a0();
                    mMax.z = curM.z + 0.5f * func_801317a0();
                    mMin.z = curM.z - 0.5f * func_801317a0();
                    mMax.y = curM.y;
                    mMin.y = curM.y - func_801318bc();
                    break;
                default:
                    mMax.x = curM.x + 0.5f * func_801317a0();
                    mMin.x = curM.x - 0.5f * func_801317a0();
                    mMax.z = curM.z + 0.5f * func_801317a0();
                    mMin.z = curM.z - 0.5f * func_801317a0();
                    mMax.y = curM.y + func_801318bc();
                    mMin.y = curM.y;
                    break;
                }
            }

            if (*(s32 *)(npc + 0x2ec) == 0) {
                switch (dir) {
                case 2:
                case 3:
                    nMax.x = curN.x + 0.5f * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
                    nMin.x = curN.x - 0.5f * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
                    nMax.z = curN.z + 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
                    nMin.z = curN.z - 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
                    nMax.y = curN.y + 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
                    nMin.y = curN.y - 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
                    break;
                case 1:
                default:
                    nMax.x = curN.x + 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
                    nMin.x = curN.x - 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
                    nMax.z = curN.z + 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
                    nMin.z = curN.z - 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
                    nMax.y = curN.y + 0.5f * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
                    nMin.y = curN.y - 0.5f * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
                    break;
                }
            } else {
                switch (dir) {
                case 2:
                case 3:
                    nMax.x = curN.x + 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
                    nMin.x = curN.x - 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
                    nMax.z = curN.z + 0.5f * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
                    nMin.z = curN.z - 0.5f * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
                    nMax.y = curN.y + 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
                    nMin.y = curN.y - 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
                    break;
                case 1:
                default:
                    nMax.x = curN.x + 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
                    nMin.x = curN.x - 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
                    nMax.z = curN.z + 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
                    nMin.z = curN.z - 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
                    nMax.y = curN.y + 0.5f * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
                    nMin.y = curN.y - 0.5f * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
                    break;
                }
            }

            if (mMax.x < nMin.x) {
                continue;
            }
            if (mMin.x > nMax.x) {
                continue;
            }
            if (mMax.y < nMin.y) {
                continue;
            }
            if (mMin.y > nMax.y) {
                continue;
            }
            if (is3d) {
                if (mMax.z < nMin.z) {
                    continue;
                }
                if (mMin.z > nMax.z) {
                    continue;
                }
            }
            break;
        }

        v1.x = v0.x + (f32)i * (v1.x - v0.x) / (f32)steps;
        v1.y = v0.y + (f32)i * (v1.y - v0.y) / (f32)steps;
        v1.z = v0.z + (f32)i * (v1.z - v0.z) / (f32)steps;
        v3.x = v2.x + (f32)i * (v3.x - v2.x) / (f32)steps;
        v3.y = v2.y + (f32)i * (v3.y - v2.y) / (f32)steps;
        v3.z = v2.z + (f32)i * (v3.z - v2.z) / (f32)steps;
    }

    switch (marioGetGravity()) {
    case 2:
    case 3:
        base = v1.x;
        break;
    default:
        base = v1.y;
        break;
    }

    switch (marioGetGravity()) {
    case 2:
        edge = v3.x;
        switch (dir) {
        case 2:
        case 3:
            offset = t * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
            break;
        default:
            offset = t * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
            break;
        }
        *outDist = base - (edge + offset);
        break;
    case 3:
        edge = v3.x;
        switch (dir) {
        case 2:
        case 3:
            offset = t * -(npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
            break;
        default:
            offset = t * -(*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
            break;
        }
        *outDist = -(base - (edge + offset));
        break;
    case 1:
        edge = v3.y;
        switch (dir) {
        case 2:
        case 3:
            offset = t * -(*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
            break;
        default:
            offset = t * -(npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
            break;
        }
        *outDist = -(base - (edge + offset));
        break;
    default:
        edge = v3.y;
        switch (dir) {
        case 2:
        case 3:
            offset = t * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
            break;
        default:
            offset = t * (npc_getPartHeight_801ba124(part) * *(f32 *)(part + 0xf8));
            break;
        }
        *outDist = base - (edge + offset);
        break;
    }
}

#ifdef __cplusplus
}
#endif


#ifdef __cplusplus
extern "C" {
#endif

typedef void (*NpcSpinCb)(void *, s32);
extern s32 func_801c45a4(s32, void *, void *, void *, void *);
extern f32 func_801317a0(void);
extern void func_801cc644(void *, void *, void *);
extern s32 func_8016bba4(void);
extern s32 marioCalcDamageToEnemy(s32, s32);

void func_801c85ec(u8 * npc);
void func_801ccb68(u8 * npc, u8 * part, void * arg);
void func_801cd210(u8 * npc, u8 * part, s32 flag);
s32 func_801bcc8c(u8 * a, u8 * b);

void func_801c498c(s32 a0, void * a1, Vec3 * pos_v, void * a3, Vec3 * out_v) {
    f32 * pos = (f32 *)pos_v;
    f32 * out = (f32 *)out_v;
    f32 r3[3], r2[3], r[3], p[3];
    p[0] = pos[0]; p[1] = pos[1]; p[2] = pos[2];
    if (func_801c45a4(a0, a1, p, a3, r) != 0) {
        out[0] = r[0]; out[1] = r[1]; out[2] = r[2];
        return;
    }
    p[0] = pos[0]; p[1] = pos[1]; p[2] = pos[2];
    p[0] -= 0.1f * func_801317a0();
    if (func_801c45a4(a0, a1, p, a3, r2) != 0) {
        out[0] = r2[0]; out[1] = r2[1]; out[2] = r2[2];
        return;
    }
    p[0] = pos[0]; p[1] = pos[1]; p[2] = pos[2];
    p[0] += 0.1f * func_801317a0();
    if (func_801c45a4(a0, a1, p, a3, r3) != 0) {
        out[0] = r3[0]; out[1] = r3[1]; out[2] = r3[2];
        return;
    }
    out[0] = pos[0]; out[1] = pos[1]; out[2] = pos[2];
}

void func_801c85ec(u8 * npc) {
    s32 st = *(s32 *)(npc + 0x2f8);
    if (st == 4 && (*(u32 *)(npc + 0x46c) & 0x40U)) {
        f32 step = (2.5f * (360.0f * *(f32 *)(npc + 0x4b4))) * *(f32 *)(npc + 0x444);
        if (*(f32 *)(npc + 0x4b0) != 180.0f) {
            if (__fabs(compAngle(*(f32 *)(npc + 0x4b0), 180.0f)) <= __fabs(step)) {
                *(f32 *)(npc + 0x4b0) = 180.0f;
            } else {
                *(f32 *)(npc + 0x4b0) = reviseAngle(*(f32 *)(npc + 0x4b0) + step);
            }
            if (*(f32 *)(npc + 0x4b0) == 180.0f) {
                NpcSpinCb cb = *(NpcSpinCb *)(npc + 0x6c0);
                if (cb != NULL) {
                    cb(npc, 1);
                }
            }
        } else {
            NpcSpinCb cb = *(NpcSpinCb *)(npc + 0x6c0);
            if (cb != NULL) {
                cb(npc, 2);
            }
        }
    } else if (st == 5) {
        *(f32 *)(npc + 0x4b0) = reviseAngle((1440.0f * *(f32 *)(npc + 0x444)) * *(f32 *)(npc + 0x4b4) + *(f32 *)(npc + 0x4b0));
    } else if (st == 2 && *(s32 *)(npc + 0x18) == 6 && *(s32 *)(npc + 0x4f0) > 0) {
        *(f32 *)(npc + 0x4b0) = reviseAngle((1440.0f * *(f32 *)(npc + 0x444)) * *(f32 *)(npc + 0x4b4) + *(f32 *)(npc + 0x4b0));
    } else {
        *(f32 *)(npc + 0x4b0) = 0.0f;
    }
}

void func_801ccb68(u8 * npc, u8 * part, void * arg) {
    u8 * mp = (u8 *)marioGetPtr();
    if (*(s32 *)(npc + 0x2f8) != 3) {
        func_801cc644(npc, part, arg);
        return;
    }
    {
        u32 flags = *(u32 *)(part + 0x2c);
        u8 * def = part + 0x54;
        u8 * owner = *(u8 **)(part + 0x388);
        Vec3 p2, pos;
        s32 pose;
        *(_NpcVec3Raw*)&pos = *(_NpcVec3Raw*)(part + 8);
        pose = (flags & 0x00200000U) ? *(s32 *)(owner + 0x508) : *(s32 *)(part + 0x48);
        if (flags & 0x01000000U) {
            func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)def, pose, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
        } else {
            func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)def, pose, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
        }
        pos.x = *(f32 *)(def + 0x138);
        pos.y = *(f32 *)(def + 0x13c);
        pos.z = *(f32 *)(def + 0x140);
        p2 = pos;
        func_800c9f60(0, 0, 0, (p2.x + *(f32 *)(mp + 0x5c)) / 2.0f, (p2.y + *(f32 *)(mp + 0x60)) / 2.0f, (p2.z + *(f32 *)(mp + 0x64)) / 2.0f);
        *(f32 *)(npc + 0x668) = 0.3f;
        *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
        if ((s32)*(u8 *)(mp + 0x38) == 1 && arg != NULL) {
            func_801496cc(arg);
            *(s32 *)(mp + 0x1344) += 1;
        }
    }
}

void func_801cd210(u8 * npc, u8 * part, s32 flag) {
    u8 * mp = (u8 *)marioGetPtr();
    if (flag == 0) {
        return;
    }
    {
        u32 flags = *(u32 *)(part + 0x2c);
        u8 * def = part + 0x54;
        u8 * owner = *(u8 **)(part + 0x388);
        Vec3 p2, pos;
        s32 pose;
        *(_NpcVec3Raw*)&pos = *(_NpcVec3Raw*)(part + 8);
        pose = (flags & 0x00200000U) ? *(s32 *)(owner + 0x508) : *(s32 *)(part + 0x48);
        if (flags & 0x01000000U) {
            func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)def, pose, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
        } else {
            func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)def, pose, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
        }
        pos.x = *(f32 *)(def + 0x138);
        pos.y = *(f32 *)(def + 0x13c);
        pos.z = *(f32 *)(def + 0x140);
        p2 = pos;
        func_800c9f60(0, 0, 0, (p2.x + *(f32 *)(mp + 0x5c)) / 2.0f, (p2.y + *(f32 *)(mp + 0x60)) / 2.0f, (p2.z + *(f32 *)(mp + 0x64)) / 2.0f);
        *(f32 *)(npc + 0x680) = 0.35f;
        if (func_8016bba4() != 0) {
            s32 dmg = marioCalcDamageToEnemy(0x14, *(s32 *)(npc + 0x4a0));
            func_801c65e8(0, (NpcPart *)part, 0x1d, dmg, 0, 0);
        } else {
            func_801c65e8(0, (NpcPart *)part, 0x1d, 0, 0, 0);
        }
    }
}

s32 func_801bcc8c(u8 * a, u8 * b) {
    u8 * npc = *(u8 **)(a + 0x40);
    u32 bf = *(u32 *)(b + 4);
    s32 is3d;
    u32 nf;
    if (npc == NULL) {
        return 0;
    }
    nf = *(u32 *)(npc + 8);
    if (nf & 0x00100000U) {
        if (camCheck3d(*(s32 *)((u8 *)marioGetPtr() + 0x120)) == 0) {
            is3d = 0;
        } else {
            is3d = 1;
        }
    } else if (*(s32 *)(npc + 0x2ec) != 0 || (nf & 0x02000000U)) {
        is3d = 1;
    } else {
        is3d = 0;
    }
    if (!is3d) {
        if (bf & 0x20000000U) return 0;
    } else {
        if (bf & 0x40000000U) return 0;
    }
    nf = *(u32 *)(npc + 8);
    if ((nf & 0x01000000U) && (bf & 0x80U)) return 0;
    if (bf & 0x200U) return 0;
    if ((*(u32 *)(npc + 0x46c) & 0x00010000U) && (bf & 0x04000000U)) return 0;
    if (bf & 0x10000000U) return 0;
    if (bf & 0x00080000U) return 0;
    if (!(bf & 0x80000000U)) return 1;
    if (nf & 0x04000000U) return 0;
    if (__fabsf(*(f32 *)(npc + 0x2a0) - *(f32 *)(b + 0xf0)) > 100.0f) return 0;
    return !(__fabsf(*(f32 *)(npc + 0x2a4) - *(f32 *)(b + 0xf4)) > 200.0f);
}


void func_801b0d10(s32 mode, u8 *npcA, u8 *npcB, void **outA, void **outB) {
    s32 checkZ = 1;
    Vec3 minA, maxA, minB, maxB;
    u8 *pA, *pB;
    s32 bestA, bestB;
    if (outA != NULL) *outA = NULL;
    if (outB != NULL) *outB = NULL;
    if (*(s32 *)((u8 *)lbl_805ae188 + 0xc) == 0) {
        checkZ = 0;
    }
    func_801c4afc(npcA, &minA, &maxA);
    func_801c4afc(npcB, &minB, &maxB);
    if (minA.x > maxB.x) return;
    if (minB.x > maxA.x) return;
    if (minA.y > maxB.y) return;
    if (minB.y > maxA.y) return;
    if (checkZ != 0) {
        if (minA.z > maxB.z) return;
        if (minB.z > maxA.z) return;
    }
    bestA = -1;
    bestB = -1;
    for (pA = *(u8 **)(npcA + 0x714); pA != NULL; pA = *(u8 **)(pA + 0x390)) {
        u32 flg;
        if (*(s32 *)(pA + 4) <= bestA) continue;
        flg = *(u32 *)(pA + 0x2c);
        if (flg & 1U) continue;
        if (mode == 0 && (flg & 2U)) continue;
        if (mode == 1 && (flg & 4U)) continue;
        for (pB = *(u8 **)(npcB + 0x714); pB != NULL; pB = *(u8 **)(pB + 0x390)) {
            if (*(s32 *)(pB + 4) <= bestB) continue;
            if (func_801b0ed4(mode, (u8 *)pA, (u8 *)pB) != 0) {
                if (outA != NULL) *outA = pA;
                if (outB != NULL) *outB = pB;
                if (bestA < *(s32 *)(pA + 4)) bestA = *(s32 *)(pA + 4);
                if (bestB < *(s32 *)(pB + 4)) bestB = *(s32 *)(pB + 4);
            }
        }
    }
}

void func_801b33a0(u8 *req) {
    u8 *npc = *(u8 **)(req + 4);
    u8 *other = *(u8 **)(req + 0xc);
    u32 old14 = *(u32 *)(npc + 0x14);
    u32 old20 = *(u32 *)(npc + 0x20);
    u32 old340 = *(u32 *)(npc + 0x340);
    u32 old4f8 = *(u32 *)(npc + 0x4f8);
    u32 old4f4 = *(u32 *)(npc + 0x4f4);
    u32 old4fc = *(u32 *)(npc + 0x4fc);
    u8 *part;
    s32 res;
    *(u32 *)(npc + 0x14) = *(u32 *)(req + 8);
    *(u32 *)(npc + 0x20) = *(u32 *)(req + 0xc);
    *(u32 *)(npc + 0x340) = *(u32 *)(req + 0x10);
    *(u32 *)(npc + 0x4f8) = *(u32 *)(req + 0x18);
    *(u32 *)(npc + 0x4f4) = *(u32 *)(req + 0x1c);
    *(u32 *)(npc + 0x4fc) = 0;
    *(s32 *)(npc + 0x300) = 4;
    if (*(s32 *)(req + 8) == 4 && other != NULL) {
        u8 *p = other;
        s32 i;
        for (i = 0; i < 4; p += 4, i++) {
            s32 id = *(s32 *)(p + 0x4c0);
            if (id == 0 || *(s32 *)npc == id) {
                *(s32 *)(other + 0x4c0 + i * 4) = *(s32 *)npc;
                break;
            }
        }
    }
    part = (u8 *)npcGetPartById((NpcEntry *)npc, *(s32 *)(npc + 0x4f8));
    res = func_801c65e8((s32)other, (NpcPart *)part, *(s32 *)(npc + 0x14), *(s32 *)(npc + 0x4f4),
                        (s32)(*(u32 *)(npc + 0x4fc) | *(u32 *)(req + 0x38)), 0);
    if (res == 3 || res == 1) {
        *(u32 *)(npc + 0x14) = old14;
        *(u32 *)(npc + 0x20) = old20;
        *(u32 *)(npc + 0x340) = old340;
        *(u32 *)(npc + 0x4f8) = old4f8;
        *(u32 *)(npc + 0x4f4) = old4f4;
        *(u32 *)(npc + 0x4fc) = old4fc;
        return;
    }
    *(f32 *)(npc + 0x3bc) = *(f32 *)(req + 0x24);
    {
        f32 f14 = *(f32 *)(req + 0x14);
        *(f32 *)(npc + 0x3c0) = f14;
        *(f32 *)(npc + 0x3b8) = *(f32 *)(req + 0x20);
        *(s64 *)(npc + 0x438) = *(s64 *)(gp + 0xf8);
        *(s64 *)(npc + 0x418) = 0;
        *(f32 *)(npc + 0x3b4) = f14;
    }
    if (*(s32 *)(npc + 0x14) == 0x13) {
        *(u32 *)(npc + 0x720) = *(u32 *)(npc + 0x20);
    }
    if (*(s32 *)(npc + 0x14) == 0x12) {
        *(u32 *)(npc + 0x71c) = *(u32 *)(npc + 0x20);
    }
    if (*(s32 *)(npc + 0x14) == 0x12 || *(s32 *)(npc + 0x14) == 0x13) {
        *(f32 *)(npc + 0x3bc) = 0.0f;
        *(f32 *)(npc + 0x3b8) = 0.0f;
    }
    marioGetPtr();
}

void func_801ceeac(u8 *npc, s32 *outA, s32 *outB) {
    u32 maskA = 0, maskB = 0, maskC = 0, maskD = 0, maskE = 0;
    u32 bitsLo = 0, bitsHi = 0;
    s32 valid = 0, resB = 0;
    if (*(s32 *)(npc + 0x2f8) != 2) return;
    switch (*(s32 *)(npc + 0x620)) {
        case 0x2f: {
            s32 id = *(s32 *)(npc + 0x49c);
            u32 f = *(u32 *)(npc + 0x478);
            maskA = 1; maskB = 2; maskC = 4; maskD = 8;
            bitsLo = f & 3U; bitsHi = f & 0xcU;
            valid = 1;
            if (id >= 0xa3 && id < 0xa8) {
                if (func_8021dddc() == 0) {
                    *outA = 0;
                    *outB = 0;
                    return;
                }
            }
            break;
        }
        case 0x2d: {
            u32 f = *(u32 *)(npc + 0x478);
            maskA = 0x10; maskB = 0x20; maskC = 0x40; maskD = 0x80;
            bitsLo = f & 0x30U; bitsHi = f & 0xc0U;
            valid = 1;
            break;
        }
        case 0x2a: {
            u32 f = *(u32 *)(npc + 0x478);
            maskA = 0x100; maskB = 0x200; maskC = 0x400; maskD = 0x800; maskE = 0x1000;
            bitsLo = f & 0x300U; bitsHi = f & 0x1c00U;
            valid = 1;
            break;
        }
        case 0x2b: {
            u32 f = *(u32 *)(npc + 0x478);
            maskA = 0x2000; maskB = 0x4000; maskC = 0x8000; maskD = 0x10000;
            bitsLo = f & 0x6000U; bitsHi = f & 0x18000U;
            valid = 1;
            break;
        }
    }
    if (valid == 0) return;
    if (*(u32 *)(npc + 0x46c) & 0x20U) {
        if (bitsHi & maskE) {
            *outA = 1;
            resB = 1;
        } else if (bitsHi & maskD) {
            *outA = (*(u32 *)(npc + 8) & 8U) ? 1 : 0;
        } else if (bitsHi & maskC) {
            *outA = 1;
        } else {
            *outA = 0;
        }
    } else {
        if (bitsLo & maskB) {
            *outA = (*(u32 *)(npc + 8) & 8U) ? 1 : 0;
        } else {
            *outA = (bitsLo & maskA) ? 1 : 0;
        }
    }
    *outB = resB;
}

void func_801be7c8(u8 *npc, u8 *mp) {
    u32 f8 = *(u32 *)(npc + 8);
    s32 st;
    if (f8 & 0x40000000U) return;
    if (*(u32 *)(npc + 0xc) & 0x20U) return;
    if (*(u32 *)(npc + 0x46c) & 0x00020000U) return;
    if (f8 & 0x00020000U) return;
    if (*(u32 *)mp & 0x02000000U) return;
    st = *(s32 *)(npc + 0x2f8);
    if (st == 4) return;
    if (st == 5) return;
    if (st == 2 && *(s32 *)(npc + 0x18) == 6 && *(s32 *)(npc + 0x4f0) > 0) return;
    if (st == 5 || st == 6 || st == 7) return;
    if (!(f8 & 0x00400000U)) {
        if (func_8012a354() != 0) return;
        if (!(*(f32 *)(mp + 0x48) > 0.0f) || (*(u32 *)mp & 0x40000000U)) {
            u32 f10 = *(u32 *)(npc + 0x10);
            if (f10 & 0x04000000U) {
                if (f10 & 3U) return;
            } else {
                s32 st2 = *(s32 *)(npc + 0x2f8);
                if (st2 == 2 && *(s32 *)(npc + 0x4f0) <= 0) return;
                if (st2 == 2 && *(s32 *)(npc + 0x1c) == 0x25) return;
                if (f10 & 3U) return;
                if (*(f32 *)(npc + 0x578) > 0.0f) return;
            }
        }
    }
    if (!(*(u32 *)(npc + 8) & 0x00080000U)) {
        s32 npc3d;
        if (*(u32 *)(npc + 8) & 0x00080000U) {
            if (marioCheck3d()) npc3d = 1;
            else npc3d = 0;
        } else {
            npc3d = *(s32 *)(npc + 0x2ec) != 0;
        }
        if (npc3d == 0 && marioCheck3d() != 0) return;
        if (*(u32 *)(npc + 8) & 0x00080000U) {
            if (marioCheck3d()) npc3d = 1;
            else npc3d = 0;
        } else {
            npc3d = *(s32 *)(npc + 0x2ec) != 0;
        }
        if (npc3d == 1 && marioCheck3d() == 0) return;
    }
    if (*(u32 *)(npc + 8) & 0x00400000U) {
        func_801be9c4(npc, mp);
    } else {
        func_801beed4(npc, mp);
    }
}

s32 func_801b0264(u8 *npc) {
    s32 rev;
    u8 *mp = (u8 *)marioGetPtr();
    u32 pad;
    rev = (s32)((*(u32 *)(mp + 0x10) >> 4) & 1U);
    pad = *(u16 *)(mp + 0x30e);
    if (camCheck3d(*(s32 *)(mp + 0x120)) == 0) {
        u32 btn = *(u16 *)(mp + 0x314);
        if (rev == 0) {
            if ((btn & 2U) && !(btn & ~2U)) return 1;
        } else {
            if ((btn & 1U) && !(btn & ~1U)) return 1;
        }
    } else if (npc != NULL) {
        u8 *cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
        f32 camAng = *(f32 *)(cam + 0x180);
        f32 ang = reviseAngle(angleABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64),
                                       *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8)) - camAng);
        if (rev == 0) {
            if (ang < 45.0f || ang > 315.0f) {
                if ((pad & 2U) && !(pad & ~2U)) return 1;
            } else if (ang < 135.0f) {
                if ((pad & 4U) && !(pad & ~4U)) return 1;
            } else if (ang < 225.0f) {
                if ((pad & 1U) && !(pad & ~1U)) return 1;
            } else if (ang <= 315.0f) {
                if ((pad & 8U) && !(pad & ~8U)) return 1;
            }
        } else {
            if (ang < 45.0f || ang > 315.0f) {
                if ((pad & 1U) && !(pad & ~1U)) return 1;
            } else if (ang < 135.0f) {
                if ((pad & 8U) && !(pad & ~8U)) return 1;
            } else if (ang < 225.0f) {
                if ((pad & 2U) && !(pad & ~2U)) return 1;
            } else if (ang <= 315.0f) {
                if ((pad & 4U) && !(pad & ~4U)) return 1;
            }
        }
    }
    return 0;
}

s32 func_801b2640(u8 *npc) {
    u8 *mp;
    f32 gravAng, dx, dy, dz;
    if (*(s32 *)(npc + 0x37c) == 0) return 0;
    mp = (u8 *)marioGetPtr();
    if (!(*(u32 *)(npc + 0xc) & 0x2000U) && func_8012b498() != 0) return 1;
    if (*(u32 *)mp & 0x02000000U) return 1;
    if (func_80176a10() != 0) return 1;
    if (*(u32 *)(npc + 0x46c) & 0x00040000U) return 1;
    switch (marioGetGravity()) {
        case 2: gravAng = 270.0f; break;
        case 3: gravAng = 90.0f; break;
        case 1: gravAng = 180.0f; break;
        default: gravAng = 0.0f; break;
    }
    if (*(f32 *)(npc + 0x618) != gravAng) return 1;
    if (!(*(u32 *)(npc + 8) & 0x100U)) {
        if (*(s32 *)(npc + 0x2ec) == 0) {
            if (marioCheck3d() != 0) return 1;
        } else {
            if (marioCheck3d() == 0) return 1;
        }
    }
    {
        u32 fl = *(u32 *)(npc + 8);
        u8 *hit;
        if (fl & 0x1000U) return 0;
        hit = *(u8 **)(mp + 0x3b0);
        if (hit != NULL && !(fl & 0x400U) && *(void **)(hit + 0x388) == npc) {
            return 1;
        }
        dx = (f32)__fabs(*(f32 *)(mp + 0x5c) - *(f32 *)(npc + 0x2a0));
        dy = (f32)__fabs(*(f32 *)(mp + 0x60) - *(f32 *)(npc + 0x2a4));
        dz = (f32)__fabs(*(f32 *)(mp + 0x64) - *(f32 *)(npc + 0x2a8));
        if (!(fl & 0x200U) && *(f32 *)(mp + 0x48)) goto ret_true;
    }
    if (dx > *(f32 *)(npc + 0x55c)) goto ret_true;
    if (dy > *(f32 *)(npc + 0x560)) goto ret_true;
    if (marioCheck3d() != 0 && dz > *(f32 *)(npc + 0x564)) goto ret_true;
    return 0;
ret_true:
    return 1;
}

void func_801cd95c(u8 *npc) {
    Vec3 vel;
    vel.x = *(f32 *)(npc + 0x3f0);
    vel.y = *(f32 *)(npc + 0x3f4);
    vel.z = *(f32 *)(npc + 0x3f8);
    f32 savedSpd;
    *(Vec3 *)(npc + 0x2c8) = *(Vec3 *)(npc + 0x2bc);
    *(Vec3 *)(npc + 0x2bc) = *(Vec3 *)(npc + 0x2a0);
    if (*(u32 *)(npc + 0x46c) & 4U) return;
    if (0.0f != *(f32 *)(npc + 0x618)) {
        Mtx34 mT, mInv, mFwd;
        PSMTXRotRad(mInv, 'z', 0.017453292f * reviseAngle(-*(f32 *)(npc + 0x618)));
        PSMTXRotRad(mFwd, 'z', 0.017453292f * *(f32 *)(npc + 0x618));
        PSMTXTrans(mT, vel.x, vel.y, vel.z);
        PSMTXConcat(mInv, mT, mT);
        vel.x = mT[0][3];
        vel.y = 0.0f;
        vel.z = mT[2][3];
        PSMTXTrans(mT, vel.x, vel.y, vel.z);
        PSMTXConcat(mFwd, mT, mT);
        vel.x = mT[0][3];
        vel.y = mT[1][3];
        vel.z = mT[2][3];
    } else {
        vel.y = 0.0f;
    }
    savedSpd = *(f32 *)(npc + 0x3b4);
    if (*(u32 *)(npc + 8) & 4U) {
        PSVECAdd(npc + 0x2a0, &vel, npc + 0x2a0);
    } else {
        Vec3 pos;
        Vec3 v2;
        void *hit;
        pos.x = *(f32 *)(npc + 0x2a0);
        pos.y = *(f32 *)(npc + 0x2a4);
        pos.z = *(f32 *)(npc + 0x2a8);
        *(u32 *)&v2.x = *(u32 *)&vel.x;
        *(u32 *)&v2.y = *(u32 *)&vel.y;
        *(u32 *)&v2.z = *(u32 *)&vel.z;
        hit = func_801cf16c(npc, &pos, &v2, (f32 *)(npc + 0x3b4), *(f32 *)(npc + 0x618));
        *(void **)(npc + 0x408) = hit;
        if (hit != NULL) {
            Vec3 v3;
            PSVECSubtract(&pos, npc + 0x2a0, &vel);
            *(u32 *)&v3.x = *(u32 *)&vel.x;
            *(u32 *)&v3.y = *(u32 *)&vel.y;
            *(u32 *)&v3.z = *(u32 *)&vel.z;
            func_801cf16c(npc, (Vec3 *)(npc + 0x2a0), &v3, (f32 *)(npc + 0x3b4), *(f32 *)(npc + 0x618));
        } else {
            *(Vec3 *)(npc + 0x2a0) = pos;
        }
    }
    if (*(s32 *)(npc + 0x2f8) == 3) {
        *(f32 *)(npc + 0x3b4) = savedSpd;
    }
}

extern s32 func_80133000(Vec3 *pos, Vec3 *dir, Vec3 *outPos, s32 a, f32 *dist);
extern f32 func_80053cc8(Vec3 *pos);

void npcDropFromCatch(void);
void func_801bd584(u8 *npc);

void npcDropFromCatch(void) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *npc = *(u8 **)(mp + 0x3a4);
    Vec3 pos, dir, outPos, tmp;
    f32 dist;
    f32 ang;
    if (npc == NULL) {
        return;
    }
    *(u32 *)(npc + 0x46c) &= ~0x44U;
    *(f32 *)(npc + 0x3bc) = 0.0f;
    *(f32 *)(npc + 0x3b8) = 0.0f;
    *(s32 *)(npc + 0x41c) = 0;
    *(s32 *)(npc + 0x418) = 0;
    *(f32 *)(npc + 0x420) = 0.0f;
    *(void **)(mp + 0x3a4) = NULL;
    *(u32 *)(npc + 0x398) &= ~8U;
    PSVECScale((const Vec3 *)(mp + 0x1370), &tmp, 0.5f * func_801318bc());
    PSVECAdd((const Vec3 *)(mp + 0x5c), &tmp, &pos);
    dir = *(Vec3 *)(mp + 0x1370);
    {
        f32 npcW = *(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8);
        dist = 0.5f * func_801318f8() + npcW;
    }
    if (func_80133000(&pos, &dir, &outPos, 0, &dist) != 0) {
        *(u32 *)(npc + 0x10) |= 0x8000U;
    }
    if (*(s32 *)(npc + 0x364) != 0) {
        s32 is3d;
        if (*(u32 *)(npc + 8) & 0x00080000U) {
            if (marioCheck3d()) {
                is3d = 1;
            } else {
                is3d = 0;
            }
        } else {
            is3d = (*(s32 *)(npc + 0x2ec) != 0);
        }
        func_801c65e8(0, func_801c2480((NpcEntry *)npc, is3d), 0x25, 0, 0, 0);
    }
    ang = func_80053cc8((Vec3 *)(npc + 0x2a0));
    if (__fabsf(compAngle(ang, 90.0f)) < 45.0f) {
        ang = 90.0f;
    } else if (__fabsf(compAngle(ang, 270.0f)) < 45.0f) {
        ang = 270.0f;
    } else if (__fabsf(compAngle(ang, 180.0f)) < 45.0f) {
        ang = 180.0f;
    } else {
        ang = 0.0f;
    }
    *(f32 *)(npc + 0x3c8) = ang;
    if (*(u32 *)(npc + 8) & 0x00400000U) {
        u8 *part;
        *(s32 *)(npc + 0x2f8) = 1;
        func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
        part = *(u8 **)(npc + 0x714);
        while (part != NULL) {
            func_801ca238((NpcEntry *)npc, (NpcAnim *)(part + 0x54));
            part = *(u8 **)(part + 0x390);
        }
        *(u32 *)(npc + 0x46c) = (*(u32 *)(npc + 0x46c) & ~0x200U) | 0x100U;
        *(u32 *)(npc + 0x398) |= 1U;
    }
}

void func_801bd584(u8 *npc) {
    Vec3 delta;
    Vec3 pos;
    Vec3 zero = {0.0f, 0.0f, 0.0f};
    delta.x = *(f32 *)(npc + 0x3fc);
    delta.y = *(f32 *)(npc + 0x400);
    delta.z = *(f32 *)(npc + 0x404);
    *(Vec3 *)(npc + 0x3fc) = zero;
    if (*(u32 *)(npc + 8) & 0x40000000U) return;
    if (*(u32 *)(npc + 0xc) & 0x20U) return;
    if (*(u32 *)(npc + 0x46c) & 0x20000U) return;
    if (*(u32 *)(npc + 0x46c) & 4U) return;
    if (*(f32 *)(npc + 0x618) != 0.0f) {
        f32 mtxTrans[3][4];
        f32 mtxRotNeg[3][4];
        f32 mtxRotPos[3][4];
        PSMTXRotRad(mtxRotNeg, 'z', 0.017453292f * reviseAngle(-*(f32 *)(npc + 0x618)));
        PSMTXRotRad(mtxRotPos, 'z', 0.017453292f * *(f32 *)(npc + 0x618));
        PSMTXTrans(mtxTrans, delta.x, delta.y, delta.z);
        PSMTXConcat(mtxRotNeg, mtxTrans, mtxTrans);
        delta.x = mtxTrans[0][3];
        delta.y = 0.0f;
        delta.z = mtxTrans[2][3];
        PSMTXTrans(mtxTrans, delta.x, 0.0f, delta.z);
        PSMTXConcat(mtxRotPos, mtxTrans, mtxTrans);
        delta.x = mtxTrans[0][3];
        delta.y = mtxTrans[1][3];
        delta.z = mtxTrans[2][3];
    } else {
        delta.y = 0.0f;
    }
    if (*(u32 *)(npc + 8) & 4U) {
        *(f32 *)(npc + 0x2a0) += delta.x;
        *(f32 *)(npc + 0x2a4) += delta.y;
        *(f32 *)(npc + 0x2a8) += delta.z;
    } else {
        pos.x = *(f32 *)(npc + 0x2a0);
        pos.y = *(f32 *)(npc + 0x2a4);
        pos.z = *(f32 *)(npc + 0x2a8);
        if (((s32 (*)(u8 *, Vec3 *, Vec3, f32 *, f32))func_801cf16c)(npc, &pos, delta, (f32 *)(npc + 0x3b4), *(f32 *)(npc + 0x618)) != 0) {
            ((s32 (*)(u8 *, Vec3 *, Vec3, f32 *, f32))func_801cf16c)(npc, (Vec3 *)(npc + 0x2a0), (Vec3){ pos.x - *(f32 *)(npc + 0x2a0), pos.y - *(f32 *)(npc + 0x2a4), pos.z - *(f32 *)(npc + 0x2a8) }, (f32 *)(npc + 0x3b4), *(f32 *)(npc + 0x618));
        } else {
            *(f32 *)(npc + 0x2a0) = pos.x;
            *(f32 *)(npc + 0x2a4) = pos.y;
            *(f32 *)(npc + 0x2a8) = pos.z;
        }
    }
}


typedef struct {
    Vec3 pos;
    u32 w0;
    u32 w[21];
} NpcSetupEntryV3;

typedef struct {
    u16 version;
    u16 pad;
    NpcSetupEntryV3 entries[100];
} NpcSetupFileV3;

typedef struct {
    Vec3 pos;
    u32 w0;
    u32 w[21];
    s32 extra;
} NpcSetupEntryV4;

typedef struct {
    u16 version;
    u16 pad;
    NpcSetupEntryV4 entries[100];
} NpcSetupFileV4;

typedef struct {
    Vec3 pos;
    u32 w0;
    u32 w[23];
} NpcSetupEntryV5;

typedef struct {
    u16 version;
    u16 pad;
    NpcSetupEntryV5 entries[100];
} NpcSetupFileV5;

typedef struct {
    Vec3 pos;
    u32 w0_0;
    u32 w0_1;
    u32 w0_2;
    s32 inserted;
    u32 w1[20];
    f32 f_6c;
} NpcSetupEntryV6;

typedef struct {
    u16 version;
    u16 pad;
    NpcSetupEntryV6 entries[100];
} NpcSetupFileV6;

void npcUpdateSetupFile3To4(NpcSetupFileV3 *file);
void npcUpdateSetupFile5To6(NpcSetupFileV5 *file);

void npcUpdateSetupFile3To4(NpcSetupFileV3 *file) {
    NpcSetupEntryV3 tmp[100];
    NpcSetupFileV4 *dst = (NpcSetupFileV4 *)file;
    s32 i;
    for (i = 0; i < 100; i++) {
        tmp[i] = file->entries[i];
    }
    for (i = 0; i < 100; i++) {
        memset(&dst->entries[i], 0, sizeof(NpcSetupEntryV4));
    }
    for (i = 0; i < 100; i++) {
        dst->entries[i].pos.x = tmp[i].pos.x;
        dst->entries[i].pos.y = tmp[i].pos.y;
        dst->entries[i].pos.z = tmp[i].pos.z;
        dst->entries[i].w0 = tmp[i].w0;
        dst->entries[i].w[0] = tmp[i].w[0];
        dst->entries[i].w[1] = tmp[i].w[1];
        dst->entries[i].w[2] = tmp[i].w[2];
        dst->entries[i].w[3] = tmp[i].w[3];
        dst->entries[i].w[4] = tmp[i].w[4];
        dst->entries[i].w[5] = tmp[i].w[5];
        dst->entries[i].w[6] = tmp[i].w[6];
        dst->entries[i].w[7] = tmp[i].w[7];
        dst->entries[i].w[8] = tmp[i].w[8];
        dst->entries[i].w[9] = tmp[i].w[9];
        dst->entries[i].w[10] = tmp[i].w[10];
        dst->entries[i].w[11] = tmp[i].w[11];
        dst->entries[i].w[12] = tmp[i].w[12];
        dst->entries[i].w[13] = tmp[i].w[13];
        dst->entries[i].w[14] = tmp[i].w[14];
        dst->entries[i].w[15] = tmp[i].w[15];
        dst->entries[i].w[16] = tmp[i].w[16];
        dst->entries[i].w[17] = tmp[i].w[17];
        dst->entries[i].w[18] = tmp[i].w[18];
        dst->entries[i].w[19] = tmp[i].w[19];
        dst->entries[i].w[20] = tmp[i].w[20];
        dst->entries[i].extra = 2;
    }
    dst->version = 4;
}

void npcUpdateSetupFile5To6(NpcSetupFileV5 *file) {
    NpcSetupEntryV5 tmp[100];
    NpcSetupFileV6 *dst = (NpcSetupFileV6 *)file;
    s32 i;
    for (i = 0; i < 100; i++) {
        tmp[i] = file->entries[i];
    }
    for (i = 0; i < 100; i++) {
        memset(&dst->entries[i], 0, sizeof(NpcSetupEntryV6));
    }
    for (i = 0; i < 100; i++) {
        dst->entries[i].pos.x = tmp[i].pos.x;
        dst->entries[i].pos.y = tmp[i].pos.y;
        dst->entries[i].pos.z = tmp[i].pos.z;
        dst->entries[i].w0_0 = tmp[i].w0;
        dst->entries[i].w0_1 = tmp[i].w[0];
        dst->entries[i].w0_2 = tmp[i].w[1];
        dst->entries[i].w1[0] = tmp[i].w[2];
        dst->entries[i].w1[1] = tmp[i].w[3];
        dst->entries[i].w1[2] = tmp[i].w[4];
        dst->entries[i].w1[3] = tmp[i].w[5];
        dst->entries[i].w1[4] = tmp[i].w[6];
        dst->entries[i].w1[5] = tmp[i].w[7];
        dst->entries[i].w1[6] = tmp[i].w[8];
        dst->entries[i].w1[7] = tmp[i].w[9];
        dst->entries[i].w1[8] = tmp[i].w[10];
        dst->entries[i].w1[9] = tmp[i].w[11];
        dst->entries[i].w1[10] = tmp[i].w[12];
        dst->entries[i].w1[11] = tmp[i].w[13];
        dst->entries[i].w1[12] = tmp[i].w[14];
        dst->entries[i].w1[13] = tmp[i].w[15];
        dst->entries[i].w1[14] = tmp[i].w[16];
        dst->entries[i].w1[15] = tmp[i].w[17];
        dst->entries[i].w1[16] = tmp[i].w[18];
        dst->entries[i].w1[17] = tmp[i].w[19];
        dst->entries[i].w1[18] = tmp[i].w[20];
        dst->entries[i].w1[19] = tmp[i].w[21];
        dst->entries[i].f_6c = *(f32 *)&tmp[i].w[22];
        dst->entries[i].inserted = 300;
    }
    dst->version = 6;
}


typedef struct {
    Vec3 pos;
    s32 unk0c;
} NpcSetupEntryV0;

typedef struct {
    u16 version;
    u16 pad;
    NpcSetupEntryV0 entries[100];
} NpcSetupFileV0;

typedef struct {
    s32 unk00;
    Vec3 pos;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} NpcSetupEntryV1;

typedef struct {
    u16 version;
    u16 pad;
    NpcSetupEntryV1 entries[100];
} NpcSetupFileV1;

typedef struct {
    Vec3 pos;
    u32 w[4];
    u32 z[16];
    u32 end;
} NpcSetupEntryV2;

typedef struct {
    u16 version;
    u16 pad;
    NpcSetupEntryV2 entries[100];
} NpcSetupFileV2;

void npcUpdateSetupFile0To1(NpcSetupFileV0 *file);
void npcUpdateSetupFile1To2(NpcSetupFileV1 *file);

void npcUpdateSetupFile0To1(NpcSetupFileV0 *file) {
    NpcSetupEntryV0 tmp[100];
    NpcSetupFileV1 *dst = (NpcSetupFileV1 *)file;
    s32 i;
    for (i = 0; i < 100; i++) {
        tmp[i] = file->entries[i];
    }
    for (i = 0; i < 100; i++) {
        memset(&dst->entries[i], 0, sizeof(NpcSetupEntryV1));
    }
    for (i = 0; i < 100; i++) {
        dst->entries[i].pos.x = tmp[i].pos.x;
        dst->entries[i].pos.y = tmp[i].pos.y;
        dst->entries[i].pos.z = tmp[i].pos.z;
        dst->entries[i].unk10 = tmp[i].unk0c;
        dst->entries[i].unk00 = 0;
        dst->entries[i].unk14 = 220;
        dst->entries[i].unk18 = 0;
    }
    dst->version = 1;
}

void npcUpdateSetupFile1To2(NpcSetupFileV1 *file) {
    NpcSetupEntryV1 tmp[100];
    NpcSetupFileV2 *dst = (NpcSetupFileV2 *)file;
    s32 i;
    for (i = 0; i < 100; i++) {
        tmp[i] = file->entries[i];
    }
    for (i = 0; i < 100; i++) {
        memset(&dst->entries[i], 0, sizeof(NpcSetupEntryV2));
    }
    for (i = 0; i < 100; i++) {
        dst->entries[i].pos.x = tmp[i].pos.x;
        dst->entries[i].pos.y = tmp[i].pos.y;
        dst->entries[i].pos.z = tmp[i].pos.z;
        dst->entries[i].w[0] = (u32)tmp[i].unk10;
        dst->entries[i].w[1] = (u32)tmp[i].unk00;
        dst->entries[i].w[2] = (u32)tmp[i].unk14;
        dst->entries[i].w[3] = (u32)tmp[i].unk18;
        {
            s32 j;
            for (j = 0; j < 16; j++) {
                dst->entries[i].z[j] = 0;
            }
        }
        dst->entries[i].end = 0xFFFFFFFFU;
    }
    dst->version = 2;
}


void npcUpdateSetupFile2To3(NpcSetupFileV2 *file);
void npcUpdateSetupFile4To5(NpcSetupFileV4 *file);

typedef struct {
    Vec3 pos;
    u32 id;
    u32 rest[20];
} NpcSetupEntryV2_23;

typedef struct {
    u16 version;
    u16 pad;
    NpcSetupEntryV2_23 entries[100];
} NpcSetupFileV2_23;

void npcUpdateSetupFile2To3(NpcSetupFileV2 *file) {
    NpcSetupEntryV2_23 tmp[100];
    NpcSetupFileV2_23 *src = (NpcSetupFileV2_23 *)file;
    NpcSetupFileV3 *dst = (NpcSetupFileV3 *)file;
    s32 i;
    for (i = 0; i < 100; i++) {
        tmp[i] = src->entries[i];
    }
    for (i = 0; i < 100; i++) {
        memset(&dst->entries[i], 0, sizeof(NpcSetupEntryV3));
    }
    for (i = 0; i < 100; i++) {
        dst->entries[i].pos.x = tmp[i].pos.x;
        dst->entries[i].pos.y = tmp[i].pos.y;
        dst->entries[i].pos.z = tmp[i].pos.z;
        dst->entries[i].w0 = tmp[i].id;
        dst->entries[i].w[0] = tmp[i].rest[0];
        dst->entries[i].w[1] = tmp[i].rest[1];
        dst->entries[i].w[2] = tmp[i].rest[2];
        dst->entries[i].w[3] = tmp[i].rest[3];
        dst->entries[i].w[4] = tmp[i].rest[4];
        dst->entries[i].w[5] = tmp[i].rest[5];
        dst->entries[i].w[6] = tmp[i].rest[6];
        dst->entries[i].w[7] = tmp[i].rest[7];
        dst->entries[i].w[8] = tmp[i].rest[8];
        dst->entries[i].w[9] = tmp[i].rest[9];
        dst->entries[i].w[10] = tmp[i].rest[10];
        dst->entries[i].w[11] = tmp[i].rest[11];
        dst->entries[i].w[12] = tmp[i].rest[12];
        dst->entries[i].w[13] = tmp[i].rest[13];
        dst->entries[i].w[14] = tmp[i].rest[14];
        dst->entries[i].w[15] = tmp[i].rest[15];
        dst->entries[i].w[16] = tmp[i].rest[16];
        dst->entries[i].w[17] = tmp[i].rest[17];
        dst->entries[i].w[18] = tmp[i].rest[18];
        dst->entries[i].w[19] = tmp[i].rest[19];
        dst->entries[i].w[20] = 0;
    }
    dst->version = 3;
}

typedef struct {
    Vec3 pos;
    u32 w[23];
    f32 f_68;
} NpcSetupEntryV5_45;

typedef struct {
    u16 version;
    u16 pad;
    NpcSetupEntryV5_45 entries[100];
} NpcSetupFileV5_45;

typedef struct {
    Vec3 pos;
    u32 id;
    u32 rest[22];
} NpcSetupEntryV4_45;

typedef struct {
    u16 version;
    u16 pad;
    NpcSetupEntryV4_45 entries[100];
} NpcSetupFileV4_45;

void npcUpdateSetupFile4To5(NpcSetupFileV4 *file) {
    NpcSetupEntryV4_45 tmp[100];
    NpcSetupFileV4_45 *src = (NpcSetupFileV4_45 *)file;
    NpcSetupFileV5_45 *dst = (NpcSetupFileV5_45 *)file;
    s32 i;
    for (i = 0; i < 100; i++) {
        tmp[i] = src->entries[i];
    }
    for (i = 0; i < 100; i++) {
        memset(&dst->entries[i], 0, sizeof(NpcSetupEntryV5_45));
    }
    for (i = 0; i < 100; i++) {
        dst->entries[i].pos.x = tmp[i].pos.x;
        dst->entries[i].pos.y = tmp[i].pos.y;
        dst->entries[i].pos.z = tmp[i].pos.z;
        dst->entries[i].w[0] = tmp[i].id;
        dst->entries[i].w[1] = tmp[i].rest[0];
        dst->entries[i].w[2] = tmp[i].rest[1];
        dst->entries[i].w[3] = tmp[i].rest[2];
        dst->entries[i].w[4] = tmp[i].rest[3];
        dst->entries[i].w[5] = tmp[i].rest[4];
        dst->entries[i].w[6] = tmp[i].rest[5];
        dst->entries[i].w[7] = tmp[i].rest[6];
        dst->entries[i].w[8] = tmp[i].rest[7];
        dst->entries[i].w[9] = tmp[i].rest[8];
        dst->entries[i].w[10] = tmp[i].rest[9];
        dst->entries[i].w[11] = tmp[i].rest[10];
        dst->entries[i].w[12] = tmp[i].rest[11];
        dst->entries[i].w[13] = tmp[i].rest[12];
        dst->entries[i].w[14] = tmp[i].rest[13];
        dst->entries[i].w[15] = tmp[i].rest[14];
        dst->entries[i].w[16] = tmp[i].rest[15];
        dst->entries[i].w[17] = tmp[i].rest[16];
        dst->entries[i].w[18] = tmp[i].rest[17];
        dst->entries[i].w[19] = tmp[i].rest[18];
        dst->entries[i].w[20] = tmp[i].rest[19];
        dst->entries[i].w[21] = tmp[i].rest[20];
        dst->entries[i].w[22] = tmp[i].rest[21];
        dst->entries[i].f_68 = 0.0f;
    }
    dst->version = 5;
}


extern u8 *gp;
typedef struct NpcGXColor {
    u8 r, g, b, a;
} NpcGXColor;
extern void FontDrawStart(void);
extern void FontDrawColor(const NpcGXColor *col);
extern void FontDrawStringCenterMtx(const f32 mtx[3][4], const char *str);

extern void dispEntry(s32 camId, s32 mode, void (*cb)(s32, void *), void *param, f32 order);
void npcTimerDisp(s32 camId, void *param);
void npcTimerDisp(s32 camId, void *param) {
    s32 started = 0;
    s32 i;
    (void)camId;
    (void)param;

    for (i = 0; i < 0x14; i++) {
        u8 *t = (u8 *)lbl_805ae188 + i * 0x58;
        if (*(u32 *)(t + 0x48) & 1U) {
            f32 mtxTrans[3][4];
            f32 mtxScale[3][4];
            f32 mtxRot[3][4];
            Vec3 off = {0.0f, 0.0f, 10.0f};
            NpcGXColor col;

            ((void (*)(f32[3][4], f32, f32, f32))PSMTXScale)(mtxScale, *(f32 *)(t + 0x68), *(f32 *)(t + 0x6c), *(f32 *)(t + 0x70));
            if (*(s32 *)(t + 0x98) >= 0) {
                u8 *cam = (u8 *)camGetPtr(*(s32 *)((u8 *)marioGetPtr() + 0x120));
                ((void (*)(f32[3][4], char, f32))PSMTXRotRad)(mtxRot, 'y', 0.01745329238474369f * -*(f32 *)(cam + 0x180));
            } else {
                ((void (*)(f32[3][4], char, f32))PSMTXRotRad)(mtxRot, 'y', 0.0f);
            }
            ((void (*)(const f32[3][4], const void *, void *))PSMTXMultVec)(mtxRot, &off, &off);
            ((void (*)(f32[3][4], f32, f32, f32))PSMTXTrans)(mtxTrans,
                       *(f32 *)(t + 0x5c) + off.x,
                       *(f32 *)(t + 0x60) + (30.0f * *(f32 *)(t + 0x90)) / 800.0f,
                       *(f32 *)(t + 0x64) + off.z);
            ((void (*)(const f32[3][4], const f32[3][4], f32[3][4]))PSMTXConcat)(mtxTrans, mtxScale, mtxTrans);
            ((void (*)(const f32[3][4], const f32[3][4], f32[3][4]))PSMTXConcat)(mtxTrans, mtxRot, mtxTrans);
            if (!started) {
                FontDrawStart();
                started = 1;
            }
            col.r = t[0x94];
            col.g = t[0x95];
            col.b = t[0x96];
            col.a = t[0x97];
            FontDrawColor(&col);
            FontDrawStringCenterMtx(mtxTrans, (const char *)(t + 0x50));
        }
    }
}

void npcTimerMain(void);
void npcTimerMain(void) {
    s32 i;
    u8 *t;
    for (i = 0; i < 0x14; i++) {
        t = (u8 *)lbl_805ae188 + i * 0x58;
        if (*(u32 *)(t + 0x48) & 1U) {
            s64 diff = *(s64 *)(gp + 0xf8) - *(s64 *)(t + 0x80);
            u32 tbFreq;
            u32 ticksPerMs;
            u32 ticksPerUs;
            *(s64 *)(t + 0x78) = diff;
            tbFreq = *(u32 *)0x800000f8 >> 2;
            ticksPerMs = tbFreq / 1000U;
            if (diff / (s64)ticksPerMs > 500) {
                *(s64 *)(t + 0x78) = (u32)((1000 / *(s32 *)(gp + 4)) * ticksPerMs);
            }
            ticksPerUs = tbFreq / 125000U;
            if ((f32)((*(s64 *)(t + 0x88) * 8) / (s64)ticksPerUs) / 1000.0f >= 800.0f) {
                *(u32 *)(t + 0x48) &= ~1U;
            } else {
                f32 ms;
                *(s64 *)(t + 0x88) += *(s64 *)(t + 0x78);
                ms = (f32)((*(s64 *)(t + 0x88) * 8) / (s64)ticksPerUs) / 1000.0f;
                if (ms > 800.0f) {
                    ms = 800.0f;
                }
                *(f32 *)(t + 0x90) = ms;
                *(s64 *)(t + 0x80) = *(s64 *)(gp + 0xf8);
            }
        }
    }
    ((void (*)(s32, s32, void (*)(s32, void *), void *, f32))dispEntry)(5, 0xa, npcTimerDisp, NULL, 0.0f);
}


extern void *__memAlloc(s32 heap, u32 size);
extern void __assert2(const char *file, s32 line, const char *cond, const char *msg, ...);
extern void *memset(void *dst, s32 val, u32 n);
extern char *strcpy(char *dst, const char *src);
extern s32 animPoseEntry(const char *name, s32 group);
extern const char lbl_80339c04[];
u8 *npcAddPart(u8 *npc, u8 *partDef);

u8 *npcAddPart(u8 *npc, u8 *partDef) {
    u8 *part = (u8 *)__memAlloc(1, 0x398);
    u8 *p;
    void (*cb)(u8 *, s32);

    if (part == 0) {
        __assert2(lbl_80339c04 + 0x30, 0x31d3, lbl_80339c04 + 0x39, lbl_80339c04 + 0x538, (const char *)(npc + 0x24), *(s32 *)(npc + 0x49c));
        return 0;
    }

    memset(part, 0, 0x398);
    *(u8 **)(part + 0x388) = npc;
    *(u16 *)(part + 0) = *(u16 *)(partDef + 0);
    *(u16 *)(part + 2) = *(u16 *)(partDef + 2);
    *(u32 *)(part + 4) = *(u32 *)(partDef + 4);
    *(f32 *)(part + 8) = *(f32 *)(partDef + 8);
    *(f32 *)(part + 0xc) = *(f32 *)(partDef + 0xc);
    *(f32 *)(part + 0x10) = *(f32 *)(partDef + 0x10);
    *(u32 *)(part + 0x2c) = *(u32 *)(partDef + 0x14);
    *(u32 *)(part + 0x30) = *(u32 *)(partDef + 0x18);
    *(f32 *)(part + 0x3c) = *(f32 *)(partDef + 0x1c);
    *(f32 *)(part + 0x40) = *(f32 *)(partDef + 0x20);
    *(f32 *)(part + 0x44) = *(f32 *)(partDef + 0x24);
    *(u32 *)(part + 0x384) = *(u32 *)(partDef + 0x30);
    *(u32 *)(part + 0x4c) = *(u32 *)(partDef + 0x28);
    *(u32 *)(part + 0x50) = *(u32 *)(partDef + 0x2c);
    *(f32 *)(part + 0x20) = *(f32 *)(partDef + 0x3c);
    *(f32 *)(part + 0x24) = *(f32 *)(partDef + 0x40);
    *(f32 *)(part + 0x28) = *(f32 *)(partDef + 0x44);
    *(f32 *)(part + 0x358) = 1.0f;
    *(s32 *)(part + 0x378) = 1;
    *(s32 *)(part + 0x48) = -1;
    *(f32 *)(part + 0x37c) = 1.0f;
    *(f32 *)(part + 0x380) = 0.0f;
    *(s32 *)(part + 0x54) = -1;
    *(u32 *)(part + 0x9c) = *(u32 *)(partDef + 0x38);

    if (*(const char **)(partDef + 0x34) != 0) {
        strcpy((char *)(part + 0x58), *(const char **)(partDef + 0x34));
        *(s32 *)(part + 0x54) = animPoseEntry(*(const char **)(partDef + 0x34), 0);
    }

    {
        NpcGXColor col = {0xff, 0xff, 0xff, 0xff};
        *(NpcGXColor *)(part + 0x10c) = col;
    }
    {
        Vec3 s1 = {1.0f, 1.0f, 1.0f};
        *(Vec3 *)(part + 0xf4) = s1;
    }
    {
        Vec3 s2 = {1.0f, 1.0f, 1.0f};
        *(Vec3 *)(part + 0x100) = s2;
    }
    *(f32 *)(part + 0x2a0) = 1.0f;
    *(s32 *)(part + 0x2a4) = 0;

    p = *(u8 **)(npc + 0x714);
    if (p == 0) {
        *(u8 **)(npc + 0x714) = part;
    } else {
        while (*(u8 **)(p + 0x390) != 0) {
            p = *(u8 **)(p + 0x390);
        }
        *(u8 **)(p + 0x390) = part;
        *(u8 **)(part + 0x38c) = p;
    }

    cb = *(void (**)(u8 *, s32))(part + 0x384);
    if (cb != 0) {
        cb(part, 1);
    }
    return part;
}


void func_801bc5d0(void *a0, u8 *npc, u16 *a2);
void func_801bc7cc(u8 *npc, f32 f1, f32 f2, f32 f3);
void func_801ccf74(u8 *npc, void *part, Vec3 *pos);
void func_801cd404(u8 *npc, u8 *part, Vec3 *pos);

void func_801bc5d0(void *a0, u8 *npc, u16 *a2) {
    u8 * mp = (u8 *)marioGetPtr();
    (void)a0;

    *(u32 *)(npc + 0x4c0) = 0;
    *(u32 *)(npc + 0x4c4) = 0;
    *(u32 *)(npc + 0x4c8) = 0;
    *(u32 *)(npc + 0x4cc) = 0;
    *(u32 *)(npc + 0x2fc) = *(u32 *)(npc + 0x2f8);
    *(u32 *)(npc + 0x2f8) = 4;
    *(f32 *)(npc + 0x2ac) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(npc + 0x2b0) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(npc + 0x2b4) = *(f32 *)(npc + 0x2a8);
    *(u32 *)(npc + 0x2b8) = *a2;
    *(u32 *)(npc + 0x398) |= 8U;
    *(u32 *)(npc + 0x10) &= ~0x300000U;
    *(u32 *)(npc + 0x46c) &= ~0x300U;

    if (!marioCheck3d() || (*(u32 *)(npc + 8) & 0x80000U)) {
        *(s32 *)(npc + 0x4ac) = 0;
        if (*(f32 *)(mp + 0x5c) > *(f32 *)(npc + 0x2a0)) {
            *(f32 *)(npc + 0x4b4) = (f32)*(s32 *)(npc + 0x508);
        } else {
            *(f32 *)(npc + 0x4b4) = -1.0f * (f32)*(s32 *)(npc + 0x508);
        }
    } else {
        *(s32 *)(npc + 0x4ac) = 1;
        if (*(f32 *)(mp + 0x64) > *(f32 *)(npc + 0x2a8)) {
            *(f32 *)(npc + 0x4b4) = (f32)*(s32 *)(npc + 0x508);
        } else {
            *(f32 *)(npc + 0x4b4) = -1.0f * (f32)*(s32 *)(npc + 0x508);
        }
    }

    *(u32 *)(npc + 0x46c) &= ~0x10000U;
    switch (marioGetGravity()) {
        case 2:
            *(f32 *)(npc + 0x618) = 270.0f;
            break;
        case 3:
            *(f32 *)(npc + 0x618) = 90.0f;
            break;
        case 1:
            *(f32 *)(npc + 0x618) = 180.0f;
            break;
        default:
            *(f32 *)(npc + 0x618) = 0.0f;
            break;
    }
}

void func_801bc7cc(u8 *npc, f32 f1, f32 f2, f32 f3) {
    u8 * mp = (u8 *)marioGetPtr();
    u8 * cam;
    f32 ang;
    f32 snap;

    *(u32 *)(npc + 0x46c) = (*(u32 *)(npc + 0x46c) & ~0x40U) | 0x200U;
    f3 *= 1.5f;
    *(u32 *)(npc + 0x2f8) = 5;
    *(u32 *)(npc + 0x398) |= 0x10U;
    *(f32 *)(npc + 0x3b4) = f1;
    *(s64 *)(npc + 0x438) = *(s64 *)(gp + 0xf8);
    *(s64 *)(npc + 0x418) = 0;
    *(f32 *)(npc + 0x3b8) = f2;
    *(f32 *)(npc + 0x3bc) = f3;
    *(u32 *)(npc + 0x33c) = 0;

    cam = (u8 *)camGetPtr(*(s32 *)(mp + 0x120));
    if (compAngle(*(f32 *)(cam + 0x180), f1) >= 0.0f) {
        *(f32 *)(npc + 0x4b4) = 1.0f;
    } else {
        *(f32 *)(npc + 0x4b4) = -1.0f;
    }

    ang = func_80053cc8((Vec3 *)(npc + 0x2a0));
    if (__fabsf(compAngle(ang, 90.0f)) < 45.0f) {
        snap = 90.0f;
    } else if (__fabsf(compAngle(ang, 270.0f)) < 45.0f) {
        snap = 270.0f;
    } else if (__fabsf(compAngle(ang, 180.0f)) < 45.0f) {
        snap = 180.0f;
    } else {
        snap = 0.0f;
    }
    *(f32 *)(npc + 0x3c8) = snap;
    *(f32 *)(npc + 0x4b4) *= (f32)*(s32 *)(npc + 0x508);

    if (!marioCheck3d() || (*(u32 *)(npc + 8) & 0x80000U)) {
        *(s32 *)(npc + 0x4ac) = 0;
    } else {
        *(s32 *)(npc + 0x4ac) = 1;
    }
    *(s32 *)(npc + 0x598) = 0x00ffffff;
}

void func_801ccf74(u8 *npc, void *part, Vec3 *pos) {
    u8 * mp = (u8 *)marioGetPtr();
    if (pos == NULL) {
        return;
    }
    *(f32 *)(npc + 0x680) = 0.35f;
    PSVECSubtract(pos, (Vec3 *)(mp + 0x5c), (Vec3 *)(npc + 0x674));
    *(f32 *)(npc + 0x678) = 0.0f;
    if (PSVecMag((Vec3 *)(npc + 0x674)) <= 0.0f) {
        PSVECSubtract((Vec3 *)(npc + 0x2bc), (Vec3 *)(npc + 0x2a0), (Vec3 *)(npc + 0x674));
        if (PSVecMag((Vec3 *)(npc + 0x674)) <= 0.0f) {
            Vec3 defV = {1.0f, 0.0f, 0.0f};
            *(Vec3 *)(npc + 0x674) = defV;
        }
    }
    if (!camCheck3d(*(s32 *)(mp + 0x120))) {
        *(f32 *)(npc + 0x67c) = 0.0f;
        if (PSVecMag((Vec3 *)(npc + 0x674)) <= 0.0f) {
            Vec3 defV = {1.0f, 0.0f, 0.0f};
            *(Vec3 *)(npc + 0x674) = defV;
        }
    }
    PSVECNormalize((Vec3 *)(npc + 0x674), (Vec3 *)(npc + 0x674));
    if (func_8016bba4()) {
        func_801c65e8(0, (NpcPart *)part, 0x1d, marioCalcDamageToEnemy(0x12, *(s32 *)(npc + 0x4a0)), 0, 0);
    } else {
        func_801c65e8(0, (NpcPart *)part, 0x1d, 0, 0, 0);
    }
}

static inline void _npcPartGetPosOut(u8 *part, Vec3 *outPos) {
    u32 flags = *(u32 *)(part + 0x2c);
    u8 *sub = part + 0x54;
    Vec3 tmp = *(Vec3 *)(part + 8);
    u8 *owner = *(u8 **)(part + 0x388);
    s32 param = (flags & 0x200000U) ? *(s32 *)(owner + 0x508) : *(s32 *)(part + 0x48);
    if (flags & 0x1000000U) {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)sub, param, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
    } else {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)sub, param, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
    }
    tmp.x = *(f32 *)(sub + 0x138);
    tmp.y = *(f32 *)(sub + 0x13c);
    tmp.z = *(f32 *)(sub + 0x140);
    outPos->x = tmp.x;
    outPos->y = tmp.y;
    outPos->z = tmp.z;
}

void func_801cd404(u8 *npc, u8 *part, Vec3 *pos) {
    u8 * mp = (u8 *)marioGetPtr();
    if (pos == NULL) {
        return;
    }
    {
        Vec3 vPos;
        _npcPartGetPosOut(part, &vPos);
        *(f32 *)(npc + 0x698) = 0.35f;
        PSVECSubtract(pos, (Vec3 *)(mp + 0x5c), (Vec3 *)(npc + 0x68c));
        *(f32 *)(npc + 0x690) = 0.0f;
        if (PSVecMag((Vec3 *)(npc + 0x68c)) <= 0.0f) {
            PSVECSubtract((Vec3 *)(npc + 0x2bc), (Vec3 *)(npc + 0x2a0), (Vec3 *)(npc + 0x68c));
            if (PSVecMag((Vec3 *)(npc + 0x68c)) <= 0.0f) {
                Vec3 defV = {1.0f, 0.0f, 0.0f};
                *(Vec3 *)(npc + 0x68c) = defV;
            }
        }
        if (!camCheck3d(*(s32 *)(mp + 0x120))) {
            *(f32 *)(npc + 0x694) = 0.0f;
            if (PSVecMag((Vec3 *)(npc + 0x68c)) <= 0.0f) {
                Vec3 defV = {1.0f, 0.0f, 0.0f};
                *(Vec3 *)(npc + 0x68c) = defV;
            }
        }
        PSVECNormalize((Vec3 *)(npc + 0x68c), (Vec3 *)(npc + 0x68c));
    }
}


extern const char * lbl_8042a940[];
extern s32 spmarioGetSystemLevel(void);
extern void * hitCheckVecFilter(void *, void *);
extern void func_800bff18(s32, f32, f32, f32, f32);
extern s32 pouchGetLevel(void);
extern s32 irand(s32);

extern const char lbl_80339c04[];
static s32 npcSearchTbl(s32 *tbl, s32 key) {
    s32 i;
    if (tbl == NULL) {
        return 0;
    }
    for (i = 0; i < 100; i++, tbl += 2) {
        if (tbl[0] <= 0) {
            return 0;
        }
        if (tbl[0] == key) {
            return tbl[1];
        }
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return 0;
}

extern void animPoseMain(s32);
extern f32 dispCalcZ(void *);
extern void npcHitboxDisp(s32 camId, void *partPtr);
#define NPC_PSMTX44 ((void (*)(const f32 (*)[4], const Vec3 *, Vec3 *))PSMTX44MultVec)
extern "C" void func_80058388(void);
extern "C" void shadowEntry(void);
extern "C" void func_8003763c(void);
#define NPC_F58388 ((f32 (*)(s32))func_80058388)
#define NPC_SHADOW ((void (*)(f32, f32, f32, f32))shadowEntry)
#define NPC_F3763C ((void (*)(f32, f32, f32))func_8003763c)
void func_801ca448(u8 *npc, u8 *wk, s32 createNew);

void npcDispMain(void);
void npcDispMain(void) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 dt = 0.000001f * (f32)(*(s64 *)(gp + 0x108) * 8 / (s64)((*(u32 *)0x800000f8U >> 2) / 125000U));
    u8 *cam = (u8 *)camGetPtr(5);
    s32 flat = (*(s32 *)(cam + 0x158) == 0);
    s32 i;
    u8 *npc = (u8 *)lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, npc += 0x748) {
        s32 c;
        u8 *p;
        Vec3 v;
        *(s32 *)(npc + 0x654) = 2;
        if (!(*(u32 *)(npc + 8) & 1U) || (*(u32 *)(npc + 8) & 0x40000000U)) continue;
        if (*(u32 *)(npc + 0xc) & 0x20U) continue;
        if (*(u32 *)(npc + 0x46c) & 0x20000U) continue;
        *(s32 *)(npc + 0x6e8) = 0;
        *(s32 *)(npc + 0x6ec) = 0;
        {
            void (*cb)(u8 *) = (void (*)(u8 *))npcSearchTbl(*(s32 **)(npc + 0x718), 0xb);
            if (cb) cb(npc);
        }
        *(u32 *)(npc + 0x88) &= ~3U;
        cam = (u8 *)camGetPtr(5);
        {
            f32 zNear = NPC_F58388(5);
            if (flat == 1 && *(s32 *)(npc + 0x2f8) == 7) {
                *(u32 *)(npc + 0x654) &= ~2U;
            } else {
                s32 g;
                c = 0;
                if (flat == 0 && (g = *(s32 *)(npc + 0x2ec)) == 1) {
                    s32 ok;
                    if (g == 0 && 0.0f != *(f32 *)(npc + 0x3c4)) ok = 0;
                    else if (g == 1 && 270.0f != *(f32 *)(npc + 0x3c4)) ok = 0;
                    else ok = (*(s32 *)(npc + 0x3cc) == 0);
                    if (ok && !(*(u32 *)(npc + 8) & 0x80000U) && *(s32 *)(npc + 0x2f8) != 3 && !(*(u32 *)(npc + 0x88) & 0x80000000U)) c = 1;
                }
                PSMTXMultVec((f32 (*)[4])(cam + 0x54), (Vec3 *)(npc + 0x2a0), &v);
                NPC_PSMTX44((f32 (*)[4])(cam + 0x94), &v, &v);
                {
                    if ((*(u32 *)(npc + 8) & 0x10000U) || *(s32 *)(npc + 0x1a0) != 0 || *(s32 *)(npc + 0x2f8) == 6 || *(s32 *)(npc + 0x2f8) == 7 || *(s32 *)(npc + 0x2f8) == 5 || *(s32 *)(npc + 0x2f8) == 0xf || (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x1c) == 6) || (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x1c) == 0x25)) {
                        if (*(s32 *)(npc + 0x44) == -1 || (*(u32 *)(npc + 8) & 0x800000U) || c) {
                            *(u32 *)(npc + 0x654) &= ~2U;
                        } else {
                            *(u32 *)(npc + 0x654) = (*(u32 *)(npc + 0x654) | 1U) & ~2U;
                            *(u32 *)(npc + 0x88) |= 1U;
                        }
                    } else {
                        f32 dm = func_801adda4(cam, *(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64));
                        f32 dn = func_801adda4(cam, *(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8));
                        s32 culled = 1;
                        if ((u32)(*(s32 *)(npc + 0x2f8) - 6) <= 1U) {
                            if (v.z >= 0.0f) goto npc_done;
                        } else {
                            if (v.z <= zNear || v.z >= 0.0f) goto npc_done;
                        }
                        if (v.x < -1.8f || v.x > 1.8f || v.y < -2.0f || v.y > 2.0f) goto npc_done;
                        if (*(u32 *)(npc + 0x10) & 0x800000U) goto npc_done;
                        if (flat == 1 && dm > dn) {
                            if (dm - dn >= 200.0f) goto npc_done;
                        }
                        culled = 0;
                      npc_done:
                        if (culled == 0) {
                            if (*(s32 *)(npc + 0x44) == -1 || (*(u32 *)(npc + 8) & 0x800000U) || c) {
                                *(u32 *)(npc + 0x654) &= ~2U;
                            } else {
                                *(u32 *)(npc + 0x654) = (*(u32 *)(npc + 0x654) | 1U) & ~2U;
                                *(u32 *)(npc + 0x88) |= 1U;
                            }
                        } else {
                            *(u32 *)(npc + 0x88) |= 2U;
                        }
                    }
                }
            }
        }
        for (p = *(u8 **)(npc + 0x714); p != NULL; p = *(u8 **)(p + 0x390)) {
            if (*(s32 *)((u8 *)lbl_805ae188 + 0x24) != 0) {
                dispEntry(5, 0xb, (void (*)(s32, void *))npcHitboxDisp, p, dispCalcZ(p + 8));
            }
            *(u32 *)(p + 0x98) &= ~3U;
            cam = (u8 *)camGetPtr(5);
            {
                f32 zNear = NPC_F58388(5);
                if (flat == 1 && *(s32 *)(npc + 0x2f8) == 7) continue;
                {
                    s32 g;
                    c = 0;
                    if (flat == 0 && (g = *(s32 *)(npc + 0x2ec)) == 1) {
                        s32 ok;
                        if (g == 0 && 0.0f != *(f32 *)(npc + 0x3c4)) ok = 0;
                        else if (g == 1 && 270.0f != *(f32 *)(npc + 0x3c4)) ok = 0;
                        else ok = (*(s32 *)(npc + 0x3cc) == 0);
                        if (ok && !(*(u32 *)(npc + 8) & 0x80000U) && *(s32 *)(npc + 0x2f8) != 3 && !(*(u32 *)(p + 0x98) & 0x80000000U)) c = 1;
                    }
                    PSMTXMultVec((f32 (*)[4])(cam + 0x54), (Vec3 *)(p + 8), &v);
                    NPC_PSMTX44((f32 (*)[4])(cam + 0x94), &v, &v);
                {
                    if ((*(u32 *)(npc + 8) & 0x10000U) || *(s32 *)(npc + 0x2f8) == 6 || *(s32 *)(npc + 0x2f8) == 7 || *(s32 *)(npc + 0x2f8) == 5 || *(s32 *)(npc + 0x2f8) == 0xf || (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x1c) == 6) || (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x1c) == 0x25)) {
                        if (*(s32 *)(p + 0x54) == -1 || (*(u32 *)(npc + 8) & 0x800000U) || c) {
                            *(u32 *)(npc + 0x654) &= ~2U;
                        } else {
                            *(u32 *)(npc + 0x654) = (*(u32 *)(npc + 0x654) | 1U) & ~2U;
                            *(u32 *)(p + 0x98) |= 1U;
                        }
                    } else {
                        f32 dm = func_801adda4(cam, *(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64));
                        f32 dn = func_801adda4(cam, *(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), *(f32 *)(p + 8), *(f32 *)(p + 0x10));
                        s32 culled = 1;
                        if ((u32)(*(s32 *)(npc + 0x2f8) - 6) <= 1U) {
                            if (v.z >= 0.0f) goto part_done;
                        } else {
                            if (v.z <= zNear || v.z >= 0.0f) goto part_done;
                        }
                        if (v.x < -1.8f || v.x > 1.8f || v.y < -2.0f || v.y > 2.0f) goto part_done;
                        if (*(u32 *)(npc + 0x10) & 0x800000U) goto part_done;
                        if (flat == 1 && dm < dn) {
                            if (dm - dn >= 200.0f) goto part_done;
                        }
                        culled = 0;
                      part_done:
                        if (culled == 0) {
                            if (*(s32 *)(p + 0x54) == -1 || (*(u32 *)(npc + 8) & 0x800000U) || c) {
                                *(u32 *)(npc + 0x654) &= ~2U;
                            } else {
                                *(u32 *)(npc + 0x654) = (*(u32 *)(npc + 0x654) | 1U) & ~2U;
                                *(u32 *)(p + 0x98) |= 1U;
                            }
                        } else {
                            *(u32 *)(p + 0x98) |= 2U;
                        }
                    }
                }
                }
            }
        }
        if (*(u32 *)(npc + 0x654) & 2U) {
            if (flat == 1) {
                f32 nz;
                Vec3 w;
                cam = (u8 *)camGetPtr(5);
                PSMTXMultVec((f32 (*)[4])(cam + 0x54), (Vec3 *)(npc + 0x2a0), &w);
                NPC_PSMTX44((f32 (*)[4])(cam + 0x94), &w, &w);
                nz = w.z;
                PSMTXMultVec((f32 (*)[4])(cam + 0x54), (Vec3 *)((u8 *)marioGetPtr() + 0x5c), &w);
                NPC_PSMTX44((f32 (*)[4])(cam + 0x94), &w, &w);
                if (nz < w.z) {
                    *(f32 *)(npc + 0x658) = 0.0f;
                } else {
                    *(f32 *)(npc + 0x658) -= dt;
                    if (*(f32 *)(npc + 0x658) < 0.0f) *(f32 *)(npc + 0x658) = 0.0f;
                }
            } else {
                *(f32 *)(npc + 0x658) = 0.0f;
            }
        } else {
            if (flat == 1) {
                f32 nz;
                Vec3 w;
                cam = (u8 *)camGetPtr(5);
                PSMTXMultVec((f32 (*)[4])(cam + 0x54), (Vec3 *)(npc + 0x2a0), &w);
                NPC_PSMTX44((f32 (*)[4])(cam + 0x94), &w, &w);
                nz = w.z;
                PSMTXMultVec((f32 (*)[4])(cam + 0x54), (Vec3 *)((u8 *)marioGetPtr() + 0x5c), &w);
                NPC_PSMTX44((f32 (*)[4])(cam + 0x94), &w, &w);
                if (nz < w.z) {
                    *(f32 *)(npc + 0x658) = 1.0f;
                } else {
                    *(f32 *)(npc + 0x658) += dt;
                    if (*(f32 *)(npc + 0x658) > 1.0f) *(f32 *)(npc + 0x658) = 1.0f;
                }
            } else {
                *(f32 *)(npc + 0x658) = 1.0f;
            }
        }
        *(s32 *)(npc + 0x654) = 2;
        if (*(u32 *)(npc + 0x88) & 2U) {
            if (*(f32 *)(npc + 0x658) > 0.0f) {
                *(u32 *)(npc + 0x88) = (*(u32 *)(npc + 0x88) | 1U) & ~2U;
                *(u32 *)(npc + 0x654) &= ~2U;
            }
        } else {
            *(u32 *)(npc + 0x654) &= ~2U;
        }
        if (*(u32 *)(npc + 0x88) & 1U) {
            *(u32 *)(npc + 0x654) = (*(u32 *)(npc + 0x654) | 1U) & ~2U;
        }
        for (p = *(u8 **)(npc + 0x714); p != NULL; p = *(u8 **)(p + 0x390)) {
            if (*(u32 *)(p + 0x98) & 2U) {
                if (*(f32 *)(npc + 0x658) > 0.0f) {
                    *(u32 *)(p + 0x98) = (*(u32 *)(p + 0x98) | 1U) & ~2U;
                    *(u32 *)(npc + 0x654) &= ~2U;
                }
            } else {
                *(u32 *)(npc + 0x654) &= ~2U;
            }
            if (*(u32 *)(p + 0x98) & 1U) {
                *(u32 *)(npc + 0x654) = (*(u32 *)(npc + 0x654) | 1U) & ~2U;
            }
        }
        if (*(u32 *)(npc + 8) & 0x10000U) {
            *(u32 *)(npc + 0x654) &= ~2U;
        }
        if ((!(*(u32 *)(npc + 0x88) & 2U) || *(f32 *)(npc + 0x658) > 0.0f) && *(f32 *)(npc + 0x444) > 0.0f && *(s32 *)(npc + 0x44) != -1 && !(*(u32 *)(npc + 0xc) & 0x40U)) {
            animPoseMain(*(s32 *)(npc + 0x44));
        }
        if (*(u32 *)(npc + 0x88) & 1U) {
            f32 z;
            s32 alpha;
            s32 drawn = 0;
            z = dispCalcZ(npc + 0x2a0);
            alpha = (s32)((f32)*(u8 *)(npc + 0xff) * *(f32 *)(npc + 0x658));
            if (*(s32 *)(npc + 0x44) != -1 && !(*(u32 *)(npc + 0x88) & 0x80U)) {
                if ((u8)alpha != 0xff) {
                    dispEntry(*(s32 *)(npc + 0x298), 0xa, (void (*)(s32, void *))npcDisp_xlu, npc, z);
                } else {
                    dispEntry(*(s32 *)(npc + 0x298), 4, (void (*)(s32, void *))npcDisp, npc, z);
                    dispEntry(*(s32 *)(npc + 0x298), 7, (void (*)(s32, void *))npcDisp, npc, z);
                    dispEntry(*(s32 *)(npc + 0x298), 0xa, (void (*)(s32, void *))npcDisp, npc, z);
                }
                dispEntry(*(s32 *)(npc + 0x298), 0xb, (void (*)(s32, void *))npcDisp_general, npc, z);
                drawn = 1;
            }
            if (*(s32 *)(npc + 0x44) != -1 && *(s32 *)(npc + 0x29c) != -1) {
                if ((u8)alpha != 0xff) {
                    dispEntry(1, 0xa, (void (*)(s32, void *))npcDisp_offscreen_xlu, npc, z);
                } else {
                    dispEntry(1, 4, (void (*)(s32, void *))npcDisp_offscreen, npc, z);
                    dispEntry(1, 7, (void (*)(s32, void *))npcDisp_offscreen, npc, z);
                    dispEntry(1, 0xa, (void (*)(s32, void *))npcDisp_offscreen, npc, z);
                }
                dispEntry(1, 0xb, (void (*)(s32, void *))npcDisp_general, npc, z);
                drawn = 1;
            }
            func_801ca448(npc, npc + 0x44, drawn);
            if (!(*(u32 *)(npc + 0xc) & 0x10000000U)) {
                u32 raw[3];
                Vec3 &sp = *(Vec3 *)raw;
                s32 id = *(s32 *)(npc + 0x49c);
                raw[0] = *(u32 *)(npc + 0x2a0); raw[1] = *(u32 *)(npc + 0x2a4); raw[2] = *(u32 *)(npc + 0x2a8);
                switch (id) {
                    case 0x13f: case 0x140: case 0x141: case 0x142: case 0x143:
                        if (sp.y > 140.0f) sp.y = 140.0f;
                        break;
                }
                switch (id) {
                    case 0xc2:
                    case 0xc4:
                    case 0xc6:
                        NPC_SHADOW(sp.x, 5.0f + sp.y, sp.z, 1.33f * (*(f32 *)(npc + 0x3a0) / 3.0f) * *(f32 *)(npc + 0x290));
                        break;
                    default:
                        NPC_SHADOW(sp.x, sp.y, sp.z, 1.33f * (*(f32 *)(npc + 0x3a0) / 3.0f) * *(f32 *)(npc + 0x290));
                        break;
                }
                NPC_F3763C(1.0f, 0.2f, 0.4f);
            }
        } else {
            func_801ca448(npc, npc + 0x44, 0);
        }
        for (p = *(u8 **)(npc + 0x714); p != NULL; p = *(u8 **)(p + 0x390)) {
            s32 alpha = (s32)((f32)*(u8 *)(p + 0x10f) * *(f32 *)(npc + 0x658));
            if ((!(*(u32 *)(p + 0x98) & 2U) || *(f32 *)(npc + 0x658) > 0.0f) && *(f32 *)(npc + 0x444) > 0.0f && *(s32 *)(p + 0x54) != -1 && !(*(u32 *)(npc + 0xc) & 0x40U)) {
                animPoseMain(*(s32 *)(p + 0x54));
            }
            if (*(u32 *)(p + 0x98) & 1U) {
                s32 d = 0;
                if (*(s32 *)(p + 0x54) != -1 && !(*(u32 *)(p + 0x98) & 0x80U)) {
                    if ((u8)alpha != 0xff) {
                        dispEntry(*(s32 *)(npc + 0x298), 0xa, (void (*)(s32, void *))npcPartDisp_xlu, p, dispCalcZ(p + 8));
                    } else {
                        dispEntry(*(s32 *)(npc + 0x298), 4, (void (*)(s32, void *))npcPartDisp, p, dispCalcZ(p + 8));
                        dispEntry(*(s32 *)(npc + 0x298), 7, (void (*)(s32, void *))npcPartDisp, p, dispCalcZ(p + 8));
                        dispEntry(*(s32 *)(npc + 0x298), 0xa, (void (*)(s32, void *))npcPartDisp, p, dispCalcZ(p + 8));
                    }
                    dispEntry(*(s32 *)(npc + 0x298), 0xb, (void (*)(s32, void *))npcPartDisp_general, p, dispCalcZ(p + 8));
                    d = 1;
                }
                if (*(u32 *)(p + 0x2c) & 0x40000000U) {
                    u32 raw[3];
                    Vec3 &sp = *(Vec3 *)raw;
                    s32 id = *(s32 *)(npc + 0x49c);
                    raw[0] = *(u32 *)(p + 8); raw[1] = *(u32 *)(p + 0xc); raw[2] = *(u32 *)(p + 0x10);
                    switch (id) {
                        case 0x13f: case 0x140: case 0x141: case 0x142: case 0x143:
                            if (sp.y > 140.0f) sp.y = 140.0f;
                            break;
                    }
                    NPC_SHADOW(sp.x, sp.y, sp.z, *(f32 *)(p + 0x2a0) * (1.5f * (1.33f * ((*(f32 *)(p + 0x3c) * *(f32 *)(p + 0xf4)) / 3.0f))));
                    NPC_F3763C(1.0f, 0.2f, 0.4f);
                }
                func_801ca448(npc, p + 0x54, d);
            } else {
                func_801ca448(npc, p + 0x54, 0);
                if ((*(u32 *)(p + 0x2c) & 0x80000000U) && !(*(u32 *)(p + 0x98) & 0x80U)) {
                    u32 raw[3];
                    Vec3 &sp = *(Vec3 *)raw;
                    s32 id = *(s32 *)(npc + 0x49c);
                    raw[0] = *(u32 *)(p + 8); raw[1] = *(u32 *)(p + 0xc); raw[2] = *(u32 *)(p + 0x10);
                    switch (id) {
                        case 0x13f: case 0x140: case 0x141: case 0x142: case 0x143:
                            if (sp.y > 140.0f) sp.y = 140.0f;
                            break;
                    }
                    NPC_SHADOW(sp.x, sp.y, sp.z, *(f32 *)(p + 0x2a0) * (1.5f * (1.33f * ((*(f32 *)(p + 0x3c) * *(f32 *)(p + 0xf4)) / 3.0f))));
                    NPC_F3763C(1.0f, 0.2f, 0.4f);
                }
            }
        }
    }
}

const char * func_801aef10(u8 *npc, s32 flag);
void func_801afefc(void);
void func_801b000c(void);
void func_801b0154(void);
u8 * npcNameToPtr(const char *name);
void npcGetDefense(u8 *def, s32 type, s32 *outDef, u32 *outAttr);
void func_801c0284(u8 *npc, s32 partId, s32 type, s32 *outDef, u32 *outAttr);
void * npcGetScript(u8 *npc, s32 type);
void npcUpdateSetupFile(u8 *file);
s32 func_801c360c(u8 *npc, s32 key);
void func_801c3720(const char *name, const char *offName);
f32 func_801c3968(u8 *npc, s32 partId);
f32 func_801c3a84(u8 *part);
void func_801c8b98(u8 *npc);
void func_801cc0cc(u8 *npc);
s32 func_801d10cc(s32 unused, u8 *npc);
s32 func_801d1424(s32 unused, u8 *npc);
s32 npcTryCatchCard(u8 *npc, u32 flags);

#pragma dont_inline on
const char * func_801aef10(u8 *npc, s32 flag) {
    const char **p = lbl_8042a940;
    if (*(s32 *)(npc + 0x44) == -1) {
        if (flag == 0) {
            return lbl_80339c04 + 0x12e;
        }
        return lbl_80339c04 + 0x144;
    }
    while (p[0] != NULL) {
        if (strcmp(p[0], (const char *)(npc + 0x48)) == 0) {
            if (flag == 0) {
                return p[1];
            }
            return p[2];
        }
        p += 3;
    }
    if (flag == 0) {
        return lbl_80339c04 + 0x12e;
    }
    return lbl_80339c04 + 0x144;
}
#pragma dont_inline off


#pragma dont_inline on
void func_801afefc(void) {
    s32 i;
    u8 *npc = (u8 *)lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1U) && !(*(u32 *)(npc + 8) & 0x40000000U) &&
            !(*(u32 *)(npc + 0xc) & 0x20U) && !(*(u32 *)(npc + 0x46c) & 0x00020000U)) {
            void (*cb)(u8 *);
            s32 *tbl = *(s32 **)(npc + 0x718);
            if (tbl == NULL) {
                cb = NULL;
            } else {
                s32 j;
                for (j = 0; j < 100; j++) {
                    if (tbl[0] <= 0) {
                        cb = NULL;
                        goto done_9;
                    }
                    if (tbl[0] == 9) {
                        cb = (void (*)(u8 *))tbl[1];
                        goto done_9;
                    }
                    tbl += 2;
                }
                __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
                cb = NULL;
            done_9:;
            }
            if (cb != NULL) {
                cb(npc);
            }
        }
    }
}
#pragma dont_inline off

void func_801b000c(void) {
    s32 i;
    u8 *npc = (u8 *)lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1U) && !(*(u32 *)(npc + 8) & 0x40000000U) &&
            !(*(u32 *)(npc + 0xc) & 0x20U) && !(*(u32 *)(npc + 0x46c) & 0x00020000U) &&
            spmarioGetSystemLevel() == 0) {
            if (*(f32 *)(npc + 0x624) > 0.0f) {
                *(f32 *)(npc + 0x624) -= *(f32 *)(npc + 0x444);
                if (*(f32 *)(npc + 0x624) <= 0.0f) {
                    *(f32 *)(npc + 0x624) = 0.0f;
                    if (*(s32 *)(npc + 0x620) == 0x2a) {
                        s32 sfx = spsndSFXOn_3D(lbl_80339c04 + 0x15a, (Vec3 *)(npc + 0x2a0));
                        if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                            spsndSFX_flagOn(sfx, 0x400);
                        }
                    }
                    *(s32 *)(npc + 0x620) = 0;
                    *(u64 *)(npc + 0x418) = *(u64 *)(npc + 0x430);
                    *(f32 *)(npc + 0x420) = *(f32 *)(npc + 0x444);
                    if (*(void **)(npc + 0x628) != NULL) {
                        effSoftDelete(*(void **)(npc + 0x628));
                        *(void **)(npc + 0x628) = NULL;
                    }
                }
            }
        }
    }
}

#pragma dont_inline on
void func_801b0154(void) {
    s32 i;
    u8 *npc = (u8 *)lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1U) && !(*(u32 *)(npc + 8) & 0x40000000U) &&
            !(*(u32 *)(npc + 0xc) & 0x20U) && !(*(u32 *)(npc + 0x46c) & 0x00020000U)) {
            void (*cb)(u8 *);
            s32 *tbl = *(s32 **)(npc + 0x718);
            if (tbl == NULL) {
                cb = NULL;
            } else {
                s32 j;
                for (j = 0; j < 100; j++) {
                    if (tbl[0] <= 0) {
                        cb = NULL;
                        goto done_10;
                    }
                    if (tbl[0] == 10) {
                        cb = (void (*)(u8 *))tbl[1];
                        goto done_10;
                    }
                    tbl += 2;
                }
                __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
                cb = NULL;
            done_10:;
            }
            if (cb != NULL) {
                cb(npc);
            }
        }
    }
}
#pragma dont_inline off

u8 * npcNameToPtr(const char *name) {
    NpcWork *wp;
    s32 num;
    u8 *npc;
    s32 i;
    i = 0;
    wp = lbl_805ae188;
    npc = (u8 *)wp->entries;
    num = wp->num;
    for (; i < num; i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1U) && strcmp((const char *)(npc + 0x24), name) == 0) {
            return npc;
        }
    }
    if (!(i < wp->num)) {
        __assert2(lbl_80339c04 + 0x30, 0x1c04, lbl_80339c04 + 0x1d6, lbl_80339c04 + 0x394, name);
    }
    return NULL;
}

#pragma dont_inline on
void npcGetDefense(u8 *def, s32 type, s32 *outDef, u32 *outAttr) {
    s32 endKey;
    *outDef = 0;
    *outAttr = 0;
    if (def == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2ec3, lbl_80339c04 + 0x39, lbl_80339c04 + 0x502);
        return;
    }
    endKey = 0;
    if (type >= 0x29) {
        endKey = 0x29;
    }
    while (def[0] != endKey) {
        if (def[0] == type) {
            break;
        }
        def += 4;
    }
    *outDef = (s8)def[1];
    *outAttr = *(u16 *)(def + 2);
}
#pragma dont_inline off

void func_801c0284(u8 *npc, s32 partId, s32 type, s32 *outDef, u32 *outAttr) {
    u8 *part;
    *outDef = 0;
    *outAttr = 0;
    part = *(u8 **)(npc + 0x714);
    if (part == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    part = (u8 *)npcGetPartById((NpcEntry *)npc, partId);
    if (part == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    {
        u8 *def = *(u8 **)(part + 0x4c);
        if (def == NULL) {
            __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24, partId);
            return;
        }
        npcGetDefense(def, type, outDef, outAttr);
    }
}

void * npcGetScript(u8 *npc, s32 type) {
    switch (type) {
        case 1: return *(void **)(npc + 0x360);
        case 2: return *(void **)(npc + 0x364);
        case 3: return *(void **)(npc + 0x370);
        case 4: return *(void **)(npc + 0x368);
        case 5: return *(void **)(npc + 0x36c);
        case -1: return *(void **)(npc + 0x378);
        case -2: return *(void **)(npc + 0x37c);
        case 16: return *(void **)(npc + 0x34c);
        case 11: return *(void **)(npc + 0x350);
        case 12: return *(void **)(npc + 0x354);
        case 13: return *(void **)(npc + 0x358);
        case 6:
        case 7: return *(void **)(npc + 0x374);
        default: return NULL;
    }
}

void npcUpdateSetupFile(u8 *file) {
    if (*(u16 *)file == 6) {
        return;
    }
    {
        while (*(u16 *)file < 6) {
            void (*funcs[7])(void *) = {
                (void (*)(void *))npcUpdateSetupFile0To1,
                (void (*)(void *))npcUpdateSetupFile1To2,
                (void (*)(void *))npcUpdateSetupFile2To3,
                (void (*)(void *))npcUpdateSetupFile3To4,
                (void (*)(void *))npcUpdateSetupFile4To5,
                (void (*)(void *))npcUpdateSetupFile5To6,
                NULL
            };
            funcs[*(u16 *)file](file);
        }
    }
}

s32 func_801c360c(u8 *npc, s32 key) {
    return npcSearchTbl(*(s32 **)(npc + 0x718), key);
}

static inline u8 *findNpcByName_801c3720(const char *name) {
    NpcWork *wp = lbl_805ae188;
    s32 num;
    u8 *npc = (u8 *)wp->entries;
    s32 i;
    num = wp->num;
    for (i = 0; i < num; i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1U) && strcmp((const char *)(npc + 0x24), name) == 0) {
            return npc;
        }
    }
    return NULL;
}

void func_801c3720(const char *name, const char *offName) {
    u8 *npc = findNpcByName_801c3720(name);
    s32 id = offscreenNameToId(offName);
    if (npc != NULL && *(s32 *)(npc + 0x29c) != -1) {
        if (*(s32 *)(npc + 0x29c) != id) {
            __assert2(lbl_80339c04 + 0x30, 0x3447, lbl_80339c04 + 0x559, lbl_80339c04 + 0x56f);
        }
        *(s32 *)(npc + 0x29c) = -1;
    }
}

static inline u8 *npcPartFind_inl(u8 *npc, s32 partId) {
    u8 *part = *(u8 **)(npc + 0x714);
    while (part != NULL) {
        if (*(u16 *)part == partId) {
            return part;
        }
        part = *(u8 **)(part + 0x390);
    }
    return NULL;
}
f32 func_801c3968(u8 *npc, s32 partId) {
    u8 *part = npcPartFind_inl(npc, partId);
    s32 t = npcSearchTbl(*(s32 **)(part + 0x50), 3);
    f32 res = *(f32 *)(part + 0x40);
    f32 v = (f32)t;
    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabsf(v) > 1.0) {
        res = v;
    }
    return res * *(f32 *)(part + 0xf8);
}

f32 func_801c3a84(u8 *part) {
    f32 v = (f32)npcSearchTbl(*(s32 **)(part + 0x50), 3);
    f32 res = *(f32 *)(part + 0x40);
    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabsf(v) > 1.0) {
        res = v;
    }
    return res * *(f32 *)(part + 0xf8);
}

void func_801c8b98(u8 *npc) {
    if (*(s32 *)(npc + 0x2f8) != 3) {
        *(f32 *)(npc + 0x3e8) = 0.0f;
    } else if (*(s32 *)(npc + 0x314) == 5) {
        *(f32 *)(npc + 0x3e8) = reviseAngle(*(f32 *)(npc + 0x3e8) + 2.0f * (2160.0f * *(f32 *)(npc + 0x444)));
    } else {
        *(f32 *)(npc + 0x3e8) = reviseAngle(*(f32 *)(npc + 0x3e8) + 2160.0f * *(f32 *)(npc + 0x444));
    }

    if (*(s32 *)(npc + 0x2f8) == 3 && *(s32 *)(npc + 0x314) == 5 && *(f32 *)(npc + 0x3b8) > 100.0f) {
        *(f32 *)(npc + 0x3ec) += *(f32 *)(npc + 0x444);
        if (*(f32 *)(npc + 0x3ec) >= 0.016f) {
            struct {
                u32 unk0[3];
                Vec3 pos;
                Vec3 dir;
                Vec3 hitPos;
                Vec3 hitNorm;
                f32 dist;
                void *userData;
            } hc;
            Vec3 pos;
            *(f32 *)(npc + 0x3ec) -= 0.016f;
            pos = *(Vec3 *)(npc + 0x2a0);
            Vec3 dir = { 0.0f, -1.0f, 0.0f };
            pos.y += 5.0f;
            hc.pos = pos;
            hc.dir = dir;
            hc.dist = 10.0f;
            hc.userData = npc;
            if (hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0)) != NULL && (*(u32 *)(gp + 0x14) & 1U)) {
                func_800bff18(0, *(f32 *)(npc + 0x2a0), hc.hitPos.y, *(f32 *)(npc + 0x2a8), 1.0f);
            }
        }
    }
    if (*(u32 *)(npc + 0x10) & 2U) {
        *(f32 *)(npc + 0x4d0) = 180.0f;
    } else {
        *(f32 *)(npc + 0x4d0) = 0.0f;
    }
}

void func_801cc0cc(u8 *npc) {
    if (!(*(u32 *)(npc + 0x35c) & 1U)) {
        return;
    }
    *(u32 *)(npc + 0x35c) &= ~1U;
    if (!(*(u32 *)(npc + 0x398) & 0x40U)) {
        return;
    }
    *(u32 *)(npc + 0x398) &= ~0x40U;
    __assert2(lbl_80339c04 + 0x30, 0x44c5, lbl_80339c04 + 0x39, lbl_80339c04 + 0x5fd);
}

static inline u8 *_inline_findPart_c0284(u8 *part, s32 partId) {
    while (part != NULL) {
        if (*(u16 *)part == partId) {
            return part;
        }
        part = *(u8 **)(part + 0x390);
    }
    return NULL;
}

static inline void _inline_801c0284(u8 *npc, s32 partId, s32 type, s32 *outDef, u32 *outAttr) {
    u8 *part;
    *outDef = 0;
    *outAttr = 0;
    part = *(u8 **)(npc + 0x714);
    if (part == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    part = _inline_findPart_c0284(part, partId);
    if (part == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    if (*(u8 **)(part + 0x4c) == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24, partId);
        return;
    }
    npcGetDefense(*(u8 **)(part + 0x4c), type, outDef, outAttr);
}

s32 func_801d10cc(s32 unused, u8 *npc) {
    u8 *part;
    s32 res = 0;
    (void)unused;
    if (*(f32 *)(npc + 0x668) <= 0.0f) {
        return 0;
    }
    if (*(s32 *)(npc + 0x2f8) != 1) {
        return 0;
    }
    for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
        if (!(*(u32 *)(part + 0x2c) & 1U) && (*(u32 *)(part + 0x34) & 0x10000000U) && *(s32 *)(part + 4) > -1) {
            s32 def;
            u32 attr;
            _inline_801c0284(npc, *(u16 *)part, 0x1c, &def, &attr);
            if (!(attr & 4U)) {
                res = *(u16 *)part;
            }
        }
    }
    return res;
}

s32 func_801d1424(s32 unused, u8 *npc) {
    u8 *part;
    s32 res = 0;
    (void)unused;
    if (*(s32 *)(npc + 0x2f8) != 1) {
        return 0;
    }
    for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
        if (!(*(u32 *)(part + 0x2c) & 1U) && !(*(u32 *)(part + 0x30) & 0x10000U) &&
            (*(u32 *)(part + 0x34) & 0x10000000U) && *(s32 *)(part + 4) > -1) {
            s32 def;
            u32 attr;
            _inline_801c0284(npc, *(u16 *)part, 0x1e, &def, &attr);
            if (!(attr & 4U)) {
                res = *(u16 *)part;
            }
        }
    }
    return res;
}

s32 npcTryCatchCard(u8 *npc, u32 flags) {
    u8 *part = (u8 *)func_801c2480((NpcEntry *)npc, *(s32 *)((u8 *)lbl_805ae188 + 0xc));
    s32 def;
    u32 attr;
    if (part == NULL) {
        return 0;
    }
    _inline_801c0284(npc, *(u16 *)part, 0x30, &def, &attr);
    if (attr & 5U) {
        return 0;
    }
    def += (pouchGetLevel() - *(s32 *)(npc + 0x61c)) * 5;
    if (flags & 0x20000U) {
        def += 50;
    }
    if (irand(99) < def) {
        return 1;
    }
    return 0;
}


extern s32 func_801c3050(s32, void *, void *);
extern f32 func_801318bc(void);
extern s32 marioCalcDamageToEnemy(s32, s32);
extern void * animPoseGetAnimPosePtr(s32);
extern void animPoseSetDispCallback(s32, void *, void *);
extern void animPoseSetLocalTime(s32, f32);
extern void animPoseMain(s32);
extern s32 animPoseSetAnim(s32, const char *, s32);
extern void spsndSetSfxPlayerPos(s32, void *);
extern s32 camCheck3d(s32);
extern double sin(double);
extern double cos(double);
extern f32 dispCalcZ(void *);

static inline s32 _npcPlaySfx3d(u8 *npc, const char *name, void *pos) {
    s32 sfxId = spsndSFXOn_3D(name, (Vec3 *)pos);
    if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
        spsndSFX_flagOn(sfxId, 0x400);
    }
    return sfxId;
}

static Vec3 _npcPartGetHitPos(u8 *part) {
    u32 fl = *(u32 *)(part + 0x2c);
    u8 *anim = part + 0x54;
    Vec3 res = *(Vec3 *)(part + 8);
    u8 *owner = *(u8 **)(part + 0x388);
    s32 dir = (fl & 0x00200000U) ? *(s32 *)(owner + 0x508) : *(s32 *)(part + 0x48);
    if (fl & 0x01000000U) {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
    } else {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
    }
    res.x = *(f32 *)(anim + 0x138);
    res.y = *(f32 *)(anim + 0x13c);
    res.z = *(f32 *)(anim + 0x140);
    return res;
}

s32 func_801bb6fc(u8 *mp, u8 *hitObj, u8 *npc, s32 u1, s32 u2, u32 *outFlag, u32 *out2);
void func_801c8760(u8 *npc);
void func_801ca448(u8 *npc, u8 *wk, s32 createNew);
void func_801ca768(u8 *npc, u8 *wk, void *pos);
void func_801cc644(void *npcVoid, void *partVoid, void *hitPosVoid);

s32 func_801bb6fc(u8 *mp, u8 *hitObj, u8 *npc, s32 u1, s32 u2, u32 *outFlag, u32 *out2) {
    s32 bestId;
    s32 bestPri;
    u8 *part;
    s32 bestValid;
    (void)u1;
    (void)u2;

    *outFlag = 0;
    *out2 = 0;

    switch (*(s32 *)(npc + 0x2f8)) {
        case 1:
        case 3:
            break;
        case 2:
            if (*(s32 *)(npc + 0x4f0) <= 0) {
                return 0;
            }
            break;
        default:
            return 0;
    }

    bestId = 0;
    bestPri = -1;
    for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
        s32 valid;
        if (*(u32 *)(part + 0x2c) & 1U) {
            continue;
        }
        if (hitObj == NULL) {
            if ((*(u32 *)(part + 0x34) & (0x10000000U << *(s32 *)(mp + 0x18))) == 0) {
                continue;
            }
        } else {
            if (func_801c3050(*(s32 *)(mp + 0x18), hitObj, part) == 0) {
                continue;
            }
        }
        valid = 1;
        if (hitObj == NULL) {
            Vec3 p = _npcPartGetHitPos(part);
            if (*(f32 *)(mp + 0x60) + func_801318bc() >= p.y) {
                valid = 0;
            }
        } else {
            Vec3 p = _npcPartGetHitPos(part);
            if (20.0f + *(f32 *)(hitObj + 0x18) >= p.y) {
                valid = 0;
            }
        }
        if (*(f32 *)(mp + 0x48) > 0.0f && (*(u32 *)(part + 0x30) & 0x100U) != 0) {
            if ((*(u32 *)mp & 0x40000000U) == 0) {
                continue;
            }
        }
        if (*(s32 *)(part + 4) > bestPri) {
            bestId = *(u16 *)part;
            bestPri = *(s32 *)(part + 4);
            bestValid = valid;
        }
    }

    if (bestId == 0) {
        return 0;
    }

    part = *(u8 **)(npc + 0x714);
    while (part != NULL) {
        if (*(u16 *)part == bestId) {
            goto found_801bb6fc;
        }
        part = *(u8 **)(part + 0x390);
    }
    part = NULL;
found_801bb6fc:

    if ((*(u32 *)(part + 0x30) & 0x1000U) == 0) {
        return 0;
    }

    marioCalcDamageToEnemy(3, *(s32 *)(npc + 0x4a0));
    *outFlag |= 0x02000000U;
    return bestValid ? bestId : 0;
}

void func_801c8760(u8 *npc) {
    u8 *wk = npc + 0x4d4;
    if ((u32)(*(s32 *)(npc + 0x2f8) - 6) <= 1U) {
        memset(wk, 0, 0x18);
    }

    if (*(f32 *)(wk + 4) > 0.0f) {
        if (*(s32 *)wk != 0) {
            *(f32 *)(wk + 0xc) = 0.0f;
            if (*(f32 *)(wk + 0x10) <= 0.0f) {
                s32 is3d;
                *(f32 *)(wk + 0xc) = 0.0f;
                *(f32 *)(wk + 0x10) = 60.0f;
                marioGetPtr();
                if (*(u32 *)(npc + 8) & 0x00080000U) {
                    if (marioCheck3d()) {
                        is3d = 1;
                    } else {
                        is3d = 0;
                    }
                } else {
                    is3d = (*(s32 *)(npc + 0x2ec) != 0);
                }
                func_801c65e8(0, func_801c2480((NpcEntry *)npc, is3d), 0x2c, 0, 0x10, 0);
            }
        } else {
            s32 is3d;
            *(s32 *)wk = 1;
            *(f32 *)(wk + 0x10) = 60.0f;
            *(f32 *)(wk + 8) = 0.0f;
            *(f32 *)(wk + 0xc) = 0.0f;
            marioGetPtr();
            if (*(u32 *)(npc + 8) & 0x00080000U) {
                if (marioCheck3d()) {
                    is3d = 1;
                } else {
                    is3d = 0;
                }
            } else {
                is3d = (*(s32 *)(npc + 0x2ec) != 0);
            }
            func_801c65e8(0, func_801c2480((NpcEntry *)npc, is3d), 0x2c, 0, 0x10, 0);
        }
    }

    if (*(s32 *)wk == 0) {
        *(f32 *)(wk + 0x14) = 0.0f;
        return;
    }

    *(f32 *)(wk + 8) += *(f32 *)(npc + 0x444);
    *(f32 *)(wk + 0xc) += *(f32 *)(npc + 0x444);
    if (*(f32 *)(wk + 4) > 0.0f) {
        *(f32 *)(wk + 0x10) = 1080.0f;
    } else if (*(f32 *)(wk + 0x10) > 180.0f) {
        *(f32 *)(wk + 0x10) -= 8.0f;
        if (*(f32 *)(wk + 0x10) < 180.0f) {
            *(f32 *)(wk + 0x10) = 180.0f;
        }
    }

    {
        f32 step = *(f32 *)(wk + 0x10) * *(f32 *)(npc + 0x444);
        if (*(f32 *)(wk + 0xc) >= 2.2f) {
            *(f32 *)(wk + 0x14) = reviseAngle(*(f32 *)(wk + 0x14) + step);
            switch (*(s32 *)(npc + 0x49c)) {
                case 0x13f:
                case 0x140:
                case 0x141:
                case 0x142: {
                    f64 a = __fabs(compAngle(0.0f, *(f32 *)(wk + 0x14)));
                    f32 d = (f32)a;
                    if (d < step || d < 1.0f) {
                        *(f32 *)(wk + 0x14) = 0.0f;
                        *(f32 *)(wk + 0x10) = 0.0f;
                    }
                    break;
                }
                default: {
                    f64 a = __fabs(compAngle(180.0f, *(f32 *)(wk + 0x14)));
                    f32 d = (f32)a;
                    if (d < step || d < 1.0f) {
                        *(f32 *)(wk + 0x14) = 0.0f;
                        *(f32 *)(wk + 0x10) = 0.0f;
                        *(s32 *)(npc + 0x508) = *(s32 *)(npc + 0x508) - *(s32 *)(npc + 0x508) * 2;
                        *(s32 *)(npc + 0x108) = *(s32 *)(npc + 0x508);
                        if (*(s32 *)(npc + 0x508) > 0) {
                            *(f32 *)(npc + 0x104) = 180.0f;
                        } else {
                            *(f32 *)(npc + 0x104) = 0.0f;
                        }
                    }
                    break;
                }
            }
        } else if (*(f32 *)(wk + 0x10) * (2.2f - *(f32 *)(wk + 0xc)) >= 180.0f) {
            *(f32 *)(wk + 0x14) = reviseAngle(*(f32 *)(wk + 0x14) + step);
        } else {
            *(f32 *)(wk + 0x14) = reviseAngle(*(f32 *)(wk + 0x14) + step);
            switch (*(s32 *)(npc + 0x49c)) {
                case 0x13f:
                case 0x140:
                case 0x141:
                case 0x142: {
                    f64 a = __fabs(compAngle(0.0f, *(f32 *)(wk + 0x14)));
                    f32 d = (f32)a;
                    if (d < step || d < 1.0f) {
                        *(f32 *)(wk + 0x14) = 0.0f;
                        *(f32 *)(wk + 0x10) = 0.0f;
                    }
                    break;
                }
                default: {
                    f64 a = __fabs(compAngle(180.0f, *(f32 *)(wk + 0x14)));
                    f32 d = (f32)a;
                    if (d < step || d < 1.0f) {
                        *(f32 *)(wk + 0x14) = 0.0f;
                        *(f32 *)(wk + 0x10) = 0.0f;
                        *(s32 *)(npc + 0x508) = *(s32 *)(npc + 0x508) - *(s32 *)(npc + 0x508) * 2;
                        *(s32 *)(npc + 0x108) = *(s32 *)(npc + 0x508);
                        if (*(s32 *)(npc + 0x508) > 0) {
                            *(f32 *)(npc + 0x104) = 180.0f;
                        } else {
                            *(f32 *)(npc + 0x104) = 0.0f;
                        }
                    }
                    break;
                }
            }
        }
    }

    if (*(f32 *)(wk + 4) > 0.0f) {
        *(f32 *)(wk + 4) -= *(f32 *)(npc + 0x444);
        if (*(f32 *)(wk + 4) < 0.0f) {
            *(f32 *)(wk + 4) = 0.0f;
        }
    }
}

void func_801ca448(u8 *npc, u8 *wk, s32 createNew) {
    s32 anyActive = 0;
    s32 i;
    u8 *slot;

    if (*(s32 *)(wk + 0x15c) == 0) {
        return;
    }

    *(f32 *)(wk + 0x160) += *(f32 *)(npc + 0x444);
    if (*(f32 *)(wk + 0x160) >= *(f32 *)(wk + 0x164)) {
        *(f32 *)(wk + 0x160) -= *(f32 *)(wk + 0x164);
        slot = wk + 0x16c;
        for (i = 0; i < 3; i++, slot += 0x48) {
            if ((*(u16 *)slot & 3U) == 0) {
                break;
            }
        }
        if (i >= 3) {
            *(f32 *)(wk + 0x160) = *(f32 *)(wk + 0x164);
        } else if (createNew != 0) {
            u8 *ap = (u8 *)animPoseGetAnimPosePtr(*(s32 *)wk);
            *(u16 *)slot |= 1;
            *(f32 *)(slot + 4) = 0.0f;
            *(f32 *)(slot + 8) = *(f32 *)(wk + 0x168);
            slot[0x10] = wk[0xb8];
            slot[0x11] = wk[0xb9];
            slot[0x12] = wk[0xba];
            slot[0x13] = wk[0xbb];
            PSMTXCopy(*(Mtx34 *)(wk + 0xd4), *(Mtx34 *)(slot + 0x14));
            *(s32 *)(slot + 0xc) = animPoseEntry((const char *)(wk + 4), 0);
            animPoseSetDispCallback(*(s32 *)(slot + 0xc), *(void **)(ap + 0x16c), *(void **)(ap + 0x170));
            animPoseSetAnim(*(s32 *)(slot + 0xc), *(const char **)(ap + 0x14), 1);
            animPoseSetLocalTime(*(s32 *)(slot + 0xc), *(f32 *)(ap + 0x20));
            *(s32 *)(ap + 0x44) = -1;
            animPoseMain(*(s32 *)(slot + 0xc));
            *(u32 *)(slot + 0x44) = *(u32 *)(wk + 0x244);
            if (*(void **)(wk + 0x248) != NULL) {
                ((void (*)(void *, void *))(*(void **)(wk + 0x248)))(wk, slot);
            }
        } else {
            *(f32 *)(wk + 0x160) = *(f32 *)(wk + 0x164);
        }
    }

    slot = wk + 0x16c;
    for (i = 0; i < 3; i++, slot += 0x48) {
        if (*(u16 *)slot & 1U) {
            *(f32 *)(slot + 4) += *(f32 *)(npc + 0x444);
            if (*(f32 *)(slot + 4) >= *(f32 *)(slot + 8)) {
                *(u16 *)slot &= ~1U;
                animPoseRelease(*(s32 *)(slot + 0xc));
            } else {
                Vec3 pos;
                f32 rad;
                pos.x = *(f32 *)(slot + 0x20);
                pos.y = *(f32 *)(slot + 0x30);
                pos.z = *(f32 *)(slot + 0x40);
                rad = 0.0174532925f * -*(f32 *)((u8 *)camGetPtr(*(s32 *)(npc + 0x298)) + 0x180);
                pos.x -= 1000.0f * (*(f32 *)(slot + 4) * (f32)sin(rad));
                pos.z -= 1000.0f * (*(f32 *)(slot + 4) * (f32)cos(rad));
                dispEntry(*(s32 *)(npc + 0x298), 0xa, (void (*)(s32, void *))func_801b5118, slot, dispCalcZ(&pos));
                anyActive = 1;
            }
        }
    }

    if (!anyActive) {
        for (i = 0; i < 3; i++) {
            if ((*(u16 *)(wk + 0x16c + i * 0x48) & 2U) == 0) {
                break;
            }
        }
        if (i >= 3) {
            *(s32 *)(wk + 0x15c) = 0;
        }
    }
}

void func_801ca768(u8 *npc, u8 *wk, void *pos) {
    u8 mode = wk[0x20];
    if (mode == 0) {
        return;
    }
    *(f32 *)(wk + 0x44) += *(f32 *)(npc + 0x444);
    switch (mode) {
        case 1:
        case 2:
            switch (wk[0x21]) {
                case 0:
                    if (*(f32 *)(wk + 0x44) >= *(f32 *)(wk + 0x30)) {
                        *(f32 *)(wk + 0x44) -= *(f32 *)(wk + 0x30);
                        *(s32 *)(wk + 0x24) = _npcPlaySfx3d(npc, *(const char **)(wk + 0x28), pos);
                        wk[0x21] = 1;
                    }
                    break;
                case 1:
                    if (*(f32 *)(wk + 0x44) >= *(f32 *)(wk + 0x38)) {
                        *(f32 *)(wk + 0x44) -= *(f32 *)(wk + 0x38);
                        if (mode == 1) {
                            *(s32 *)(wk + 0x24) = _npcPlaySfx3d(npc, *(const char **)(wk + 0x28), pos);
                        } else {
                            *(s32 *)(wk + 0x24) = _npcPlaySfx3d(npc, *(const char **)(wk + 0x2c), pos);
                        }
                        wk[0x21] = 2;
                    }
                    break;
                case 2:
                    if (*(f32 *)(wk + 0x44) >= *(f32 *)(wk + 0x34)) {
                        *(f32 *)(wk + 0x44) -= *(f32 *)(wk + 0x34);
                        *(s32 *)(wk + 0x24) = _npcPlaySfx3d(npc, *(const char **)(wk + 0x28), pos);
                        wk[0x21] = 1;
                    }
                    break;
            }
            break;
        case 3:
            if (wk[0x21] == 0) {
                if (*(f32 *)(wk + 0x44) >= *(f32 *)(wk + 0x30)) {
                    wk[0x21] = 3;
                    *(s32 *)(wk + 0x24) = _npcPlaySfx3d(npc, *(const char **)(wk + 0x28), pos);
                }
            } else {
                if (*(u32 *)(npc + 0x46c) & 0x80000000U) {
                    if (*(u32 *)(wk + 0x24) != 0xFFFFFFFFU) {
                        spsndSFXOff(*(s32 *)(wk + 0x24));
                        *(s32 *)(wk + 0x24) = -1;
                    }
                } else {
                    if (*(u32 *)(wk + 0x24) == 0xFFFFFFFFU) {
                        *(s32 *)(wk + 0x24) = _npcPlaySfx3d(npc, *(const char **)(wk + 0x28), pos);
                    }
                }
                spsndSetSfxPlayerPos(*(s32 *)(wk + 0x24), pos);
            }
            break;
        case 4:
            if (wk[0x21] == 0) {
                wk[0x21] = 3;
                *(s32 *)(wk + 0x24) = _npcPlaySfx3d(npc, *(const char **)(wk + 0x3c), pos);
            }
            break;
    }
}

void func_801cc644(void *npcVoid, void *partVoid, void *hitPosVoid) {
    u8 *npc = (u8 *)npcVoid;
    Vec3 *hitPos = (Vec3 *)hitPosVoid;
    u8 *part = (u8 *)partVoid;
    u8 *mp = (u8 *)marioGetPtr();

    if (hitPos != NULL) {
        Vec3 res;
        _npcPartGetPosOut(part, &res);
        func_800c9f60(0, 0, 0,
            (res.x + *(f32 *)(mp + 0x5c)) / 2.0f,
            (res.y + *(f32 *)(mp + 0x60)) / 2.0f,
            (res.z + *(f32 *)(mp + 0x64)) / 2.0f);
        *(f32 *)(npc + 0x668) = 0.3f;
        PSVECSubtract(hitPos, (Vec3 *)(mp + 0x5c), (Vec3 *)(npc + 0x65c));
        *(f32 *)(npc + 0x660) = 0.0f;
        if (PSVecMag((Vec3 *)(npc + 0x65c)) <= 0.0f) {
            PSVECSubtract((Vec3 *)(npc + 0x2bc), (Vec3 *)(npc + 0x2a0), (Vec3 *)(npc + 0x65c));
            if (PSVecMag((Vec3 *)(npc + 0x65c)) <= 0.0f) {
                Vec3 defV = {1.0f, 0.0f, 0.0f};
                *(Vec3 *)(npc + 0x65c) = defV;
            }
        }
        if (camCheck3d(*(s32 *)(mp + 0x120)) == 0) {
            *(f32 *)(npc + 0x664) = 0.0f;
            if (PSVecMag((Vec3 *)(npc + 0x65c)) <= 0.0f) {
                Vec3 defV = {1.0f, 0.0f, 0.0f};
                *(Vec3 *)(npc + 0x65c) = defV;
            }
        }
        PSVECNormalize((Vec3 *)(npc + 0x65c), (Vec3 *)(npc + 0x65c));
    } else {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        *(Vec3 *)(npc + 0x65c) = zero;
    }

    func_801c65e8(0, (NpcPart *)part, 0x1c, 0, 0, 0);
    if ((s32)mp[0x38] == 1 && hitPos != NULL) {
        func_801496cc(hitPos);
        *(s32 *)(mp + 0x1344) += 1;
    }
}

#ifdef __cplusplus
}
#endif



void func_801be9c4(u8 *npc, u8 *mp);

extern "C" double sqrt(double);

s32 func_801b20dc(NpcEntry *npcIn) {
    u8 *npc = (u8 *)npcIn;
    u8 *mp;
    u8 *found;
    f32 gravAngle;
    f32 maxDist;
    f32 dx, dy, dz;
    f32 dist;

    if (*(s32 *)(npc + 0x378) == 0) {
        return 0;
    }
    mp = (u8 *)marioGetPtr();
    if (mp == NULL) {
        return 0;
    }
    if (!(*(u32 *)mp & 1U)) {
        return 0;
    }
    if (!(*(u32 *)(npc + 0xc) & 0x2000U) && func_8012b498() != 0) {
        return 0;
    }
    if (!(*(u32 *)(npc + 8) & 0x200U) && *(f32 *)(mp + 0x48)) {
        return 0;
    }
    if (*(u32 *)(npc + 0x46c) & 0x40000U) {
        return 0;
    }
    if (*(u32 *)mp & 0x02000000U) {
        return 0;
    }
    if (func_80176a10() != 0) {
        return 0;
    }

    switch (marioGetGravity()) {
        case 2: gravAngle = 270.0f; break;
        case 3: gravAngle = 90.0f; break;
        case 1: gravAngle = 180.0f; break;
        default: gravAngle = 0.0f; break;
    }
    if (*(f32 *)(npc + 0x618) != gravAngle) {
        return 0;
    }
    if (*(s32 *)(npc + 0x2f8) != 1) {
        return 0;
    }
    if (*(s32 *)(npc + 0x38c) == 0 || *(s32 *)(npc + 0x38c) == 2) {
        found = NULL;
        maxDist = 1000.0f;
        if (*(void **)(mp + 0x3b0) != NULL && *(u8 **)((u8 *)(*(void **)(mp + 0x3b0)) + 0x388) == npc) {
            if (!(*(u32 *)(npc + 8) & 0x400U)) {
                goto done;
            }
        }
        if (!(*(u32 *)(npc + 8) & 0x100U)) {
            if (*(s32 *)(npc + 0x2ec) == 0) {
                if (marioCheck3d() != 0) {
                    goto done;
                }
            } else {
                if (marioCheck3d() == 0) {
                    goto done;
                }
            }
        }

        dx = (f32)__fabs(*(f32 *)(mp + 0x5c) - *(f32 *)(npc + 0x2a0));
        dy = (f32)__fabs(*(f32 *)(mp + 0x60) - *(f32 *)(npc + 0x2a4));
        dz = (f32)__fabs(*(f32 *)(mp + 0x64) - *(f32 *)(npc + 0x2a8));

        if (*(f32 *)(npc + 0x618) != 0.0f) {
            Mtx34 mtx;
            Vec3 range;
            PSMTXRotRad(mtx, 'z', 0.017453292f * *(f32 *)(npc + 0x618));
            PSMTXMultVecSR(mtx, (Vec3 *)(npc + 0x550), &range);
            range.x = __fabsf(range.x);
            range.y = __fabsf(range.y);
            range.z = __fabsf(range.z);
            if (dx > range.x || dy > range.y) {
                goto done;
            }
            if (marioCheck3d() == 0) {
                dist = (f32)sqrt(dx * dx + dy * dy);
            } else {
                if (dz > range.z) {
                    goto done;
                }
                dist = (f32)sqrt(dz * dz + (dx * dx + dy * dy));
            }
        } else {
            if (dx > *(f32 *)(npc + 0x550) || dy > *(f32 *)(npc + 0x554)) {
                goto done;
            }
            if (marioCheck3d() == 0) {
                dist = (f32)sqrt(dx * dx + dy * dy);
            } else {
                if (dz > *(f32 *)(npc + 0x558)) {
                    goto done;
                }
                dist = (f32)sqrt(dz * dz + (dx * dx + dy * dy));
            }
        }

        if (dist < maxDist) {
            found = mp;
        }
    done:
        if (found != NULL) {
            return 1;
        }
    }
    return 0;
}

void func_801be9c4(u8 *npc, u8 *mp) {
    f32 marioW = func_801317a0();
    f32 marioH = func_801318bc();
    s32 is3d;

    *(s32 *)(npc + 0x590) = 0;
    if (*(f32 *)(npc + 0x2a4) > *(f32 *)(mp + 0x60) + func_801318bc()) {
        return;
    }
    if (*(f32 *)(mp + 0x60) > *(f32 *)(npc + 0x2a4) + *(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8)) {
        return;
    }

    if (*(u32 *)(npc + 8) & 0x80000U) {
        is3d = marioCheck3d() ? 1 : 0;
    } else {
        is3d = (*(s32 *)(npc + 0x2ec) != 0);
    }

    if (!is3d) {
        u8 *cam5 = (u8 *)camGetPtr(5);
        if (*(s32 *)(cam5 + 0x158) != 1) {
            return;
        }
        if (__fabsf(compAngle(0.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0f ||
            __fabsf(compAngle(180.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0f) {
            f32 dx = *(f32 *)(npc + 0x2a0) - *(f32 *)(mp + 0x5c);
            f32 halfDx = dx * 0.5f;
            f32 absDx = __fabsf(dx);
            f32 npcW = *(f32 *)(npc + 0x3a0) * *(f32 *)(npc + 0xe4);
            (void)halfDx;
            if (absDx <= (5.0f + (func_801317a0() + npcW)) * 0.5f) {
                f32 npcD = *(f32 *)(npc + 0x3a4) * *(f32 *)(npc + 0xec);
                *(s32 *)(npc + 0x590) = 1;
                if (__fabsf(*(f32 *)(mp + 0x64) - *(f32 *)(npc + 0x2a8)) < 0.5 * func_801317a0() + 0.5 * npcD) {
                    f32 push;
                    if (__fabsf(compAngle(0.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0f) {
                        f32 d2 = *(f32 *)(npc + 0x3a4) * *(f32 *)(npc + 0xec);
                        push = (f32)((*(f32 *)(npc + 0x2a8) + (0.5 * func_801317a0() + 0.5 * d2)) - *(f32 *)(mp + 0x64));
                    } else {
                        f32 d2 = *(f32 *)(npc + 0x3a4) * *(f32 *)(npc + 0xec);
                        push = (f32)((*(f32 *)(npc + 0x2a8) - (0.5 * func_801317a0() + 0.5 * d2)) - *(f32 *)(mp + 0x64));
                    }
                    *(f32 *)(mp + 0x13c) += push;
                }
            }
        } else {
            f32 dz = *(f32 *)(npc + 0x2a8) - *(f32 *)(mp + 0x64);
            f32 halfDz = dz * 0.5f;
            f32 absDz = __fabsf(dz);
            f32 npcW = *(f32 *)(npc + 0x3a0) * *(f32 *)(npc + 0xe4);
            (void)halfDz;
            if (absDz <= (5.0f + (func_801317a0() + npcW)) * 0.5f) {
                f32 npcD = *(f32 *)(npc + 0x3a4) * *(f32 *)(npc + 0xec);
                *(s32 *)(npc + 0x590) = 1;
                if (__fabsf(*(f32 *)(mp + 0x5c) - *(f32 *)(npc + 0x2a0)) < 0.5 * func_801317a0() + 0.5 * npcD) {
                    f32 push;
                    if (__fabsf(compAngle(270.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0f) {
                        f32 d2 = *(f32 *)(npc + 0x3a4) * *(f32 *)(npc + 0xec);
                        push = (f32)((*(f32 *)(npc + 0x2a0) + (0.5 * func_801317a0() + 0.5 * d2)) - *(f32 *)(mp + 0x5c));
                    } else {
                        f32 d2 = *(f32 *)(npc + 0x3a4) * *(f32 *)(npc + 0xec);
                        push = (f32)((*(f32 *)(npc + 0x2a0) - (0.5 * func_801317a0() + 0.5 * d2)) - *(f32 *)(mp + 0x5c));
                    }
                    *(f32 *)(mp + 0x134) += push;
                }
            }
        }
    } else {
        Vec3 mPos;
        f32 rad, dist, ang, pushX, pushZ, len, limit;
        mPos.x = *(f32 *)(mp + 0x5c);
        mPos.z = *(f32 *)(mp + 0x64);
        mPos.y = *(f32 *)(npc + 0x2a4);
        dist = PSVECDistance(&mPos, (Vec3 *)(npc + 0x2a0));
        rad = (5.0f + (marioW + *(f32 *)(npc + 0x3a0))) * 0.5f;
        if (dist <= rad) {
            *(f32 *)(npc + 0x2a0) = *(f32 *)(npc + 0x2bc);
            *(f32 *)(npc + 0x2a8) = *(f32 *)(npc + 0x2c4);
            dist = PSVECDistance(&mPos, (Vec3 *)(npc + 0x2a0));
            if (dist <= rad) {
                ang = angleABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8));
                if (__fabsf(compAngle(ang, *(f32 *)(mp + 0x178))) < 40.0f) {
                    pushX = (rad - dist) * -(f32)sin(0.017453292f * *(f32 *)(mp + 0x178));
                    pushZ = (rad - dist) * (f32)cos(0.017453292f * *(f32 *)(mp + 0x178));
                } else {
                    pushX = (*(f32 *)(npc + 0x2a0) - rad * (f32)sin(0.017453292f * ang)) - *(f32 *)(mp + 0x5c);
                    pushZ = (*(f32 *)(npc + 0x2a8) + rad * (f32)cos(0.017453292f * ang)) - *(f32 *)(mp + 0x64);
                }
                len = (f32)sqrt(pushX * pushX + pushZ * pushZ);
                limit = (*(f32 *)(mp + 0x1a4) > 4.0f) ? 3.0f : 1.5f;
                if (len > limit) {
                    f32 sc = 2.0f / len;
                    pushX *= sc;
                    pushZ *= sc;
                }
                *(f32 *)(mp + 0x134) += pushX;
                *(f32 *)(mp + 0x13c) += pushZ;
                *(s32 *)(npc + 0x58c) = 1;
                *(s32 *)(npc + 0x590) = 1;
            }
        }
    }
}

#ifdef __cplusplus
extern "C" {
#endif
extern const char lbl_80339c04[];
extern void *memcpy(void *, const void *, u32);
extern s32 pouchCheckPixlSelected(s32);
extern const char *getSpmarioDVDRoot(void);
extern s32 fileAsyncf(s32, void *, const char *, ...);
extern void *fileAllocf(s32, const char *, ...);
extern void fileFree(void *);
extern void func_8016a3bc(void);
extern void func_801c077c(void *);
extern void func_801c0a90(void *);
extern void func_801c0d10(void *);
extern void func_801c11ac(void *);
extern void func_801c16b0(void *);
extern void func_801c1b5c(void *);
extern s32 func_801cb754(const char *, s32);
extern void *npcEntryFromSetupEnemy(s32, void *, s32, void *);
extern void evtDeleteID(s32);
extern s32 evtCheckID(s32);
void npcDelete(const char *name);
s32 npcReadSetupFile(const char *mapName, s32 isFirst);
void func_801d1d7c(u8 *npc, s32 unused, s32 type, Vec3 *pos, s32 arg7);

static inline s32 npcCheckInitEventsDone(void) {
    u8 *npc = *(u8 **)((u8 *)lbl_805ae188 + 8);
    s32 i;
    for (i = 0; i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1U) && *(s32 *)(npc + 0x390) != 0) {
            if (evtCheckID(*(s32 *)(npc + 0x390)) != 0) {
                return 0;
            }
            *(s32 *)(npc + 0x390) = 0;
        }
    }
    return 1;
}

void npcDelete(const char *name) {
    u8 *mp = (u8 *)marioGetPtr();
    u8 *wp = (u8 *)lbl_805ae188;
    u8 *npc = *(u8 **)(wp + 8);
    s32 i;
    s32 num = *(s32 *)(wp + 4);
    for (i = 0; i < num; i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1U) && strcmp((const char *)(npc + 0x24), name) == 0) {
            break;
        }
    }
    if (i >= *(s32 *)(wp + 4)) {
        __assert2(lbl_80339c04 + 0x30, 0x1c2d, lbl_80339c04 + 0x1d6, lbl_80339c04 + 0x3ac);
    }
    npc[0x5cc] = 0;
    *(f32 *)(npc + 0x5f0) = 0.0f;
    if (*(u32 *)(npc + 0x5d0) != 0xffffffffU) {
        spsndSFXOff(*(s32 *)(npc + 0x5d0));
    }
    *(s32 *)(npc + 0x5d0) = -1;
    {
        u8 *sfxp = npc;
        for (i = 0; i < 4; i++, sfxp += 4) {
            if (*(u32 *)(sfxp + 0x5ac) != 0xffffffffU) {
                spsndSFXOff(*(s32 *)(sfxp + 0x5ac));
                *(s32 *)(sfxp + 0x5ac) = -1;
            }
        }
    }
    if (*(u8 **)(mp + 0x3a4) != NULL && *(s32 *)(mp + 0x3a8) == 1) {
        u8 *caught = *(u8 **)(mp + 0x3a4);
        if ((*(u32 *)(caught + 8) & 1U) && caught == npc) {
            ((void (*)(s32))npcDropFromCatch)(*(s32 *)(mp + 0x18));
        }
    } else if (*(s32 *)(npc + 0x2f8) == 4) {
        *(u32 *)(npc + 0x46c) &= ~4U;
        func_8016a3bc();
    }
    {
        u8 *p = npc;
        for (i = 0; i < 4; i++, p += 4) {
            u8 *c = *(u8 **)(p + 0x734);
            if (c != NULL) {
                *(void **)(c + 0x730) = NULL;
                *(void **)(p + 0x734) = NULL;
            }
        }
    }
    if (*(u8 **)(npc + 0x728) != NULL) {
        if (*(u8 **)(npc + 0x72c) != NULL) {
            *(void **)(*(u8 **)(npc + 0x728) + 0x72c) = *(void **)(npc + 0x72c);
            *(void **)(*(u8 **)(npc + 0x72c) + 0x728) = *(void **)(npc + 0x728);
        } else {
            *(void **)(*(u8 **)(npc + 0x728) + 0x72c) = NULL;
        }
    } else if (*(u8 **)(npc + 0x72c) != NULL) {
        *(void **)(*(u8 **)(npc + 0x72c) + 0x728) = NULL;
    }
    {
        void (*cb)(void *);
        s32 *tbl = *(s32 **)(npc + 0x718);
        if (tbl == NULL) {
            cb = NULL;
        } else {
            s32 j;
            for (j = 0; j < 0x64; j++, tbl += 2) {
                if (tbl[0] <= 0) {
                    cb = NULL;
                    goto got_cb;
                }
                if (tbl[0] == 0x10) {
                    cb = (void (*)(void *))tbl[1];
                    goto got_cb;
                }
            }
            __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
            cb = NULL;
        }
    got_cb:
        if (cb != NULL) {
            cb(npc);
        }
    }
    if (*(void **)(npc + 0x318) != NULL) {
        effSoftDelete(*(void **)(npc + 0x318));
        *(void **)(npc + 0x318) = NULL;
    }
    if (*(void **)(npc + 0x628) != NULL) {
        effDelete(*(void **)(npc + 0x628));
        *(void **)(npc + 0x628) = NULL;
    }
    while (*(u16 **)(npc + 0x714) != NULL) {
        func_801c23b0((NpcEntry *)npc, **(u16 **)(npc + 0x714));
    }
    if (*(s32 *)(npc + 0x394) != 0) {
        evtDeleteID(*(s32 *)(npc + 0x394));
        *(s32 *)(npc + 0x394) = 0;
    }
    if (*(s32 *)(npc + 0x44) != -1) {
        u8 *sub = npc + 0x1b0;
        *(s32 *)(npc + 0x1a0) = 0;
        for (i = 0; i < 3; i++, sub += 0x48) {
            if (*(u16 *)sub & 1U) {
                *(u16 *)sub &= ~1U;
                animPoseRelease(*(s32 *)(sub + 0xc));
            }
        }
        animPoseRelease(*(s32 *)(npc + 0x44));
        *(s32 *)(npc + 0x44) = -1;
    }
    {
        u32 f = *(u32 *)(npc + 8);
        *(u32 *)(npc + 8) = f & ~0x80000001U;
        if (!(f & 0x40000U)) {
            *(u32 *)(npc + 8) |= 0x40000U;
        }
    }
    *(s32 *)((u8 *)lbl_805ae188 + 0x34) = *(s32 *)((u8 *)lbl_805ae188 + 0x34) - 1;
}

s32 npcReadSetupFile(const char *mapName, s32 isFirst) {
    u8 *buf = *(u8 **)((u8 *)lbl_805ae188 + 0x18);
    if (isFirst != 0) {
        buf = (u8 *)__memAlloc(0, 0x2bc4);
        *(void **)((u8 *)lbl_805ae188 + 0x18) = buf;
        *(s32 *)((u8 *)lbl_805ae188 + 0x1c) = 0;
    }
    switch (*(s32 *)((u8 *)lbl_805ae188 + 0x1c)) {
        case 0: {
            s32 r = fileAsyncf(0, NULL, lbl_80339c04 + 0x528, getSpmarioDVDRoot(), mapName);
            if (r == 0) {
                break;
            }
            if (r == -1) {
                memset(buf, 0, 0x2bc4);
                *(u16 *)buf = 6;
                (*(s32 *)((u8 *)lbl_805ae188 + 0x1c))++;
                break;
            }
            {
                u8 *f = (u8 *)fileAllocf(0, lbl_80339c04 + 0x528, getSpmarioDVDRoot(), mapName);
                if (f == NULL || (s32)f == -1) {
                    memset(buf, 0, 0x2bc4);
                    *(u16 *)buf = 6;
                    (*(s32 *)((u8 *)lbl_805ae188 + 0x1c))++;
                    break;
                }
                memcpy(*(void **)((u8 *)lbl_805ae188 + 0x18), **(void ***)((u8 *)f + 0xa4), 0x2bc4);
                fileFree((void *)f);
                (*(s32 *)((u8 *)lbl_805ae188 + 0x1c))++;
                break;
            }
        }
        case 1:
            if (*(u16 *)buf != 6) {
                while (*(u16 *)buf < 6) {
                    void (*tbl[7])(void *) = {
                        func_801c077c, func_801c0a90, func_801c0d10,
                        func_801c11ac, func_801c16b0, func_801c1b5c, NULL
                    };
                    tbl[*(u16 *)buf](buf);
                }
            }
            (*(s32 *)((u8 *)lbl_805ae188 + 0x1c))++;
            /* fallthrough */
        case 2: {
            s32 i;
            u8 *p = buf + 4;
            for (i = 0; i < 0x64; i++, p += 0x70) {
                s32 id = i + 1;
                if (*(s32 *)(p + 0xc) == 0) {
                    break;
                }
                if (func_801cb754(mapName, id) != 0) {
                    npcEntryFromSetupEnemy(id, p, *(s32 *)(p + 0xc), p + 0x10);
                }
            }
            if (i <= 0) {
                func_801cb754(mapName, -1);
            }
            (*(s32 *)((u8 *)lbl_805ae188 + 0x1c))++;
            break;
        }
        case 3:
            if (npcCheckInitEventsDone() != 0) {
                __memFree(0, *(void **)((u8 *)lbl_805ae188 + 0x18));
                *(void **)((u8 *)lbl_805ae188 + 0x18) = NULL;
                return 1;
            }
            break;
    }
    return 0;
}

void func_801d1d7c(u8 *npc, s32 unused, s32 type, Vec3 *pos, s32 arg7) {
    s32 sfx;
    (void)unused;
    switch (type) {
        case 1:
        case 2:
        case 3:
            sfx = spsndSFXOn_3D(lbl_80339c04 + 0x64, pos);
            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                spsndSFX_flagOn(sfx, 0x400);
            }
            break;
        case 4:
            sfx = spsndSFXOn_3D(lbl_80339c04 + 0x65d, pos);
            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                spsndSFX_flagOn(sfx, 0x400);
            }
            break;
        case 6:
            sfx = spsndSFXOn_3D(lbl_80339c04 + 0x670, pos);
            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                spsndSFX_flagOn(sfx, 0x400);
            }
            break;
        case 5:
            if (pouchCheckPixlSelected(0xe5) != 0) {
                spsndSFXOn_3D(lbl_80339c04 + 0x684, pos);
            } else if (arg7 == 2) {
                sfx = spsndSFXOn_3D(lbl_80339c04 + 0x69c, pos);
                if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                    spsndSFX_flagOn(sfx, 0x400);
                }
            } else {
                sfx = spsndSFXOn_3D(lbl_80339c04 + 0x64, pos);
                if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                    spsndSFX_flagOn(sfx, 0x400);
                }
            }
            break;
        case 7:
            sfx = spsndSFXOn_3D(lbl_80339c04 + 0x64, pos);
            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                spsndSFX_flagOn(sfx, 0x400);
            }
            break;
        case 8:
            sfx = spsndSFXOn_3D(lbl_80339c04 + 0x64, pos);
            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                spsndSFX_flagOn(sfx, 0x400);
            }
            break;
        case 9:
            sfx = spsndSFXOn_3D(lbl_80339c04 + 0x64, pos);
            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                spsndSFX_flagOn(sfx, 0x400);
            }
            break;
        case 0:
            break;
    }
}


void func_801d2028(u8 *npc, s32 unused, s32 type, Vec3 *pos, s32 arg7);
void func_801d2028(u8 *npc, s32 unused, s32 type, Vec3 *pos, s32 arg7) {
    s32 sfx;
    (void)unused;
    switch (type) {
        case 1:
        case 2:
            sfx = spsndSFXOn_3D(lbl_80339c04 + 0x64, pos);
            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                spsndSFX_flagOn(sfx, 0x400);
            }
            break;
        case 4:
            sfx = spsndSFXOn_3D(lbl_80339c04 + 0x65d, pos);
            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                spsndSFX_flagOn(sfx, 0x400);
            }
            break;
        case 5:
            if (*(s16 *)(((u8 *)lbl_8043bf30) + *(s32 *)(npc + 0x49c) * 0x68 + 0x3a) < 0) {
                sfx = spsndSFXOn_3D(lbl_80339c04 + 0x6af, pos);
                if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                    spsndSFX_flagOn(sfx, 0x400);
                }
            } else if (pouchCheckPixlSelected(0xe5) != 0) {
                spsndSFXOn_3D(lbl_80339c04 + 0x684, pos);
            } else if (arg7 == 2) {
                sfx = spsndSFXOn_3D(lbl_80339c04 + 0x69c, pos);
                if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                    spsndSFX_flagOn(sfx, 0x400);
                }
            } else {
                spsndSFXOn_3D(lbl_80339c04 + 0x6c1, pos);
            }
            break;
        case 0:
        case 3:
            break;
    }
}


typedef struct {
    char name[8];
    u32 unk8;
    u32 unkc;
} NpcUnk10;

void func_801cb274(NpcUnk10 *arr);
void func_801cb274(NpcUnk10 *arr) {
    s32 i, j, k;
    for (i = 0; i < 63; i++) {
        if (strcmp(arr[i].name, lbl_80339c04 + 0x59e) == 0) {
            continue;
        }
        for (j = 63; j > i; j--) {
            if (strcmp(arr[j].name, lbl_80339c04 + 0x59e) == 0) {
                continue;
            }
            if (strcmp(arr[j].name, arr[i].name) == 0) {
                memset(&arr[j], 0, 0x10);
                for (k = j; k < 63; k++) {
                    arr[k] = arr[k + 1];
                }
                memset(&arr[63], 0, 0x10);
            }
        }
    }
}


extern u32 strlen(const char *);
extern void mtxGetScaleElement(void *, f32 *);
extern s32 sprintf(char *, const char *, ...);
extern char *strncpy(char *, const char *, u32);
extern void animPoseSetEffect(s32, const char *, s32);
extern void animPoseSetEffectAnim(s32, const char *, s32);
extern void animPoseSetLocalTimeRate(s32, f32);
s32 _npcSetAnim(NpcEntry *npc_in, NpcAnim *anim_in, s32 animId, s32 force) {
    u8 *wp = (u8 *)npc_in;
    u8 *npc = (u8 *)anim_in;
    u8 *tbl = *(u8 **)(npc + 0x48);
    s32 ret = 0;
    const char *name;
    s32 poseId;
    s32 unkBB;
    if (tbl == 0) {
        tbl = 0;
    } else {
        while (*(s32 *)tbl != -1) {
            if (*(s32 *)tbl == animId) {
                break;
            }
            tbl += 8;
        }
    }
    if (tbl == 0) {
        return 0;
    }
    poseId = *(s32 *)npc;
    if (poseId == -1) {
        return 0;
    }
    name = *(const char **)(tbl + 4);
    unkBB = *(u8 *)(npc + 0xbb);
    if (name != 0) {
        u32 flag = *(u32 *)(npc + 0x44) & 0x00040000U;
        if (!flag) {
            ret = animPoseSetAnim(poseId, name, force);
        } else {
            u32 len = strlen(name);
            if (flag == 0) {
                ret = 0;
            } else {
                f32 scale[3];
                char buf[0x40];
                mtxGetScaleElement(npc + 0xd4, scale);
                if (scale[2] < 0.0f) {
                    if (((const char *)((u32)len + (u32)name))[-1] != 'R') {
                        sprintf(buf, lbl_80339c04 + 0x178, name);
                        name = buf;
                    }
                } else {
                    if (((const char *)((u32)len + (u32)name))[-1] == 'R') {
                        strncpy(buf, name, len - 1);
                        name = buf;
                        *(char *)(name + (len - 1)) = 0;
                    }
                }
                ret = animPoseSetAnim(poseId, name, force != 0) != 0;
            }
        }
    }
    if (unkBB == 0xff || (*(u32 *)(wp + 8) & 0x00080000U) || (*(u32 *)(npc + 0x44) & 0x410U)) {
        animPoseSetEffect(*(s32 *)npc, 0, 0);
    } else {
        animPoseSetEffect(*(s32 *)npc, lbl_80339c04 + 0x4f3, 1);
        animPoseSetEffectAnim(*(s32 *)npc, lbl_80339c04 + 0x4fa, 1);
    }
    if (ret != 0) {
        if (*(s32 *)(npc + 0xc8) != 0xf && animId == 0xf) {
            animPoseSetLocalTimeRate(*(s32 *)npc, 0.0f);
        }
        if (*(s32 *)(npc + 0xc8) == 0xf && animId != 0xf) {
            animPoseSetLocalTimeRate(*(s32 *)npc, 1.0f);
        }
        *(s32 *)(npc + 0xc8) = animId;
    }
    return ret;
}



u16 func_801d1240(void *arg0, u8 *npc, void *arg2, void *arg3, s32 flag);

u16 func_801d1240(void *arg0, u8 *npc, void *arg2, void *arg3, s32 flag) {
    u8 *part;
    u16 res = 0;
    (void)arg0;
    (void)arg2;
    (void)arg3;
    if (flag == 0) {
        if (*(f32 *)(npc + 0x680) > 0.0f) {
            return 0;
        }
        switch (*(s32 *)(npc + 0x2f8)) {
            case 1:
            case 2:
            case 0xb:
            case 0xc:
            case 0xd:
                break;
            default:
                return 0;
        }
    } else {
        switch (*(s32 *)(npc + 0x2f8)) {
            case 1:
                break;
            case 2:
            case 0xb:
            case 0xc:
            case 0xd:
                if (*(s32 *)(npc + 0x70c) != 0) {
                    return 0;
                }
                break;
            default:
                return 0;
        }
    }
    for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
        if (!(*(u32 *)(part + 0x2c) & 1U) && (*(u32 *)(part + 0x34) & 0x10000000U) && *(s32 *)(part + 4) > -1) {
            s32 def1;
            u32 def2;
            _inline_801c0284(npc, *(u16 *)part, 0x1d, &def1, &def2);
            if (!(def2 & 4U)) {
                res = *(u16 *)part;
            }
        }
    }
    return res;
}


typedef struct {
    const char *name;
    s32 area;
    u32 flags;
} NpcMapInfo;

extern NpcMapInfo lbl_8042abe8[];

s32 func_801cb754(const char *mapName, s32 idx) {
    NpcUnk10 *arr = (NpcUnk10 *)(*(u8 **)&lbl_805ae188 + 0x728);
    if (idx <= 1) {
        s32 i;
        for (i = 0; i < 0x40; i++) {
            if (strcmp(arr[i].name, lbl_80339c04 + 0x59e) == 0) {
                memset(&arr[i], 0, 0x10);
                strcpy(arr[i].name, mapName);
                break;
            }
            if (strcmp(arr[i].name, mapName) == 0) {
                break;
            }
        }
        if (i >= 0x40) {
            func_801cb274(arr);
            for (i = 0; i < 0x40; i++) {
                if (strcmp(arr[i].name, lbl_80339c04 + 0x59e) == 0) {
                    memset(&arr[i], 0, 0x10);
                    strcpy(arr[i].name, mapName);
                    break;
                }
                if (strcmp(arr[i].name, mapName) == 0) {
                    break;
                }
            }
            if (i >= 0x40) {
                __assert2(lbl_80339c04 + 0x30, 0x43df, lbl_80339c04 + 0x59f, lbl_80339c04 + 0x5c0);
            }
        }
        if (i > 0) {
            typedef struct { u8 c0, c1, c2, c3, c4, c5, c6, c7; u32 u8a, uca; } NpcUnk10B;
            NpcUnk10B *arrB = (NpcUnk10B *)arr;
            NpcUnk10B tmp = arrB[i];
            s32 j;
            for (j = i; j >= 1; j--) {
                arrB[j] = arrB[j - 1];
            }
            arrB[0] = tmp;
        }
        {
            NpcMapInfo *info0 = lbl_8042abe8;
            NpcMapInfo *info1 = lbl_8042abe8;
            while (info0->name != NULL && strcmp(info0->name, arr[0].name) != 0) {
                info0++;
            }
            while (info1->name != NULL && strcmp(info1->name, arr[1].name) != 0) {
                info1++;
            }
            if (info0->area != info1->area) {
                memset(arr, 0, 0x400);
                strcpy(arr[0].name, mapName);
            } else {
                s32 k;
                for (k = 1; k < 0x40; k++) {
                    NpcMapInfo *inf = lbl_8042abe8;
                    s32 clear = 0;
                    while (inf->name != NULL && strcmp(inf->name, arr[k].name) != 0) {
                        inf++;
                    }
                    if (strcmp(arr[k].name, lbl_80339c04 + 0x59e) != 0) {
                        if (!(inf->flags & 1U)) {
                            clear = 1;
                        } else if (!(inf->flags & 2U)) {
                            if (info0->flags & 4U) {
                                if (k >= 2) {
                                    clear = 1;
                                }
                            } else {
                                clear = 1;
                            }
                        }
                        if (clear != 0) {
                            memset(&arr[k], 0, 0x10);
                        }
                    }
                }
                for (k = 1; k < 0x3f; k++) {
                    s32 allEmpty = 1;
                    if (strcmp(arr[k].name, lbl_80339c04 + 0x59e) == 0) {
                        s32 m;
                        for (m = k; m < 0x3f; m++) {
                            if (strcmp(arr[m + 1].name, lbl_80339c04 + 0x59e) != 0) {
                                allEmpty = 0;
                            }
                            arr[m] = arr[m + 1];
                        }
                        memset(&arr[0x3f], 0, 0x10);
                        if (allEmpty == 0) {
                            k--;
                        }
                    }
                }
            }
        }
    }
    if (idx <= 0) {
        return 1;
    }
    return ((*(u32 *)((u8 *)&arr[0].unk8 + (idx / 32) * 4)) & (1U << (idx % 32))) == 0;
}


extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_801b2928(u8 *a, u8 *b, void *hitA, void *hitB, u8 *req);
extern void func_80094020(s32 a, s32 b, f32 x, f32 y, f32 z);
static void *npcFindDefFunc15(u8 *npc) {
    s32 *tbl = *(s32 **)(npc + 0x718);
    s32 i;
    if (tbl == NULL) {
        return NULL;
    }
    for (i = 0; i < 100; i++, tbl += 2) {
        if (tbl[0] <= 0) {
            return NULL;
        }
        if (tbl[0] == 0xf) {
            return (void *)tbl[1];
        }
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return NULL;
}

void func_801b19e4(void);
void func_801b19e4(void) {
    void *hitA;
    void *hitB;
    u8 *ep;
    s32 i;

    ep = (u8 *)lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, ep += 0x748) {
        u32 f0 = *(u32 *)(ep + 8);
        if ((f0 & 1U) && !(f0 & 0x40000000U) && !(*(u32 *)(ep + 0xc) & 0x20U) && !(*(u32 *)(ep + 0x46c) & 0x20000U)) {
            s32 tid = *(s32 *)(ep + 0x340);
            if (tid > 0) {
                NpcEntry *target = npcIdToPtr(tid);
                if (target == NULL) {
                    *(s32 *)(ep + 0x340) = 0;
                } else if (!(*(u32 *)((u8 *)target + 8) & 1U)) {
                    *(s32 *)(ep + 0x340) = 0;
                } else {
                    s32 keepId = 0;
                    func_801b0d10(*(s32 *)((u8 *)lbl_805ae188 + 0xc), ep, (u8 *)target, &hitA, &hitB);
                    if (hitA != NULL) {
                        keepId = *(s32 *)(ep + 0x340);
                    }
                    *(s32 *)(ep + 0x340) = keepId;
                }
            }
        }
    }

    if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) {
        return;
    }

    ep = (u8 *)lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, ep += 0x748) {
        u32 f0 = *(u32 *)(ep + 8);
        if ((f0 & 1U) && !(f0 & 0x40000000U)) {
            *(u32 *)(ep + 0x46c) &= ~0x400U;
        }
    }

    {
        NpcEntry *entries = lbl_805ae188->entries;
        for (i = 0; i < lbl_805ae188->num - 1; i++) {
            u8 *a = (u8 *)entries + i * 0x748;
            s32 j;
            for (j = i + 1; j < lbl_805ae188->num; j++) {
            u8 *b = (u8 *)entries + j * 0x748;
            u32 fa, fb;
            s32 ta, tb;
            u8 reqA[0x3c];
            u8 reqB[0x3c];
            s32 resA, resB;
            s32 doEff;

            fa = *(u32 *)(a + 8);
            if (!(fa & 1U) || (fa & 0x40000000U) || (*(u32 *)(a + 0xc) & 0x20U) || (*(u32 *)(a + 0x46c) & 0x20000U)) {
                continue;
            }
            fb = *(u32 *)(b + 8);
            if (!(fb & 1U) || (fb & 0x40000000U) || (*(u32 *)(b + 0xc) & 0x20U) || (*(u32 *)(b + 0x46c) & 0x20000U)) {
                continue;
            }

            ta = *(s32 *)(a + 0x2f8);
            if ((ta == 6 || ta == 7) && !(*(u32 *)(a + 0x10) & 0x100000U) && !(*(u32 *)(a + 0x10) & 0x200000U)) {
                continue;
            }
            tb = *(s32 *)(b + 0x2f8);
            if ((tb == 6 || tb == 7) && !(*(u32 *)(b + 0x10) & 0x100000U) && !(*(u32 *)(b + 0x10) & 0x200000U)) {
                continue;
            }
            if (ta == 2 && *(s32 *)(a + 0x1c) == 0x27) {
                continue;
            }
            if (tb == 2 && *(s32 *)(b + 0x1c) == 0x27) {
                continue;
            }

            func_801b0d10(*(s32 *)((u8 *)lbl_805ae188 + 0xc), a, b, &hitA, &hitB);
            if (hitA == NULL || hitB == NULL) {
                if (*(s32 *)(a + 0x304) == 2 && *(u8 **)(a + 0x310) == b) {
                    *(s32 *)(a + 0x304) = -1;
                }
                if (*(s32 *)(b + 0x304) == 2 && *(u8 **)(b + 0x310) == a) {
                    *(s32 *)(b + 0x304) = -1;
                }
                continue;
            }

            if (hitA != NULL) {
                *(u32 *)(a + 0x46c) |= 0x400U;
            }
            if (hitB != NULL) {
                *(u32 *)(b + 0x46c) |= 0x400U;
            }

            if ((*(s32 *)(a + 0x2f8) == 4 || *(s32 *)(b + 0x2f8) == 4) && *(u16 *)((u8 *)marioGetPtr() + 0x2c) == 0x49) {
                continue;
            }

            memset(reqA, 0, 0x3c);
            *(s32 *)(reqA + 0x34) = -1;
            resA = 0;
            memset(reqB, 0, 0x3c);
            *(s32 *)(reqB + 0x34) = -1;
            resB = 0;

            if (*(s32 *)(a + 0x340) != *(s32 *)b) {
                resA = func_801b2928(a, b, hitA, hitB, reqA);
            }
            if (*(s32 *)(b + 0x340) != *(s32 *)a) {
                resB = func_801b2928(b, a, hitB, hitA, reqB);
            }

            doEff = 1;
            if (*(s32 *)reqA != 0 && *(s32 *)reqB != 0 &&
                *(s32 *)(a + 0x71c) == 0 && *(s32 *)(b + 0x71c) == 0 &&
                *(s32 *)(a + 0x720) == 0 && *(s32 *)(b + 0x720) == 0) {
                if (*(s32 *)(a + 0x49c) == 0xaf && *(u16 *)hitA == 3) {
                    if (resB == 6 && resA == 4) {
                        *(s32 *)(reqA + 8) = 0x13;
                        doEff = 0;
                        *(s32 *)(reqB + 8) = 0x12;
                    }
                } else if (*(s32 *)(b + 0x49c) == 0xaf && *(u16 *)hitB == 3) {
                    if (resA == 6 && resB == 4) {
                        *(s32 *)(reqB + 8) = 0x13;
                        doEff = 0;
                        *(s32 *)(reqA + 8) = 0x12;
                    }
                }
            }

            if (*(s32 *)reqA != 0) {
                if (resB != 0x15) {
                    s32 sfx;
                    func_801b33a0(reqA);
                    sfx = spsndSFXOn_3D(lbl_80339c04 + 0x16b, (Vec3 *)(a + 0x2a0));
                    if (*(s32 *)((u8 *)entries + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)((u8 *)entries + 0x44)) & 0x20000000U)) {
                        spsndSFX_flagOn(sfx, 0x400);
                    }
                }
            } else if (resA == -1) {
                *(u32 *)(a + 0x46c) |= 8U;
                *(u8 **)(a + 0x724) = b;
            } else if (resA == 0x15) {
                void (*fn)(u8 *, u8 *) = (void (*)(u8 *, u8 *))npcFindDefFunc15(a);
                if (fn != NULL) {
                    fn(a, b);
                }
            }

            if (*(s32 *)reqB != 0) {
                if (resA != 0x15) {
                    s32 sfx;
                    func_801b33a0(reqB);
                    sfx = spsndSFXOn_3D(lbl_80339c04 + 0x16b, (Vec3 *)(b + 0x2a0));
                    if (*(s32 *)((u8 *)entries + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)((u8 *)entries + 0x44)) & 0x20000000U)) {
                        spsndSFX_flagOn(sfx, 0x400);
                    }
                }
            } else if (resB == -1) {
                *(u32 *)(b + 0x46c) |= 8U;
                *(u8 **)(b + 0x724) = a;
            } else if (resB == 0x15) {
                void (*fn)(u8 *, u8 *) = (void (*)(u8 *, u8 *))npcFindDefFunc15(b);
                if (fn != NULL) {
                    fn(b, a);
                }
            }

            if (doEff != 0 && (*(s32 *)reqA != 0 || *(s32 *)reqB != 0)) {
                if (*(s32 *)reqA != 0) {
                    func_80094020(0, 0, *(f32 *)(reqA + 0x28), *(f32 *)(reqA + 0x2c), *(f32 *)(reqA + 0x30));
                } else {
                    func_80094020(0, 0, *(f32 *)(reqB + 0x28), *(f32 *)(reqB + 0x2c), *(f32 *)(reqB + 0x30));
                }
            }
        }
        }
    }
}

extern s32 func_80158930(void);
extern void spsndSFXOn(const char *name);
extern void func_802500b0(s32 arg0, f32 x, f32 y, f32 z);
extern void marioTakeDamage(Vec3 *pos, s32 dmg, s32 attr);
extern NpcEntry *npcEntry(const char *name, const char *animPose, s32 id, s32 flag);

void func_801aefd0(void);
void func_801bd86c(u8 *npc, u8 *part);
s32 func_801cc150(u8 *npc, u8 *part, Vec3 *pos, s32 dmg, s32 attr, u32 flags);
u8 *npcEntryFromTemplate(u8 *tmpl);

void func_801aefd0(void) {
    s32 i;
    u8 *npc = (u8 *)lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, npc += 0x748) {
        u32 flag8 = *(u32 *)(npc + 8);
        if (!(flag8 & 1U)) continue;
        if (flag8 & 0x40000000U) continue;
        if (*(u32 *)(npc + 0xc) & 0x20U) continue;
        if (*(u32 *)(npc + 0x46c) & 0x20000U) continue;
        if (*(s32 *)(npc + 0x3cc) == 0xa) continue;

        if (*(u32 *)(npc + 0x3e4) & 1U) {
            if (*(s32 *)(npc + 0x3cc) != 0) {
                *(s32 *)(npc + 0x3cc) = 0;
            }
            if (*(s32 *)(npc + 0x2ec) == 0) {
                *(f32 *)(npc + 0x3c4) = 0.0f;
            } else {
                *(f32 *)(npc + 0x3c4) = 270.0f;
            }
            *(f32 *)(npc + 0x3d4) = 1.0f;
            continue;
        }

        if (*(s32 *)(npc + 0x2ec) == 0) {
            switch (*(s32 *)(npc + 0x3cc)) {
                case 0:
                    *(f32 *)(npc + 0x3d4) = 1.0f;
                    if (*(f32 *)(npc + 0x3c4) == 0.0f) {
                        *(s32 *)(npc + 0x3cc) = 0;
                        break;
                    }
                    {
                        const char *sfxName = func_801aef10(npc, 0);
                        *(s32 *)(npc + 0x3cc) = 1;
                        *(f32 *)(npc + 0x3d0) = 0.0f;
                        *(f32 *)(npc + 0x3d8) = 0.0f;
                        if (sfxName != NULL) {
                            s32 sfx = spsndSFXOn_3D(sfxName, (Vec3 *)(npc + 0x2a0));
                            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                                spsndSFX_flagOn(sfx, 0x400);
                            }
                        }
                    }
                    *(f32 *)(npc + 0x3dc) = 0.0f;
                    *(f32 *)(npc + 0x3e0) = 0.66f;
                case 1:
                    *(f32 *)(npc + 0x3d8) += *(f32 *)(npc + 0x444);
                    if (*(f32 *)(npc + 0x3d8) < 0.33f) {
                        *(f32 *)(npc + 0x3d0) = *(f32 *)(npc + 0x3d8) / 0.33f;
                    } else {
                        const char *sfxName;
                        *(f32 *)(npc + 0x3d8) = 1.0f;
                        *(f32 *)(npc + 0x3d0) = 1.0f;
                        *(s32 *)(npc + 0x3cc) = 2;
                        sfxName = func_801aef10(npc, 1);
                        if (sfxName != NULL) {
                            s32 sfx = spsndSFXOn_3D(sfxName, (Vec3 *)(npc + 0x2a0));
                            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                                spsndSFX_flagOn(sfx, 0x400);
                            }
                        }
                    }
                    break;
                case 2:
                    *(f32 *)(npc + 0x3dc) += *(f32 *)(npc + 0x444);
                    if (*(f32 *)(npc + 0x3dc) >= *(f32 *)(npc + 0x3e0)) {
                        *(f32 *)(npc + 0x3dc) = *(f32 *)(npc + 0x3e0);
                    }
                    *(f32 *)(npc + 0x3c4) = reviseAngle(-90.0f + (450.0f * *(f32 *)(npc + 0x3dc)) / *(f32 *)(npc + 0x3e0));
                    if (*(f32 *)(npc + 0x3dc) >= *(f32 *)(npc + 0x3e0)) {
                        *(f32 *)(npc + 0x3c4) = 0.0f;
                        *(s32 *)(npc + 0x3cc) = 3;
                    }
                    break;
                case 3:
                    *(f32 *)(npc + 0x3dc) += *(f32 *)(npc + 0x444);
                    if (*(f32 *)(npc + 0x3dc) >= 0.2f + *(f32 *)(npc + 0x3e0)) {
                        *(s32 *)(npc + 0x3cc) = 0;
                    } else {
                        *(f32 *)(npc + 0x3d4) = (*(f32 *)(npc + 0x3e0) - *(f32 *)(npc + 0x3dc)) / 0.2f;
                    }
                    break;
            }
        } else if (*(s32 *)(npc + 0x2ec) == 1) {
            switch (*(s32 *)(npc + 0x3cc)) {
                case 0:
                    if (*(f32 *)(npc + 0x3c4) == 270.0f) {
                        *(s32 *)(npc + 0x3cc) = 0;
                        break;
                    }
                    {
                        const char *sfxName = func_801aef10(npc, 0);
                        *(s32 *)(npc + 0x3cc) = 1;
                        *(f32 *)(npc + 0x3d0) = 0.0f;
                        *(f32 *)(npc + 0x3d8) = 0.0f;
                        if (sfxName != NULL) {
                            s32 sfx = spsndSFXOn_3D(sfxName, (Vec3 *)(npc + 0x2a0));
                            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                                spsndSFX_flagOn(sfx, 0x400);
                            }
                        }
                    }
                    *(f32 *)(npc + 0x3dc) = 0.0f;
                    *(f32 *)(npc + 0x3e0) = 0.66f;
                case 1:
                    *(f32 *)(npc + 0x3d8) += *(f32 *)(npc + 0x444);
                    if (*(f32 *)(npc + 0x3d8) < 0.33f) {
                        *(f32 *)(npc + 0x3d0) = *(f32 *)(npc + 0x3d8) / 0.33f;
                    } else {
                        const char *sfxName;
                        *(f32 *)(npc + 0x3d8) = 1.0f;
                        *(f32 *)(npc + 0x3d0) = 1.0f;
                        *(s32 *)(npc + 0x3cc) = 2;
                        sfxName = func_801aef10(npc, 1);
                        if (sfxName != NULL) {
                            s32 sfx = spsndSFXOn_3D(sfxName, (Vec3 *)(npc + 0x2a0));
                            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                                spsndSFX_flagOn(sfx, 0x400);
                            }
                        }
                    }
                    break;
                case 2:
                    *(f32 *)(npc + 0x3dc) += *(f32 *)(npc + 0x444);
                    if (*(f32 *)(npc + 0x3dc) >= *(f32 *)(npc + 0x3e0)) {
                        *(f32 *)(npc + 0x3dc) = *(f32 *)(npc + 0x3e0);
                    }
                    *(f32 *)(npc + 0x3c4) = reviseAngle(-((450.0f * *(f32 *)(npc + 0x3dc)) / *(f32 *)(npc + 0x3e0)));
                    if (*(f32 *)(npc + 0x3dc) >= *(f32 *)(npc + 0x3e0)) {
                        *(f32 *)(npc + 0x3c4) = 270.0f;
                        *(s32 *)(npc + 0x3cc) = 3;
                    }
                    break;
                case 3:
                    *(f32 *)(npc + 0x3dc) += *(f32 *)(npc + 0x444);
                    if (*(f32 *)(npc + 0x3dc) >= 0.2f + *(f32 *)(npc + 0x3e0)) {
                        *(s32 *)(npc + 0x3cc) = 0;
                    } else {
                        *(f32 *)(npc + 0x3d4) = (*(f32 *)(npc + 0x3e0) - *(f32 *)(npc + 0x3dc)) / 0.2f;
                    }
                    break;
            }
        }

        func_801cd834(npc, NULL, npc + 0x44);
        {
            u8 *part = *(u8 **)(npc + 0x714);
            while (part != NULL) {
                func_801cd834(npc, part, part + 0x54);
                part = *(u8 **)(part + 0x390);
            }
        }
    }
}

#pragma dont_inline off

static inline s32 npcPartLookupAttr3(u8 *part) {
    s32 (*tbl)[2] = *(s32 (**)[2])(part + 0x50);
    s32 i;
    if (tbl == NULL) {
        return 0;
    }
    for (i = 0; i < 100; i++, tbl++) {
        if ((*tbl)[0] <= 0) {
            return 0;
        }
        if ((*tbl)[0] == 3) {
            return (*tbl)[1];
        }
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return 0;
}

static inline Vec3 npcPartGetWorldPos(u8 *part) {
    Vec3 res = *(Vec3 *)(part + 8);
    u8 *owner = *(u8 **)(part + 0x388);
    u32 flags = *(u32 *)(part + 0x2c);
    s32 anim = (flags & 0x00200000U) ? *(s32 *)(owner + 0x508) : *(s32 *)(part + 0x48);
    if (flags & 0x01000000U) {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)(part + 0x54), anim, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
    } else {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)(part + 0x54), anim, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
    }
    res.x = *(f32 *)(part + 0x54 + 0x138);
    res.y = *(f32 *)(part + 0x54 + 0x13c);
    res.z = *(f32 *)(part + 0x54 + 0x140);
    return res;
}

void func_801bd86c(u8 *npc, u8 *part) {
    f32 dy = *(f32 *)(part + 0x330);
    *(f32 *)(part + 0x330) = 0.0f;
    *(f32 *)(part + 0x18) = *(f32 *)(part + 0xc);

    if (*(u32 *)(part + 0x2c) & 0x02000000U) {
        f32 t0 = *(f32 *)(part + 0x314);
        f32 t = t0 - *(f32 *)(part + 0x318);
        f32 step;
        if (t < 0.0f) {
            t = 0.0f;
        }
        step = (*(f32 *)(part + 0x350) * *(f32 *)(part + 0x318) +
                (-686.0f * *(f32 *)(part + 0x358)) * (t0 * t0 - t * t)) *
               *(f32 *)(part + 0x354);
        if (*(f32 *)(part + 0x35c) > 0.0f) {
            f32 minStep = -*(f32 *)(part + 0x35c) * *(f32 *)(part + 0x318);
            if (step < minStep) {
                step = minStep;
            }
        }
        dy += step;
    }

    if (dy == 0.0f) {
        return;
    }

    {
        Vec3 pos = npcPartGetWorldPos(part);
        u8 chk[0x44];
        if (dy > 0.0f) {
            f32 h;
            f32 fv;
            f32 halfH;
            Vec3 up = {0.0f, 1.0f, 0.0f};
            Vec3 p2 = pos;
            *(u32 *)(part + 0x38) |= 1U;
            fv = (f32)npcPartLookupAttr3(part);
            h = *(f32 *)(part + 0x40);
            if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs((f64)fv) > 1.0) {
                h = fv;
            }
            halfH = 0.5f * (h * *(f32 *)(part + 0xf8));
            *(Vec3 *)(chk + 0xc) = p2;
            *(Vec3 *)(chk + 0x18) = up;
            *(f32 *)(chk + 0x3c) = halfH + __fabsf(dy);
            *(void **)(chk + 0x40) = *(void **)(part + 0x388);
            if (hitCheckVecFilter(chk, *(void **)(npc + 0x6d0)) != NULL) {
                *(f32 *)(part + 0xc) += (*(f32 *)(chk + 0x28) - halfH) - pos.y;
                *(s32 *)(part + 0x30c) = 0;
                *(s32 *)(part + 0x308) = 0;
                *(f32 *)(part + 0x350) = 0.0f;
            } else {
                *(f32 *)(part + 0xc) += dy;
            }
        } else {
            f32 h;
            f32 fv;
            f32 halfH;
            Vec3 down = {0.0f, -1.0f, 0.0f};
            Vec3 p3 = pos;
            void *hit;
            fv = (f32)npcPartLookupAttr3(part);
            h = *(f32 *)(part + 0x40);
            if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs((f64)fv) > 1.0) {
                h = fv;
            }
            halfH = 0.5f * (h * *(f32 *)(part + 0xf8));
            *(Vec3 *)(chk + 0xc) = p3;
            *(Vec3 *)(chk + 0x18) = down;
            *(f32 *)(chk + 0x3c) = halfH + __fabsf(dy);
            *(void **)(chk + 0x40) = *(void **)(part + 0x388);
            hit = hitCheckVecFilter(chk, *(void **)(npc + 0x6d0));
            *(void **)(part + 0x364) = hit;
            if (hit == NULL) {
                *(f32 *)(chk + 0xc) = pos.x + 0.45f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
                hit = hitCheckVecFilter(chk, *(void **)(npc + 0x6d0));
                *(void **)(part + 0x364) = hit;
                if (hit == NULL) {
                    *(f32 *)(chk + 0xc) = pos.x - 0.45f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
                    hit = hitCheckVecFilter(chk, *(void **)(npc + 0x6d0));
                    *(void **)(part + 0x364) = hit;
                }
            }
            if (hit != NULL) {
                *(u32 *)(part + 0x38) &= ~1U;
                *(f32 *)(part + 0xc) = *(f32 *)(chk + 0x28) + halfH;
                *(f32 *)(part + 0xc) += (*(f32 *)(chk + 0x28) + halfH) - pos.y;
                *(s32 *)(part + 0x30c) = 0;
                *(s32 *)(part + 0x308) = 0;
                if (*(u32 *)(part + 0x2c) & 0x08000000U) {
                    if (*(f32 *)(part + 0x350) < 0.0f) {
                        *(f32 *)(part + 0x350) *= -1.0f;
                    }
                    *(f32 *)(part + 0x350) *= 0.75f;
                    if (*(f32 *)(part + 0x350) < 100.0f) {
                        *(f32 *)(part + 0x350) = 0.0f;
                    } else {
                        *(f32 *)(part + 0x324) *= 0.6f;
                    }
                    *(u32 *)(part + 0x2fc) = *(u32 *)((u8 *)gp + 0xfc);
                    *(u32 *)(part + 0x2f8) = *(u32 *)((u8 *)gp + 0xf8);
                }
            } else {
                *(u32 *)(part + 0x38) |= 1U;
                *(f32 *)(part + 0xc) += dy;
            }
        }
    }
}

extern void func_801317e0(void);
extern s32 func_8013262c(void);
extern void func_801326c8(s32 idx, Vec3 *out);
extern f32 func_8013294c(s32 idx);
extern f32 func_80132b48(s32 idx);
extern s32 func_8005869c(s32 camId);

void func_801c25d8(s32 idx, u8 *npc);
void func_801c25d8(s32 idx, u8 *npc) {
    u8 *mp;
    s32 is3d;
    u32 bitCur;
    u32 bitPrev;
    u8 *part;

    func_801318bc();
    mp = (u8 *)marioGetPtr();
    func_801317e0();

    if (*(u32 *)(npc + 8) & 0x00080000U) {
        if (marioCheck3d()) {
            is3d = 1;
        } else {
            is3d = 0;
        }
    } else {
        is3d = (*(s32 *)(npc + 0x2ec) != 0);
    }
    if ((*(u32 *)(npc + 8) & 0x00080000U) ||
        ((*(u32 *)(npc + 0x10) & 3U) && *(s32 *)(npc + 0x2f8) == 3)) {
        is3d = (marioCheck3d() != 0);
    }

    bitCur = 0x10000000U << idx;
    bitPrev = 0x01000000U << idx;
    for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
        Vec3 pos;
        s32 ok;
        s32 g;
        s32 partIs3d;
        f32 halfW;
        f32 halfH;
        f32 halfD;
        s32 swapXZ;
        s32 hit;
        s32 count;
        s32 i;

        if (*(u32 *)(part + 0x34) & bitCur) {
            *(u32 *)(part + 0x34) |= bitPrev;
        } else {
            *(u32 *)(part + 0x34) &= ~bitPrev;
        }
        *(u32 *)(part + 0x34) &= ~bitCur;

        {
            Vec3 tmp = *(Vec3 *)(part + 8);
            u8 *owner = *(u8 **)(part + 0x388);
            u32 flags = *(u32 *)(part + 0x2c);
            s32 anim = (flags & 0x00200000U) ? *(s32 *)(owner + 0x508) : *(s32 *)(part + 0x48);
            NpcAnim *animPtr = (NpcAnim *)(part + 0x54);
            if (flags & 0x01000000U) {
                func_801b4514((NpcEntry *)owner, (NpcPart *)part, animPtr, anim, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
            } else {
                func_801b4514((NpcEntry *)owner, (NpcPart *)part, animPtr, anim, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
            }
            tmp.x = *(f32 *)(part + 0x54 + 0x138);
            tmp.y = *(f32 *)(part + 0x54 + 0x13c);
            tmp.z = *(f32 *)(part + 0x54 + 0x140);
            pos = tmp;
        }
        *(f32 *)(part + 0x1a4) = *(f32 *)(part + 0x198);
        *(f32 *)(part + 0x1a8) = *(f32 *)(part + 0x19c);
        *(f32 *)(part + 0x1ac) = *(f32 *)(part + 0x1a0);
        *(f32 *)(part + 0x198) = *(f32 *)(part + 0x18c);
        *(f32 *)(part + 0x19c) = *(f32 *)(part + 0x190);
        *(f32 *)(part + 0x1a0) = *(f32 *)(part + 0x194);

        g = *(s32 *)(npc + 0x2ec);
        if (g == 0 && 0.0f != *(f32 *)(npc + 0x3c4)) {
            ok = 0;
        } else if (g == 1 && 270.0f != *(f32 *)(npc + 0x3c4)) {
            ok = 0;
        } else {
            ok = (*(s32 *)(npc + 0x3cc) == 0);
        }
        if (!ok) {
            continue;
        }
        if (*(u32 *)(part + 0x2c) & 1U) {
            continue;
        }
        if (*(u16 *)(mp + 0x2c) == 0x49) {
            continue;
        }
        if (func_8005869c(5) == 0) {
            continue;
        }
        if (*(u32 *)mp & 0x02000000U) {
            continue;
        }

        partIs3d = is3d;
        if (*(u32 *)(npc + 0xc) & 0x00010000U) {
            if (!(*(u32 *)(part + 0x2c) & 8U) && *(s32 *)(npc + 0x2f8) != 3) {
                if (is3d == 0 && marioCheck3d()) {
                    continue;
                }
                if (is3d == 1 && !marioCheck3d()) {
                    continue;
                }
            } else {
                if (marioCheck3d()) {
                    partIs3d = 1;
                } else {
                    partIs3d = 0;
                }
            }
        } else if (!(*(u32 *)(npc + 8) & 0x00080000U) && *(s32 *)(npc + 0x2f8) != 3) {
            if (is3d == 0 && marioCheck3d()) {
                continue;
            }
            if (is3d == 1 && !marioCheck3d()) {
                continue;
            }
        }

        if (!camCheck3d(*(s32 *)(mp + 0x120)) && partIs3d == 0 && !marioCheck3d()) {
            if (__fabsf(compAngle(*(f32 *)(npc + 0x3c8), *(f32 *)((u8 *)camGetPtr(*(s32 *)((u8 *)marioGetPtr() + 0x120)) + 0x180))) > 45.0f) {
                continue;
            }
        }

        if (partIs3d == 0 && (*(u32 *)(part + 0x2c) & 2U)) {
            continue;
        }
        if (partIs3d == 1 && (*(u32 *)(part + 0x2c) & 4U)) {
            continue;
        }

        if (__fabsf(compAngle(0.0f, *(f32 *)(npc + 0x618))) <= 45.0f ||
            __fabsf(compAngle(180.0f, *(f32 *)(npc + 0x618))) <= 45.0f) {
            f32 fv;
            f32 h;
            halfW = 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
            fv = (f32)npcPartLookupAttr3(part);
            h = *(f32 *)(part + 0x40);
            if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs((f64)fv) > 1.0) {
                h = fv;
            }
            halfH = (f32)__fabs(0.5f * (h * *(f32 *)(part + 0xf8)));
            halfD = 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
        } else {
            f32 fv;
            f32 h;
            halfH = 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
            fv = (f32)npcPartLookupAttr3(part);
            h = *(f32 *)(part + 0x40);
            if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs((f64)fv) > 1.0) {
                h = fv;
            }
            halfW = (f32)__fabs(0.5f * (h * *(f32 *)(part + 0xf8)));
            halfD = 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
        }

        if (0.0f == halfW || 0.0f == halfH || 0.0f == halfD) {
            continue;
        }

        swapXZ = 0;
        if (*(s32 *)(npc + 0x2ec) == 1 && !(*(u32 *)(npc + 8) & 0x00080000U)) {
            if (!(*(u32 *)(npc + 0x10) & 3U) || *(s32 *)(npc + 0x2f8) != 3) {
                if (!(*(u32 *)(part + 0x2c) & 8U)) {
                    swapXZ = 1;
                }
            }
        }

        if (!camCheck3d(*(s32 *)(mp + 0x120))) {
            if (__fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180), 90.0f)) < 45.0f ||
                __fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180), 270.0f)) < 45.0f) {
                if (swapXZ) {
                    swapXZ = 0;
                } else {
                    swapXZ = 1;
                }
            }
        } else {
            if (__fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180), 180.0f)) < 45.0f ||
                __fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180), 0.0f)) < 45.0f) {
                swapXZ = !swapXZ;
            }
        }

        hit = 0;
        count = func_8013262c();
        for (i = 0; i < count; i++) {
            Vec3 mPos;
            f32 mw;
            f32 mh;
            f32 md;
            u16 shape;

            func_801326c8(i, &mPos);
            if (marioGetGravity() == 2 || marioGetGravity() == 3) {
                mw = 0.5f * func_80132b48(i);
                mh = 0.5f * func_8013294c(i);
                md = 0.5f * func_8013294c(i);
            } else {
                mh = 0.5f * func_80132b48(i);
                mw = 0.5f * func_8013294c(i);
                md = 0.5f * func_8013294c(i);
            }

            shape = *(u16 *)(part + 2);
            if (shape != 3 && shape != 2) {
                if (swapXZ) {
                    if (mPos.z - mw > pos.z + halfW) continue;
                    if (pos.z - halfW > mPos.z + mw) continue;
                    if (mPos.y + mh < pos.y - halfH) continue;
                    if (mPos.y - mh > pos.y + halfH) continue;
                    if (partIs3d == 1) {
                        if (mPos.x - md > pos.x + halfD) continue;
                        if (pos.x - halfD > mPos.x + md) continue;
                    }
                } else {
                    if (mPos.x - mw > pos.x + halfW) continue;
                    if (pos.x - halfW > mPos.x + mw) continue;
                    if (mPos.y + mh < pos.y - halfH) continue;
                    if (mPos.y - mh > pos.y + halfH) continue;
                    if (partIs3d == 1) {
                        if (mPos.z - md > pos.z + halfD) continue;
                        if (pos.z - halfD > mPos.z + md) continue;
                    }
                }
                hit = 1;
                break;
            } else {
                Vec3 base = mPos;
                s32 found = 0;
                s32 ix;
                for (ix = 0; ix < 3; ix++) {
                    s32 iy;
                    for (iy = 0; iy < 3; iy++) {
                        s32 iz;
                        for (iz = 0; iz < 3; iz++) {
                            Vec3 pt;
                            f32 dx;
                            f32 dy;
                            f32 dz;
                            pt = base;
                            pt.x += mw * (f32)(ix - 1);
                            pt.y += mh * (f32)(iy - 1);
                            pt.z += md * (f32)(iz - 1);
                            dx = pt.x - pos.x;
                            dy = pt.y - pos.y;
                            dz = pt.z - pos.z;
                            if (!partIs3d) {
                                if ((dx * dx) / (halfW * halfW) + (dy * dy) / (halfH * halfH) > 1.0f) continue;
                                found = 1;
                                break;
                            } else {
                                if ((dx * dx) / (halfW * halfW) + (dy * dy) / (halfH * halfH) +
                                    (dz * dz) / (halfD * halfD) > 1.0f) continue;
                                found = 1;
                                break;
                            }
                        }
                        if (found) break;
                    }
                    if (found) break;
                }
                if (found) {
                    hit = 1;
                    break;
                }
            }
        }

        if (hit) {
            *(u32 *)(part + 0x34) |= bitCur;
        }
    }
}

s32 func_801c3050(s32 unused, void *boxPtr, void *partPtr) {
    u8 *box = (u8 *)boxPtr;
    u8 *part = (u8 *)partPtr;
    u8 *mp = (u8 *)marioGetPtr();
    u8 *owner = *(u8 **)(part + 0x388);
    s32 is3d;
    f32 w2;
    f32 h2;
    Vec3 pos;
    f32 halfW;
    f32 halfH;
    f32 halfD;
    f32 fv;
    f32 h;
    s32 swapXZ;
    u16 shape;

    (void)unused;
    if (*(u32 *)(owner + 8) & 0x00080000U) {
        if (marioCheck3d()) {
            is3d = 1;
        } else {
            is3d = 0;
        }
    } else {
        is3d = (*(s32 *)(owner + 0x2ec) != 0);
    }

    w2 = 20.0f;
    h2 = 10.0f;
    if (*(u32 *)(owner + 8) & 0x00400000U) return 0;
    if (*(u32 *)(part + 0x2c) & 1U) return 0;
    if (!(*(u32 *)(owner + 8) & 0x00080000U)) {
        if (is3d == 0 && marioCheck3d()) return 0;
        if (is3d == 1 && !marioCheck3d()) return 0;
    }
    if (is3d == 0 && (*(u32 *)(part + 0x2c) & 2U)) return 0;
    if (is3d == 1 && (*(u32 *)(part + 0x2c) & 4U)) return 0;

    pos = npcPartGetWorldPos(part);
    halfW = 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
    fv = (f32)npcPartLookupAttr3(part);
    h = *(f32 *)(part + 0x40);
    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs((f64)fv) > 1.0) {
        h = fv;
    }
    halfH = __fabsf(0.5f * (h * *(f32 *)(part + 0xf8)));
    halfD = 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));

    swapXZ = 0;
    if (*(s32 *)(owner + 0x2ec) == 1 && !(*(u32 *)(owner + 8) & 0x00080000U)) {
        if (!(*(u32 *)(owner + 0x10) & 3U) || *(s32 *)(owner + 0x2f8) != 3) {
            swapXZ = 1;
        }
    }

    if (!camCheck3d(*(s32 *)(mp + 0x120))) {
        if (__fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180), 90.0f)) < 45.0f ||
            __fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180), 270.0f)) < 45.0f) {
            if (swapXZ) swapXZ = 0;
            else swapXZ = 1;
        }
    } else {
        if (__fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180), 180.0f)) < 45.0f ||
            __fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180), 0.0f)) < 45.0f) {
            swapXZ = !swapXZ;
        }
    }

    shape = *(u16 *)(part + 2);
    if (shape != 3 && shape != 2) {
        if (swapXZ) {
            f32 tmp = halfW;
            halfW = halfD;
            halfD = tmp;
        }
        if (*(f32 *)(box + 0x14) - 0.5f * w2 > pos.x + halfW) return 0;
        if (pos.x - halfW > *(f32 *)(box + 0x14) + 0.5f * w2) return 0;
        if (*(f32 *)(box + 0x18) + h2 < pos.y - halfH) return 0;
        if (*(f32 *)(box + 0x18) > pos.y + halfH) return 0;
        if (is3d == 1) {
            if (*(f32 *)(box + 0x1c) > pos.z + halfD) return 0;
            if (pos.z - halfD > 10.0f + *(f32 *)(box + 0x1c)) return 0;
        }
    } else {
        f32 r = (halfW + halfH) * 0.5f + ((0.5f * w2 + 0.5f * h2) * 0.5f);
        Vec3 c = *(Vec3 *)(box + 0x14);
        f32 distSq;
        c.y += 0.5f * h2;
        c.z += 2.0f;
        if (is3d == 0) {
            if (swapXZ) {
                f32 dy = c.y - pos.y;
                f32 dz = c.z - pos.z;
                distSq = dz * dz + dy * dy;
            } else {
                f32 dy = c.y - pos.y;
                f32 dx = c.x - pos.x;
                distSq = dx * dx + dy * dy;
            }
        } else {
            f32 dy = c.y - pos.y;
            f32 dz = c.z - pos.z;
            f32 dx = c.x - pos.x;
            distSq = dz * dz + (dx * dx + dy * dy);
        }
        if ((f32)sqrt((f64)distSq) > r) return 0;
    }
    return 1;
}

s32 func_801cc150(u8 *npc, u8 *part, Vec3 *pos, s32 dmg, s32 attr, u32 flags) {
    u8 *mp = (u8 *)marioGetPtr();

    if ((func_8016bba4() || func_80158930()) && !(flags & 2U)) {
        if (npc != NULL && *(f32 *)(npc + 0x680) <= 0.0f && *(void **)(npc + 0x684) != NULL) {
            Vec3 p2;
            ((void (*)(u8 *, u8 *, Vec3 *))(*(void **)(npc + 0x684)))(npc, part, pos);
            spsndSFXOn(lbl_80339c04 + 0x71);
            p2 = npcPartGetWorldPos(part);
            func_802500b0(0, p2.x, p2.y, p2.z);
        }
        return 0;
    }

    if (!(flags & 1U)) {
        u8 *mp2 = (u8 *)marioGetPtr();
        s32 cond = func_80149680() ? (*(s32 *)(mp2 + 0x1344) < 0xa) : 0;
        if (cond) {
            if (npc != NULL && *(f32 *)(npc + 0x668) <= 0.0f && *(void **)(npc + 0x66c) != NULL) {
                s32 sfx;
                ((void (*)(u8 *, u8 *, Vec3 *))(*(void **)(npc + 0x66c)))(npc, part, pos);
                sfx = spsndSFXOn_3D(lbl_80339c04 + 0x88, pos);
                if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                    spsndSFX_flagOn(sfx, 0x400);
                }
            }
            return 0;
        }
    }

    if (!(flags & 4U) && (*(u32 *)(mp + 0x10) & 0x80U) && !(*(u32 *)(part + 0x30) & 0x10000U)) {
        s32 hit = 0;
        if (*(f32 *)(npc + 0x634) <= 0.0f && *(s32 *)(npc + 0x620) == 0x2b) {
            return 0;
        }
        if (*(f32 *)(npc + 0x634) <= 0.0f) {
            u16 partId = *(u16 *)part;
            s32 defVal = 0;
            u32 defAttr = 0;
            u8 *p = *(u8 **)(npc + 0x714);
            *(f32 *)(npc + 0x634) = 1.0f;
            if (p == NULL) {
                __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
            } else {
                while (p != NULL) {
                    if (*(u16 *)p == partId) break;
                    p = *(u8 **)(p + 0x390);
                }
                if (p == NULL) {
                    __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
                } else if (*(u8 **)(p + 0x4c) == NULL) {
                    __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24);
                } else {
                    npcGetDefense(*(u8 **)(p + 0x4c), 0x2b, &defVal, &defAttr);
                }
            }
            if (!(defAttr & 5U)) {
                defVal += (pouchGetLevel() - *(s32 *)(npc + 0x61c)) * 3;
                if (irand(0x63) < defVal) {
                    hit = 1;
                }
            }
        }
        if (hit) {
            Vec3 p3 = npcPartGetWorldPos(part);
            s32 is3d;
            *(f32 *)(npc + 0x634) = 1.0f;
            if (*(void **)(npc + 0x69c) != NULL) {
                ((void (*)(u8 *, u8 *, Vec3 *))(*(void **)(npc + 0x69c)))(npc, part, &p3);
            }
            if (*(u32 *)(npc + 8) & 0x00080000U) {
                if (marioCheck3d()) is3d = 1;
                else is3d = 0;
            } else {
                is3d = (*(s32 *)(npc + 0x2ec) != 0);
            }
            func_801c65e8(0, func_801c2480((NpcEntry *)npc, is3d), 0x1e, 0, 0x20, 0);
            return 0;
        }
    }

    if (pos != NULL) {
        marioTakeDamage(pos, dmg, attr);
    } else {
        marioTakeDamage(NULL, dmg, attr);
    }
    return 1;
}

u8 *npcEntryFromTemplate(u8 *tmpl) {
    u8 *npc;
    u8 *tribe;
    f32 ang;
    u8 *p0;

    if (*(void **)(tmpl + 0xc) != NULL && !((s32 (*)(void))(*(void **)(tmpl + 0xc)))()) {
        return NULL;
    }

    tribe = (u8 *)&lbl_8043bf30[*(s32 *)(tmpl + 0x14)];
    npc = (u8 *)npcEntry(*(const char **)(tmpl + 0x18), *(const char **)(tribe + 0), *(s32 *)(tmpl + 4),
                         !(*(u32 *)(tmpl + 0x2c) & 0x00040000U));
    *(s32 *)(npc + 0x49c) = *(s32 *)(tmpl + 0x14);
    *(s32 *)(npc + 0x4a0) = *(s32 *)(tmpl + 0x14);
    *(f32 *)(npc + 0x2a0) = *(f32 *)(tmpl + 0x20);
    *(f32 *)(npc + 0x2a4) = *(f32 *)(tmpl + 0x24);
    *(f32 *)(npc + 0x2a8) = *(f32 *)(tmpl + 0x28);
    *(f32 *)(npc + 0x2bc) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(npc + 0x2c0) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(npc + 0x2c4) = *(f32 *)(npc + 0x2a8);
    *(f32 *)(npc + 0x2c8) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(npc + 0x2cc) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(npc + 0x2d0) = *(f32 *)(npc + 0x2a8);
    *(f32 *)(npc + 0x2e0) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(npc + 0x2e4) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(npc + 0x2e8) = *(f32 *)(npc + 0x2a8);
    *(u32 *)(npc + 0x8c) = *(u32 *)(tribe + 4);
    *(f32 *)(npc + 0x39c) = (f32)*(s16 *)(tribe + 0xe);
    *(f32 *)(npc + 0x3a0) = (f32)*(s16 *)(tribe + 0x10);
    *(f32 *)(npc + 0x3a4) = (f32)*(s16 *)(tribe + 0x12);
    *(f32 *)(npc + 0x4bc) = 0.5f * *(f32 *)(npc + 0x39c);
    *(s32 *)(npc + 0x4ec) = *(u8 *)(tribe + 0x18);
    *(s32 *)(npc + 0x4f0) = *(u8 *)(tribe + 0x18);
    *(s32 *)(npc + 0x61c) = *(s16 *)(tribe + 0xc);
    *(u32 *)(npc + 8) |= *(u32 *)(tmpl + 0x2c);
    *(u32 *)(npc + 0x478) = *(u32 *)(tribe + 0x54);
    *(u32 *)(npc + 0x348) = *(u32 *)(tmpl + 0x34);
    *(u32 *)(npc + 0x360) = *(u32 *)(tmpl + 0x38);
    *(u32 *)(npc + 0x364) = *(u32 *)(tmpl + 0x3c);
    *(u32 *)(npc + 0x368) = *(u32 *)(tmpl + 0x40);
    *(u32 *)(npc + 0x36c) = *(u32 *)(tmpl + 0x44);
    *(u32 *)(npc + 0x374) = *(u32 *)(tmpl + 0x48);
    *(u32 *)(npc + 0x378) = *(u32 *)(tmpl + 0x4c);
    *(u32 *)(npc + 0x37c) = *(u32 *)(tmpl + 0x50);
    *(u32 *)(npc + 0x398) = 0;
    *(u32 *)(npc + 0x370) = *(u32 *)(tmpl + 0x54);
    *(u32 *)(npc + 0x718) = *(u32 *)(tmpl + 0x58);
    *(u32 *)(npc + 0x57c) = *(u32 *)(tmpl + 0x5c);
    *(u32 *)(npc + 0x580) = *(u32 *)(tmpl + 0x60);
    *(u32 *)(npc + 0x584) = *(u32 *)(tmpl + 0x64);
    *(u32 *)(npc + 0x390) = 0;
    *(u32 *)(npc + 0x394) = 0;
    *(u32 *)(npc + 0x2f8) = 0;

    if (*(void **)(tmpl + 0x30) != NULL) {
        u8 *evt = (u8 *)evtEntry(*(void **)(tmpl + 0x30), 0, 0x20);
        *(u8 **)(evt + 0x168) = npc;
        *(u32 *)(npc + 0x390) = *(u32 *)(evt + 0x158);
    }

    *(u32 *)(npc + 0x38c) = 0;
    *(u32 *)(npc + 0x2ec) = 0;
    ang = func_80053cc8((Vec3 *)(npc + 0x2a0));
    {
        f32 grav;
        if (__fabsf(compAngle(ang, 90.0f)) < 45.0f) {
            grav = 90.0f;
        } else if (__fabsf(compAngle(ang, 270.0f)) < 45.0f) {
            grav = 270.0f;
        } else if (__fabsf(compAngle(ang, 180.0f)) < 45.0f) {
            grav = 180.0f;
        } else {
            grav = 0.0f;
        }
        *(f32 *)(npc + 0x3c8) = grav;
    }

    if (*(u8 **)(tribe + 0x1c) != NULL) {
        s32 i;
        u8 *partDef = *(u8 **)(tribe + 0x1c);
        for (i = 0; i < (s32)*(u8 *)(tribe + 0x19); i++, partDef += 0x48) {
            u8 *p = (u8 *)npcAddPart(npc, partDef);
            *(f32 *)(p + 0x37c) = *(f32 *)(tribe + 0x58);
            *(f32 *)(p + 0x380) = *(f32 *)(tribe + 0x5c);
        }
    }

    p0 = (u8 *)func_801c2480((NpcEntry *)npc, 0);
    if (p0 != NULL) {
        *(void **)(npc + 0x6f4) = *(void **)(p0 + 0x4c);
    } else {
        *(void **)(npc + 0x6f4) = NULL;
    }

    *(s32 *)(npc + 0x574) = 0;
    if (*(u16 *)(tribe + 0x4e) != 0 && irand(0x63) < *(u16 *)(tribe + 0x4e) && *(s32 **)(tribe + 0x50) != NULL) {
        s32 items[12];
        s32 count = 0;
        s32 total = 0;
        s32 (*drop)[2] = *(s32 (**)[2])(tribe + 0x50);
        s32 r;
        s32 j;
        for (count = 0; count < 12; drop++, count++) {
            total += (*drop)[1];
            items[count] = (*drop)[0];
            if (items[count] == 0) break;
        }
        if (count >= 12) {
            __assert2(lbl_80339c04 + 0x30, 0x2aa5, lbl_80339c04 + 0x3cf, lbl_80339c04 + 0x3dc);
        }
        r = irand(total - 1);
        drop = *(s32 (**)[2])(tribe + 0x50);
        for (j = 0; j < count; drop++, j++) {
            r -= (*drop)[1];
            if (r < 0) break;
        }
        *(s32 *)(npc + 0x574) = items[j];
    }

    return npc;
}

/* === Batch npcdrv 1 === */
s32 mtx_setup(s32, void *, void *, void *, s32, void *, void *, s32);
extern const char * animPoseGetCurrentAnim(s32);
extern void mapSetPaperAmbColor(void *);
extern void * dispGetCurWork(void);
extern void mapResetPaperAmbColor(void);
extern void * func_800a1260(s32, s32, s32, s32, f32, f32, f32, f32);
extern void func_800a13f0(void *, s32, void *);
extern void * func_800a82c0(s32);
extern void func_800a83a8(void *, s32, void *);
extern void * func_800b3014(s32);
extern void func_800b31ac(void *, s32, void *);

s32 func_801bde20(u8 * npc);
s32 func_801d02ac(u8 * npc, s32 status);
void func_801ceb08(u8 * npc);

static inline s32 npc_b1_get_def(s32 * tbl, s32 key) {
    s32 i;
    if (tbl == 0) {
        return 0;
    }
    for (i = 0; i < 100; i++, tbl += 2) {
        if (tbl[0] <= 0) {
            return 0;
        }
        if (tbl[0] == key) {
            return tbl[1];
        }
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return 0;
}

void npcDispSub(s32 camId, NpcEntry * npcArg, NpcPart * part, NpcAnim * animArg, s32 facingLeft, Vec3 * pos, Vec3 * basePos, s32 isXlu) {
    u8 * npc = (u8 *)npcArg;
    u8 * anim = (u8 *)animArg;
    camGetPtr(camId);
    if ((*(u32 *)(npc + 8) & 1U) && !(*(u32 *)(npc + 8) & 0x80000000U)) {
    mtx_setup(camId, npc, part, anim, facingLeft, pos, basePos, isXlu);
    {
        u8 col[4];
        *(u8 *)(anim + 0xbc) = *(u8 *)(anim + 0xb8);
        *(u8 *)(anim + 0xbd) = *(u8 *)(anim + 0xb9);
        *(u8 *)(anim + 0xbe) = *(u8 *)(anim + 0xba);
        *(u8 *)(anim + 0xbf) = *(u8 *)(anim + 0xbb);
        *(u8 *)(anim + 0xbf) = (u8)((f32)*(u8 *)(anim + 0xbb) * *(f32 *)(npc + 0x658));
        col[0] = *(u8 *)(anim + 0xbc);
        col[1] = *(u8 *)(anim + 0xbd);
        col[2] = *(u8 *)(anim + 0xbe);
        col[3] = *(u8 *)(anim + 0xbf);
        animPoseSetMaterialEvtColor(*(s32 *)anim, col);
    }
    animPoseSetFlagF0On(*(s32 *)anim, 0x2000);
    {
        const char * cur = animPoseGetCurrentAnim(*(s32 *)anim);
        s32 poseId = *(s32 *)anim;
        u32 len = strlen(cur);
        if (*(u32 *)(anim + 0x44) & 0x00040000U) {
            Vec3 sc;
            char buf[64];
            mtxGetScaleElement(anim + 0xd4, (f32 *)&sc);
            if (sc.z < 0.0f) {
                if (cur[len - 1] != 'R') {
                    sprintf(buf, lbl_80339c04 + 0x178, cur);
                    cur = buf;
                }
            } else {
                if (cur[len - 1] == 'R') {
                    strncpy(buf, cur, len - 1);
                    cur = buf;
                    *(char *)(cur + (len - 1)) = '\0';
                }
            }
            animPoseSetAnim(poseId, cur, 0);
        }
    }
    {
        u8 amb[4] = { 0xff, 0xff, 0xff, 0xff };
        mapSetPaperAmbColor(amb);
    }
    if (isXlu != 0) {
        animPoseDrawMtx(*(s32 *)anim, anim + 0xd4, 1, 0.0f, 2.0f);
        animPoseDrawMtx(*(s32 *)anim, anim + 0xd4, 2, 0.0f, 2.0f);
        animPoseDrawMtx(*(s32 *)anim, anim + 0xd4, 3, 0.0f, 2.0f);
    } else {
        switch (*(u8 *)((u8 *)dispGetCurWork() + 1)) {
        case 4:
            animPoseDrawMtx(*(s32 *)anim, anim + 0xd4, 1, 0.0f, 2.0f);
            break;
        case 7:
            animPoseDrawMtx(*(s32 *)anim, anim + 0xd4, 2, 0.0f, 2.0f);
            break;
        case 10:
        default:
            animPoseDrawMtx(*(s32 *)anim, anim + 0xd4, 3, 0.0f, 2.0f);
            break;
        }
    }
    mapResetPaperAmbColor();
    if (*(void **)(anim + 0x250) != 0) {
        ((void (*)(void *, void *, void *, s32))(*(void **)(anim + 0x250)))(npc, part, anim, facingLeft);
    }
    }
}

typedef struct NpcHitCheck {
    u8 unk_00[0x0c];
    Vec3 pos;
    Vec3 dir;
    Vec3 hitPos;
    u8 unk_30[0x0c];
    f32 dist;
    void * userData;
} NpcHitCheck;

static inline void npc_bde20_setpos0(NpcHitCheck *hc, u8 *npc) {
    Vec3 s;
    s.x = *(f32 *)(npc + 0x2a0);
    s.y = *(f32 *)(npc + 0x2a4) - 2.5f;
    s.z = *(f32 *)(npc + 0x2a8);
    hc->pos = s;
}
static inline void npc_bde20_setpos_neg(NpcHitCheck *hc, u8 *npc, f32 w) {
    Vec3 s;
    s.x = *(f32 *)(npc + 0x2a0) - 0.45f * w;
    s.y = *(f32 *)(npc + 0x2a4) - 2.5f;
    s.z = *(f32 *)(npc + 0x2a8);
    hc->pos = s;
}
static inline void npc_bde20_setpos_pos(NpcHitCheck *hc, u8 *npc, f32 w) {
    Vec3 s;
    s.x = *(f32 *)(npc + 0x2a0) + 0.45f * w;
    s.y = *(f32 *)(npc + 0x2a4) - 2.5f;
    s.z = *(f32 *)(npc + 0x2a8);
    hc->pos = s;
}

extern const u8 npcdrv_rodata_pad0[0x2a4];
const u8 npcdrv_rodata_pad0[0x2a4] = { 1 };
s32 func_801bde20(u8 * npc) {
    NpcHitCheck hc;
    f32 w = *(f32 *)(npc + 0x3a0) * *(f32 *)(npc + 0xe4);
    {
        Vec3 d = { 0.0f, 1.0f, 0.0f };
        hc.dist = 5.0f;
        npc_bde20_setpos0(&hc, npc);
        hc.dir = d;
        hc.userData = npc;
        *(void **)(npc + 0x410) = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
        if (*(void **)(npc + 0x410) != 0) {
            *(u32 *)(npc + 0x46c) = (*(u32 *)(npc + 0x46c) & ~1U) | 2U;
            *(f32 *)(npc + 0x2a4) = hc.hitPos.y;
            *(u32 *)(npc + 0x41c) = 0;
            *(u32 *)(npc + 0x418) = 0;
            *(f32 *)(npc + 0x420) = 0.0f;
            return 1;
        }
    }
    {
        Vec3 d = { 0.0f, 1.0f, 0.0f };
        hc.dist = 5.0f;
        npc_bde20_setpos_neg(&hc, npc, w);
        hc.dir = d;
        hc.userData = npc;
        *(void **)(npc + 0x410) = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
        if (*(void **)(npc + 0x410) != 0) {
            *(u32 *)(npc + 0x46c) = (*(u32 *)(npc + 0x46c) & ~1U) | 2U;
            *(f32 *)(npc + 0x2a4) = hc.hitPos.y;
            *(u32 *)(npc + 0x41c) = 0;
            *(u32 *)(npc + 0x418) = 0;
            *(f32 *)(npc + 0x420) = 0.0f;
            return 1;
        }
    }
    {
        Vec3 d = { 0.0f, 1.0f, 0.0f };
        hc.dist = 5.0f;
        npc_bde20_setpos_pos(&hc, npc, w);
        hc.dir = d;
        hc.userData = npc;
        *(void **)(npc + 0x410) = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
        if (*(void **)(npc + 0x410) != 0) {
            *(u32 *)(npc + 0x46c) = (*(u32 *)(npc + 0x46c) & ~1U) | 2U;
            *(f32 *)(npc + 0x2a4) = hc.hitPos.y;
            *(u32 *)(npc + 0x41c) = 0;
            *(u32 *)(npc + 0x418) = 0;
            *(f32 *)(npc + 0x420) = 0.0f;
            return 1;
        }
    }
    *(u32 *)(npc + 0x46c) = (*(u32 *)(npc + 0x46c) | 1U) & ~2U;
    *(u32 *)(npc + 8) &= ~0x2000U;
    {
        void (*cb)(void *) = (void (*)(void *))npc_b1_get_def(*(s32 **)(npc + 0x718), 5);
        if (cb != 0) {
            cb(npc);
        }
    }
    return 0;
}

s32 func_801d02ac(u8 * npc, s32 status) {
    u8 * tribe;
    if (*(s32 *)(npc + 0x620) == 0x30) {
        return 0;
    }
    if (*(void **)(npc + 0x628) != 0) {
        if (*(s32 *)(npc + 0x620) == 0x2a) {
            s32 sfx = spsndSFXOn_3D(lbl_80339c04 + 0x15a, (Vec3 *)(npc + 0x2a0));
            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                spsndSFX_flagOn(sfx, 0x400);
            }
        }
        effSoftDelete(*(void **)(npc + 0x628));
        *(void **)(npc + 0x628) = 0;
    }
    *(s32 *)(npc + 0x620) = status;
    tribe = (u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)];
    switch (status) {
    case 0x2a: {
        s32 sfx;
        *(f32 *)(npc + 0x624) = 0.001f * (f32)*(u16 *)(tribe + 0x42);
        *(void **)(npc + 0x628) = func_800a1260(2, 1, 0, 0, 0.0f, 0.0f, 0.0f, 1.0f);
        func_800a13f0(*(void **)(npc + 0x628), -1, npc + 0x24);
        sfx = spsndSFXOn_3D(lbl_80339c04 + 0x606, (Vec3 *)(npc + 0x2a0));
        if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
            spsndSFX_flagOn(sfx, 0x400);
        }
        break;
    }
    case 0x2b: {
        s32 sfx;
        *(f32 *)(npc + 0x624) = 0.001f * (f32)*(u16 *)(tribe + 0x44);
        *(void **)(npc + 0x628) = func_800a82c0(1);
        func_800a83a8(*(void **)(npc + 0x628), -1, npc + 0x24);
        sfx = spsndSFXOn_3D(lbl_80339c04 + 0x611, (Vec3 *)(npc + 0x2a0));
        if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
            spsndSFX_flagOn(sfx, 0x400);
        }
        break;
    }
    case 0x2d: {
        *(f32 *)(npc + 0x624) = 0.001f * (f32)*(u16 *)(tribe + 0x40);
        if (*(f32 *)((u8 *)lbl_805ae188 + 0xb40) <= 0.0f) {
            s32 sfx = spsndSFXOn_3D(lbl_80339c04 + 0x621, (Vec3 *)(npc + 0x2a0));
            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                spsndSFX_flagOn(sfx, 0x400);
            }
            *(f32 *)((u8 *)lbl_805ae188 + 0xb40) = 0.016f;
        }
        func_800b31ac(func_800b3014(2), -1, npc + 0x24);
        break;
    }
    case 0x2f: {
        *(f32 *)(npc + 0x624) = 0.001f * (f32)*(u16 *)(tribe + 0x3e);
        if (*(f32 *)((u8 *)lbl_805ae188 + 0xb44) <= 0.0f) {
            s32 sfx = spsndSFXOn_3D(lbl_80339c04 + 0x637, (Vec3 *)(npc + 0x2a0));
            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                spsndSFX_flagOn(sfx, 0x400);
            }
            *(f32 *)((u8 *)lbl_805ae188 + 0xb44) = 0.016f;
        }
        func_800b31ac(func_800b3014(1), -1, npc + 0x24);
        break;
    }
    }
    return 1;
}

void func_801ceb08(u8 * npc) {
    Vec3 oldPos = *(Vec3 *)(npc + 0x2a0);
    if (*(f32 *)(npc + 0x444) <= 0.0f) {
        return;
    }
    ((void (*)(void *))(*(void **)(npc + 0x6d4)))(npc);
    if (*(s32 *)(npc + 0x59c) != 0) {
        Vec3 z0 = { 0.0f, 0.0f, 0.0f };
        Vec3 delta = z0;
        f32 period = (f32)*(s32 *)(npc + 0x5a4) / 1000.0f;
        f32 prevY = *(f32 *)(npc + 0x5a0) * (f32)sin(0.01745329238474369f * ((360.0f * *(f32 *)(npc + 0x5a8)) / period));
        f32 newY;
        Vec3 rotDelta;
        Vec3 curMove;
        *(f32 *)(npc + 0x5a8) += *(f32 *)(npc + 0x444);
        if (*(f32 *)(npc + 0x5a8) > period) {
            *(f32 *)(npc + 0x5a8) -= period;
        }
        newY = *(f32 *)(npc + 0x5a0) * (f32)sin(0.01745329238474369f * ((360.0f * *(f32 *)(npc + 0x5a8)) / period));
        delta.y = newY - prevY;
        rotDelta = delta;
        curMove = *(Vec3 *)(npc + 0x3f0);
        if (0.0f != *(f32 *)(npc + 0x618)) {
            Mtx34 transM, rotM;
            PSMTXRotRad(rotM, 'z', 0.01745329238474369f * reviseAngle(*(f32 *)(npc + 0x618)));
            PSMTXTrans(transM, rotDelta.x, rotDelta.y, rotDelta.z);
            PSMTXConcat(rotM, transM, transM);
            rotDelta.x = transM[0][3];
            rotDelta.y = transM[1][3];
            rotDelta.z = transM[2][3];
        }
        PSVECAdd(&curMove, &rotDelta, (Vec3 *)(npc + 0x3f0));
    }
    ((void (*)(void *))(*(void **)(npc + 0x6d8)))(npc);
    *(f32 *)(npc + 0x2d4) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(npc + 0x2d8) = *(f32 *)(npc + 0x2a4);
    *(f32 *)(npc + 0x2dc) = *(f32 *)(npc + 0x2a8);
    if (*(f32 *)(npc + 0x680) && *(void **)(npc + 0x688) != 0) {
        ((void (*)(void *))(*(void **)(npc + 0x688)))(npc);
    }
    if (*(f32 *)(npc + 0x668) && *(void **)(npc + 0x670) != 0) {
        ((void (*)(void *))(*(void **)(npc + 0x670)))(npc);
    }
    if (*(f32 *)(npc + 0x698) && *(void **)(npc + 0x6a0) != 0) {
        ((void (*)(void *))(*(void **)(npc + 0x6a0)))(npc);
    }
    if (*(s32 *)(npc + 0x62c) != 0) {
        s32 t = --(*(s32 *)(npc + 0x62c));
        if (t & 1) {
            f32 shake = 5.0f * ((f32)(t / 4) * 0.125f);
            if (t & 2) {
                if (!marioCheck3d()) {
                    *(f32 *)(npc + 0x3fc) += shake;
                } else {
                    *(f32 *)(npc + 0x404) += shake;
                }
            } else {
                if (!marioCheck3d()) {
                    *(f32 *)(npc + 0x3fc) -= shake;
                } else {
                    *(f32 *)(npc + 0x404) -= shake;
                }
            }
        }
    }
    func_801bd584(npc);
    {
        Vec3 newPos = *(Vec3 *)(npc + 0x2a0);
        func_801d1580((NpcEntry *)npc, &newPos, &oldPos);
    }
    {
        Vec3 z = { 0.0f, 0.0f, 0.0f };
        *(Vec3 *)(npc + 0x3f0) = z;
    }
}

s32 func_801c45a4(s32 is3d, void * unused, void * posArg, void * partArg, void * outArg) {
    Vec3 * pos = (Vec3 *)posArg;
    Vec3 * out = (Vec3 *)outArg;
    u8 * part = (u8 *)partArg;
    u8 * anim = part + 0x54;
    u8 * owner;
    u32 partFlag;
    s32 facing;
    Vec3 center, tmpPos;
    (void)unused;

    out->x = pos->x;
    out->y = pos->y;
    out->z = pos->z;
    partFlag = *(u32 *)(part + 0x2c);
    tmpPos = *(Vec3 *)(part + 8);
    owner = *(u8 **)(part + 0x388);
    if (partFlag & 0x00200000U) {
        facing = *(s32 *)(owner + 0x508);
    } else {
        facing = *(s32 *)(part + 0x48);
    }
    if (partFlag & 0x01000000U) {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, facing, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
    } else {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, facing, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
    }
    tmpPos.x = *(f32 *)(anim + 0x138);
    tmpPos.y = *(f32 *)(anim + 0x13c);
    tmpPos.z = *(f32 *)(anim + 0x140);
    center.x = tmpPos.x;
    center.y = tmpPos.y;
    center.z = tmpPos.z;
    if ((s32)*(u16 *)(part + 2) >= 2 && (s32)*(u16 *)(part + 2) < 4) {
        f32 dy;
        f32 rx = 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
        f32 defVal = (f32)npc_b1_get_def(*(s32 **)(part + 0x50), 3);
        f32 h = *(f32 *)(part + 0x40);
        f32 ry, rz, dx;
        if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs((f64)defVal) > 1.0) {
            h = defVal;
        }
        ry = 0.5f * (h * *(f32 *)(part + 0xf8));
        rz = 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
        dx = (f32)__fabs((f64)(pos->x - center.x));
        if (dx >= rx) {
            out->y = *(f32 *)(part + 0xc);
            return 0;
        }
        if (0.0f == dx) {
            out->y = *(f32 *)(part + 0xc) + ry;
        } else {
            dy = ((f32)sqrt((f64)(rx * rx - dx * dx)) * ry) / rx;
            out->y = center.y + dy;
        }
        if (is3d != 0) {
            f32 dz = (f32)__fabs((f64)(pos->z - center.z));
            if (dz >= rz) {
                out->y = *(f32 *)(part + 0xc);
                return 0;
            }
            if (0.0f != dz) {
                f32 dy2 = ((f32)sqrt((f64)(rz * rz - dz * dz)) * ry) / rz;
                if (dy2 < dy) {
                    out->y = center.y + dy2;
                }
            }
        }
    } else {
        f32 defVal = (f32)npc_b1_get_def(*(s32 **)(part + 0x50), 3);
        f32 h = *(f32 *)(part + 0x40);
        if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs((f64)defVal) > 1.0) {
            h = defVal;
        }
        out->y = 0.5f * (h * *(f32 *)(part + 0xf8)) + center.y;
    }
    return 1;
}

typedef struct NpcGXColorB2 {
    u8 r, g, b, a;
} NpcGXColorB2;

typedef struct NpcEnemyTemplateRaw {
    u8 b0, b1, b2, b3;
    u32 w0, w1, w2, w3, w4, w5, w6;
    Vec3 pos;
    u32 w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20, w21, w22, w23, w24;
} NpcEnemyTemplateRaw;

typedef struct NpcHitCheckB2 {
    u8 unk00[0xc];
    Vec3 pos;
    Vec3 dir;
    Vec3 hitPos;
    Vec3 hitNorm;
    f32 dist;
    void *userData;
} NpcHitCheckB2;

extern void gxsubInit_Cam(void *);
extern void gxsubDrawLineSquareMtx(f32 mtx[3][4], s32, NpcGXColorB2, f32, f32);
extern void gxsubDrawDottedLine(f32 mtx[3][4], s32, NpcGXColorB2, f32, f32);
extern s32 strncmp(const char *, const char *, u32);
extern NpcEnemyTemplateRaw npcEnemyTemplates[];
extern s32 func_80170690(u8 *, Vec3 *, s32, f32, f32);
extern void *func_8009461c(s32, f32, f32, f32, f32, f32, f32);
extern void func_80094810(void *, s32, u8 *, s32);

s32 func_801b8064(u8 *mp, u8 *npc, s32 unused, s32 *outArg3, s32 *outDmg);

void func_801b5214(s32 camId, NpcEntry *npcArg, NpcAnim *partArg) {
    u8 *npc = (u8 *)npcArg;
    u8 *part = (u8 *)partArg;
    u32 flags = *(u32 *)(npc + 8);
    if (!(flags & 1U)) {
        return;
    }
    if (flags & 0x80000000U) {
        return;
    }
    if (*(s32 *)(npc + 0x3cc) != 0 && !(*(u32 *)(npc + 0x3e4) & 2U) && *(s32 *)(npc + 0x6e8) == 0) {
        f32 mtx[3][4];
        Vec3 minP, maxP, minP2, maxP2;
        f32 dy, dx, scale, inv, w, h, absDy, absDx;
        const char *mapName;

        *(s32 *)(npc + 0x6e8) = 1;
        mtx_setup(*(s32 *)(npc + 0x298), npc, 0, npc + 0x44, *(s32 *)(npc + 0x508), npc + 0x2a0, npc + 0x2a0, 0);
        func_801c4afc(npc, &minP, &maxP);
        minP2 = minP;
        maxP2 = maxP;
        if (*(void **)(npc + 0x6b4) != 0) {
            ((void (*)(u8 *, Vec3 *, Vec3 *))(*(void **)(npc + 0x6b4)))(npc, &minP2, &maxP2);
        }
        dx = 2.0f * (minP.x - minP2.x) + (maxP.x - minP.x);
        dy = (maxP.y - minP.y) + (maxP2.y - maxP.y);
        scale = *(f32 *)(npc + 0x3d0);
        inv = 1.0f - scale;
        absDx = __fabsf(dx);
        absDy = __fabsf(dy);
        h = __fabsf(maxP2.y - minP2.y);
        w = __fabsf(maxP2.x - minP2.x);
        PSMTXTrans(mtx, -0.5f * (absDx * inv), (absDy * 0.5f) * inv + absDy * 0.5f, 0.0f);
        PSMTXConcat((const f32 (*)[4])(npc + 0x118), mtx, mtx);
        gxsubInit_Cam(camGetPtr(camId));
        mapName = (const char *)(gp + 0x44);
        if ((strncmp(mapName, lbl_80339c04 + 0x17c, 2) == 0 && strcmp(mapName, lbl_80339c04 + 0x17f) != 0) ||
            strcmp(mapName, lbl_80339c04 + 0x186) == 0) {
            NpcGXColorB2 col = { 0xff, 0xff, 0xff, 0 };
            col.a = (u8)(255.0f * *(f32 *)(npc + 0x3d4));
            gxsubDrawLineSquareMtx(mtx, 10, col, w * *(f32 *)(npc + 0x3d0), h * *(f32 *)(npc + 0x3d0));
        } else {
            NpcGXColorB2 col = { 0, 0, 0, 0 };
            col.a = (u8)(255.0f * *(f32 *)(npc + 0x3d4));
            gxsubDrawLineSquareMtx(mtx, 10, col, w * *(f32 *)(npc + 0x3d0), h * *(f32 *)(npc + 0x3d0));
        }
    }
    if ((*(u32 *)(npc + 0xc) & 0x200U) && *(s32 *)(npc + 0x6ec) == 0) {
        f32 mtx[3][4];
        Vec3 minB, maxB;
        f32 minY, halfH;
        const char *mapName;

        *(s32 *)(npc + 0x6ec) = 1;
        mtx_setup(*(s32 *)(npc + 0x298), npc, 0, npc + 0x44, *(s32 *)(npc + 0x508), npc + 0x2a0, npc + 0x2a0, 0);
        func_801c4afc(npc, &minB, &maxB);
        minY = minB.y;
        if (*(void **)(npc + 0x6b4) != 0) {
            ((void (*)(u8 *, Vec3 *, Vec3 *))(*(void **)(npc + 0x6b4)))(npc, &minB, &maxB);
        }
        halfH = 0.5f * __fabsf(maxB.y - minY);
        gxsubInit_Cam(camGetPtr(camId));
        PSMTXTrans(mtx, 0.0f, halfH, 0.0f);
        PSMTXConcat((const f32 (*)[4])(part + 0xd4), mtx, mtx);
        mapName = (const char *)(gp + 0x44);
        if ((strncmp(mapName, lbl_80339c04 + 0x17c, 2) == 0 && strcmp(mapName, lbl_80339c04 + 0x17f) != 0) ||
            strcmp(mapName, lbl_80339c04 + 0x186) == 0) {
            NpcGXColorB2 col = { 0xff, 0xff, 0xff, 0xff };
            gxsubDrawDottedLine(mtx, 10, col, maxB.x - minB.x, maxB.y - minB.y);
        } else {
            NpcGXColorB2 col = { 0, 0, 0, 0xff };
            gxsubDrawDottedLine(mtx, 10, col, maxB.x - minB.x, maxB.y - minB.y);
        }
    }
}

void *npcEntryFromSetupEnemy(s32 setupId, void *posArg, s32 templateNo, void *setupDataArg) {
    Vec3 *pos = (Vec3 *)posArg;
    u8 *setupData = (u8 *)setupDataArg;
    NpcEnemyTemplateRaw tmpl;
    char nameBuf[32];
    u8 *tribe;
    u8 *npc;
    s32 dir;
    f32 ang;
    u32 tribeId;

    if (templateNo <= 0) {
        __assert2(lbl_80339c04 + 0x30, 0x2d2f, lbl_80339c04 + 0x405, lbl_80339c04 + 0x413, templateNo, templateNo);
    }
    if (templateNo >= 0x1b3) {
        __assert2(lbl_80339c04 + 0x30, 0x2d30, lbl_80339c04 + 0x434, lbl_80339c04 + 0x413, templateNo, templateNo);
    }
    tmpl = npcEnemyTemplates[templateNo];
    switch (templateNo) {
        case 0xb1:
            tribeId = *(u32 *)(setupData + 0x10) + 0x151;
            tmpl.w4 = tribeId;
            break;
        default:
            tribeId = tmpl.w4;
            break;
    }
    tribe = (u8 *)&lbl_8043bf30[tribeId];
    tmpl.pos.x = pos->x;
    tmpl.pos.y = pos->y;
    tmpl.pos.z = pos->z;
    tmpl.w0 = *(u32 *)(setupData + 0x0);
    tmpl.w22 = *(u32 *)(setupData + 0x4);
    tmpl.w23 = *(u32 *)(setupData + 0x8);
    tmpl.w24 = *(u32 *)(setupData + 0xc);
    if (tmpl.w5 == 0) {
        s32 idVal = *(s32 *)(setupData + 0x0);
        if (idVal == 0) {
            idVal = *(s32 *)((u8 *)lbl_805ae188 + 0x14);
        }
        sprintf(nameBuf, lbl_80339c04 + 0x450, idVal);
        tmpl.w5 = (u32)nameBuf;
    }
    npc = npcEntryFromTemplate((u8 *)&tmpl);
    if (npc == 0) {
        return 0;
    }
    *(s32 *)(npc + 4) = setupId;
    *(f32 *)(npc + 0x4a4) = (f32)*(s16 *)(tribe + 0x14);
    *(f32 *)(npc + 0x4a8) = (f32)*(s16 *)(tribe + 0x16);
    *(u32 *)(npc + 0x510) = *(u32 *)(setupData + 0x10);
    *(u32 *)(npc + 0x514) = *(u32 *)(setupData + 0x14);
    *(u32 *)(npc + 0x518) = *(u32 *)(setupData + 0x18);
    *(u32 *)(npc + 0x51c) = *(u32 *)(setupData + 0x1c);
    *(u32 *)(npc + 0x520) = *(u32 *)(setupData + 0x20);
    *(u32 *)(npc + 0x524) = *(u32 *)(setupData + 0x24);
    *(u32 *)(npc + 0x528) = *(u32 *)(setupData + 0x28);
    *(u32 *)(npc + 0x52c) = *(u32 *)(setupData + 0x2c);
    *(u32 *)(npc + 0x530) = *(u32 *)(setupData + 0x30);
    *(u32 *)(npc + 0x534) = *(u32 *)(setupData + 0x34);
    *(u32 *)(npc + 0x538) = *(u32 *)(setupData + 0x38);
    *(u32 *)(npc + 0x53c) = *(u32 *)(setupData + 0x3c);
    *(u32 *)(npc + 0x540) = *(u32 *)(setupData + 0x40);
    *(u32 *)(npc + 0x544) = *(u32 *)(setupData + 0x44);
    *(u32 *)(npc + 0x548) = *(u32 *)(setupData + 0x48);
    *(u32 *)(npc + 0x54c) = *(u32 *)(setupData + 0x4c);
    dir = *(s32 *)(setupData + 0x50);
    *(s32 *)(npc + 0x504) = dir;
    if (dir == 0) {
        u8 *mp = (u8 *)marioGetPtr();
        *(s32 *)(npc + 0x504) = -1;
        if (mp != 0 && *(f32 *)(npc + 0x2a0) < *(f32 *)(mp + 0x5c)) {
            *(s32 *)(npc + 0x504) = 1;
        }
    }
    dir = *(s32 *)(npc + 0x504);
    *(s32 *)(npc + 0x508) = dir;
    *(s32 *)(npc + 0x108) = dir;
    if (dir > 0) {
        *(f32 *)(npc + 0x104) = 180.0f;
    } else {
        *(f32 *)(npc + 0x104) = 0.0f;
    }
    *(s32 *)(npc + 0x2ec) = *(s32 *)(setupData + 0x54);
    ang = func_80053cc8((Vec3 *)(npc + 0x2a0));
    if (__fabsf(compAngle(ang, 90.0f)) < 45.0f) {
        ang = 90.0f;
    } else if (__fabsf(compAngle(ang, 270.0f)) < 45.0f) {
        ang = 270.0f;
    } else if (__fabsf(compAngle(ang, 180.0f)) < 45.0f) {
        ang = 180.0f;
    } else {
        ang = 0.0f;
    }
    *(f32 *)(npc + 0x3c8) = ang;
    *(u32 *)(npc + 0x598) = *(u32 *)(setupData + 0x58);
    *(f32 *)(npc + 0x618) = *(f32 *)(setupData + 0x5c);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(f32 *)(npc + 0x3c4) = 0.0f;
    } else {
        *(f32 *)(npc + 0x3c4) = 270.0f;
    }
    *(s32 *)(npc + 0x3cc) = 0;
    return npc;
}

s32 func_801b8064(u8 *mp, u8 *npc, s32 unused, s32 *outArg3, s32 *outDmg) {
    s32 is2d;
    u8 *part;
    s32 bestId;
    s32 bestPri;

    (void)unused;
    *outArg3 = 0;
    *outDmg = 0;
    switch (*(s32 *)(npc + 0x2f8)) {
        case 2:
            if (*(s32 *)(npc + 0x1c) == 0x27) {
                return 0;
            }
            break;
        case 1:
        case 3:
            break;
        default:
            return 0;
    }
    if (*(u16 *)(mp + 0x2c) != 0x10) {
        return 0;
    }
    if (*(f32 *)(npc + 0x630) > 0.0f) {
        return 0;
    }
    if (*(s32 *)(npc + 0x49c) >= 0x140 && *(s32 *)(npc + 0x49c) < 0x143) {
        u8 *carried = *(u8 **)(mp + 0x3b0);
        if (carried != 0 && *(u8 **)(carried + 0x388) == npc) {
            return 0;
        }
    }
    if (*(u32 *)(npc + 8) & 0x00080000U) {
        is2d = marioCheck3d() ? 0 : 1;
    } else {
        is2d = (*(s32 *)(npc + 0x2ec) == 0);
    }
    bestId = 0;
    bestPri = -1;
    for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
        u32 pflags;
        Vec3 posCopy;
        Vec3 partPos;
        u8 *owner;
        s32 dir;
        s32 hit;
        s32 tableVal;
        f32 radius;

        if (*(u32 *)(part + 0x2c) & 1U) {
            continue;
        }
        if (!(*(u32 *)(npc + 8) & 0x00080000U) && !(*(u32 *)(npc + 0xc) & 0x00010000U)) {
            if (marioCheck3d() != 0 && *(s32 *)(npc + 0x2ec) == 0) {
                continue;
            }
            if (marioCheck3d() == 0 && *(s32 *)(npc + 0x2ec) == 1) {
                continue;
            }
        }
        pflags = *(u32 *)(part + 0x2c);
        if (is2d) {
            if (pflags & 2U) {
                continue;
            }
        } else {
            if (pflags & 4U) {
                continue;
            }
        }
        if (*(s32 *)(part + 4) <= bestPri) {
            continue;
        }
        posCopy = *(Vec3 *)(part + 8);
        owner = *(u8 **)(part + 0x388);
        if (pflags & 0x00200000U) {
            dir = *(s32 *)(owner + 0x508);
        } else {
            dir = *(s32 *)(part + 0x48);
        }
        if (pflags & 0x01000000U) {
            func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)(part + 0x54), dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
        } else {
            func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)(part + 0x54), dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
        }
        partPos = *(Vec3 *)(part + 0x18c);
        posCopy = partPos;
        {
            s32 *tbl = *(s32 **)(part + 0x50);
            tableVal = 0;
            if (tbl != 0) {
                s32 k;
                for (k = 0; k < 100; k++, tbl += 2) {
                    if (tbl[0] <= 0) {
                        tableVal = 0;
                        break;
                    }
                    if (tbl[0] == 3) {
                        tableVal = tbl[1];
                        break;
                    }
                }
                if (k == 100) {
                    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
                    tableVal = 0;
                }
            }
        }
        radius = *(f32 *)(part + 0x40);
        if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && (f64)__fabsf((f32)tableVal) > 1.0) {
            radius = (f32)tableVal;
        }
        hit = func_80170690(mp, &partPos, is2d, *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4), radius * *(f32 *)(part + 0xf8));
        if (hit != 0) {
            u16 partId = *(u16 *)part;
            s32 defVal = 0;
            u32 defAttr = 0;
            u8 *p = *(u8 **)(npc + 0x714);
            if (p == 0) {
                __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
            } else {
                while (p != 0) {
                    if (*(u16 *)p == partId) {
                        break;
                    }
                    p = *(u8 **)(p + 0x390);
                }
                if (p == 0) {
                    __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
                } else if (*(u8 **)(p + 0x4c) == 0) {
                    __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24);
                } else {
                    npcGetDefense(*(u8 **)(p + 0x4c), 1, &defVal, &defAttr);
                }
            }
            if (defAttr & 4U) {
                hit = 0;
            }
        }
        if (hit != 0) {
            s32 dmg = marioCalcDamageToEnemy(1, *(s32 *)(npc + 0x4a0));
            *outDmg = dmg;
            if (dmg <= 0) {
                *outDmg = 0;
            }
            if (*(u32 *)(part + 0x30) & 2U) {
                bestId = *(u16 *)part;
                bestPri = *(s32 *)(part + 4);
            }
        }
    }
    return bestId;
}

void func_801d1580(NpcEntry *npcArg, Vec3 *posA, Vec3 *posB) {
    u8 *npc = (u8 *)npcArg;
    NpcHitCheckB2 hc;
    Vec3 diff;

    PSVECSubtract(posA, posB, &diff);
    if (diff.y != 0.0f) {
        if (diff.y < 0.0f) {
            Vec3 dir1 = { 0.0f, -1.0f, 0.0f };
            Vec3 dir2 = { 0.0f, 1.0f, 0.0f };
            Vec3 start1, start2;
            void *res;
            hc.dist = 1.0f + (f32)__fabs((f64)diff.y);
            start1.x = posB->x;
            start1.y = posB->y + hc.dist;
            start1.z = posB->z;
            hc.pos = start1;
            hc.dir = dir1;
            hc.userData = npc;
            res = hitCheckVecFilter(&hc, (void *)func_801cf0a0);
            if (res != 0) {
                *(void **)(npc + 0x64c) = res;
                *(u32 *)(npc + 0x46c) |= 0x20U;
                if (*(s32 *)(npc + 0x40c) == 0 && *(s32 *)(npc + 0x2f8) != 4 && *(f32 *)(npc + 0x6f8) <= 0.0f &&
                    *(s32 *)(npc + 0x49c) != 0x106 && *(s32 *)(npc + 0x49c) != 0x107 && *(s32 *)(npc + 0x49c) != 0x108) {
                    void *eff = func_8009461c(1, hc.hitPos.x, hc.hitPos.y, hc.hitPos.z, 1.0f, 1.0f, 1.0f);
                    s32 sfx;
                    func_80094810(eff, -1, npc + 0x24, 0);
                    sfx = spsndSFXOn_3D(lbl_80339c04 + 0x64b, (Vec3 *)(npc + 0x2a0));
                    if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                        spsndSFX_flagOn(sfx, 0x400);
                    }
                    *(f32 *)(npc + 0x6f8) = 0.25f;
                }
            }
            hc.dist = 1.0f + (f32)__fabs((f64)diff.y);
            start2.x = posB->x;
            start2.y = posB->y;
            start2.z = posB->z;
            hc.pos = start2;
            hc.dir = dir2;
            hc.userData = npc;
            res = hitCheckVecFilter(&hc, (void *)func_801cf0a0);
            if (res != 0) {
                *(void **)(npc + 0x64c) = res;
                *(u32 *)(npc + 0x46c) &= ~0x20U;
                *(u32 *)(npc + 0x418) = *(u32 *)(npc + 0x430);
                *(u32 *)(npc + 0x41c) = *(u32 *)(npc + 0x434);
                *(f32 *)(npc + 0x420) = *(f32 *)(npc + 0x444);
                *(f32 *)(npc + 0x3bc) = 0.0f;
                if (*(s32 *)(npc + 0x40c) == 0 && *(s32 *)(npc + 0x2f8) != 4 && *(f32 *)(npc + 0x6f8) <= 0.0f &&
                    *(s32 *)(npc + 0x49c) != 0x106 && *(s32 *)(npc + 0x49c) != 0x107 && *(s32 *)(npc + 0x49c) != 0x108) {
                    void *eff = func_8009461c(1, hc.hitPos.x, hc.hitPos.y, hc.hitPos.z, 1.0f, 1.0f, 1.0f);
                    s32 sfx;
                    func_80094810(eff, -1, npc + 0x24, 1);
                    sfx = spsndSFXOn_3D(lbl_80339c04 + 0x64b, (Vec3 *)(npc + 0x2a0));
                    if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                        spsndSFX_flagOn(sfx, 0x400);
                    }
                    *(f32 *)(npc + 0x6f8) = 0.25f;
                }
            }
        } else {
            Vec3 dir3 = { 0.0f, 1.0f, 0.0f };
            Vec3 dir4 = { 0.0f, -1.0f, 0.0f };
            Vec3 start3, start4;
            void *res;
            hc.dist = 1.0f + (f32)__fabs((f64)diff.y);
            start3.x = posB->x;
            start3.y = posB->y - hc.dist;
            start3.z = posB->z;
            hc.pos = start3;
            hc.dir = dir3;
            hc.userData = npc;
            res = hitCheckVecFilter(&hc, (void *)func_801cf0a0);
            if (res != 0) {
                *(void **)(npc + 0x64c) = res;
                *(u32 *)(npc + 0x46c) |= 0x20U;
                if (*(s32 *)(npc + 0x40c) == 0 && *(s32 *)(npc + 0x2f8) != 4 && *(f32 *)(npc + 0x6f8) <= 0.0f &&
                    *(s32 *)(npc + 0x49c) != 0x106 && *(s32 *)(npc + 0x49c) != 0x107 && *(s32 *)(npc + 0x49c) != 0x108) {
                    void *eff = func_8009461c(1, hc.hitPos.x, hc.hitPos.y, hc.hitPos.z, 1.0f, 1.0f, 1.0f);
                    s32 sfx;
                    func_80094810(eff, -1, npc + 0x24, 1);
                    sfx = spsndSFXOn_3D(lbl_80339c04 + 0x64b, (Vec3 *)(npc + 0x2a0));
                    if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                        spsndSFX_flagOn(sfx, 0x400);
                    }
                    *(f32 *)(npc + 0x6f8) = 0.25f;
                }
            }
            hc.dist = 1.0f + (f32)__fabs((f64)diff.y);
            start4.x = posB->x;
            start4.y = posB->y;
            start4.z = posB->z;
            hc.pos = start4;
            hc.dir = dir4;
            hc.userData = npc;
            res = hitCheckVecFilter(&hc, (void *)func_801cf0a0);
            if (res != 0) {
                *(void **)(npc + 0x64c) = res;
                *(u32 *)(npc + 0x46c) &= ~0x20U;
                if (*(s32 *)(npc + 0x40c) == 0 && *(s32 *)(npc + 0x2f8) != 4 && *(f32 *)(npc + 0x6f8) <= 0.0f &&
                    *(s32 *)(npc + 0x49c) != 0x106 && *(s32 *)(npc + 0x49c) != 0x107 && *(s32 *)(npc + 0x49c) != 0x108) {
                    void *eff = func_8009461c(1, hc.hitPos.x, hc.hitPos.y, hc.hitPos.z, 1.0f, 1.0f, 1.0f);
                    s32 sfx;
                    func_80094810(eff, -1, npc + 0x24, 0);
                    sfx = spsndSFXOn_3D(lbl_80339c04 + 0x64b, (Vec3 *)(npc + 0x2a0));
                    if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                        spsndSFX_flagOn(sfx, 0x400);
                    }
                    *(f32 *)(npc + 0x6f8) = 0.25f;
                }
            }
        }
    }
    if (!(*(u32 *)(npc + 0x46c) & 0x20U)) {
        *(f32 *)(npc + 0x644) = 0.0f;
        *(f32 *)(npc + 0x648) = 0.0f;
    }
}

extern const f64 lbl_80338b80;
extern const f64 lbl_80338b88;

s32 mtx_setup(s32 camId, void *npcArg, void *partArg, void *animArg, s32 dir, void *posArg, void *basePosArg, s32 unused) {
    u8 *npc = (u8 *)npcArg;
    u8 *part = (u8 *)partArg;
    u8 *anim = (u8 *)animArg;
    Vec3 pos = *(Vec3 *)posArg;
    Vec3 basePos = *(Vec3 *)basePosArg;
    s32 ret = 0;
    u8 *cam = (u8 *)camGetPtr(5);
    s32 isPartMode = 0;
    f32 (*mtx)[4] = (f32 (*)[4])(anim + 0xd4);
    f32 mtxTrans[3][4];
    f32 mtxFaceY[3][4];
    f32 mtxScale2[3][4];
    f32 mtxFlipZ[3][4];
    f32 mtxScaleOrigNeg[3][4];
    f32 mtxScaleOrigPos[3][4];
    f32 mtxOffPos[3][4];
    f32 mtxOffNeg[3][4];
    f32 mtxRotX1[3][4];
    f32 mtxRotY1[3][4];
    f32 mtxRotZ1[3][4];
    f32 mtxRotOrigNeg1[3][4];
    f32 mtxRotOrigPos1[3][4];
    f32 mtxPivRot[3][4];
    f32 mtxPivNeg[3][4];
    f32 mtxPivPos[3][4];
    f32 mtxRotX2[3][4];
    f32 mtxRotY2[3][4];
    f32 mtxRotZ2[3][4];
    f32 mtxRotOrigNeg2[3][4];
    f32 mtxRotOrigPos2[3][4];
    f32 mtxRotX3[3][4];
    f32 mtxRotY3[3][4];
    f32 mtxRotZ3[3][4];
    f32 mtxRotOrigNeg3[3][4];
    f32 mtxRotOrigPos3[3][4];
    f32 mtxCam1[3][4];
    f32 mtxCam2[3][4];
    f32 mtxGrav[3][4];
    Vec3 offset;
    f32 faceAngle;
    f32 checkAng;

    (void)unused;

    if (part != 0 && (*(u32 *)(part + 0x2c) & 0x01000000U)) {
        isPartMode = 1;
    }

    if (*(u32 *)(gp + 0x14) != *(u32 *)(anim + 0xd0)) {
        PSMTXTrans(mtxScaleOrigNeg, -*(f32 *)(anim + 0x64), -*(f32 *)(anim + 0x68), -*(f32 *)(anim + 0x6c));
        PSMTXTrans(mtxScaleOrigPos, *(f32 *)(anim + 0x64), *(f32 *)(anim + 0x68), *(f32 *)(anim + 0x6c));
        PSMTXScale(mtx, *(f32 *)(anim + 0xac), *(f32 *)(anim + 0xb0), *(f32 *)(anim + 0xb4));
        PSMTXScale(mtxScale2, *(f32 *)(anim + 0xa0), *(f32 *)(anim + 0xa4), *(f32 *)(anim + 0xa8));
        PSMTXConcat(mtxScaleOrigNeg, mtx, mtx);
        PSMTXConcat(mtxScale2, mtx, mtx);
        PSMTXConcat(mtxScaleOrigPos, mtx, mtx);

        PSMTXTrans(mtxRotOrigNeg1, -*(f32 *)(anim + 0x94), -*(f32 *)(anim + 0x98), -*(f32 *)(anim + 0x9c));
        PSMTXTrans(mtxRotOrigPos1, *(f32 *)(anim + 0x94), *(f32 *)(anim + 0x98), *(f32 *)(anim + 0x9c));
        PSMTXRotRad(mtxRotX1, 'x', 0.01745329238474369f * *(f32 *)(anim + 0x88));
        PSMTXRotRad(mtxRotY1, 'y', 0.01745329238474369f * *(f32 *)(anim + 0x8c));
        PSMTXRotRad(mtxRotZ1, 'z', 0.01745329238474369f * *(f32 *)(anim + 0x90));
        PSMTXConcat(mtxRotOrigNeg1, mtx, mtx);
        switch (*(u8 *)(anim + 0xcc)) {
            case 3:
                PSMTXConcat(mtxRotY1, mtx, mtx);
                PSMTXConcat(mtxRotZ1, mtx, mtx);
                PSMTXConcat(mtxRotX1, mtx, mtx);
                break;
            case 2:
                PSMTXConcat(mtxRotX1, mtx, mtx);
                PSMTXConcat(mtxRotY1, mtx, mtx);
                PSMTXConcat(mtxRotZ1, mtx, mtx);
                break;
            case 1:
                PSMTXConcat(mtxRotZ1, mtx, mtx);
                PSMTXConcat(mtxRotX1, mtx, mtx);
                PSMTXConcat(mtxRotY1, mtx, mtx);
                break;
            case 0:
            default:
                PSMTXConcat(mtxRotZ1, mtx, mtx);
                PSMTXConcat(mtxRotY1, mtx, mtx);
                PSMTXConcat(mtxRotX1, mtx, mtx);
                break;
        }
        PSMTXConcat(mtxRotOrigPos1, mtx, mtx);

        if (isPartMode) {
            offset = (Vec3){0};
            PSMTXTrans(mtxOffNeg, -offset.x, -offset.y, -offset.z);
            PSMTXTrans(mtxOffPos, offset.x, offset.y, offset.z);
            PSMTXConcat(mtxOffPos, mtx, mtx);
        } else {
            pos.x += -*(f32 *)(anim + 0x4c);
            pos.y += *(f32 *)(anim + 0x50);
            pos.z += -*(f32 *)(anim + 0x54);
            if (*(u32 *)(anim + 0x44) & 0x00010000U) {
                pos.z += -4.0f;
            }
            if (*(u32 *)(anim + 0x44) & 0x00020000U) {
                pos.z += -2.0f;
                pos.y = (f32)(pos.y + lbl_80338b80);
            }
            if (*(u32 *)(anim + 0x44) & 0x00080000U) {
                pos.z += -2.0f;
                pos.y = (f32)(pos.y + lbl_80338b88);
            }
            if (part != 0) {
                pos.x -= *(f32 *)(part + 0x20) * (f32)*(s32 *)(*(u8 **)(part + 0x388) + 0x508);
                pos.y -= *(f32 *)(part + 0x24);
                pos.z -= *(f32 *)(part + 0x28);
                pos.x += -*(f32 *)(part + 0x20);
                pos.y += *(f32 *)(part + 0x24);
                pos.z += -*(f32 *)(part + 0x28);
            }
            PSVECSubtract(&pos, &basePos, &offset);
            if (*(u32 *)(anim + 0x44) & 0x00001000U) {
                offset = (Vec3){0};
            }
            PSMTXTrans(mtxOffNeg, -offset.x, -offset.y, -offset.z);
            PSMTXTrans(mtxOffPos, offset.x, offset.y, offset.z);
            PSMTXConcat(mtxOffPos, mtx, mtx);
        }

        if (!isPartMode) {
            Vec3 pivot;
            pivot = (Vec3){0, *(f32 *)(npc + 0x4bc) * *(f32 *)(npc + 0xe8), 0};
            f32 ang;
            if (*(u32 *)(anim + 0x44) & 0x00001000U) {
                pivot = (Vec3){0};
            }
            PSMTXTrans(mtxPivNeg, -pivot.x, -pivot.y, pivot.z);
            PSMTXTrans(mtxPivPos, pivot.x, pivot.y, pivot.z);
            ang = reviseAngle(reviseAngle(*(f32 *)(npc + 0x4d0) + *(f32 *)(npc + 0x4b0) + *(f32 *)(npc + 0x4b8)));
            PSMTXRotRad(mtxPivRot, 'z', 0.01745329238474369f * ang);
            PSMTXConcat(mtxPivNeg, mtx, mtx);
            PSMTXConcat(mtxPivRot, mtx, mtx);
            PSMTXConcat(mtxPivPos, mtx, mtx);
        }

        if (!(*(u32 *)(anim + 0x44) & 0x01000000U)) {
            if (*(u32 *)(anim + 0x44) & 0x00000020U) {
                faceAngle = *(f32 *)(anim + 0xc0);
            } else if (dir > 0) {
                faceAngle = 180.0f;
            } else {
                faceAngle = 0.0f;
            }
        } else {
            faceAngle = 0.0f;
        }

        if (!(*(u32 *)(anim + 0x44) & 0x04000000U)) {
            faceAngle += *(f32 *)(npc + 0x4e8);
        }
        faceAngle += *(f32 *)(npc + 0x3c4);
        {
            f32 flipAng = reviseAngle(*(f32 *)(npc + 0x3c8));
            if (flipAng >= 180.0f) {
                flipAng -= 180.0f;
            }
            faceAngle -= flipAng;
        }
        faceAngle += *(f32 *)(npc + 0x3e8);

        PSMTXTrans(mtxRotOrigNeg2, -*(f32 *)(anim + 0x94), -*(f32 *)(anim + 0x98), -*(f32 *)(anim + 0x9c));
        PSMTXTrans(mtxRotOrigPos2, *(f32 *)(anim + 0x94), *(f32 *)(anim + 0x98), *(f32 *)(anim + 0x9c));
        PSMTXRotRad(mtxRotX2, 'x', 0.01745329238474369f * *(f32 *)(anim + 0x7c));
        PSMTXRotRad(mtxRotY2, 'y', 0.01745329238474369f * *(f32 *)(anim + 0x80));
        PSMTXRotRad(mtxRotZ2, 'z', 0.01745329238474369f * *(f32 *)(anim + 0x84));
        PSMTXConcat(mtxRotOrigNeg2, mtx, mtx);
        switch (*(u8 *)(anim + 0xcc)) {
            case 3:
                PSMTXConcat(mtxRotY2, mtx, mtx);
                PSMTXConcat(mtxRotZ2, mtx, mtx);
                PSMTXConcat(mtxRotX2, mtx, mtx);
                break;
            case 2:
                PSMTXConcat(mtxRotX2, mtx, mtx);
                PSMTXConcat(mtxRotY2, mtx, mtx);
                PSMTXConcat(mtxRotZ2, mtx, mtx);
                break;
            case 1:
                PSMTXConcat(mtxRotZ2, mtx, mtx);
                PSMTXConcat(mtxRotX2, mtx, mtx);
                PSMTXConcat(mtxRotY2, mtx, mtx);
                break;
            case 0:
            default:
                PSMTXConcat(mtxRotZ2, mtx, mtx);
                PSMTXConcat(mtxRotY2, mtx, mtx);
                PSMTXConcat(mtxRotX2, mtx, mtx);
                break;
        }
        PSMTXConcat(mtxRotOrigPos2, mtx, mtx);

        checkAng = faceAngle + *(f32 *)(anim + 0x74);
        if (*(u32 *)(anim + 0x44) & 0x00000100U) {
            if (camCheck3d(camId)) {
                checkAng += -angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), pos.x, pos.z);
            } else {
                checkAng += -*(f32 *)((u8 *)camGetPtr(camId) + 0x180);
            }
        } else if (*(u32 *)(anim + 0x44) & 0x00000200U) {
            checkAng += -*(f32 *)((u8 *)camGetPtr(camId) + 0x180);
        }
        checkAng += angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), pos.x, pos.z);

        if (!(__fabsf(compAngle(0.0f, reviseAngle(checkAng))) <= 90.0f) && !(*(u32 *)(anim + 0x44) & 0x00000040U)) {
            PSMTXScale(mtxFlipZ, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(mtxFlipZ, mtx, mtx);
        }

        PSMTXRotRad(mtxFaceY, 'y', 0.01745329238474369f * reviseAngle(faceAngle));
        PSMTXConcat(mtxFaceY, mtx, mtx);

        PSMTXTrans(mtxRotOrigNeg3, -*(f32 *)(anim + 0x94), -*(f32 *)(anim + 0x98), -*(f32 *)(anim + 0x9c));
        PSMTXTrans(mtxRotOrigPos3, *(f32 *)(anim + 0x94), *(f32 *)(anim + 0x98), *(f32 *)(anim + 0x9c));
        PSMTXRotRad(mtxRotX3, 'x', 0.01745329238474369f * *(f32 *)(anim + 0x70));
        PSMTXRotRad(mtxRotY3, 'y', 0.01745329238474369f * *(f32 *)(anim + 0x74));
        PSMTXRotRad(mtxRotZ3, 'z', 0.01745329238474369f * *(f32 *)(anim + 0x78));
        PSMTXConcat(mtxRotOrigNeg3, mtx, mtx);
        switch (*(u8 *)(anim + 0xcc)) {
            case 3:
                PSMTXConcat(mtxRotY3, mtx, mtx);
                PSMTXConcat(mtxRotZ3, mtx, mtx);
                PSMTXConcat(mtxRotX3, mtx, mtx);
                break;
            case 2:
                PSMTXConcat(mtxRotX3, mtx, mtx);
                PSMTXConcat(mtxRotY3, mtx, mtx);
                PSMTXConcat(mtxRotZ3, mtx, mtx);
                break;
            case 1:
                PSMTXConcat(mtxRotZ3, mtx, mtx);
                PSMTXConcat(mtxRotX3, mtx, mtx);
                PSMTXConcat(mtxRotY3, mtx, mtx);
                break;
            case 0:
            default:
                PSMTXConcat(mtxRotZ3, mtx, mtx);
                PSMTXConcat(mtxRotY3, mtx, mtx);
                PSMTXConcat(mtxRotX3, mtx, mtx);
                break;
        }
        PSMTXConcat(mtxRotOrigPos3, mtx, mtx);

        if (*(u32 *)(anim + 0x44) & 0x00000100U) {
            if (camCheck3d(camId)) {
                PSMTXRotRad(mtxCam1, 'y', 0.01745329238474369f * -angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), pos.x, pos.z));
            } else {
                PSMTXRotRad(mtxCam1, 'y', 0.01745329238474369f * -*(f32 *)((u8 *)camGetPtr(camId) + 0x180));
            }
            PSMTXConcat(mtxCam1, mtx, mtx);
        } else if (*(u32 *)(anim + 0x44) & 0x00000200U) {
            PSMTXRotRad(mtxCam2, 'y', 0.01745329238474369f * -*(f32 *)((u8 *)camGetPtr(camId) + 0x180));
            PSMTXConcat(mtxCam2, mtx, mtx);
        }

        if (!(*(u32 *)(anim + 0x44) & 0x00100000U)) {
            PSMTXRotRad(mtxGrav, 'z', 0.01745329238474369f * *(f32 *)(npc + 0x618));
            PSMTXConcat(mtxGrav, mtx, mtx);
        }

        PSMTXConcat(mtxOffNeg, mtx, mtx);
        PSMTXTrans(mtxTrans, pos.x, pos.y, pos.z);
        PSMTXConcat(mtxTrans, mtx, mtx);

        if (isPartMode) {
            PSMTXTrans(mtxTrans, -*(f32 *)(anim + 0x4c), *(f32 *)(anim + 0x50), -*(f32 *)(anim + 0x54));
            PSMTXConcat(mtxTrans, mtx, mtx);
        }

        PSMTXTrans(mtxTrans, *(f32 *)(anim + 0x58), *(f32 *)(anim + 0x5c), *(f32 *)(anim + 0x60));
        PSMTXConcat(mtxTrans, mtx, mtx);

        *(u32 *)(anim + 0xd0) = *(u32 *)(gp + 0x14);
        ret = 1;
    }
    return ret;
}


extern s32 func_801817b8(void);
extern s32 func_80182a74(void);
extern void *evtEntryType(void *script, s32 prio, s32 flags, s32 type);
extern s32 pouchGetEnemiesDefeated(void);
extern void pouchSetEnemiesDefeated(s32 count);
extern s32 lbl_80338884[];

static inline void *func_801ad058_getCb(u8 *npc, s32 key) {
    s32 *tbl = *(s32 **)(npc + 0x718);
    s32 j;
    if (tbl == 0) {
        return 0;
    }
    for (j = 0; j < 100; j++, tbl += 2) {
        if (tbl[0] <= 0) {
            return 0;
        }
        if (tbl[0] == key) {
            return (void *)tbl[1];
        }
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return 0;
}

static inline void *func_801ad058_call6dc(u8 *npc, s32 arg) {
    void *(*fn)(u8 *, s32) = *(void *(**)(u8 *, s32))(npc + 0x6dc);
    if (fn != 0) {
        return fn(npc, arg);
    }
    return 0;
}

void func_801ad058(void);
void func_801ad058(void) {
    s32 i;
    u8 *npc = (u8 *)lbl_805ae188->entries;
    s32 triggered;
    s32 evType;
    for (i = 0; i < lbl_805ae188->num; i++, npc += 0x748) {
        if (!(*(u32 *)(npc + 8) & 1U)) {
            continue;
        }
        if (*(u32 *)(npc + 8) & 0x40000000U) {
            continue;
        }
        if (*(u32 *)(npc + 0xc) & 0x20U) {
            continue;
        }
        if (*(u32 *)(npc + 0x46c) & 0x20000U) {
            continue;
        }
        func_801aabe4((NpcEntry *)npc);
        triggered = 0;
        evType = 0;
        if (*(u32 *)((u8 *)lbl_805ae188 + 0x10) >= 0x3cU && func_801817b8() == 0 && func_80182a74() == 0) {
            if ((*(u32 *)(npc + 0x398) & 1U) && !(*(u32 *)(npc + 0x46c) & 0x10U) && !(*(u32 *)(npc + 8) & 0x800U)) {
                *(u32 *)(npc + 0x398) &= ~0x00030001U;
                *(u32 *)(npc + 8) &= ~0x20000000U;
                *(u32 *)(npc + 0x10) &= ~0x00200000U;
                func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                *(s32 *)(npc + 0x31c) = 0;
                *(s32 *)(npc + 0x320) = 0;
                if (*(s32 *)(npc + 0x394) != 0) {
                    evtDeleteID(*(s32 *)(npc + 0x394));
                }
                if (*(void **)(npc + 0x360) != 0) {
                    u8 *ev = (u8 *)evtEntry(*(void **)(npc + 0x360), 0, 0);
                    *(u8 **)(ev + 0x168) = npc;
                    triggered = 1;
                    evType = 1;
                    *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                    *(s32 *)(npc + 0x38c) = 0;
                    *(s32 *)(npc + 0x42c) = 0;
                    *(s32 *)(npc + 0x428) = 0;
                    *(u32 *)(npc + 0x10) &= ~0x02000000U;
                    if (*(s32 *)(npc + 0x2f8) != 1) {
                        *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                    }
                    if (*(s32 *)(npc + 0x2f4) == 2) {
                        *(s64 *)(npc + 0x418) = *(s64 *)(npc + 0x430);
                        *(f32 *)(npc + 0x420) = *(f32 *)(npc + 0x444);
                    }
                }
            } else if (*(u32 *)(npc + 0x398) & 2U) {
                void *script = func_801ad058_call6dc(npc, *(s32 *)(npc + 0x14));
                if (script == 0) {
                    *(u32 *)(npc + 0x398) &= ~2U;
                    goto check_400;
                } else {
                    u8 *ev;
                    *(s32 *)(npc + 0x18) = *(s32 *)(npc + 0x14);
                    *(u32 *)(npc + 8) &= ~0x20000800U;
                    func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                    *(u32 *)(npc + 0x398) &= ~0x00030002U;
                    *(u32 *)(npc + 0x10) &= ~0x00200000U;
                    if (*(s32 *)(npc + 0x394) != 0) {
                        evtDeleteID(*(s32 *)(npc + 0x394));
                    }
                    if (*(u32 *)(npc + 0x4fc) & 0x00200000U) {
                        ev = (u8 *)evtEntryType(script, 0, 0, 0);
                        *(u32 *)(npc + 0x10) |= 0x00020000U;
                    } else {
                        ev = (u8 *)evtEntryType(script, 0, 0, 0xff);
                    }
                    *(u8 **)(ev + 0x168) = npc;
                    *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                    *(s32 *)(npc + 0x42c) = 0;
                    *(s32 *)(npc + 0x428) = 0;
                    if (*(s32 *)(npc + 0x18) != 0x2c) {
                        *(s32 *)(npc + 0x4d4) = 0;
                        *(f32 *)(npc + 0x4e4) = 0.0f;
                        *(f32 *)(npc + 0x4dc) = 0.0f;
                        *(f32 *)(npc + 0x4e0) = 0.0f;
                        *(f32 *)(npc + 0x498) = 1.0f;
                    }
                    triggered = 1;
                    evType = 2;
                    *(u32 *)(npc + 0x10) &= ~0x02000000U;
                    *(s32 *)(npc + 0x14) = 0;
                    if (*(s32 *)(npc + 0x2f8) != 2) {
                        *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                    }
                    *(s64 *)(npc + 0x418) = *(s64 *)(npc + 0x430);
                    *(f32 *)(npc + 0x420) = *(f32 *)(npc + 0x444);
                }
            } else {
            check_400:
                if (*(u32 *)(npc + 0x398) & 0x400U) {
                    void *script = *(void **)(npc + 0x358);
                    if (script == 0) {
                        *(u32 *)(npc + 0x398) &= ~0x400U;
                        goto check_100;
                    } else {
                        u8 *ev;
                        *(u32 *)(npc + 8) &= ~0x20000800U;
                        func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                        *(u32 *)(npc + 0x398) &= ~0x00030400U;
                        *(u32 *)(npc + 0x10) &= ~0x00200000U;
                        if (*(s32 *)(npc + 0x394) != 0) {
                            evtDeleteID(*(s32 *)(npc + 0x394));
                        }
                        ev = (u8 *)evtEntry(script, 0, 0);
                        *(u8 **)(ev + 0x168) = npc;
                        triggered = 1;
                        evType = 0xd;
                        *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                        *(s32 *)(npc + 0x42c) = 0;
                        *(s32 *)(npc + 0x428) = 0;
                        *(s32 *)(npc + 0x4d4) = 0;
                        *(f32 *)(npc + 0x4e4) = 0.0f;
                        *(f32 *)(npc + 0x4dc) = 0.0f;
                        *(f32 *)(npc + 0x4e0) = 0.0f;
                        *(f32 *)(npc + 0x498) = 1.0f;
                        *(u32 *)(npc + 0x10) &= ~0x02000000U;
                        if (*(s32 *)(npc + 0x2f8) != 0xd) {
                            *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                        }
                    }
                } else {
                check_100:
                    if (*(u32 *)(npc + 0x398) & 0x100U) {
                        void *script = *(void **)(npc + 0x350);
                        if (script == 0) {
                            *(u32 *)(npc + 0x398) &= ~0x100U;
                            goto check_200;
                        } else {
                            u8 *ev;
                            *(u32 *)(npc + 8) &= ~0x20000800U;
                            func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                            *(u32 *)(npc + 0x398) &= ~0x00030100U;
                            *(u32 *)(npc + 0x10) &= ~0x00200000U;
                            if (*(s32 *)(npc + 0x394) != 0) {
                                evtDeleteID(*(s32 *)(npc + 0x394));
                            }
                            ev = (u8 *)evtEntry(script, 0, 0);
                            *(u8 **)(ev + 0x168) = npc;
                            triggered = 1;
                            evType = 0xb;
                            *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                            *(s32 *)(npc + 0x42c) = 0;
                            *(s32 *)(npc + 0x428) = 0;
                            *(s32 *)(npc + 0x4d4) = 0;
                            *(f32 *)(npc + 0x4e4) = 0.0f;
                            *(f32 *)(npc + 0x4dc) = 0.0f;
                            *(f32 *)(npc + 0x4e0) = 0.0f;
                            *(f32 *)(npc + 0x498) = 1.0f;
                            *(u32 *)(npc + 0x10) &= ~0x02000000U;
                            if (*(s32 *)(npc + 0x2f8) != 0xb) {
                                *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                            }
                        }
                    } else {
                    check_200:
                        if (*(u32 *)(npc + 0x398) & 0x200U) {
                            void *script = *(void **)(npc + 0x354);
                            if (script == 0) {
                                *(u32 *)(npc + 0x398) &= ~0x200U;
                                goto check_8;
                            } else {
                                u8 *ev;
                                *(s32 *)(npc + 0x18) = *(s32 *)(npc + 0x14);
                                *(u32 *)(npc + 8) &= ~0x20000800U;
                                func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                                *(u32 *)(npc + 0x398) &= ~0x00030200U;
                                *(u32 *)(npc + 0x10) &= ~0x00200000U;
                                if (*(s32 *)(npc + 0x394) != 0) {
                                    evtDeleteID(*(s32 *)(npc + 0x394));
                                }
                                ev = (u8 *)evtEntry(script, 0, 0);
                                *(u8 **)(ev + 0x168) = npc;
                                triggered = 1;
                                evType = 0xc;
                                *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                                *(s32 *)(npc + 0x42c) = 0;
                                *(s32 *)(npc + 0x428) = 0;
                                *(s32 *)(npc + 0x4d4) = 0;
                                *(f32 *)(npc + 0x4e4) = 0.0f;
                                *(f32 *)(npc + 0x4dc) = 0.0f;
                                *(f32 *)(npc + 0x4e0) = 0.0f;
                                *(f32 *)(npc + 0x498) = 1.0f;
                                *(u32 *)(npc + 0x10) &= ~0x02000000U;
                                *(s32 *)(npc + 0x14) = 0;
                                if (*(s32 *)(npc + 0x2f8) != 0xc) {
                                    *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                                }
                            }
                        } else {
                        check_8:
                            if (*(u32 *)(npc + 0x398) & 8U) {
                                *(s32 *)(npc + 0x31c) = 0;
                                *(s32 *)(npc + 0x320) = 0;
                                if (*(void **)(npc + 0x368) == 0) {
                                    *(u32 *)(npc + 0x398) &= ~8U;
                                    goto check_10;
                                } else {
                                    u8 *ev;
                                    *(s32 *)(npc + 0x18) = *(s32 *)(npc + 0x14);
                                    *(u32 *)(npc + 8) &= ~0x20000800U;
                                    func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                                    *(u32 *)(npc + 0x398) &= ~0x00030008U;
                                    *(u32 *)(npc + 0x10) &= ~0x00200000U;
                                    *(u32 *)(npc + 0x46c) &= ~0x300U;
                                    if (*(s32 *)(npc + 0x394) != 0) {
                                        evtDeleteID(*(s32 *)(npc + 0x394));
                                    }
                                    ev = (u8 *)evtEntry(*(void **)(npc + 0x368), 0, 0);
                                    *(u8 **)(ev + 0x168) = npc;
                                    triggered = 1;
                                    evType = 4;
                                    *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                                    *(s32 *)(npc + 0x42c) = 0;
                                    *(s32 *)(npc + 0x428) = 0;
                                    *(s32 *)(npc + 0x4d4) = 0;
                                    *(f32 *)(npc + 0x4e4) = 0.0f;
                                    *(f32 *)(npc + 0x4dc) = 0.0f;
                                    *(f32 *)(npc + 0x4e0) = 0.0f;
                                    *(u32 *)(npc + 0x10) &= ~0x02000000U;
                                    *(f32 *)(npc + 0x498) = 1.0f;
                                    *(s32 *)(npc + 0x14) = 0;
                                    if (*(s32 *)(npc + 0x2f8) != 4) {
                                        *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                                    }
                                }
                            } else {
                            check_10:
                                if (*(u32 *)(npc + 0x398) & 0x10U) {
                                    if (*(void **)(npc + 0x36c) == 0) {
                                        *(u32 *)(npc + 0x398) &= ~0x10U;
                                        goto check_20;
                                    } else {
                                        u8 *ev;
                                        *(s32 *)(npc + 0x18) = *(s32 *)(npc + 0x14);
                                        *(u32 *)(npc + 8) &= ~0x20000800U;
                                        func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                                        *(u32 *)(npc + 0x398) &= ~0x00030010U;
                                        *(u32 *)(npc + 0x10) |= 0x00200000U;
                                        *(u32 *)(npc + 0x46c) &= ~0x100U;
                                        if (*(s32 *)(npc + 0x394) != 0) {
                                            evtDeleteID(*(s32 *)(npc + 0x394));
                                        }
                                        ev = (u8 *)evtEntry(*(void **)(npc + 0x36c), 0, 0);
                                        *(u8 **)(ev + 0x168) = npc;
                                        triggered = 1;
                                        evType = 5;
                                        *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                                        *(s32 *)(npc + 0x42c) = 0;
                                        *(s32 *)(npc + 0x428) = 0;
                                        *(u32 *)(npc + 0x10) &= ~0x02000000U;
                                        *(s32 *)(npc + 0x314) = 0;
                                        *(f32 *)(npc + 0x498) = 1.0f;
                                        *(s32 *)(npc + 0x14) = 0;
                                        if (*(s32 *)(npc + 0x2f8) != 5) {
                                            *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                                        }
                                    }
                                } else {
                                check_20:
                                    if (*(u32 *)(npc + 0x398) & 0x20U) {
                                        if (*(void **)(npc + 0x370) == 0) {
                                            *(u32 *)(npc + 0x398) &= ~0x20U;
                                            goto check_80000000;
                                        } else {
                                            u8 *ev;
                                            *(s32 *)(npc + 0x18) = *(s32 *)(npc + 0x14);
                                            *(u32 *)(npc + 8) &= ~0x20000800U;
                                            func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                                            *(u32 *)(npc + 0x398) &= ~0x00030020U;
                                            *(u32 *)(npc + 0x10) &= ~0x00200000U;
                                            *(u32 *)(npc + 0x46c) &= ~0x300U;
                                            if (*(s32 *)(npc + 0x394) != 0) {
                                                evtDeleteID(*(s32 *)(npc + 0x394));
                                            }
                                            ev = (u8 *)evtEntry(*(void **)(npc + 0x370), 0, 0);
                                            *(u8 **)(ev + 0x168) = npc;
                                            triggered = 1;
                                            evType = 3;
                                            *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                                            *(s32 *)(npc + 0x42c) = 0;
                                            *(s32 *)(npc + 0x428) = 0;
                                            *(u32 *)(npc + 0x10) &= ~0x02000000U;
                                            *(f32 *)(npc + 0x498) = 1.0f;
                                            *(s32 *)(npc + 0x14) = 0;
                                            if (*(s32 *)(npc + 0x2f8) != 3) {
                                                *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                                            }
                                        }
                                    } else {
                                    check_80000000:
                                        if (*(u32 *)(npc + 0x398) & 0x80000000U) {
                                            void *script = *(void **)(npc + 0x374);
                                            if (script == 0) {
                                                *(u32 *)(npc + 0x398) &= ~0x80000000U;
                                                goto check_40;
                                            } else {
                                                u8 *ev;
                                                *(s32 *)(npc + 0x18) = *(s32 *)(npc + 0x14);
                                                *(u32 *)(npc + 8) &= ~0x20000800U;
                                                func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                                                *(s32 *)(npc + 0x398) = 0;
                                                *(u32 *)(npc + 0x10) &= ~0x00200000U;
                                                *(u32 *)(npc + 0x46c) &= ~0x300U;
                                                if (*(s32 *)(npc + 0x394) != 0) {
                                                    evtDeleteID(*(s32 *)(npc + 0x394));
                                                }
                                                ev = (u8 *)evtEntryType(script, 0, 0, 0);
                                                *(u32 *)(npc + 0x10) |= 0x00020000U;
                                                triggered = 1;
                                                evType = 6;
                                                *(u8 **)(ev + 0x168) = npc;
                                                *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                                                *(s32 *)(npc + 0x42c) = 0;
                                                *(s32 *)(npc + 0x428) = 0;
                                                *(s32 *)(npc + 0x4d4) = 0;
                                                *(f32 *)(npc + 0x4e4) = 0.0f;
                                                *(f32 *)(npc + 0x4dc) = 0.0f;
                                                *(f32 *)(npc + 0x4e0) = 0.0f;
                                                *(u32 *)(npc + 0x10) &= ~0x02000000U;
                                                *(f32 *)(npc + 0x498) = 1.0f;
                                                *(s32 *)(npc + 0x14) = 0;
                                                if (*(s32 *)(npc + 0x2f8) != 6) {
                                                    *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                                                }
                                                if (!(*(u32 *)(npc + 8) & 0x40000U)) {
                                                    pouchSetEnemiesDefeated(pouchGetEnemiesDefeated() + 1);
                                                }
                                                if (!(*(u32 *)(npc + 8) & 0x80U)) {
                                                    u32 j;
                                                    for (j = 0; j < 0x2fU; j++) {
                                                        if (*(s32 *)(npc + 0x4a0) == lbl_80338884[j]) {
                                                            break;
                                                        }
                                                    }
                                                    if (j >= 0x2fU) {
                                                        u8 *pp = (u8 *)pouchGetPtr();
                                                        if (*(s32 *)(pp + 0x34c) != 0) {
                                                            *(s32 *)(pp + 0x34c) -= 1;
                                                        }
                                                    }
                                                }
                                            }
                                        } else {
                                        check_40:
                                            if (*(u32 *)(npc + 0x398) & 0x40U) {
                                                void *script = *(void **)(npc + 0x34c);
                                                if (script == 0) {
                                                    *(u32 *)(npc + 0x398) &= ~0x40U;
                                                    goto check_10000;
                                                } else {
                                                    u8 *ev;
                                                    *(u32 *)(npc + 8) &= ~0x20000000U;
                                                    func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                                                    *(u32 *)(npc + 0x398) &= ~0x40U;
                                                    *(u32 *)(npc + 0x10) &= ~0x00200000U;
                                                    if (*(s32 *)(npc + 0x394) != 0) {
                                                        evtDeleteID(*(s32 *)(npc + 0x394));
                                                    }
                                                    ev = (u8 *)evtEntry(script, 0, 0);
                                                    *(u8 **)(ev + 0x168) = npc;
                                                    triggered = 1;
                                                    evType = 0x10;
                                                    *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                                                    *(s32 *)(npc + 0x2f8) = 0x10;
                                                    *(s32 *)(npc + 0x42c) = 0;
                                                    *(s32 *)(npc + 0x428) = 0;
                                                    if (*(s32 *)(npc + 0x2f8) != 0x10) {
                                                        *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                                                    }
                                                }
                                            } else {
                                            check_10000:
                                                if (*(void **)(npc + 0x378) != 0 && (*(u32 *)(npc + 0x398) & 0x10000U) &&
                                                    !(*(u32 *)(npc + 0x46c) & 0x10U) && !(*(u32 *)(npc + 8) & 0x800U)) {
                                                    u8 *ev;
                                                    *(u32 *)(npc + 8) &= ~0x20000000U;
                                                    func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                                                    *(u32 *)(npc + 0x398) &= ~0x10000U;
                                                    *(u32 *)(npc + 0x10) &= ~0x00200000U;
                                                    *(s32 *)(npc + 0x31c) = 0;
                                                    *(s32 *)(npc + 0x320) = 0;
                                                    if (*(s32 *)(npc + 0x394) != 0) {
                                                        evtDeleteID(*(s32 *)(npc + 0x394));
                                                    }
                                                    ev = (u8 *)evtEntry(*(void **)(npc + 0x378), 0, 0);
                                                    *(u8 **)(ev + 0x168) = npc;
                                                    triggered = 1;
                                                    evType = -1;
                                                    *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                                                    *(s32 *)(npc + 0x38c) = 1;
                                                    *(s32 *)(npc + 0x42c) = 0;
                                                    *(s32 *)(npc + 0x428) = 0;
                                                    *(u32 *)(npc + 0x10) &= ~0x02000000U;
                                                    if (*(s32 *)(npc + 0x2f8) != 1) {
                                                        *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                                                    }
                                                    if (*(s32 *)(npc + 0x2f4) == 2) {
                                                        *(s64 *)(npc + 0x418) = *(s64 *)(npc + 0x430);
                                                        *(f32 *)(npc + 0x420) = *(f32 *)(npc + 0x444);
                                                    }
                                                } else if (*(void **)(npc + 0x37c) != 0 && (*(u32 *)(npc + 0x398) & 0x20000U) &&
                                                           !(*(u32 *)(npc + 0x46c) & 0x10U) && !(*(u32 *)(npc + 8) & 0x1000U) &&
                                                           !(*(u32 *)(npc + 8) & 0x800U)) {
                                                    u8 *ev;
                                                    *(u32 *)(npc + 8) &= ~0x20000000U;
                                                    func_801ca238((NpcEntry *)npc, (NpcAnim *)(npc + 0x44));
                                                    *(u32 *)(npc + 0x398) &= ~0x20000U;
                                                    *(u32 *)(npc + 0x10) &= ~0x00200000U;
                                                    *(s32 *)(npc + 0x31c) = 0;
                                                    *(s32 *)(npc + 0x320) = 0;
                                                    if (*(s32 *)(npc + 0x394) != 0) {
                                                        evtDeleteID(*(s32 *)(npc + 0x394));
                                                    }
                                                    ev = (u8 *)evtEntry(*(void **)(npc + 0x37c), 0, 0);
                                                    *(u8 **)(ev + 0x168) = npc;
                                                    triggered = 1;
                                                    evType = -2;
                                                    *(s32 *)(npc + 0x394) = *(s32 *)(ev + 0x158);
                                                    *(s32 *)(npc + 0x38c) = 2;
                                                    *(s32 *)(npc + 0x42c) = 0;
                                                    *(s32 *)(npc + 0x428) = 0;
                                                    *(u32 *)(npc + 0x10) &= ~0x02000000U;
                                                    if (*(s32 *)(npc + 0x2f8) != 1) {
                                                        *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                                                    }
                                                    if (*(s32 *)(npc + 0x2f4) == 2) {
                                                        *(s64 *)(npc + 0x418) = *(s64 *)(npc + 0x430);
                                                        *(f32 *)(npc + 0x420) = *(f32 *)(npc + 0x444);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (triggered != 0) {
            void (*cb)(u8 *, s32, s32);
            s32 j;
            u8 *p;
            *(u8 *)(npc + 0x5cc) = 0;
            *(f32 *)(npc + 0x5f0) = 0.0f;
            if (*(u32 *)(npc + 0x5d0) != 0xffffffffU) {
                spsndSFXOff(*(s32 *)(npc + 0x5d0));
                *(s32 *)(npc + 0x5d0) = -1;
            }
            p = npc;
            for (j = 0; j < 4; j++, p += 4) {
                if (*(u32 *)(p + 0x5ac) != 0xffffffffU && (*(u32 *)(p + 0x5bc) & 1U)) {
                    spsndSFXOff(*(s32 *)(p + 0x5ac));
                    *(s32 *)(p + 0x5ac) = -1;
                }
            }
            *(u32 *)(npc + 0x46c) &= ~0x10U;
            cb = (void (*)(u8 *, s32, s32))func_801ad058_getCb(npc, 8);
            if (cb != 0) {
                switch (evType) {
                    case 2:
                    case 6:
                    case 12:
                        cb(npc, evType, *(s32 *)(npc + 0x18));
                        break;
                    default:
                        cb(npc, evType, 0);
                        break;
                }
            }
        }
    }
}


static inline s32 func_801c5140_getParam(u8 *part, s32 key) {
    s32 *tbl = *(s32 **)(part + 0x50);
    s32 i;
    if (tbl == 0) {
        return 0;
    }
    for (i = 0; i < 100; i++, tbl += 2) {
        if (tbl[0] <= 0) {
            return 0;
        }
        if (tbl[0] == key) {
            return tbl[1];
        }
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return 0;
}

static inline f32 func_801c5140_getH(u8 *part) {
    f32 v = (f32)func_801c5140_getParam(part, 3);
    f32 h = *(f32 *)(part + 0x40);
    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabsf(v) > 1.0) {
        h = v;
    }
    return h * *(f32 *)(part + 0xf8);
}

void func_801c5140(u8 *npc, Vec3 *outMin, Vec3 *outMax);
void func_801c5140(u8 *npc, Vec3 *outMin, Vec3 *outMax) {
    u8 *part;
    f32 mtx[3][4];
    {
        Vec3 initMin = {1000000.0f, 1000000.0f, 1000000.0f};
        *outMin = initMin;
    }
    {
        Vec3 initMax = {-1000000.0f, -1000000.0f, -1000000.0f};
        *outMax = initMax;
    }

    switch (*(s32 *)(npc + 0x49c)) {
        case 0x5e:
        case 0x5f:
        case 0x8e:
        case 0x90:
        case 0x92:
        case 0x94:
        case 0x118:
        case 0x11a:
        case 0x11c:
        case 0x128:
        case 0x12c:
        case 0x131:
        case 0x1f8:
            for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
                f32 yMin, yMax, w, d, xMin, xMax, zMin, zMax;
                u32 fl = *(u32 *)(part + 0x2c);
                if (fl & 1U) continue;
                if (fl & 0x10000000U) continue;
                switch (*(u16 *)(part + 2)) {
                    case 0:
                    case 2:
                        yMin = *(f32 *)(part + 0xc);
                        {
                            f32 hh = func_801c5140_getH(part);
                            yMax = *(f32 *)(part + 0xc) + hh;
                        }
                        break;
                    default:
                        yMin = *(f32 *)(part + 0xc) - 0.5f * func_801c5140_getH(part);
                        yMax = *(f32 *)(part + 0xc) + 0.5f * func_801c5140_getH(part);
                        break;
                }
                w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
                xMin = *(f32 *)(part + 8) - 0.5f * w;
                xMax = *(f32 *)(part + 8) + 0.5f * w;
                d = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);
                zMin = *(f32 *)(part + 0x10) - 0.5f * d;
                zMax = *(f32 *)(part + 0x10) + 0.5f * d;
                if (xMin < outMin->x) outMin->x = xMin;
                if (xMax > outMax->x) outMax->x = xMax;
                if (yMin < outMin->y) outMin->y = yMin;
                if (yMax > outMax->y) outMax->y = yMax;
                if (zMin < outMin->z) outMin->z = zMin;
                if (zMax > outMax->z) outMax->z = zMax;
                break;
            }
            break;
        case 0x45:
        case 0x47:
        case 0x49:
        case 0x4b:
        case 0xa3:
        case 0xa4:
        case 0xa5:
        case 0xa6:
        case 0xa7:
        case 0xa8:
        case 0xa9:
        case 0xaa:
        case 0xab:
        case 0xaf:
        case 0xc8:
        case 0xc9:
        case 0xca:
            for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
                u32 fl = *(u32 *)(part + 0x2c);
                Vec3 pos;
                Vec3 c;
                u8 *owner;
                u8 *anim;
                s32 a6;
                f32 w, d, yMin, yMax, xMin, xMax, zMin, zMax;
                if (fl & 1U) continue;
                if (fl & 6U) continue;
                if (fl & 0x10000000U) continue;
                *(_NpcVec3Raw*)&pos = *(_NpcVec3Raw*)(part + 8);
                anim = part + 0x54;
                owner = *(u8 **)(part + 0x388);
                if (fl & 0x00200000U) {
                    a6 = *(s32 *)(owner + 0x508);
                } else {
                    a6 = *(s32 *)(part + 0x48);
                }
                if (fl & 0x01000000U) {
                    func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, a6, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
                } else {
                    func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, a6, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
                }
                d = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);
                w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
                pos = *(Vec3 *)(anim + 0x138);
                c = pos;
                switch (*(s32 *)(npc + 0x49c)) {
                    case 0xa8:
                    case 0xa9:
                    case 0xaa:
                    case 0xab:
                        if (*(s32 *)(npc + 0x2ec) == 1) {
                            f32 tmp = d;
                            d = w;
                            w = tmp;
                        }
                        break;
                }
                yMin = c.y - 0.5f * func_801c5140_getH(part);
                yMax = c.y + 0.5f * func_801c5140_getH(part);
                xMin = c.x - 0.5f * w;
                xMax = c.x + 0.5f * w;
                zMin = c.z - 0.5f * d;
                zMax = c.z + 0.5f * d;
                if (xMin < outMin->x) outMin->x = xMin;
                if (xMax > outMax->x) outMax->x = xMax;
                if (yMin < outMin->y) outMin->y = yMin;
                if (yMax > outMax->y) outMax->y = yMax;
                if (zMin < outMin->z) outMin->z = zMin;
                if (zMax > outMax->z) outMax->z = zMax;
            }
            switch (*(s32 *)(npc + 0x49c)) {
                case 0xa8:
                case 0xa9:
                case 0xaa:
                case 0xab:
                    if (*(s32 *)(npc + 0x2ec) == 1) {
                Vec3 center;
                center.x = 0.5f * (outMin->x + outMax->x);
                center.y = outMin->y;
                center.z = 0.5f * (outMin->z + outMax->z);
                PSMTXRotRad(mtx, 'y', 1.5707963705062866f);
                outMin->x -= center.x;
                outMin->y -= center.y;
                outMin->z -= center.z;
                PSMTXMultVec(mtx, outMin, outMin);
                outMin->x += center.x;
                outMin->y += center.y;
                outMin->z += center.z;
                outMax->x -= center.x;
                outMax->y -= center.y;
                outMax->z -= center.z;
                PSMTXMultVec(mtx, outMax, outMax);
                outMax->x += center.x;
                outMax->y += center.y;
                outMax->z += center.z;
                {
                    f32 tz = outMin->z;
                    outMin->z = outMax->z;
                    outMax->z = tz;
                }
                    }
                    break;
            }
            break;
        case 0x20:
        case 0x7a:
        case 0x7b:
        case 0xc2:
        case 0xc4:
        case 0xc6:
        case 0x105:
        case 0x144:
        case 0x145:
        case 0x146:
            for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
                f32 yMin, yMax, w, d, xMin, xMax, zMin, zMax;
                u32 fl = *(u32 *)(part + 0x2c);
                if (fl & 1U) continue;
                if (fl & 6U) continue;
                if (fl & 0x10000000U) continue;
                switch (*(u16 *)(part + 2)) {
                    case 0:
                    case 2:
                        yMin = *(f32 *)(part + 0xc);
                        {
                            f32 hh = func_801c5140_getH(part);
                            yMax = *(f32 *)(part + 0xc) + hh;
                        }
                        break;
                    default:
                        yMin = *(f32 *)(part + 0xc) - 0.5f * func_801c5140_getH(part);
                        yMax = *(f32 *)(part + 0xc) + 0.5f * func_801c5140_getH(part);
                        break;
                }
                w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
                xMin = *(f32 *)(part + 8) - 0.5f * w;
                xMax = *(f32 *)(part + 8) + 0.5f * w;
                d = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);
                zMin = *(f32 *)(part + 0x10) - 0.5f * d;
                zMax = *(f32 *)(part + 0x10) + 0.5f * d;
                if (xMin < outMin->x) outMin->x = xMin;
                if (xMax > outMax->x) outMax->x = xMax;
                if (yMin < outMin->y) outMin->y = yMin;
                if (yMax > outMax->y) outMax->y = yMax;
                if (zMin < outMin->z) outMin->z = zMin;
                if (zMax > outMax->z) outMax->z = zMax;
            }
            break;
        case 0xb6:
        case 0xb8:
        case 0xba: {
            Vec3 center;
            for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
                u32 fl = *(u32 *)(part + 0x2c);
                f32 px, py, pz;
                if (fl & 1U) continue;
                if (fl & 0x10000000U) continue;
                px = *(f32 *)(part + 8);
                py = *(f32 *)(part + 0xc);
                pz = *(f32 *)(part + 0x10);
                if (px < outMin->x) outMin->x = px;
                if (px > outMax->x) outMax->x = px;
                if (py < outMin->y) outMin->y = py;
                if (py > outMax->y) outMax->y = py;
                if (pz < outMin->z) outMin->z = pz;
                if (pz > outMax->z) outMax->z = pz;
            }
            switch ((s32)*(f32 *)(npc + 0x618)) {
                case 0:
                    center.x = 0.5f * (outMin->x + outMax->x);
                    center.y = outMin->y;
                    center.z = 0.5f * (outMin->z + outMax->z);
                    break;
                case 180:
                    center.x = 0.5f * (outMin->x + outMax->x);
                    center.y = outMax->y;
                    center.z = 0.5f * (outMin->z + outMax->z);
                    break;
                case 90:
                    center.x = outMax->x;
                    center.y = 0.5f * (outMin->y + outMax->y);
                    center.z = 0.5f * (outMin->z + outMax->z);
                    break;
                case 270:
                    center.x = outMin->x;
                    center.y = 0.5f * (outMin->y + outMax->y);
                    center.z = 0.5f * (outMin->z + outMax->z);
                    break;
            }
            {
                Vec3 initMin = {1000000.0f, 1000000.0f, 1000000.0f};
                *outMin = initMin;
            }
            {
                Vec3 initMax = {-1000000.0f, -1000000.0f, -1000000.0f};
                *outMax = initMax;
            }
            PSMTXRotRad(mtx, 'z', 0.01745329238474369f * -*(f32 *)(npc + 0x618));
            for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
                u32 fl = *(u32 *)(part + 0x2c);
                Vec3 v;
                f32 yMin, yMax, w, d, cx, cz, xMin, xMax, zMin, zMax;
                if (fl & 1U) continue;
                if (fl & 0x10000000U) continue;
                v.x = *(f32 *)(part + 8) - center.x;
                v.y = *(f32 *)(part + 0xc) - center.y;
                v.z = *(f32 *)(part + 0x10) - center.z;
                PSMTXMultVec(mtx, &v, &v);
                switch (*(u16 *)(part + 2)) {
                    case 0:
                    case 2:
                        yMin = center.y + v.y;
                        {
                            f32 hh = func_801c5140_getH(part);
                            yMax = (center.y + v.y) + hh;
                        }
                        break;
                    default:
                        yMin = (center.y + v.y) - 0.5f * func_801c5140_getH(part);
                        yMax = (center.y + v.y) + 0.5f * func_801c5140_getH(part);
                        break;
                }
                w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
                cx = center.x + v.x;
                d = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);
                cz = center.z + v.z;
                xMin = cx - 0.5f * w;
                xMax = cx + 0.5f * w;
                zMin = cz - 0.5f * d;
                zMax = cz + 0.5f * d;
                if (xMin < outMin->x) outMin->x = xMin;
                if (xMax > outMax->x) outMax->x = xMax;
                if (yMin < outMin->y) outMin->y = yMin;
                if (yMax > outMax->y) outMax->y = yMax;
                if (zMin < outMin->z) outMin->z = zMin;
                if (zMax > outMax->z) outMax->z = zMax;
            }
            break;
        }
        default:
            for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
                u32 fl = *(u32 *)(part + 0x2c);
                Vec3 pos;
                Vec3 c;
                u8 *owner;
                u8 *anim;
                s32 a6;
                f32 hw, hh, hd, xMin, xMax, yMin, yMax, zMin, zMax;
                if (fl & 1U) continue;
                if (fl & 0x10000000U) continue;
                *(_NpcVec3Raw*)&pos = *(_NpcVec3Raw*)(part + 8);
                anim = part + 0x54;
                owner = *(u8 **)(part + 0x388);
                if (fl & 0x00200000U) {
                    a6 = *(s32 *)(owner + 0x508);
                } else {
                    a6 = *(s32 *)(part + 0x48);
                }
                if (fl & 0x01000000U) {
                    func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, a6, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
                } else {
                    func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, a6, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
                }
                hw = 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));
                pos = *(Vec3 *)(anim + 0x138);
                c = pos;
                hh = 0.5f * func_801c5140_getH(part);
                hd = 0.5f * (*(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc));
                xMin = c.x - hw;
                xMax = c.x + hw;
                yMin = c.y - hh;
                yMax = c.y + hh;
                zMin = c.z - hd;
                zMax = c.z + hd;
                if (xMin < outMin->x) outMin->x = xMin;
                if (xMax > outMax->x) outMax->x = xMax;
                if (yMin < outMin->y) outMin->y = yMin;
                if (yMax > outMax->y) outMax->y = yMax;
                if (zMin < outMin->z) outMin->z = zMin;
                if (zMax > outMax->z) outMax->z = zMax;
            }
            break;
    }
}

#ifdef __cplusplus
}
#endif


extern "C" s32 func_80171dc4(void);

static f32 npcGetPartHeight_801c3d94(u8 *part) {
    f32 v = (f32)npcSearchTbl(*(s32 **)(part + 0x50), 3);
    f32 h = *(f32 *)(part + 0x40);
    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs(v) > 1.0) {
        h = v;
    }
    return h;
}

static inline u8 *npcFindPartById_801c3d94(u8 *p, s32 id) {
    while (p != NULL) {
        if (*(u16 *)p == id) {
            return p;
        }
        p = *(u8 **)(p + 0x390);
    }
    return NULL;
}

void *func_801c3d94(void *mp_void, NpcPart *part_ptr, void *flag_void, void *unused) {
    u8 *mp = (u8 *)mp_void;
    u8 *part = (u8 *)part_ptr;
    s32 flag = (s32)flag_void;
    u8 *owner = *(u8 **)(part + 0x388);
    u32 f30;
    s32 def1;
    u32 def2;
    Vec3 p2;
    Vec3 pos;
    u8 *anim;
    u32 f2c;
    u8 *ow;
    s32 dir;
    u16 kind;

    (void)unused;

    if (*(u32 *)(part + 0x2c) & 1U) {
        return NULL;
    }
    if (marioCheck3d() == 0) {
        if (*(u32 *)(part + 0x2c) & 2U) {
            return NULL;
        }
    } else {
        if (*(u32 *)(part + 0x2c) & 4U) {
            return NULL;
        }
    }
    f30 = *(u32 *)(part + 0x30);
    if (f30 & 0x00000800U) {
        return NULL;
    }
    if (flag == 0) {
        if (!(f30 & 0x00000400U)) {
            return NULL;
        }
        if ((f30 & 0x00002000U) && *(u16 *)(mp + 0x2c) == 0xe && func_80171dc4() == 0) {
            return NULL;
        }
    }
    {
        s32 id = *(u16 *)part;
        u8 *p = *(u8 **)(owner + 0x714);
        def1 = 0;
        def2 = 0;
        if (p == NULL) {
            __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        } else {
            p = npcFindPartById_801c3d94(p, id);
            if (p == NULL) {
                __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
            } else if (*(void **)(p + 0x4c) == NULL) {
                __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, owner + 0x24);
            } else {
                npcGetDefense(*(u8 **)(p + 0x4c), 2, &def1, &def2);
            }
        }
    }
    if (def2 & 4U) {
        return NULL;
    }
    if (*(u32 *)(part + 0x30) & 4U) {
        return NULL;
    }

    f2c = *(u32 *)(part + 0x2c);
    anim = part + 0x54;
    *(_NpcVec3Raw*)&pos = *(_NpcVec3Raw*)(part + 8);
    ow = *(u8 **)(part + 0x388);
    dir = (f2c & 0x00200000U) ? *(s32 *)(ow + 0x508) : *(s32 *)(part + 0x48);
    if (f2c & 0x01000000U) {
        func_801b4514((NpcEntry *)ow, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(part + 8), (Vec3 *)(ow + 0x2a0), 0);
    } else {
        func_801b4514((NpcEntry *)ow, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(ow + 0x2a0), (Vec3 *)(ow + 0x2a0), 0);
    }

    kind = *(u16 *)(part + 2);
    pos.x = *(f32 *)(anim + 0x138);
    pos.y = *(f32 *)(anim + 0x13c);
    pos.z = *(f32 *)(anim + 0x140);
    p2 = pos;

    if (kind == 2 || kind == 3) {
        f32 dx, dy;
        if (*(f32 *)(mp + 0x60) < p2.y) {
            return NULL;
        }
        if (__fabsf(compAngle(*(f32 *)(mp + 0x170), 0.0f)) < 45.0f) {
            dx = *(f32 *)(mp + 0x5c) - p2.x;
        } else {
            dx = *(f32 *)(mp + 0x64) - p2.z;
        }
        dy = *(f32 *)(mp + 0x60) - p2.y;
        if (marioCheck3d() == 0) {
            f32 w = *(f32 *)(part + 0x3c);
            f32 h = *(f32 *)(part + 0x40);
            if (dx * dx + dy * dy > 0.5f * (0.5f * (w * w)) + 0.5f * (0.5f * (h * h))) {
                return NULL;
            }
        } else {
            f32 w = *(f32 *)(part + 0x3c);
            f32 h = *(f32 *)(part + 0x40);
            f32 d = *(f32 *)(part + 0x44);
            f32 dz = *(f32 *)(mp + 0x64) - p2.z;
            if (dz * dz + (dx * dx + dy * dy) > 0.5f * (0.5f * (d * d)) + (0.5f * (0.5f * (w * w)) + 0.5f * (0.5f * (h * h)))) {
                return NULL;
            }
        }
    } else {
        if (*(f32 *)(mp + 0x60) - 2.0f > 0.5f * (npcGetPartHeight_801c3d94(part) * *(f32 *)(part + 0xf8)) + p2.y) {
            return NULL;
        }
        if (part == *(u8 **)(mp + 0x3c0)) {
            if (*(f32 *)(mp + 0x60) < 0.05f * (npcGetPartHeight_801c3d94(part) * *(f32 *)(part + 0xf8)) + p2.y) {
                return NULL;
            }
        } else {
            if (*(f32 *)(mp + 0x60) < 0.25f * (npcGetPartHeight_801c3d94(part) * *(f32 *)(part + 0xf8)) + p2.y) {
                return NULL;
            }
        }

        if (marioCheck3d() != 0) {
            f32 w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
            if (0.5f * func_801317a0() + *(f32 *)(mp + 0x5c) < p2.x - 0.5f * w) {
                return NULL;
            }
            w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
            if (*(f32 *)(mp + 0x5c) - 0.5f * func_801317a0() > 0.5f * w + p2.x) {
                return NULL;
            }
            {
                f32 d = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);
                if (*(f32 *)(mp + 0x64) + 10.0f < p2.z - 0.5f * d) {
                    return NULL;
                }
                if (*(f32 *)(mp + 0x64) - 10.0f > 0.5f * d + p2.z) {
                    return NULL;
                }
            }
        } else if (__fabsf(compAngle(*(f32 *)(mp + 0x170), 0.0f)) < 45.0f) {
            f32 w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
            if (0.5f * func_801317a0() + *(f32 *)(mp + 0x5c) < p2.x - 0.5f * w) {
                return NULL;
            }
            w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
            if (*(f32 *)(mp + 0x5c) - 0.5f * func_801317a0() > 0.5f * w + p2.x) {
                return NULL;
            }
        } else {
            f32 w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
            if (0.5f * func_801317a0() + *(f32 *)(mp + 0x64) < p2.z - 0.5f * w) {
                return NULL;
            }
            w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
            if (*(f32 *)(mp + 0x64) - 0.5f * func_801317a0() > 0.5f * w + p2.z) {
                return NULL;
            }
        }
    }
    return part;
}

extern "C" {
extern void func_80058700(s32 a, s32 b, f32 c, f32 d, f32 e);

static inline void npc_grav_rot_z(Vec3 *v, f32 angle) {
    if (angle != 0.0f) {
        Mtx34 mRot, mTr;
        PSMTXRotRad(mRot, 'z', 0.01745329238474369f * reviseAngle(angle));
        PSMTXTrans(mTr, v->x, v->y, v->z);
        PSMTXConcat(mRot, mTr, mTr);
        v->x = mTr[0][3];
        v->y = mTr[1][3];
        v->z = mTr[2][3];
    }
}

static inline void npc_grav_add_rot(Vec3 *out, Vec3 base, Vec3 off, f32 angle) {
    npc_grav_rot_z(&off, angle);
    PSVECAdd(&base, &off, out);
}

static inline Vec3 npc_vec_y(f32 y) {
    Vec3 v = {0, 0, 0};
    v.y = y;
    return v;
}

static inline Vec3 npc_vec_xy(f32 x, f32 y) {
    Vec3 v = {0, 0, 0};
    v.x = x;
    v.y = y;
    return v;
}

static inline void npc_grav_hit_self_25(u8 *npc) {
    s32 is3d;
    marioGetPtr();
    if (*(u32 *)(npc + 8) & 0x00080000U) {
        if (marioCheck3d()) {
            is3d = 1;
        } else {
            is3d = 0;
        }
    } else {
        is3d = (*(s32 *)(npc + 0x2ec) != 0);
    }
    func_801c65e8(0, func_801c2480((NpcEntry *)npc, is3d), 0x25, 0, 0, 0);
}

void func_801cdb84(u8 *npc);
void func_801cdb84(u8 *npc) {
    NpcHitCheck hc;
    f32 moveY;
    f32 gravY;
    f32 mag;
    Vec3 move;
    Vec3 grav;
    Vec3 downDir;
    s32 flagA = 0;
    s32 flagB = 0;

    *(void **)(npc + 0x410) = NULL;
    *(void **)(npc + 0x40c) = NULL;
    if (*(u32 *)(npc + 0x46c) & 4U) {
        goto done_check;
    }

    move.x = *(f32 *)(npc + 0x3f0);
    moveY = *(f32 *)(npc + 0x3f4) + *(f32 *)(npc + 0x400);
    move.y = moveY;
    move.z = *(f32 *)(npc + 0x3f8);
    if (*(f32 *)(npc + 0x618) != 0.0f) {
        Mtx34 mTr, mRotNeg, mRotPos;
        PSMTXRotRad(mRotNeg, 'z', 0.01745329238474369f * reviseAngle(-*(f32 *)(npc + 0x618)));
        PSMTXRotRad(mRotPos, 'z', 0.01745329238474369f * *(f32 *)(npc + 0x618));
        PSMTXTrans(mTr, move.x, move.y, move.z);
        PSMTXConcat(mRotNeg, mTr, mTr);
        moveY = mTr[1][3];
        move.x = 0.0f;
        move.y = moveY;
        move.z = 0.0f;
        PSMTXTrans(mTr, 0.0f, moveY, 0.0f);
        PSMTXConcat(mRotPos, mTr, mTr);
        move.x = mTr[0][3];
        move.y = mTr[1][3];
        move.z = mTr[2][3];
    } else {
        move.x = 0.0f;
        move.z = 0.0f;
    }

    {
        Vec3 z = {0.0f, 0.0f, 0.0f};
        grav = z;
    }

    if (*(u32 *)(npc + 8) & 0x2000U) {
        if (((s32 (*)(u8 *, f32))func_801bde20)(npc, 0.0f) != 0) {
            return;
        }
    }

    *(u32 *)(npc + 0x46c) &= ~2U;
    func_801d2208(npc, &flagA, &flagB);

    if (*(s32 *)(npc + 0x2f8) == 2 && (*(u32 *)(npc + 0x4fc) & 0x00400000U)) {
        flagA = 0;
        flagB = 0;
        *(u64 *)(npc + 0x418) = *(u64 *)(npc + 0x430);
        *(f32 *)(npc + 0x420) = *(f32 *)(npc + 0x444);
    }
    if (*(u32 *)(npc + 0x46c) & 0x01000000U) {
        flagA = 0;
        flagB = 0;
        *(u64 *)(npc + 0x418) = *(u64 *)(npc + 0x430);
        *(f32 *)(npc + 0x420) = *(f32 *)(npc + 0x444);
    }

    gravY = 0.0f;
    if (flagA != 0) {
        f32 t = *(f32 *)(npc + 0x420);
        f32 prevT = t - *(f32 *)(npc + 0x444);
        if (prevT < 0.0f) {
            prevT = 0.0f;
        }
        if (flagB == 0) {
            f32 g = -686.0f * *(f32 *)(npc + 0x470);
            grav.y = *(f32 *)(npc + 0x3bc) * *(f32 *)(npc + 0x444) + g * (t * t - prevT * prevT);
            grav.y *= *(f32 *)(npc + 0x498);
        } else {
            grav.y = 50.0f * *(f32 *)(npc + 0x444);
        }
        if (*(f32 *)(npc + 0x474) > 0.0f) {
            f32 lim = -*(f32 *)(npc + 0x474) * *(f32 *)(npc + 0x444);
            if (grav.y < lim) {
                grav.y = lim;
            }
        }
        if (*(u32 *)(npc + 0x46c) & 0x00010000U) {
            f32 lim = -25.0f * *(f32 *)(npc + 0x444);
            if (grav.y < lim) {
                grav.y = lim;
            }
        }
        if (*(f32 *)(npc + 0x444) > 0.0f && (*(u32 *)(npc + 0x46c) & 0x20U) &&
            *(s32 *)(npc + 0x2f8) != 6 && *(s32 *)(npc + 0x2f8) != 7) {
            f32 dt, spd, newSpd, lim, negLim;
            if (*(f32 *)(npc + 0x644) == 0.0f) {
                *(f32 *)(npc + 0x648) = __fabsf(grav.y / *(f32 *)(npc + 0x444));
            }
            dt = *(f32 *)(npc + 0x444);
            spd = *(f32 *)(npc + 0x648);
            *(f32 *)(npc + 0x644) += dt;
            lim = -40.0f * dt;
            newSpd = spd - __fabsf(5.0f * (spd * dt));
            *(f32 *)(npc + 0x648) = newSpd;
            if (newSpd < 0.0f) {
                *(f32 *)(npc + 0x648) = 0.0f;
            }
            negLim = -*(f32 *)(npc + 0x648) * *(f32 *)(npc + 0x444);
            if (lim > negLim) {
                lim = negLim;
            }
            if (grav.y < lim) {
                grav.y = lim;
            }
            if (grav.y > -lim) {
                grav.y = -lim;
            }
        }
        gravY = grav.y;
        if (*(f32 *)(npc + 0x618) != 0.0f) {
            Mtx34 mTr, mRot;
            PSMTXRotRad(mRot, 'z', 0.01745329238474369f * *(f32 *)(npc + 0x618));
            PSMTXTrans(mTr, grav.x, grav.y, grav.z);
            PSMTXConcat(mRot, mTr, mTr);
            grav.x = mTr[0][3];
            grav.y = mTr[1][3];
            grav.z = mTr[2][3];
        }
    }

    PSVECAdd(&move, &grav, &move);
    mag = PSVecMag(&move);
    moveY += gravY;
    if (mag <= 1.0e-5f) {
        goto done_check;
    }

    {
        Vec3 d = {0.0f, -1.0f, 0.0f};
        downDir = d;
    }
    npc_grav_rot_z(&downDir, *(f32 *)(npc + 0x618));

    if (moveY > 0.0f) {
        void *hit;
        *(u32 *)(npc + 0x46c) |= 1U;
        if (*(u32 *)(npc + 8) & 0x10000000U) {
            hit = NULL;
        } else {
            Vec3 basePos;
            f32 offH = 0.8f * (*(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8));
            hc.dist = offH + (f32)__fabs(mag);
            offH += *(f32 *)(npc + 0x3ac);
            basePos = *(Vec3 *)(npc + 0x2a0);
            hc.pos = basePos;
            {
                f32 h = *(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8);
                npc_grav_add_rot(&hc.pos, hc.pos, npc_vec_y(h - offH), *(f32 *)(npc + 0x618));
            }
            {
                Vec3 upDir;
                upDir.x = -1.0f * downDir.x;
                upDir.y = -1.0f * downDir.y;
                upDir.z = -1.0f * downDir.z;
                hc.dir = upDir;
            }
            hc.userData = npc;
            hit = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
        }
        *(void **)(npc + 0x410) = hit;
        if (hit != NULL) {
            npc_grav_add_rot((Vec3 *)(npc + 0x2a0), hc.hitPos, npc_vec_y(-(*(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8))), *(f32 *)(npc + 0x618));
            *(u32 *)(npc + 0x41c) = 0;
            *(u32 *)(npc + 0x418) = 0;
            *(f32 *)(npc + 0x3bc) = 0.0f;
            goto done_check;
        }
        PSVECAdd((Vec3 *)(npc + 0x2a0), &move, (Vec3 *)(npc + 0x2a0));
        goto done_check;
    } else {
        void *hit;
        f32 offH = 0.8f * *(f32 *)(npc + 0x39c);
        if (offH > 48.0f) {
            offH = 48.0f;
        }
        hc.dist = offH + (f32)__fabs(mag);
        offH += *(f32 *)(npc + 0x3ac);
        npc_grav_add_rot(&hc.pos, *(Vec3 *)(npc + 0x2a0), npc_vec_y(offH), *(f32 *)(npc + 0x618));
        hc.dir = downDir;
        PSVECNormalize(&hc.dir, &hc.dir);
        hc.userData = npc;
        if (*(u32 *)(npc + 8) & 0x08000000U) {
            hit = NULL;
        } else {
            hit = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
            *(void **)(npc + 0x40c) = hit;
            if (hit != NULL) goto hit_floor;
            npc_grav_add_rot(&hc.pos, *(Vec3 *)(npc + 0x2a0), npc_vec_xy(0.35f * *(f32 *)(npc + 0x3a0), offH), *(f32 *)(npc + 0x618));
            hit = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
            *(void **)(npc + 0x40c) = hit;
            if (hit != NULL) goto hit_floor;
            npc_grav_add_rot(&hc.pos, *(Vec3 *)(npc + 0x2a0), npc_vec_xy(0.35f * -*(f32 *)(npc + 0x3a0), offH), *(f32 *)(npc + 0x618));
            hit = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
        }
        *(void **)(npc + 0x40c) = hit;
        if (hit != NULL) {
        hit_floor:
            if (*(u32 *)((u8 *)hit + 4) & 0x04000000U) {
                *(u32 *)(npc + 0x46c) |= 0x10000U;
            }
            *(u32 *)(npc + 0x46c) &= ~1U;
            if (*(f32 *)(npc + 0x618) == 0.0f) {
                *(f32 *)(npc + 0x2a4) = hc.hitPos.y - *(f32 *)(npc + 0x3ac);
            } else if (*(f32 *)(npc + 0x618) == 180.0f) {
                *(f32 *)(npc + 0x2a4) = hc.hitPos.y + *(f32 *)(npc + 0x3ac);
            } else if (*(f32 *)(npc + 0x618) == 90.0f) {
                *(f32 *)(npc + 0x2a0) = hc.hitPos.x + *(f32 *)(npc + 0x3ac);
            } else if (*(f32 *)(npc + 0x618) == 270.0f) {
                *(f32 *)(npc + 0x2a0) = hc.hitPos.x - *(f32 *)(npc + 0x3ac);
            } else {
                if (downDir.x != 0.0f) *(f32 *)(npc + 0x2a0) = hc.hitPos.x;
                if (downDir.y != 0.0f) *(f32 *)(npc + 0x2a4) = hc.hitPos.y;
                if (downDir.z != 0.0f) *(f32 *)(npc + 0x2a8) = hc.hitPos.z;
            }
            *(u32 *)(npc + 0x41c) = 0;
            *(u32 *)(npc + 0x418) = 0;
            if ((*(u32 *)(npc + 8) & 0x10U) || *(s32 *)(npc + 0x2f8) == 5 || *(s32 *)(npc + 0x2f8) == 2) {
                if (*(f32 *)(npc + 0x3bc) > 0.0f && *(const char **)(npc + 0x6e0) != NULL) {
                    s32 sfx = spsndSFXOn_3D(*(const char **)(npc + 0x6e0), (Vec3 *)(npc + 0x2a0));
                    if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                        spsndSFX_flagOn(sfx, 0x400);
                    }
                }
                if (*(u32 *)(npc + 0x46c) & 0x100U) {
                    *(f32 *)(npc + 0x3bc) = 0.0f;
                }
                if (*(f32 *)(npc + 0x3bc) < 0.0f) {
                    *(f32 *)(npc + 0x3bc) *= -1.0f;
                }
                *(f32 *)(npc + 0x3bc) *= 0.75f;
                if ((*(u32 *)(npc + 0x46c) & 0x200U) && *(f32 *)(npc + 0x3bc) < 150.0f) {
                    *(f32 *)(npc + 0x3bc) = 150.0f;
                    *(u32 *)(npc + 0x46c) &= ~0x200U;
                }
                if (*(f32 *)(npc + 0x3bc) < 100.0f) {
                    *(f32 *)(npc + 0x3bc) = 0.0f;
                    switch (*(s32 *)(npc + 0x2f8)) {
                        case 2:
                        case 5:
                            *(f32 *)(npc + 0x3b8) = 0.0f;
                            if (*(s32 *)(npc + 0x2f8) != 2 || *(s32 *)(npc + 0x18) == 6) {
                                if (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x18) == 6) {
                                    *(f32 *)(npc + 0xbc) = 0.0f;
                                }
                                if (*(s32 *)(npc + 0x4f0) <= 0) {
                                    *(u32 *)(npc + 0x10) |= 0x01000000U;
                                    *(s32 *)(npc + 0x14) = 0;
                                    *(s32 *)(npc + 0x2f8) = 6;
                                    *(u32 *)(npc + 0x398) |= 0x80000000U;
                                } else if (*(u32 *)(npc + 0xc) & 0x80U) {
                                    npc_grav_hit_self_25(npc);
                                } else if (*(s32 *)(npc + 0x2fc) == 1) {
                                    *(u32 *)(npc + 0x10) &= ~3U;
                                    *(u32 *)(npc + 0x398) |= 1U;
                                } else if (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x1c) == 0x25) {
                                } else if (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x1c) == 6) {
                                    npc_grav_hit_self_25(npc);
                                } else if (*(s32 *)(npc + 0x2f8) != 2 || *(s32 *)(npc + 0x1c) != 0x25) {
                                    if ((*(u32 *)(npc + 0x10) & 3U) || (*(s32 *)(npc + 0x620) != 0 && *(f32 *)(npc + 0x624) > 0.0f)) {
                                        npc_grav_hit_self_25(npc);
                                    } else {
                                        *(u32 *)(npc + 0x10) &= ~3U;
                                        *(u32 *)(npc + 0x398) |= 1U;
                                    }
                                }
                            }
                            break;
                    }
                } else {
                    if (*(u32 *)(npc + 0xc) & 0x00100000U) {
                        func_80058700(5, 200, 1.0f, 1.0f, 0.0f);
                    }
                    if (*(s32 *)(npc + 0x2f8) == 3) {
                        *(f32 *)(npc + 0x3bc) = 0.0f;
                    } else {
                        *(f32 *)(npc + 0x3b8) *= 0.6f;
                        if (*(s32 *)(npc + 0x2f8) == 5) {
                            *(u32 *)(npc + 0x46c) |= 0x100U;
                        } else if (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x18) == 6) {
                            *(u32 *)(npc + 0x46c) |= 0x100U;
                        }
                    }
                }
                *(u64 *)(npc + 0x438) = *(u64 *)((u8 *)gp + 0xf8);
            }
        } else {
            *(u32 *)(npc + 0x46c) |= 1U;
            PSVECAdd((Vec3 *)(npc + 0x2a0), &move, (Vec3 *)(npc + 0x2a0));
        }
    }

done_check:
    if (*(void **)(npc + 0x40c) != NULL) {
        *(u32 *)(npc + 0x10) &= ~0x00008000U;
    }
}
extern void func_801326c8(s32 idx, Vec3 *out);

void func_801beed4(u8 *npc, u8 *mp) {
    f32 marioW = func_801317a0();
    u8 *part;

    *(s32 *)(npc + 0x590) = 0;

    if (*(u32 *)(npc + 0x10) & 3U) {
        return;
    }
    if (*(u32 *)(npc + 0xc) & 1U) {
        return;
    }
    if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) {
        return;
    }
    if (func_80158930() != 0) {
        s32 st = *(s32 *)(npc + 0x2f8);
        if (st == 1 || st == 2 || st == 11 || st == 12 || st == 13) {
            return;
        }
    }

    for (part = *(u8 **)(npc + 0x714); part != NULL; part = *(u8 **)(part + 0x390)) {
        Vec3 partPos;
        Vec3 v1;
        Vec3 mPos;
        Vec3 v2;
        Vec3 tmpPos;
        u8 *anim;
        u8 *owner;
        s32 dir;
        s32 is3d;

        if (!(*(u32 *)(part + 0x34) & 0x10000000U)) {
            continue;
        }
        if (*(u32 *)(part + 0x2c) & 0x00400000U) {
            continue;
        }
        if (*(u32 *)(npc + 0xc) & 4U) {
            if (!(*(u32 *)(part + 0x2c) & 0x00800000U) && *(s32 *)(npc + 0x2f8) != 2 && !*(f32 *)(mp + 0x48)) {
                continue;
            }
        } else {
            if (*(s32 *)(npc + 0x2f8) != 2 && !*(f32 *)(mp + 0x48)) {
                continue;
            }
        }

        func_801326c8(0, &mPos);
        mPos.x += *(f32 *)(mp + 0x134);
        mPos.z += *(f32 *)(mp + 0x13c);

        anim = part + 0x54;
        tmpPos = *(Vec3 *)(part + 8);
        owner = *(u8 **)(part + 0x388);
        if (*(u32 *)(part + 0x2c) & 0x00200000U) {
            dir = *(s32 *)(owner + 0x508);
        } else {
            dir = *(s32 *)(part + 0x48);
        }
        if (*(u32 *)(part + 0x2c) & 0x01000000U) {
            func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
        } else {
            func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
        }

        tmpPos = *(Vec3 *)(anim + 0x138);
        partPos = tmpPos;

        if (*(u32 *)(npc + 8) & 0x00080000U) {
            is3d = (marioCheck3d() != 0) ? 1 : 0;
        } else {
            is3d = (*(s32 *)(npc + 0x2ec) != 0);
        }

        if ((is3d == 0 && !(*(u32 *)(npc + 8) & 0x00080000U)) ||
            ((*(u32 *)(npc + 8) & 0x00080000U) && camCheck3d(*(s32 *)((u8 *)marioGetPtr() + 0x120)) == 0)) {
            f32 dist = (f32)__fabs(partPos.x - mPos.x);
            f32 midX = (partPos.x + mPos.x) * 0.5f;
            f32 rad = (marioW + *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4)) * 0.5f;
            if (dist <= rad) {
                f32 overlap = rad - dist;
                if (!(*(u32 *)(npc + 0x10) & 0x04000000U)) {
                    if (mPos.x < midX) {
                        *(f32 *)(mp + 0x134) -= overlap;
                    } else {
                        *(f32 *)(mp + 0x134) += overlap;
                    }
                } else {
                    if (mPos.x < midX) {
                        *(f32 *)(mp + 0x134) -= overlap * *(f32 *)(npc + 0x588);
                        *(f32 *)(npc + 0x3fc) += overlap * (1.0f - *(f32 *)(npc + 0x588));
                    } else {
                        *(f32 *)(mp + 0x134) += overlap * *(f32 *)(npc + 0x588);
                        *(f32 *)(npc + 0x3fc) -= overlap * (1.0f - *(f32 *)(npc + 0x588));
                    }
                    if (mPos.x > midX) {
                        *(s32 *)(npc + 0x58c) = 1;
                        *(s32 *)(npc + 0x590) = 1;
                    }
                }
            }
        } else {
            s32 val;
            f32 h;
            f32 dist;
            f32 rad;

            v1.x = mPos.x;
            v1.z = mPos.z;
            v1.y = *(f32 *)(npc + 0x2a4);

            val = npcSearchTbl(*(s32 **)(part + 0x50), 3);
            h = *(f32 *)(part + 0x40);
            if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs((f32)val) > 1.0) {
                h = (f32)val;
            }
            partPos.y -= (f32)__fabs(0.5f * (h * *(f32 *)(part + 0xf8)));
            v2 = partPos;
            v2.y = v1.y;

            dist = PSVECDistance(&v1, &v2);
            rad = (5.0f + (marioW + *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4))) * 0.5f;
            if (dist <= rad) {
                f32 ang = angleABf(mPos.x, mPos.z, partPos.x, partPos.z);
                f32 dx, dz, len, lim;
                if (__fabsf(compAngle(ang, *(f32 *)(mp + 0x178))) < 40.0f) {
                    dx = (rad - dist) * -(f32)sin(0.01745329238474369f * *(f32 *)(mp + 0x178));
                    dz = (rad - dist) * (f32)cos(0.01745329238474369f * *(f32 *)(mp + 0x178));
                } else {
                    dx = (*(f32 *)(npc + 0x2a0) - rad * (f32)sin(0.01745329238474369f * ang)) - mPos.x;
                    dz = (*(f32 *)(npc + 0x2a8) + rad * (f32)cos(0.01745329238474369f * ang)) - mPos.z;
                }
                len = (f32)sqrt(dx * dx + dz * dz);
                lim = (*(f32 *)(mp + 0x1a4) > 4.0f) ? 3.0f : 1.5f;
                if (len > lim) {
                    f32 s = 2.0f / len;
                    dx *= s;
                    dz *= s;
                }
                *(f32 *)(mp + 0x134) += dx;
                *(f32 *)(mp + 0x13c) += dz;
                *(s32 *)(npc + 0x58c) = 1;
                *(s32 *)(npc + 0x590) = 1;
            }
        }
    }
}


extern u8 lbl_8043bae0[];

typedef struct NpcColor4 {
    u8 r, g, b, a;
} NpcColor4;

NpcEntry *npcEntry(const char *name, const char *animName, s32 instanceId, s32 param4) {
    u8 *wp = (u8 *)lbl_805ae188;
    u8 *npc = *(u8 **)(wp + 8);
    s32 max = *(s32 *)(wp + 4);
    s32 i;
    s32 j;
    u8 *p;
    f32 ang;

    for (i = 0; i < max; i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1U) && strcmp((const char *)(npc + 0x24), name) == 0) {
            break;
        }
    }

    if (name != NULL) {
        if (i < *(s32 *)(wp + 4)) {
            __assert2(lbl_80339c04 + 0x30, 0x1ae3, lbl_80339c04 + 0x18d, lbl_80339c04 + 0x19a, name);
        }
    } else {
        if (i < *(s32 *)(wp + 4)) {
            __assert2(lbl_80339c04 + 0x30, 0x1ae5, lbl_80339c04 + 0x18d, lbl_80339c04 + 0x1b3);
        }
    }

    {
        npc = *(u8 **)((u8 *)lbl_805ae188 + 8);
        for (i = 0; i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
            if (!(*(u32 *)(npc + 8) & 1U)) {
                break;
            }
        }
        if (i >= *(s32 *)((u8 *)lbl_805ae188 + 4)) {
            npc = *(u8 **)((u8 *)lbl_805ae188 + 8);
            for (j = 0; j < *(s32 *)((u8 *)lbl_805ae188 + 4); j++, npc += 0x748) {
            }
            if (name != NULL) {
                if (animName != NULL) {
                    if (i >= *(s32 *)((u8 *)lbl_805ae188 + 4)) {
                        __assert2(lbl_80339c04 + 0x30, 0x1af8, lbl_80339c04 + 0x1d6, lbl_80339c04 + 0x1e2, name, animName);
                    }
                } else {
                    if (i >= *(s32 *)((u8 *)lbl_805ae188 + 4)) {
                        __assert2(lbl_80339c04 + 0x30, 0x1afa, lbl_80339c04 + 0x1d6, lbl_80339c04 + 0x1f9, name);
                    }
                }
            } else {
                if (i >= *(s32 *)((u8 *)lbl_805ae188 + 4)) {
                    __assert2(lbl_80339c04 + 0x30, 0x1afd, lbl_80339c04 + 0x1d6, lbl_80339c04 + 0x20c);
                }
            }
        }
    }

    memset(npc, 0, 0x748);
    if (animName != NULL) {
        strcpy((char *)(npc + 0x48), animName);
        *(s32 *)(npc + 0x44) = animPoseEntry(animName, 0);
    } else {
        *(s32 *)(npc + 0x44) = -1;
    }

    if (*(s32 *)(npc + 0x44) == -2) {
        __assert2(lbl_80339c04 + 0x30, 0x1b0c, lbl_80339c04 + 0x21b, lbl_80339c04 + 0x234, animName);
    }

    {
        NpcColor4 col = { 0xff, 0xff, 0xff, 0xff };
        *(s32 *)(npc + 0x6e4) = 0;
        *(NpcColor4 *)(npc + 0xfc) = col;
        *(Vec3 *)(npc + 0xe4) = (Vec3){ 1.0f, 1.0f, 1.0f };
        *(Vec3 *)(npc + 0xf0) = (Vec3){ 1.0f, 1.0f, 1.0f };
        *(f32 *)(npc + 0x290) = 1.0f;
        *(s32 *)(npc + 0x294) = 0;
        *(u32 *)(npc + 0x88) |= 0x20U;
        *(Vec3 *)(npc + 0x2a0) = (Vec3){ 0.0f, 0.0f, 0.0f };
        *(Vec3 *)(npc + 0x2e0) = (Vec3){ 0.0f, 0.0f, 0.0f };
        *(s32 *)(npc + 0x504) = -1;
        *(s32 *)(npc + 0x508) = -1;
        *(s32 *)(npc + 0x4ec) = 1;
        *(s32 *)(npc + 0x4f0) = 1;
        *(u32 *)(npc + 8) |= 1U;
    }

    if (name != NULL) {
        if (strlen(name) >= 0x20) {
            __assert2(lbl_80339c04 + 0x30, 0x1b1d, lbl_80339c04 + 0x24d, lbl_80339c04 + 0x269);
        }
        strcpy((char *)(npc + 0x24), name);
    }

    if (param4 == 0) {
        *(u32 *)(npc + 8) |= 0x40000U;
    }

    if (animName != NULL) {
        if (strcmp(animName, lbl_80339c04 + 0x276) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x284) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x290) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x29a) == 0) {
            *(u32 *)(npc + 0x88) |= 0x10000U;
        }
        if (strcmp(animName, lbl_80339c04 + 0x2a8) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x2b6) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x2c0) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x2a8) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x2ce) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x2d8) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x2e2) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x2f0) == 0) {
            *(u32 *)(npc + 0x88) |= 0x20000U;
        }
        if (strcmp(animName, lbl_80339c04 + 0x2fc) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x30a) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x316) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x320) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x32a) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x334) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x342) == 0) {
            *(u32 *)(npc + 0x88) |= 0x80000U;
        }
    }

    if (animName != NULL) {
        if (strcmp(animName, lbl_80339c04 + 0x350) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x35c) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x36a) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x378) == 0 ||
            strcmp(animName, lbl_80339c04 + 0x385) == 0) {
            *(u32 *)(npc + 0x88) |= 0x40000U;
        }
    }

    *(s32 *)(npc + 0x298) = 5;
    *(s32 *)(npc + 0x29c) = -1;
    *(s32 *)(npc + 0x8c) = 0;
    *(s32 *)(npc + 0x46c) = 0;
    *(f32 *)(npc + 0x470) = 1.0f;
    *(f32 *)(npc + 0x650) = 1.0f;
    *(f32 *)(npc + 0x640) = 50.0f;
    *(f32 *)(npc + 0x474) = 0.0f;
    *(s32 *)(npc + 0x14) = 0;
    *(s32 *)(npc + 0x398) = 0;
    *(s32 *)(npc + 0x38c) = 0;
    *(s32 *)(npc + 0x300) = 0;
    *(s32 *)(npc + 0x30c) = -1;
    *(s32 *)(npc + 0x304) = -1;
    *(s32 *)(npc + 0x310) = 0;
    *(s32 *)(npc + 0x338) = -1;
    *(s32 *)(npc + 0x33c) = -1;
    *(s32 *)(npc + 0x340) = 0;
    *(f32 *)(npc + 0x4b0) = 0.0f;
    *(f32 *)(npc + 0x4b8) = 0.0f;

    if (instanceId == 0) {
        *(s32 *)npc = *(s32 *)((u8 *)lbl_805ae188 + 0x14);
        *(s32 *)((u8 *)lbl_805ae188 + 0x14) += 1;
        if (*(s32 *)((u8 *)lbl_805ae188 + 0x14) > 0x0fffffff) {
            *(s32 *)((u8 *)lbl_805ae188 + 0x14) = 1;
        }
    } else {
        *(s32 *)npc = instanceId;
    }

    for (j = 0; j < 16; j++) {
        ((s32 *)(npc + 0x510))[j] = 0;
    }

    *(s32 *)(npc + 0x35c) = 0;
    *(void **)(npc + 0x34c) = lbl_8043bae0;
    *(s32 *)(npc + 0x350) = 0;
    *(s32 *)(npc + 0x354) = 0;
    *(s32 *)(npc + 0x358) = 0;
    *(void **)(npc + 0x66c) = (void *)func_801cc644;
    *(void **)(npc + 0x670) = (void *)func_801cc8d0;
    *(void **)(npc + 0x684) = (void *)func_801ccf74;
    *(void **)(npc + 0x688) = (void *)func_801cd124;
    *(void **)(npc + 0x69c) = (void *)func_801cd404;
    *(void **)(npc + 0x6a0) = (void *)func_801cd5e8;
    *(void **)(npc + 0x6a4) = (void *)func_801b20dc;
    *(void **)(npc + 0x6a8) = (void *)func_801b2640;
    *(void **)(npc + 0x6bc) = (void *)func_801d029c;
    *(void **)(npc + 0x6b0) = (void *)func_801d1d7c;
    *(void **)(npc + 0x6b4) = (void *)func_801b3860;
    *(void **)(npc + 0x6dc) = (void *)func_801c0454;
    *(void **)(npc + 0x6ac) = (void *)func_801cbf9c;
    *(void **)(npc + 0x6d0) = (void *)func_801bcc8c;
    *(void **)(npc + 0x6d4) = (void *)func_801cd95c;
    *(void **)(npc + 0x6d8) = (void *)func_801cdb84;
    *(s32 *)(npc + 0x598) = 2;

    {
        Vec3 v3 = { 120.0f, 120.0f, 120.0f };
        Vec3 v4 = { 120.0f, 120.0f, 120.0f };
        *(Vec3 *)(npc + 0x550) = v3;
        *(Vec3 *)(npc + 0x55c) = v4;
    }

    *(s32 *)(npc + 0x570) = 0;
    *(s32 *)(npc + 0x574) = 0;
    *(f32 *)(npc + 0x498) = 1.0f;
    *(f32 *)(npc + 0x614) = 0.3f;
    *(f32 *)(npc + 0x658) = 1.0f;
    *(f32 *)(npc + 0x708) = 0.0f;
    *(s32 *)(npc + 0x2ec) = 0;

    {
        f32 dir;
        ang = func_80053cc8((Vec3 *)(npc + 0x2a0));
        if (__fabsf(compAngle(ang, 90.0f)) < 45.0f) {
            dir = 90.0f;
        } else if (__fabsf(compAngle(ang, 270.0f)) < 45.0f) {
            dir = 270.0f;
        } else if (__fabsf(compAngle(ang, 180.0f)) < 45.0f) {
            dir = 180.0f;
        } else {
            dir = 0.0f;
        }
        *(f32 *)(npc + 0x3c8) = dir;
    }

    *(f32 *)(npc + 0x3a0) = 30.0f;
    *(f32 *)(npc + 0x39c) = 40.0f;
    *(f32 *)(npc + 0x3a4) = 30.0f;

    p = (u8 *)lbl_8043bf30;
    for (j = 0; j < 0x217; j++, p += 0x68) {
        if (p != NULL && *(const char **)p != NULL && animName != NULL && strcmp(*(const char **)p, animName) == 0) {
            *(f32 *)(npc + 0x3a0) = (f32)*(s16 *)(p + 0x10);
            *(f32 *)(npc + 0x39c) = (f32)*(s16 *)(p + 0xe);
            *(f32 *)(npc + 0x3a4) = (f32)*(s16 *)(p + 0x12);
            break;
        }
    }

    *(f32 *)(npc + 0x4bc) = 0.5f * *(f32 *)(npc + 0x39c);
    *(s32 *)(npc + 0x57c) = 0;
    *(s32 *)(npc + 0x580) = 0;
    *(s32 *)(npc + 0x584) = 0;
    *(f32 *)(npc + 0x588) = 1.0f;
    *(f32 *)(npc + 0x45c) = 1000.0f;
    *(f32 *)(npc + 0x460) = 1000.0f;
    *(f32 *)(npc + 0x464) = 1000.0f;
    *(f32 *)(npc + 0x468) = 1000.0f;

    if (!(*(u32 *)(npc + 8) & 0x40000U)) {
        *(s32 *)((u8 *)lbl_805ae188 + 0x34) += 1;
    }

    memset(npc + 0x1b0, 0, 0xd8);
    return (NpcEntry *)npc;
}


extern void gxsubDrawLine(const Vec3 *a, const Vec3 *b, s32 width, NpcGXColorB2 col);
extern void gxsubDrawSphere(f32 mtx[3][4], NpcGXColorB2 col);

static inline u8 *findNpcPart_hit(u8 *npc, s32 id) {
    u8 *p = *(u8 **)(npc + 0x714);
    while (p != NULL) {
        if (*(u16 *)p == id) {
            return p;
        }
        p = *(u8 **)(p + 0x390);
    }
    return NULL;
}

static inline s32 getNpcPartParam3_hit(u8 *part) {
    s32 *tbl = *(s32 **)(part + 0x50);
    s32 i;
    if (tbl == NULL) {
        return 0;
    }
    for (i = 0; i < 100; i++, tbl += 2) {
        if (tbl[0] <= 0) {
            return 0;
        }
        if (tbl[0] == 3) {
            return tbl[1];
        }
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return 0;
}

void npcHitboxDisp(s32 camId, void *partPtr);
static inline Vec3 getHitboxPos_hit(u8 *part) {
    u32 flags = *(u32 *)(part + 0x2c);
    u8 *anim = part + 0x54;
    Vec3 pos = *(Vec3*)(part + 8);
    u8 *owner = *(u8 **)(part + 0x388);
    s32 animId = (flags & 0x200000U) ? *(s32 *)(owner + 0x508) : *(s32 *)(part + 0x48);
    if (flags & 0x1000000U) {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, animId, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
    } else {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, animId, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
    }
    pos = *(Vec3 *)(anim + 0x138);
    return pos;
}

void npcHitboxDisp(s32 camId, void *partPtr) {
    u8 *part = (u8 *)partPtr;
    u8 *npc = *(u8 **)(part + 0x388);
    s32 swapXZ = 0;
    f32 mtx[3][4];
    f32 transMtx[3][4];
    f32 scaleMtx[3][4];
    Vec3 center;
    Vec3 maxV;
    Vec3 minV;
    f32 sizeX;
    f32 sizeY;
    f32 sizeZ;

    if (*(s32 *)(npc + 0x2ec) == 1 && !(*(u32 *)(npc + 8) & 0x80000U)) {
        swapXZ = 1;
    }

    if (!camCheck3d(camId)) {
        if (__fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(camId) + 0x180), 90.0f)) < 45.0f) {
            if (swapXZ) {
                swapXZ = 0;
            } else {
                swapXZ = 1;
            }
        }
    } else {
        if (__fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(camId) + 0x180), 180.0f)) < 45.0f ||
            __fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(camId) + 0x180), 0.0f)) < 45.0f) {
            swapXZ = !swapXZ;
        }
    }

    center = getHitboxPos_hit(part);

    if (__fabsf(compAngle(0.0f, *(f32 *)(npc + 0x618))) <= 45.0f ||
        __fabsf(compAngle(180.0f, *(f32 *)(npc + 0x618))) <= 45.0f) {
        u8 *p = findNpcPart_hit(npc, *(u16 *)part);
        f32 v = (f32)getNpcPartParam3_hit(p);
        f32 base = *(f32 *)(p + 0x40);
        if ((*(u32 *)(*(u8 **)(p + 0x388) + 0x10) & 3U) && __fabsf(v) > 1.0) {
            base = v;
        }
        sizeY = base * *(f32 *)(p + 0xf8);
        {
            u8 *p2 = findNpcPart_hit(npc, *(u16 *)part);
            sizeX = *(f32 *)(p2 + 0x3c) * *(f32 *)(p2 + 0xf4);
        }
        {
            u8 *p3 = findNpcPart_hit(npc, *(u16 *)part);
            sizeZ = *(f32 *)(p3 + 0x44) * *(f32 *)(p3 + 0xfc);
        }
    } else {
        u8 *p = findNpcPart_hit(npc, *(u16 *)part);
        f32 v = (f32)getNpcPartParam3_hit(p);
        f32 base = *(f32 *)(p + 0x40);
        if ((*(u32 *)(*(u8 **)(p + 0x388) + 0x10) & 3U) && __fabsf(v) > 1.0) {
            base = v;
        }
        sizeX = base * *(f32 *)(p + 0xf8);
        {
            u8 *p2 = findNpcPart_hit(npc, *(u16 *)part);
            sizeY = *(f32 *)(p2 + 0x3c) * *(f32 *)(p2 + 0xf4);
        }
        {
            u8 *p3 = findNpcPart_hit(npc, *(u16 *)part);
            sizeZ = *(f32 *)(p3 + 0x44) * *(f32 *)(p3 + 0xfc);
        }
    }

    if (swapXZ) {
        f32 tmp = sizeX;
        sizeX = sizeZ;
        sizeZ = tmp;
    }

    {
        NpcGXColorB2 col = { 255, 0, 255, 255 };
        if (*(u32 *)(part + 0x30) & 4U) {
            NpcGXColorB2 c = { 255, 0, 0, 255 };
            col = c;
        }
        {
            u32 f = *(u32 *)(part + 0x2c) & 6U;
            if (f != 6U) {
                if (!camCheck3d(camId)) {
                    if (*(u32 *)(part + 0x2c) & 2U) {
                        NpcGXColorB2 c = { 160, 160, 160, 255 };
                        col = c;
                    }
                } else {
                    if (*(u32 *)(part + 0x2c) & 4U) {
                        NpcGXColorB2 c = { 160, 160, 160, 255 };
                        col = c;
                    }
                }
            } else if (f != 0U) {
                NpcGXColorB2 c = { 128, 128, 128, 255 };
                col = c;
            }
        }

        PSMTXTrans(mtx, center.x, center.y, center.z);
        {
            Vec3 t = { -sizeX * 0.5f, -sizeY * 0.5f, -sizeZ * 0.5f };
            minV = t;
        }
        PSMTXMultVec(mtx, &minV, &minV);
        {
            Vec3 t = { sizeX * 0.5f, sizeY * 0.5f, sizeZ * 0.5f };
            maxV = t;
        }
        PSMTXMultVec(mtx, &maxV, &maxV);

        gxsubInit_Cam(camGetPtr(camId));

        gxsubDrawLine(&(Vec3){ minV.x, minV.y, minV.z }, &(Vec3){ maxV.x, minV.y, minV.z }, 10, col);
        gxsubDrawLine(&(Vec3){ maxV.x, minV.y, minV.z }, &(Vec3){ maxV.x, maxV.y, minV.z }, 10, col);
        gxsubDrawLine(&(Vec3){ maxV.x, maxV.y, minV.z }, &(Vec3){ minV.x, maxV.y, minV.z }, 10, col);
        gxsubDrawLine(&(Vec3){ minV.x, maxV.y, minV.z }, &(Vec3){ minV.x, minV.y, minV.z }, 10, col);
        gxsubDrawLine(&(Vec3){ minV.x, minV.y, maxV.z }, &(Vec3){ maxV.x, minV.y, maxV.z }, 10, col);
        gxsubDrawLine(&(Vec3){ maxV.x, minV.y, maxV.z }, &(Vec3){ maxV.x, maxV.y, maxV.z }, 10, col);
        gxsubDrawLine(&(Vec3){ maxV.x, maxV.y, maxV.z }, &(Vec3){ minV.x, maxV.y, maxV.z }, 10, col);
        gxsubDrawLine(&(Vec3){ minV.x, maxV.y, maxV.z }, &(Vec3){ minV.x, minV.y, maxV.z }, 10, col);
        gxsubDrawLine(&(Vec3){ minV.x, minV.y, minV.z }, &(Vec3){ minV.x, minV.y, maxV.z }, 10, col);
        gxsubDrawLine(&(Vec3){ maxV.x, minV.y, minV.z }, &(Vec3){ maxV.x, minV.y, maxV.z }, 10, col);
        gxsubDrawLine(&(Vec3){ minV.x, maxV.y, minV.z }, &(Vec3){ minV.x, maxV.y, maxV.z }, 10, col);
        gxsubDrawLine(&(Vec3){ maxV.x, maxV.y, minV.z }, &(Vec3){ maxV.x, maxV.y, maxV.z }, 10, col);
    }

    if (*(u16 *)(part + 2) == 2 || *(u16 *)(part + 2) == 3) {
        NpcGXColorB2 scol = { 255, 0, 255, 128 };
        u32 f = *(u32 *)(part + 0x2c) & 6U;
        sizeX *= 0.5f;
        sizeY *= 0.5f;
        sizeZ *= 0.5f;
        if (f != 6U) {
            if (!camCheck3d(camId)) {
                if (*(u32 *)(part + 0x2c) & 2U) {
                    NpcGXColorB2 c = { 128, 128, 255, 128 };
                    scol = c;
                }
            } else {
                if (*(u32 *)(part + 0x2c) & 4U) {
                    NpcGXColorB2 c = { 128, 128, 255, 128 };
                    scol = c;
                }
            }
        } else if (f != 0U) {
            NpcGXColorB2 c = { 128, 128, 128, 128 };
            scol = c;
        }
        PSMTXTrans(transMtx, center.x, center.y, center.z);
        PSMTXScale(scaleMtx, sizeX, sizeY, sizeZ);
        PSMTXConcat(transMtx, scaleMtx, transMtx);
        gxsubInit_Cam(camGetPtr(camId));
        gxsubDrawSphere(transMtx, scol);
    }
}


static inline f32 getPartHeight_b4514(u8 *part) {
    f32 v = (f32)getNpcPartParam3_hit(part);
    f32 base = *(f32 *)(part + 0x40);
    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabsf(v) > 1.0) {
        base = v;
    }
    return base * *(f32 *)(part + 0xf8);
}

s32 func_801b4514(NpcEntry *npcPtr, NpcPart *partPtr, NpcAnim *animPtr, s32 dir, Vec3 *posPtr, Vec3 *basePosPtr, s32) {
    u8 *npc = (u8 *)npcPtr;
    u8 *part = (u8 *)partPtr;
    u8 *anim = (u8 *)animPtr;
    Vec3 pos = *posPtr;
    Vec3 basePos = *basePosPtr;
    s32 ret = 0;
    u8 *cam = (u8 *)camGetPtr(5);
    Mtx34 *mtx = (Mtx34 *)(anim + 0x108);
    Mtx34 mPos, mY, mScale, mFwd, mInv, mZRot, mPivotInv, mPivotFwd;
    Mtx34 mRotX, mRotY, mRotZ, mLocalInv, mLocalFwd, mBill1, mBill2, mTiltZ;
    Vec3 diff;
    Vec3 ofs = { 0.0f, 0.0f, 0.0f };
    f32 yAng, camAng;

    if (*(u32 *)((u8 *)gp + 0x14) != *(u32 *)(anim + 0x104)) {
        s32 flag = 0;
        if (part != NULL && (*(u32 *)(part + 0x2c) & 0x1000000U)) {
            flag = 1;
        }
        switch (*(u16 *)(part + 2)) {
        case 0:
        case 2:
            if ((*(u32 *)(npc + 8) & 0x2000U) && (*(u32 *)(npc + 0x46c) & 2U)) {
                ofs.y -= 0.5f * getPartHeight_b4514(part);
            } else {
                ofs.y += 0.5f * getPartHeight_b4514(part);
            }
            break;
        case 1:
        case 3:
            if ((*(u32 *)(npc + 8) & 0x2000U) && (*(u32 *)(npc + 0x46c) & 2U)) {
                ofs.y -= getPartHeight_b4514(part);
            }
            break;
        }

        PSMTXIdentity(*mtx);
        if (flag) {
            diff = ofs;
            PSMTXTrans(mInv, -diff.x, -diff.y, -diff.z);
            PSMTXTrans(mFwd, diff.x, diff.y, diff.z);
            PSMTXConcat(mFwd, *mtx, *mtx);
            pos.x += -ofs.x;
            pos.y += ofs.y;
            pos.z += -ofs.z;
        } else {
            if (part != NULL) {
                pos.x += -*(f32 *)(part + 0x20);
                pos.y += *(f32 *)(part + 0x24);
                pos.z += -*(f32 *)(part + 0x28);
                pos.x += -ofs.x;
                pos.y += ofs.y;
                pos.z += -ofs.z;
            }
            PSVECSubtract(&pos, &basePos, &diff);
            if (*(u32 *)(anim + 0x44) & 0x1000U) {
                Vec3 z = { 0.0f, 0.0f, 0.0f };
                diff = z;
            }
            PSMTXTrans(mInv, -diff.x, -diff.y, -diff.z);
            PSMTXTrans(mFwd, diff.x, diff.y, diff.z);
            PSMTXConcat(mFwd, *mtx, *mtx);
        }

        if (!flag) {
            Vec3 pivot;
            pivot = (Vec3){ 0.0f, *(f32 *)(npc + 0x4bc) * *(f32 *)(npc + 0xe8), 0.0f };
            if (*(u32 *)(anim + 0x44) & 0x1000U) {
                pivot = (Vec3){ 0.0f, 0.0f, 0.0f };
            }
            PSMTXTrans(mPivotInv, -pivot.x, -pivot.y, pivot.z);
            PSMTXTrans(mPivotFwd, pivot.x, pivot.y, pivot.z);
            PSMTXRotRad(mZRot, 'z', 0.017453292f * reviseAngle(reviseAngle(*(f32 *)(npc + 0x4b8) + (*(f32 *)(npc + 0x4d0) + *(f32 *)(npc + 0x4b0)))));
            PSMTXConcat(mPivotInv, *mtx, *mtx);
            PSMTXConcat(mZRot, *mtx, *mtx);
            PSMTXConcat(mPivotFwd, *mtx, *mtx);
        }

        {
            u32 af = *(u32 *)(anim + 0x44);
            if (!(af & 0x1000000U)) {
                if (af & 0x20U) {
                    yAng = *(f32 *)(anim + 0xc0);
                } else if (dir > 0) {
                    yAng = 180.0f;
                } else {
                    yAng = 0.0f;
                }
            } else {
                yAng = 0.0f;
            }
            if (!(af & 0x4000000U)) {
                yAng += *(f32 *)(npc + 0x4e8);
            }
            yAng += *(f32 *)(npc + 0x3c4);
            if (!(af & 0x100U) && !(af & 0x200U)) {
                f32 r = reviseAngle(*(f32 *)(npc + 0x3c8));
                if (r >= 180.0f) {
                    r -= 180.0f;
                }
                yAng -= r;
            }
        }
        yAng += *(f32 *)(npc + 0x3e8);
        camAng = yAng + *(f32 *)(anim + 0x74);
        if (*(u32 *)(anim + 0x44) & 0x100U) {
            if (camCheck3d(5)) {
                camAng += -angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), pos.x, pos.z);
            } else {
                camAng += -*(f32 *)((u8 *)camGetPtr(5) + 0x180);
            }
        } else if (*(u32 *)(anim + 0x44) & 0x200U) {
            camAng += -*(f32 *)((u8 *)camGetPtr(5) + 0x180);
        }
        camAng += angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), pos.x, pos.z);
        if (!(__fabsf(compAngle(0.0f, reviseAngle(camAng))) <= 90.0f) && !(*(u32 *)(anim + 0x44) & 0x40U)) {
            PSMTXScale(mScale, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(mScale, *mtx, *mtx);
        }
        PSMTXRotRad(mY, 'y', 0.017453292f * reviseAngle(yAng));
        PSMTXConcat(mY, *mtx, *mtx);

        PSMTXTrans(mLocalInv, -*(f32 *)(anim + 0x94), -*(f32 *)(anim + 0x98), -*(f32 *)(anim + 0x9c));
        PSMTXTrans(mLocalFwd, *(f32 *)(anim + 0x94), *(f32 *)(anim + 0x98), *(f32 *)(anim + 0x9c));
        PSMTXRotRad(mRotX, 'x', 0.017453292f * *(f32 *)(anim + 0x70));
        PSMTXRotRad(mRotY, 'y', 0.017453292f * *(f32 *)(anim + 0x74));
        PSMTXRotRad(mRotZ, 'z', 0.017453292f * *(f32 *)(anim + 0x78));
        PSMTXConcat(mLocalInv, *mtx, *mtx);
        switch (*(u8 *)(anim + 0xcc)) {
            case 3:
                PSMTXConcat(mRotY, *mtx, *mtx);
                PSMTXConcat(mRotZ, *mtx, *mtx);
                PSMTXConcat(mRotX, *mtx, *mtx);
                break;
            case 2:
                PSMTXConcat(mRotX, *mtx, *mtx);
                PSMTXConcat(mRotY, *mtx, *mtx);
                PSMTXConcat(mRotZ, *mtx, *mtx);
                break;
            case 1:
                PSMTXConcat(mRotZ, *mtx, *mtx);
                PSMTXConcat(mRotX, *mtx, *mtx);
                PSMTXConcat(mRotY, *mtx, *mtx);
                break;
            case 0:
            default:
                PSMTXConcat(mRotZ, *mtx, *mtx);
                PSMTXConcat(mRotY, *mtx, *mtx);
                PSMTXConcat(mRotX, *mtx, *mtx);
                break;
        }
        PSMTXConcat(mLocalFwd, *mtx, *mtx);

        if (*(u32 *)(anim + 0x44) & 0x100U) {
            if (camCheck3d(5)) {
                PSMTXRotRad(mBill1, 'y', 0.017453292f * -angleABf(*(f32 *)(cam + 0x15c), *(f32 *)(cam + 0x164), pos.x, pos.z));
            } else {
                PSMTXRotRad(mBill1, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(5) + 0x180));
            }
            PSMTXConcat(mBill1, *mtx, *mtx);
        } else if (*(u32 *)(anim + 0x44) & 0x200U) {
            PSMTXRotRad(mBill2, 'y', 0.017453292f * -*(f32 *)((u8 *)camGetPtr(5) + 0x180));
            PSMTXConcat(mBill2, *mtx, *mtx);
        }

        if (!(*(u32 *)(anim + 0x44) & 0x100000U)) {
            PSMTXRotRad(mTiltZ, 'z', 0.017453292f * *(f32 *)(npc + 0x618));
            PSMTXConcat(mTiltZ, *mtx, *mtx);
        }

        PSMTXConcat(mInv, *mtx, *mtx);
        PSMTXTrans(mPos, pos.x, pos.y, pos.z);
        PSMTXConcat(mPos, *mtx, *mtx);

        *(f32 *)(anim + 0x138) = (*mtx)[0][3];
        *(f32 *)(anim + 0x13c) = (*mtx)[1][3];
        *(f32 *)(anim + 0x140) = (*mtx)[2][3];
        *(u32 *)(anim + 0x104) = *(u32 *)((u8 *)gp + 0x14);
        ret = 1;
    }
    return ret;
}

extern void sincosf(f32, f32 *, f32 *);

static inline f32 getNpcHeight_1bce2c(u8 *part) {
    s32 *tbl = *(s32 **)(part + 0x50);
    s32 val;
    if (tbl == NULL) {
        val = 0;
    } else {
        s32 i;
        for (i = 0; i < 100; i++, tbl += 2) {
            if (tbl[0] <= 0) {
                val = 0;
                goto done_tbl;
            }
            if (tbl[0] == 3) {
                val = tbl[1];
                goto done_tbl;
            }
        }
        __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
        val = 0;
    }
done_tbl:
    {
        f32 h = *(f32 *)(part + 0x40);
        f32 fv = (f32)val;
        if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs(fv) > 1.0) {
            h = fv;
        }
        return h * *(f32 *)(part + 0xf8);
    }
}

s32 func_801bce2c(NpcPart* partPtr, f32* outX, f32* outZ, void* outAnglePtr, f32 dx, f32 dz) {
    u8 *part = (u8 *)partPtr;
    f32 *outAngle = (f32 *)outAnglePtr;
    u8 *tri;
    u8 *anim;
    f32 s, c;
    f32 dist;
    u8 hit[0x44];
    Vec3 base;
    Vec3 v, n, r;
    Vec3 dir;
    Vec3 start0, start1, pos;
    void *res;

    *outX = *(f32 *)(part + 8);
    *outZ = *(f32 *)(part + 0x10);
    if (0.0f == dx && 0.0f == dz) {
        return 0;
    }

    tri = *(u8 **)(part + 0x388);
    sincosf(angleABf(0.0f, 0.0f, dx, dz), &s, &c);
    dist = 0.85f * (0.45f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4)));
    dist += (f32)sqrt(dx * dx + dz * dz);

    anim = part + 0x54;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    dir.x = s;
    dir.z = c;
    *(f32 *)(hit + 0x3c) = dist;
    *(f32 *)(hit + 0x18) = s;
    *(f32 *)(hit + 0x1c) = dir.y;
    *(f32 *)(hit + 0x20) = c;
    *(void **)(hit + 0x40) = *(void **)(part + 0x388);

    *(_NpcVec3Raw*)&pos = *(_NpcVec3Raw*)(part + 8);
    {
        s32 faceDir = (*(u32 *)(part + 0x2c) & 0x00200000U)
            ? *(s32 *)(*(u8 **)(part + 0x388) + 0x508)
            : *(s32 *)(part + 0x48);
        if (*(u32 *)(part + 0x2c) & 0x01000000U) {
            func_801b4514(*(NpcEntry **)(part + 0x388), partPtr, (NpcAnim *)anim, faceDir,
                          (Vec3 *)(part + 8), (Vec3 *)(*(u8 **)(part + 0x388) + 0x2a0), 0);
        } else {
            func_801b4514(*(NpcEntry **)(part + 0x388), partPtr, (NpcAnim *)anim, faceDir,
                          (Vec3 *)(*(u8 **)(part + 0x388) + 0x2a0), (Vec3 *)(*(u8 **)(part + 0x388) + 0x2a0), 0);
        }
    }

    pos = *(Vec3 *)(anim + 0x138);
    base.x = pos.x;
    base.z = pos.z;
    base.y = pos.y - 0.5f * (*(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4));

    res = NULL;
    if (*(u32 *)(*(u8 **)(part + 0x388) + 0x598) & 1U) {
        start0.x = base.x;
        start0.y = base.y + 0.1f;
        start0.z = base.z;
        *(Vec3 *)(hit + 0xc) = start0;
        res = hitCheckVecFilter(hit, *(void **)(tri + 0x6d0));
        if (res != NULL) {
            goto check_hit;
        }
    }

    if (*(u32 *)(*(u8 **)(part + 0x388) + 0x598) & 2U) {
        f32 h = 0.2f * getNpcHeight_1bce2c(part);
        if (h > 10.0f) {
            h = 10.0f;
        }
        start1.x = base.x;
        start1.y = base.y + h;
        start1.z = base.z;
        *(Vec3 *)(hit + 0xc) = start1;
        res = hitCheckVecFilter(hit, *(void **)(tri + 0x6d0));
        if (res != NULL) {
            goto check_hit;
        }
    }

    if (*(u32 *)(*(u8 **)(part + 0x388) + 0x598) & 4U) {
        f32 h = 0.4f * getNpcHeight_1bce2c(part);
        *(f32 *)(hit + 0x3c) = dist;
        *(f32 *)(hit + 0x10) = base.y + h;
        res = hitCheckVecFilter(hit, *(void **)(tri + 0x6d0));
        if (res != NULL) {
            f32 nx = *(f32 *)(hit + 0x30);
            f32 nz = *(f32 *)(hit + 0x38);
            if (angleABf(0.0f, 0.0f, (f32)sqrt(nx * nx + nz * nz), -*(f32 *)(hit + 0x34)) >= 45.0f) {
                goto check_hit;
            }
        }
    }

    if (*(u32 *)(*(u8 **)(part + 0x388) + 0x598) & 8U) {
        f32 h = 0.75f * getNpcHeight_1bce2c(part);
        *(f32 *)(hit + 0x3c) = dist;
        *(f32 *)(hit + 0x10) = base.y + h;
        res = hitCheckVecFilter(hit, *(void **)(tri + 0x6d0));
    }

check_hit:
    if (res != NULL) {
        f32 nx = *(f32 *)(hit + 0x30);
        f32 nz = *(f32 *)(hit + 0x38);
        if (angleABf(0.0f, 0.0f, (f32)sqrt(nx * nx + nz * nz), -*(f32 *)(hit + 0x34)) >= 45.0f) {
            v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
            n.x = 0.0f; n.y = 0.0f; n.z = 0.0f;
            v.x = dx;
            v.z = dz;
            n.x = *(f32 *)(hit + 0x30);
            n.z = *(f32 *)(hit + 0x38);
            ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))VECReflect)(&v, &n, &r);
            PSVECNormalize(&r, &r);
            *outAngle = angleABf(r.x, r.z, 0.0f, 0.0f);
            *outX += r.x * (dist - *(f32 *)(hit + 0x3c));
            *outZ += r.z * (dist - *(f32 *)(hit + 0x3c));
            return (s32)res;
        }
    }

    *outX += dx;
    *outZ += dz;
    return 0;
}

extern void hitGetMapEntryBbox(s32 id, Vec3 *min, Vec3 *max);
extern s32 func_80121e18(void *hit);

static inline void npcDelete_801c8d70(u8 *npc) {
    void (*cb)(u8 *) = *(void (**)(u8 *))(npc + 0x6ac);
    if (cb != NULL) {
        cb(npc);
    }
    *(u32 *)(npc + 8) |= 0x80000000U;
    if (*(u8 **)(npc + 0x71c) != NULL) {
        *(void **)(*(u8 **)(npc + 0x71c) + 0x720) = NULL;
        *(void **)(npc + 0x71c) = NULL;
    }
    if (*(u8 **)(npc + 0x720) != NULL) {
        u8 *next = *(u8 **)(npc + 0x720);
        void (*cb2)(u8 *) = *(void (**)(u8 *))(next + 0x6ac);
        if (cb2 != NULL) {
            cb2(next);
        }
        func_801aaca4(*(u8 **)(npc + 0x720));
    }
}

static inline f32 npcMarioDistX_801c8d70(const f32 *px, f32 fallback) {
    u8 *mp = (u8 *)marioGetPtr();
    if (mp == NULL) {
        return fallback;
    } else if ((*(u32 *)mp & 1U) == 0) {
        return fallback;
    } else {
        f64 d = __fabs(*(f32 *)(mp + 0x5c) - *px);
        return (f32)d;
    }
}

static inline f32 npcMarioDistXZ_801c8d70(const Vec3 *pos, f32 fallback) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 ret;
    if (mp == NULL) {
        ret = fallback;
    } else if ((*(u32 *)mp & 1U) == 0) {
        ret = fallback;
    } else {
        ret = distABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64), pos->x, pos->z);
    }
    return ret;
}

void func_801c8d70(void);
void func_801c8d70(void) {
    s32 i;
    f32 c100;
    f32 c1000;
    u8 *npc;
    c1000 = 1000.0f;
    c100 = 100.0f;
    npc = (u8 *)lbl_805ae188->entries;
    for (i = 0; i < lbl_805ae188->num; i++, npc += 0x748) {
        if (!(*(u32 *)(npc + 8) & 1U)) {
            continue;
        }
        if (*(u32 *)(npc + 8) & 0x40000000U) {
            continue;
        }
        if (*(u32 *)(npc + 0xc) & 0x20U) {
            continue;
        }
        if (*(u32 *)(npc + 0x46c) & 0x20000U) {
            continue;
        }
        if (*(s32 *)(npc + 0x2f8) == 6 || *(s32 *)(npc + 0x2f8) == 7) {
            f32 h = *(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8);
            if (*(f32 *)(npc + 0x2a4) < -(c100 + h)) {
                npcDelete_801c8d70(npc);
            } else if (*(u32 *)(npc + 0x654) & 2U) {
                npcDelete_801c8d70(npc);
            } else {
                Vec3 bmin;
                Vec3 bmax;
                s32 out = 0;
                hitGetMapEntryBbox(0, &bmin, &bmax);
                if (*(f32 *)(npc + 0x2a0) < bmin.x - 200.0f) out = 1;
                if (*(f32 *)(npc + 0x2a0) > bmax.x + 200.0f) out = 1;
                if (*(f32 *)(npc + 0x2a4) > bmax.y + 200.0f) out = 1;
                if (*(f32 *)(npc + 0x2a4) < bmin.y - 200.0f) out = 1;
                if (*(f32 *)(npc + 0x2a8) < bmin.z - 200.0f) out = 1;
                if (*(f32 *)(npc + 0x2a8) > bmax.z + 200.0f) out = 1;
                if (out != 0) {
                    npcDelete_801c8d70(npc);
                }
            }
        } else {
            s32 out1 = 0;
            s32 out2 = 0;
            if (*(void **)(npc + 0x40c) != NULL) {
                if (func_80121e18(*(void **)(npc + 0x40c)) == 2) {
                    out1 = 1;
                }
            } else if (!(*(u32 *)(npc + 0xc) & 0x100U)) {
                Vec3 bmin;
                Vec3 bmax;
                hitGetMapEntryBbox(0, &bmin, &bmax);
                if (*(f32 *)(npc + 0x2a0) < bmin.x - c1000) out1 = 1;
                if (*(f32 *)(npc + 0x2a0) > c1000 + bmax.x) out1 = 1;
                if (*(f32 *)(npc + 0x2a4) > c1000 + bmax.y) out1 = 1;
                if (*(f32 *)(npc + 0x2a4) < bmin.y - c1000) out1 = 1;
                if (*(f32 *)(npc + 0x2a8) < bmin.z - c1000) out1 = 1;
                if (*(f32 *)(npc + 0x2a8) > c1000 + bmax.z) out1 = 1;
            }
            if (*(u32 *)lbl_805ae188 & 0x10U) {
                Vec3 bmin;
                Vec3 bmax;
                hitGetMapEntryBbox(0, &bmin, &bmax);
                if (*(f32 *)(npc + 0x2a0) < bmin.x - c1000) out2 = 1;
                if (*(f32 *)(npc + 0x2a0) > c1000 + bmax.x) out2 = 1;
                if (*(f32 *)(npc + 0x2a4) > c1000 + bmax.y) out2 = 1;
                if (*(f32 *)(npc + 0x2a4) < bmin.y - c1000) out2 = 1;
                if (*(f32 *)(npc + 0x2a8) < bmin.z - c1000) out2 = 1;
                if (*(f32 *)(npc + 0x2a8) > c1000 + bmax.z) out2 = 1;
            }
            if (!(*(u32 *)(npc + 8) & 0x400000U) && (out1 != 0 || out2 != 0)) {
                *(f32 *)(npc + 0x2a4) = -1000.0f;
                if (*(u32 *)(npc + 8) & 0x200000U) {
                    switch (*(u8 *)(npc + 0x705)) {
                        case 1:
                            *(Vec3 *)(npc + 0x2a0) = *(Vec3 *)(npc + 0x2e0);
                            *(s64 *)(npc + 0x418) = *(s64 *)(npc + 0x430);
                            *(f32 *)(npc + 0x420) = *(f32 *)(npc + 0x444);
                            break;
                        default: {
                            u8 *evt;
                            *(Vec3 *)(npc + 0x2a0) = *(Vec3 *)(npc + 0x2e0);
                            *(s64 *)(npc + 0x418) = *(s64 *)(npc + 0x430);
                            *(f32 *)(npc + 0x420) = *(f32 *)(npc + 0x444);
                            evtDeleteID(*(s32 *)(npc + 0x394));
                            evt = (u8 *)evtEntry(*(void **)(npc + 0x348), 0, 0);
                            *(void **)(evt + 0x168) = npc;
                            *(s32 *)(npc + 0x394) = *(s32 *)(evt + 0x158);
                            *(s32 *)(npc + 0x38c) = 0;
                            *(s32 *)(npc + 0x42c) = 0;
                            *(s32 *)(npc + 0x428) = 0;
                            *(u32 *)(npc + 0x10) |= 0x02000000U;
                            break;
                        }
                    }
                } else {
                    npcDelete_801c8d70(npc);
                }
            } else {
                if (!(*(u32 *)(npc + 0x10) & 0x02000000U) && !(*(u32 *)(npc + 0x654) & 1U)) {
                    if (npcMarioDistX_801c8d70((const f32 *)(npc + 0x2a0), c1000) < 300.0f) {
                        continue;
                    }
                    if (*(u32 *)(npc + 8) & 0x200000U) {
                        if (npcMarioDistX_801c8d70((const f32 *)(npc + 0x2e0), c1000) >= 300.0f) {
                            u8 *evt;
                            *(Vec3 *)(npc + 0x2a0) = *(Vec3 *)(npc + 0x2e0);
                            evtDeleteID(*(s32 *)(npc + 0x394));
                            evt = (u8 *)evtEntry(*(void **)(npc + 0x348), 0, 0);
                            *(void **)(evt + 0x168) = npc;
                            *(s32 *)(npc + 0x394) = *(s32 *)(evt + 0x158);
                            *(s32 *)(npc + 0x38c) = 0;
                            *(s32 *)(npc + 0x42c) = 0;
                            *(s32 *)(npc + 0x428) = 0;
                            *(u32 *)(npc + 0x10) |= 0x02000000U;
                        }
                    } else if (!(*(u32 *)(npc + 0xc) & 0x4000U) && !(*(u32 *)lbl_805ae188 & 8U) && *(s32 *)(npc + 0x2f8) == 3) {
                        f32 dist;
                        if (*(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1) {
                            dist = npcMarioDistX_801c8d70((const f32 *)(npc + 0x2a0), c1000);
                        } else {
                            dist = npcMarioDistXZ_801c8d70((const Vec3 *)(npc + 0x2a0), c1000);
                        }
                        if (dist < 500.0f) {
                            continue;
                        }
                        npcDelete_801c8d70(npc);
                    }
                }
            }
        }
    }
}


static inline s32 func_801b0ed4_getParam(u8 * part, s32 key) {
    s32 * tbl = *(s32 **)(part + 0x50);
    s32 i;
    if (tbl == 0) {
        return 0;
    }
    for (i = 0; i < 100; i++) {
        if (tbl[0] <= 0) {
            return 0;
        }
        if (tbl[0] == key) {
            return tbl[1];
        }
        tbl += 2;
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return 0;
}

static inline f32 func_801b0ed4_getH(u8 * part) {
    f32 h = (f32)func_801b0ed4_getParam(part, 3);
    f32 base = *(f32 *)(part + 0x40);
    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) != 0 && __fabs(h) > 1.0) {
        base = h;
    }
    return base * *(f32 *)(part + 0xf8);
}

static inline void func_801b0ed4_calcPos(u8 * part, Vec3 * out) {
    Vec3 pos = *(Vec3*)(part + 8);
    u8 * anim = part + 0x54;
    u8 * owner = *(u8 **)(part + 0x388);
    s32 dir;
    if (*(u32 *)(part + 0x2c) & 0x00200000U) {
        dir = *(s32 *)(owner + 0x508);
    } else {
        dir = *(s32 *)(part + 0x48);
    }
    if (*(u32 *)(part + 0x2c) & 0x01000000U) {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
    } else {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
    }
    pos.x = *(f32 *)(anim + 0x138);
    pos.y = *(f32 *)(anim + 0x13c);
    pos.z = *(f32 *)(anim + 0x140);
    *out = pos;
}

s32 func_801b0ed4(s32 mode, u8 * pa, u8 * pb) {
    s32 bCheck;
    s32 aCheck;
    s32 bFlip;
    s32 aFlip;
    u8 * npcA = *(u8 **)(pa + 0x388);
    u8 * npcB = *(u8 **)(pb + 0x388);
    s32 is3d = 1;
    u32 flagsB;
    Vec3 pA, pB;

    if (*(s32 *)((u8 *)lbl_805ae188 + 0xc) == 0) {
        is3d = 0;
    }
    flagsB = *(u32 *)(pb + 0x2c);
    if (flagsB & 1U) {
        return 0;
    }
    if (mode == 0 && (flagsB & 2U)) {
        return 0;
    }
    if (mode == 1 && (flagsB & 4U)) {
        return 0;
    }
    if (!((*(u32 *)(npcA + 8) & 0x00080000U) && (*(u32 *)(npcB + 8) & 0x00080000U))) {
        s32 aDim = *(s32 *)(npcA + 0x2ec);
        s32 bDim = *(s32 *)(npcB + 0x2ec);
        aFlip = 0;
        if ((*(u32 *)(npcA + 0x10) & 3U) != 0 && *(s32 *)(npcA + 0x2f8) == 3) {
            aFlip = 1;
        }
        bFlip = 0;
        if ((*(u32 *)(npcB + 0x10) & 3U) != 0 && *(s32 *)(npcB + 0x2f8) == 3) {
            bFlip = 1;
        }
        aCheck = 0;
        if (!(*(u32 *)(npcA + 8) & 0x00080000U) && !(*(u32 *)(pa + 0x2c) & 8U)) {
            aCheck = 1;
        }
        bCheck = 0;
        if (!(*(u32 *)(npcB + 8) & 0x00080000U) && !(flagsB & 8U)) {
            bCheck = 1;
        }
        if (aFlip == 0 && bFlip == 0) {
            if (aCheck == 0) {
                aDim = *(s32 *)((u8 *)camGetPtr(*(s32 *)((u8 *)marioGetPtr() + 0x120)) + 0x158) != 1;
            }
            if (bCheck == 0) {
                bDim = *(s32 *)((u8 *)camGetPtr(*(s32 *)((u8 *)marioGetPtr() + 0x120)) + 0x158) != 1;
            }
            if (aDim != bDim) {
                return 0;
            }
        } else if (aFlip != bFlip) {
            if (*(s32 *)((u8 *)camGetPtr(*(s32 *)((u8 *)marioGetPtr() + 0x120)) + 0x158) == 1) {
                if ((aFlip != 0 && bCheck != 0 && *(s32 *)(npcB + 0x2ec) == 1) ||
                    (bFlip != 0 && aCheck != 0 && *(s32 *)(npcA + 0x2ec) == 1)) {
                    return 0;
                }
            }
        }
    }

    func_801b0ed4_calcPos(pa, &pA);
    func_801b0ed4_calcPos(pb, &pB);

    if ((*(u16 *)(pa + 2) == 2 || *(u16 *)(pa + 2) == 3) &&
        (*(u16 *)(pb + 2) == 2 || *(u16 *)(pb + 2) == 3)) {
        if (is3d == 0) {
            f32 dist = distABf(pA.x, pA.y, pB.x, pB.y);
            f32 hB = func_801b0ed4_getH(pb);
            f32 hA = func_801b0ed4_getH(pa);
            f32 wB = *(f32 *)(pb + 0x3c) * *(f32 *)(pb + 0xf4);
            f32 wA = *(f32 *)(pa + 0x3c) * *(f32 *)(pa + 0xf4);
            f32 r = (hB + (hA + (wA + wB))) / 4.0f;
            if (dist > r) {
                return 0;
            }
        } else {
            Vec3 diff;
            f32 dist;
            f32 hB, hA, wB, wA, dA, dB, sum;
            PSVECSubtract(&pA, &pB, &diff);
            dist = PSVecMag(&diff);
            hB = func_801b0ed4_getH(pb);
            hA = func_801b0ed4_getH(pa);
            wB = *(f32 *)(pb + 0x3c) * *(f32 *)(pb + 0xf4);
            wA = *(f32 *)(pa + 0x3c) * *(f32 *)(pa + 0xf4);
            dA = *(f32 *)(pa + 0x44) * *(f32 *)(pa + 0xfc);
            dB = *(f32 *)(pb + 0x44) * *(f32 *)(pb + 0xfc);
            sum = dB + (dA + (hB + (hA + (wA + wB))));
            if (dist > sum / 6.0f) {
                return 0;
            }
        }
    } else {
        f32 wB = *(f32 *)(pb + 0x3c) * *(f32 *)(pb + 0xf4);
        f32 wA = *(f32 *)(pa + 0x3c) * *(f32 *)(pa + 0xf4);
        f32 hA, hB;
        if (pA.x - 0.5f * wA > pB.x + 0.5f * wB) {
            return 0;
        }
        if (pB.x - 0.5f * wB > pA.x + 0.5f * wA) {
            return 0;
        }
        hA = func_801b0ed4_getH(pa);
        hB = func_801b0ed4_getH(pb);
        if (pA.y - 0.5f * hA > pB.y + 0.5f * hB) {
            return 0;
        }
        hB = func_801b0ed4_getH(pb);
        hA = func_801b0ed4_getH(pa);
        if (pB.y - 0.5f * hB > pA.y + 0.5f * hA) {
            return 0;
        }
        if (is3d != 0) {
            f32 dB = *(f32 *)(pb + 0x44) * *(f32 *)(pb + 0xfc);
            f32 dA = *(f32 *)(pa + 0x44) * *(f32 *)(pa + 0xfc);
            if (pA.z - 0.5f * dA > pB.z + 0.5f * dB) {
                return 0;
            }
            if (pB.z - 0.5f * dB > pA.z + 0.5f * dA) {
                return 0;
            }
        }
    }
    return 1;
}


extern void func_800a4c64(s32, f32, f32, f32);
extern void * func_800bc828(s32, s32, f32, f32, f32);
extern void func_800bcb38(void *);
extern void func_801299f8(void);
extern void pouchAddXp(s32);
extern void pouchRegisterJumpCombo(s32);

typedef struct {
    u32 reqFlag;
    s32 statusId;
    s32 levelMul;
    u32 setFlag;
} NpcStatusTblEntry;

extern NpcStatusTblEntry lbl_8042aa50[];

static inline u8 * func_801c65e8_findPart(u8 * npc, s32 id) {
    u8 * p = *(u8 **)(npc + 0x714);
    while (p != 0) {
        if ((s32)*(u16 *)(p + 0) == id) {
            return p;
        }
        p = *(u8 **)(p + 0x390);
    }
    return 0;
}

static inline void func_801c65e8_getPartDef(u8 * npc, u8 * part, s32 type, s32 * outDef, u32 * outAttr) {
    s32 partId = *(u16 *)(part + 0);
    u8 * p;
    *outDef = 0;
    *outAttr = 0;
    if (*(u8 **)(npc + 0x714) == 0) {
        __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    p = func_801c65e8_findPart(npc, partId);
    if (p == 0) {
        __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    if (*(void **)(p + 0x4c) == 0) {
        __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24);
        return;
    }
    npcGetDefense(*(u8 **)(p + 0x4c), type, outDef, outAttr);
}

static inline s32 func_801c65e8_getCb(u8 * npc, s32 key) {
    s32 * tbl = *(s32 **)(npc + 0x718);
    s32 i;
    if (tbl == 0) {
        return 0;
    }
    for (i = 0; i < 100; i++) {
        if (tbl[0] <= 0) {
            return 0;
        }
        if (tbl[0] == key) {
            return tbl[1];
        }
        tbl += 2;
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return 0;
}

typedef s32 (*NpcDmgCb1)(u8 *, u8 *, s32, s32, s32, u32);
typedef s32 (*NpcDmgCb2)(u8 *, u8 *, s32, s32, s32, u32);
typedef void (*NpcDmgCb6b0)(u8 *, u8 *, s32, void *, s32);

s32 func_801c65e8(s32 arg0, NpcPart * part_arg, s32 atkType, s32 power, s32 flags_arg, s32 statusBonus) {
    s32 cbRes;
    s32 hasStatus;
    u8 * npc;
    s32 dmg;
    s32 gaveXp = 1;
    u8 * mp;
    s32 appliedStatus;
    s32 def;
    u32 attr;
    s32 xp;
    s32 killed;

    mp = (u8 *)marioGetPtr();
    appliedStatus = 0;
    if (part_arg == 0) {
        return 3;
    }
    npc = *(u8 **)((u8 *)part_arg + 0x388);
    if (*(s32 *)(npc + 0x6e4) != 0) {
        return 3;
    }

    switch (atkType) {
    case 0x25:
        def = 0;
        attr = 0;
        break;
    default:
        if ((u32)flags_arg & 0x04000000U) {
            def = 0;
            attr = 0;
        } else {
            func_801c65e8_getPartDef(npc, (u8 *)part_arg, atkType, &def, &attr);
            if ((atkType == 4 || atkType == 6) && (u8 *)arg0 != 0 && *(u8 **)((u8 *)arg0 + 0x6f4) != 0) {
                s32 def2;
                u32 attr2;
                npcGetDefense(*(u8 **)((u8 *)arg0 + 0x6f4), atkType, &def2, &attr2);
                def -= def2;
                if (def < 0) {
                    def = 0;
                }
            }
        }
        break;
    }

    if (attr & 4U) {
        return 3;
    }

    *(s32 *)(npc + 0x1c) = atkType;
    if (atkType == 1) {
        *(f32 *)(npc + 0x630) = 1.0f;
    }

    {
        NpcStatusTblEntry * ent;
        for (ent = lbl_8042aa50; ent->reqFlag != 0; ent++) {
            if ((u32)flags_arg & ent->reqFlag) {
                if (ent->reqFlag == 0x40000U) {
                    s32 t = *(s32 *)(npc + 0x49c);
                    if (t != 0x144 && t != 0x145 && t != 0x146) {
                        continue;
                    }
                }
                if (ent->reqFlag == 0x4000U) {
                    s32 t = *(s32 *)(npc + 0x49c);
                    if (t == 0x144 || t == 0x145 || t == 0x146) {
                        continue;
                    }
                }
                {
                    s32 chance;
                    u32 sAttr;
                    func_801c65e8_getPartDef(npc, (u8 *)part_arg, ent->statusId, &chance, &sAttr);
                    chance += ent->levelMul * (pouchGetLevel() - *(s32 *)(npc + 0x61c)) + statusBonus;
                    if (sAttr & 5U) {
                        chance = 0;
                    }
                    if (irand(99) < chance) {
                        flags_arg |= ent->setFlag;
                        break;
                    }
                }
            }
        }
    }

    if ((u32)flags_arg & 0x000003e0U) {
        hasStatus = 1;
    } else {
        hasStatus = 0;
    }

    if (atkType == 2) {
        *(s32 *)(mp + 0x14a0) = 0;
    }

    cbRes = 4;
    {
        NpcDmgCb1 cb = (NpcDmgCb1)func_801c65e8_getCb(*(u8 **)((u8 *)part_arg + 0x388), 0x14);
        if (cb != 0) {
            cbRes = cb((u8 *)arg0, (u8 *)part_arg, *(s32 *)(npc + 0x1c), atkType, power, (u32)flags_arg);
            if (cbRes == 3 || cbRes == 1) {
                return cbRes;
            }
        }
    }

    dmg = power - def;
    if ((attr & 2U) && dmg > 0) {
        dmg = 1;
    }
    if (attr & 1U) {
        dmg = 0;
    }
    if (cbRes == 0) {
        dmg = 0;
    }
    if (attr & 0x10U) {
        if (dmg > 0) {
            dmg -= dmg * 2;
        } else {
            dmg = 0;
        }
    } else if (dmg < 0) {
        dmg = 0;
    }

    if (dmg <= 0 && hasStatus == 0) {
        if (!(((u32)flags_arg & 0x00800000U) && (*(s32 *)(npc + 0x4f0) <= 0 || *(f32 *)(npc + 0x624) > 0.0f))) {
            gaveXp = 0;
            if (*(u32 *)((u8 *)part_arg + 0x30) & 2U) {
                gaveXp = 1;
            } else if ((u32)flags_arg & 0x001000f7U) {
                *(s32 *)(npc + 0x334) += 1;
                gaveXp = 1;
            } else if ((u32)flags_arg & 8U) {
                gaveXp = 1;
            }
            if (atkType != 0x25 && atkType != 0x26) {
                if (dmg < 0) {
                    *(s32 *)(npc + 0x4f0) -= dmg;
                }
                if (gaveXp == 0) {
                    if (atkType == 0 || atkType == 1 || atkType == 2 || atkType == 3 ||
                        atkType == 4 || atkType == 5 || atkType == 9 || atkType == 10 ||
                        atkType == 11 || atkType == 12 || atkType == 13 || atkType == 14 ||
                        atkType == 16 || atkType == 17 || atkType == 22 || atkType == 24 ||
                        atkType == 25 || atkType == 26 || atkType == 31 || atkType == 32) {
                        Vec3 p;
                        func_801b0ed4_calcPos((u8 *)part_arg, &p);
                        if (*(s32 *)(npc + 0x2f8) == 4) {
                            u8 * mp2 = (u8 *)marioGetPtr();
                            if (*(s32 *)(mp2 + 0x3a4) != 0) {
                                *(s32 *)(mp2 + 0x3a4) = 0;
                                *(s32 *)(mp2 + 0x3ac) = 0;
                                func_801299f8();
                            } else {
                                *(u32 *)(npc + 0x46c) &= ~4U;
                                func_8016a3bc();
                            }
                            *(s32 *)(npc + 0x338) = -1;
                            if (*(s32 *)(npc + 0x2f8) != 1 && *(s32 *)(npc + 0x2f8) != 2) {
                                *(s32 *)(npc + 0x2f4) = *(s32 *)(npc + 0x2f8);
                            }
                            flags_arg |= 0x800;
                            *(s32 *)(npc + 0x2f8) = 1;
                        }
                        if (!(*(u32 *)(npc + 0xc) & 0x08000000U)) {
                            if (atkType == 2) {
                                func_800c9f60(0, 0, 0, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64));
                            } else {
                                f32 h = func_801b0ed4_getH((u8 *)part_arg);
                                func_800c9f60(0, 0, 0, p.x, 0.5f * h + p.y, p.z);
                            }
                        }
                        {
                            NpcDmgCb2 cb2 = (NpcDmgCb2)func_801c65e8_getCb(*(u8 **)((u8 *)part_arg + 0x388), 0x16);
                            if (cb2 != 0) {
                                s32 r = cb2((u8 *)arg0, (u8 *)part_arg, atkType, 0x24, 0, (u32)flags_arg);
                                if (r != 4) {
                                    return r;
                                }
                            }
                        }
                        *(u32 *)(npc + 0x398) |= 2U;
                        *(s32 *)(npc + 0x14) = 0x24;
                        *(s32 *)(npc + 0x4f8) = *(u16 *)((u8 *)part_arg + 0);
                        *(s32 *)(npc + 0x4f4) = 0;
                        *(u32 *)(npc + 0x4fc) = (u32)flags_arg;
                        return 0;
                    }
                } else if (*(u32 *)((u8 *)part_arg + 0x30) & 2U) {
                    if (atkType == 0 || atkType == 1 || atkType == 2 || atkType == 3 ||
                        atkType == 4 || atkType == 5 || atkType == 9 || atkType == 10 ||
                        atkType == 11 || atkType == 12 || atkType == 13 || atkType == 14 ||
                        atkType == 16 || atkType == 17 || atkType == 22 || atkType == 24 ||
                        atkType == 25 || atkType == 26 || atkType == 29 || atkType == 31 ||
                        atkType == 32) {
                        atkType = 0x24;
                        if ((u32)flags_arg & 0x00080000U) {
                            Vec3 p;
                            f32 h;
                            func_801b0ed4_calcPos((u8 *)part_arg, &p);
                            h = func_801b0ed4_getH((u8 *)part_arg);
                            func_800c9f60(0, 0, 0, p.x, 0.5f * h + p.y, p.z);
                        }
                    }
                }
            }
        }
    }

    if (atkType == 0x12 || atkType == 0x13) {
        dmg = 0;
        gaveXp = 0;
    }

    {
        NpcStatusTblEntry * ent;
        for (ent = lbl_8042aa50; ent->setFlag != 0; ent++) {
            if ((u32)flags_arg & ent->setFlag) {
                if (func_801d02ac(npc, ent->statusId) != 0) {
                    appliedStatus = ent->statusId;
                    if (appliedStatus == 0x30) {
                        atkType = 0x30;
                    } else if (atkType == 0) {
                        atkType = appliedStatus;
                    }
                }
                break;
            }
        }
    }

    if (*(s32 *)(npc + 0x620) == 0x2d && *(f32 *)(npc + 0x624) > 0.0f && dmg > 0 && appliedStatus == 0) {
        *(f32 *)(npc + 0x624) = 0.0f;
        *(s32 *)(npc + 0x620) = 0;
        if (*(void **)(npc + 0x628) != 0) {
            effSoftDelete(*(void **)(npc + 0x628));
            *(void **)(npc + 0x628) = 0;
        }
    }

    *(s32 *)(npc + 0x14) = atkType;
    *(s32 *)(npc + 0x4f8) = *(u16 *)((u8 *)part_arg + 0);
    *(s32 *)(npc + 0x4f4) = dmg;
    *(u32 *)(npc + 0x4fc) = (u32)flags_arg;

    if (!(attr & 8U)) {
        *(s32 *)(npc + 0x4f0) -= dmg;
        if (*(s32 *)(npc + 0x4f0) <= 0) {
            *(s32 *)(npc + 0x4f0) = 0;
        }
    }

    xp = 0;
    killed = 0;
    if (!((u32)flags_arg & 0x00400000U) && !((u32)flags_arg & 0x00000400U) && !(*(u32 *)(npc + 0x10) & 0x00010000U)) {
        s32 isSpecial = (*(s32 *)(npc + 0x4a0) == 0xcb || *(s32 *)(npc + 0x4a0) == 0xcc) ? 1 : 0;
        if (atkType == 2) {
            *(s32 *)(mp + 0x14a0) = *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x3c);
            if (*(s32 *)(npc + 0x4f0) <= 0) {
                if (!(*(u32 *)(npc + 0x10) & 0x01000000U) && gaveXp != 0) {
                    s32 baseXp;
                    *(s32 *)(mp + 0x133c) += 1;
                    pouchRegisterJumpCombo(*(s32 *)(mp + 0x133c));
                    *(s32 *)(npc + 0x32c) += 1;
                    killed = 1;
                    baseXp = *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x38);
                    if (*(s32 *)(npc + 0x370) != 0 && *(s32 *)(npc + 0x32c) >= 2) {
                        if (*(s32 *)(mp + 0x1340) < 1000) {
                            *(s32 *)(mp + 0x1340) += baseXp;
                        } else {
                            *(s32 *)(mp + 0x1340) -= *(s32 *)(mp + 0x1340) * 2;
                            if (*(s32 *)(mp + 0x1340) < 0) {
                                s32 sfx = spsndSFXOn_3D(lbl_80339c04 + 0x58c, (Vec3 *)(npc + 0x2a0));
                                if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                                    spsndSFX_flagOn(sfx, 0x400);
                                }
                            }
                        }
                    } else if (isSpecial == 0) {
                        *(s32 *)(mp + 0x1340) += baseXp;
                    }
                    if (isSpecial != 0) {
                        xp = npcHandleHitXp(mp, npc, baseXp, 0);
                    } else {
                        xp = npcHandleHitXp(mp, npc, *(s32 *)(mp + 0x1340), 0);
                    }
                }
            } else if (gaveXp != 0) {
                *(s32 *)(mp + 0x133c) += 1;
                pouchRegisterJumpCombo(*(s32 *)(mp + 0x133c));
                *(s32 *)(npc + 0x32c) += 1;
                if (*(s32 *)(npc + 0x370) != 0 && *(s32 *)(npc + 0x32c) >= 2) {
                    if (*(s32 *)(mp + 0x1340) < 1000) {
                        *(s32 *)(mp + 0x1340) += *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x38);
                    } else {
                        *(s32 *)(mp + 0x1340) -= *(s32 *)(mp + 0x1340) * 2;
                        if (*(s32 *)(mp + 0x1340) < 0) {
                            s32 sfx = spsndSFXOn_3D(lbl_80339c04 + 0x58c, (Vec3 *)(npc + 0x2a0));
                            if (*(s32 *)(npc + 0x44) != -1 && !(animPoseGetFlagF0(*(s32 *)(npc + 0x44)) & 0x20000000U)) {
                                spsndSFX_flagOn(sfx, 0x400);
                            }
                        }
                    }
                } else if (isSpecial == 0) {
                    *(s32 *)(mp + 0x1340) += *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x3a);
                }
                if (isSpecial != 0) {
                    xp = npcHandleHitXp(mp, npc, *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x3a), 0);
                } else {
                    xp = npcHandleHitXp(mp, npc, *(s32 *)(mp + 0x1340), 0);
                }
            }
        } else if (*(s32 *)(npc + 0x14) == 5) {
            if ((u8 *)arg0 != 0 && *(u32 *)((u8 *)arg0 + 0x30c) <= 1U) {
                if (*(s32 *)(npc + 0x4f0) <= 0) {
                    if ((u8 *)arg0 != 0) {
                        *(s32 *)((u8 *)arg0 + 0x32c) = 0;
                        *(s32 *)((u8 *)arg0 + 0x328) += 1;
                        if (isSpecial == 0) {
                            if (*(u32 *)(npc + 0xc) & 8U) {
                                xp = 0;
                            } else {
                                *(s32 *)((u8 *)arg0 + 0x330) += *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x38);
                                xp = npcHandleHitXp(mp, npc, *(s32 *)((u8 *)arg0 + 0x330), 0);
                            }
                        } else {
                            xp = npcHandleHitXp(mp, npc, *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x38), 0);
                        }
                    } else if (isSpecial == 0) {
                        if (*(u32 *)(npc + 0xc) & 8U) {
                            xp = 0;
                        } else {
                            xp = npcHandleHitXp(mp, npc, *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x38), 1);
                        }
                    } else {
                        xp = npcHandleHitXp(mp, npc, *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x38), 0);
                    }
                    killed = 1;
                } else if (gaveXp != 0) {
                    if ((u8 *)arg0 != 0) {
                        *(s32 *)((u8 *)arg0 + 0x32c) = 0;
                        *(s32 *)((u8 *)arg0 + 0x328) += 1;
                        if (isSpecial == 0) {
                            *(s32 *)((u8 *)arg0 + 0x330) += *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x3a);
                            xp = npcHandleHitXp(mp, npc, *(s32 *)((u8 *)arg0 + 0x330), 0);
                        } else {
                            xp = npcHandleHitXp(mp, npc, *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x3a), 0);
                        }
                    } else if (isSpecial == 0) {
                        xp = npcHandleHitXp(mp, npc, *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x3a), 1);
                    } else {
                        xp = npcHandleHitXp(mp, npc, *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x3a), 0);
                    }
                }
            }
        } else if (*(s32 *)(npc + 0x14) == 4) {
            if (*(s32 *)(npc + 0x4f0) <= 0) {
                if ((u8 *)arg0 != 0) {
                    s32 curXp;
                    *(s32 *)((u8 *)arg0 + 0x31c) += 1;
                    curXp = *(s32 *)((u8 *)arg0 + 0x320) + *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x38);
                    *(s32 *)((u8 *)arg0 + 0x320) = curXp;
                    xp = npcHandleHitXp(mp, npc, isSpecial ? *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x38) : curXp, 0);
                } else {
                    xp = npcHandleHitXp(mp, npc, *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x38), 1);
                }
                killed = 1;
            } else if (gaveXp != 0) {
                if ((u8 *)arg0 != 0) {
                    s32 curXp;
                    *(s32 *)((u8 *)arg0 + 0x31c) += 1;
                    curXp = *(s32 *)((u8 *)arg0 + 0x320) + *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x3a);
                    *(s32 *)((u8 *)arg0 + 0x320) = curXp;
                    xp = npcHandleHitXp(mp, npc, isSpecial ? *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x3a) : curXp, 0);
                } else {
                    xp = npcHandleHitXp(mp, npc, *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x3a), 1);
                }
            }
        } else if (atkType != 0x24) {
            if (*(s32 *)(npc + 0x4f0) <= 0) {
                xp = npcHandleHitXp(mp, npc, *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x38), 0);
                killed = 1;
            } else if (gaveXp != 0) {
                xp = npcHandleHitXp(mp, npc, *(s16 *)((u8 *)&lbl_8043bf30[*(s32 *)(npc + 0x49c)] + 0x3a), 0);
            }
        }
        if (mp != 0 && xp != 0) {
            pouchAddXp(xp);
            if (killed != 0) {
                *(s32 *)(npc + 0x710) += 1;
            }
        }
    }

    if (*(s32 *)(npc + 0x2f8) == 4) {
        u8 * mp2 = (u8 *)marioGetPtr();
        if (*(s32 *)(mp2 + 0x3a4) != 0) {
            *(s32 *)(mp2 + 0x3a4) = 0;
            *(s32 *)(mp2 + 0x3ac) = 0;
            func_801299f8();
        } else {
            *(u32 *)(npc + 0x46c) &= ~4U;
            func_8016a3bc();
        }
        *(s32 *)(npc + 0x338) = -1;
        *(s32 *)(npc + 0x2f8) = 1;
    }

    if (!((u32)flags_arg & 0x10U)) {
        *(s32 *)(npc + 0x4d4) = 0;
        *(f32 *)(npc + 0x4e4) = 0.0f;
        *(f32 *)(npc + 0x4dc) = 0.0f;
        *(f32 *)(npc + 0x4e0) = 0.0f;
    } else {
        *(u32 *)(npc + 0x10) &= ~3U;
    }

    *(f32 *)(npc + 0x578) = 0.1f;

    if (dmg > 0) {
        Vec3 p;
        func_801b0ed4_calcPos((u8 *)part_arg, &p);
        if (!(*(u32 *)(npc + 0xc) & 0x04000000U)) {
            if (atkType == 0x21) {
                func_800a4c64(0, p.x, p.y, p.z);
            } else if (atkType != 8 && !((u32)flags_arg & 0x08000000U) && !(*(u32 *)(npc + 0xc) & 0x02000000U)) {
                switch (*(s32 *)(npc + 0x49c)) {
                case 0x13d: {
                    u8 * p4 = func_801c65e8_findPart(npc, 4);
                    Vec3 p2;
                    func_801b0ed4_calcPos(p4, &p2);
                    func_800bcb38(func_800bc828(1, dmg, p2.x, p2.y, p2.z));
                    break;
                }
                default:
                    func_800bcb38(func_800bc828(1, dmg, p.x, p.y, p.z));
                    break;
                }
            } else {
                func_800bcb38(func_800bc828(1, -1, p.x, p.y, p.z));
            }
        }
    }

    if (dmg > 0 && ((u32)flags_arg & 0x00200000U)) {
        func_80058700(5, 0xfa, 1.0f, 1.0f, 0.0f);
    }

    {
        NpcDmgCb1 cb3 = (NpcDmgCb1)func_801c65e8_getCb(*(u8 **)((u8 *)part_arg + 0x388), 0x15);
        if (cb3 != 0) {
            s32 r = cb3((u8 *)arg0, (u8 *)part_arg, *(s32 *)(npc + 0x1c), atkType, power, (u32)flags_arg);
            if (r != 4) {
                return r;
            }
        }
    }

    if (((u32)flags_arg & 0x00200000U) && *(void **)(npc + 0x6b0) != 0 && power > 0) {
        ((NpcDmgCb6b0)*(void **)(npc + 0x6b0))(npc, (u8 *)part_arg, 4, npc + 0x2a0, 0);
    }
    if (*(s32 *)(npc + 0x18) == 4 && *(void **)(npc + 0x6b0) != 0 && power > 0) {
        ((NpcDmgCb6b0)*(void **)(npc + 0x6b0))(npc, (u8 *)part_arg, 3, npc + 0x2a0, 0);
    }
    if (dmg > 0 && *(s32 *)(npc + 0x4f0) > 0 && *(void **)(npc + 0x6b0) != 0) {
        switch (atkType) {
        case 7:
            ((NpcDmgCb6b0)*(void **)(npc + 0x6b0))(npc, (u8 *)part_arg, 6, npc + 0x2a0, 0);
            break;
        case 10:
            ((NpcDmgCb6b0)*(void **)(npc + 0x6b0))(npc, (u8 *)part_arg, 7, npc + 0x2a0, 0);
            break;
        case 17:
            ((NpcDmgCb6b0)*(void **)(npc + 0x6b0))(npc, (u8 *)part_arg, 8, npc + 0x2a0, 0);
            break;
        case 15:
            ((NpcDmgCb6b0)*(void **)(npc + 0x6b0))(npc, (u8 *)part_arg, 9, npc + 0x2a0, 0);
            break;
        }
    }

    switch (atkType) {
    case 1:
    case 2:
    case 9:
    case 22:
        if (*(s32 *)(npc + 0x4f0) > 0 || ((u32)flags_arg & 0x00400000U)) {
            *(u32 *)(npc + 0x398) |= 2U;
        } else {
            *(u32 *)(npc + 0x10) |= 0x00010000U;
            if (*(s32 *)(npc + 0x2f8) == 6 || *(s32 *)(npc + 0x2f8) == 7) {
                *(u32 *)(npc + 0x10) |= 0x01000000U;
            }
            if (*(s32 *)(npc + 0x2ec) == 0 && *(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1) {
                *(s32 *)(npc + 0x2f8) = 7;
                *(s32 *)(npc + 0x14) = atkType;
                *(u32 *)(npc + 0x398) = 0x80000000U;
            } else {
                *(s32 *)(npc + 0x2f8) = 6;
                *(u32 *)(npc + 0x398) |= 0x80000000U;
            }
            *(u32 *)(npc + 0xc) |= 0x01000000U;
        }
        break;
    case 7:
    case 8:
        if (*(s32 *)(npc + 0x4f0) > 0 || ((u32)flags_arg & 0x00400000U)) {
            *(u32 *)(npc + 0x398) |= 2U;
        } else {
            *(u32 *)(npc + 0x10) |= 0x00010000U;
            if (*(s32 *)(npc + 0x2ec) == 0 && *(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1) {
                *(s32 *)(npc + 0x2f8) = 7;
                *(s32 *)(npc + 0x14) = 7;
                *(u32 *)(npc + 0x398) = 0x80000000U;
            } else {
                *(s32 *)(npc + 0x2f8) = 6;
                *(u32 *)(npc + 0x398) |= 0x80000000U;
            }
            *(u32 *)(npc + 0xc) |= 0x01000000U;
        }
        break;
    case 18:
        *(s32 *)(npc + 0x2f8) = 9;
        *(u32 *)(npc + 0x398) |= 2U;
        break;
    case 19:
        *(s32 *)(npc + 0x2f8) = 10;
        *(u32 *)(npc + 0x398) |= 2U;
        break;
    case 36:
        *(u32 *)(npc + 0x398) |= 2U;
        return 0;
    case 48:
        *(u32 *)(npc + 0x398) |= 2U;
        break;
    default:
        if (*(s32 *)(npc + 0x4f0) > 0 || ((u32)flags_arg & 0x00400000U)) {
            *(u32 *)(npc + 0x398) |= 2U;
        } else {
            *(u32 *)(npc + 0x10) |= 0x00010000U;
            if (*(s32 *)(npc + 0x2ec) == 0 && *(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1) {
                *(s32 *)(npc + 0x2f8) = 7;
                *(s32 *)(npc + 0x14) = atkType;
                *(u32 *)(npc + 0x398) = 0x80000000U;
            } else {
                *(s32 *)(npc + 0x2f8) = 6;
                *(u32 *)(npc + 0x398) |= 0x80000000U;
            }
            *(u32 *)(npc + 0xc) |= 0x01000000U;
        }
        break;
    }
    return 2;
}


extern s32 func_8014680c(void);
extern s32 camUnusedCheck(void);
extern f32 func_80150350(void);
extern void evtStartID(s32 id);
extern void evtStopID(s32 id);
extern void func_801432b8(void);
extern void func_80142c58(void);

void func_801b0480(void);
void func_801b0480(void) {
    s32 i;
    u8 *npc;
    u8 *mp;
    u8 *prevNpc;
    f32 minDist = 1000.0f;

    if (*(void **)((u8 *)lbl_805ae188 + 0x30) != NULL) {
        if (evtCheckID(*(s32 *)((u8 *)lbl_805ae188 + 0x2c)) != 0) {
            return;
        }
    }

    prevNpc = *(u8 **)((u8 *)lbl_805ae188 + 0x28);
    *(void **)((u8 *)lbl_805ae188 + 0x28) = NULL;
    mp = (u8 *)marioGetPtr();
    npc = *(u8 **)((u8 *)lbl_805ae188 + 8);

    for (i = 0; i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        s32 ok = 0;
        f32 dist;

        if ((*(u32 *)(npc + 8) & 1U) &&
            !(*(u32 *)(npc + 8) & 0x40000000U) &&
            !(*(u32 *)(npc + 0xc) & 0x20U) &&
            !(*(u32 *)(npc + 0x46c) & 0x20000U) &&
            *(void **)(npc + 0x380) != NULL &&
            (*(s32 *)(npc + 0x2f8) == 0 || *(s32 *)(npc + 0x2f8) == 1 || *(s32 *)(npc + 0x2f8) == 8) &&
            !marioKeyOffChk() &&
            !marioCtrlOffChk() &&
            func_8014680c() != 0 &&
            !camUnusedCheck()) {
            f32 mh = func_801318bc();
            f32 ny = *(f32 *)(npc + 0x2a4);
            f32 my = *(f32 *)(mp + 0x60);
            if (!(ny > my + mh)) {
                f32 nh = *(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8);
                if (!(ny + nh < my)) {
                    if (camCheck3d(*(s32 *)(mp + 0x120)) == 0 &&
                        (*(s32 *)(npc + 0x2ec) == 0 || (*(u32 *)(npc + 8) & 0x80000U))) {
                        if (__fabs(compAngle(0.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0 ||
                            __fabs(compAngle(180.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0) {
                            dist = __fabsf(*(f32 *)(mp + 0x5c) - *(f32 *)(npc + 0x2a0));
                        } else {
                            dist = __fabsf(*(f32 *)(mp + 0x64) - *(f32 *)(npc + 0x2a8));
                        }
                        goto check_dist;
                    } else if (camCheck3d(*(s32 *)(mp + 0x120)) != 0 &&
                               (*(s32 *)(npc + 0x2ec) == 1 || (*(u32 *)(npc + 8) & 0x80000U))) {
                        dist = distABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8));
                    check_dist:
                        if (!(dist > 0.5f * (*(f32 *)(mp + 0x194) + *(f32 *)(npc + 0x3a0)) + 15.0f) &&
                            !(dist >= minDist)) {
                            ok = 1;
                        }
                    }
                }
            }
        }

        if (ok == 0) {
            *(f32 *)(npc + 0x708) = 0.0f;
            continue;
        }

        if (*(s32 *)(npc + 0x360) != 0) {
            *(f32 *)(npc + 0x708) += *(f32 *)(npc + 0x444);
        }
        if (*(f32 *)(npc + 0x708) >= 3.0f) {
            *(f32 *)(npc + 0x708) = 3.0f;
            continue;
        }

        if (camCheck3d(*(s32 *)(mp + 0x120)) == 0) {
            f32 ang;
            if (__fabs(compAngle(90.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0 ||
                __fabs(compAngle(270.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0) {
                ang = reviseAngle(angleABf(0.0f, *(f32 *)(mp + 0x64), 0.0f, *(f32 *)(npc + 0x2a8)));
            } else {
                ang = reviseAngle(angleABf(*(f32 *)(mp + 0x5c), 0.0f, *(f32 *)(npc + 0x2a0), 0.0f));
            }
            if (__fabsf(compAngle(ang, reviseAngle(func_80150350()))) > 45.0f) {
                *(f32 *)(npc + 0x708) = 0.0f;
                continue;
            }
        } else {
            f32 ang;
            ok = 0;
            ang = reviseAngle(angleABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x64), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8)));
            if (!(__fabsf(compAngle(ang, reviseAngle(func_80150350()))) > 45.0f)) {
                goto set_ok;
            } else if (*(u32 *)(mp + 8) & 0x80000000U) {
                if (__fabs(compAngle(180.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0) {
                    if (*(f32 *)(mp + 0x64) >= *(f32 *)(npc + 0x2a8)) goto skip_ok;
                    goto set_ok;
                } else if (__fabs(compAngle(90.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0) {
                    if (*(f32 *)(mp + 0x5c) >= *(f32 *)(npc + 0x2a0)) goto skip_ok;
                    goto set_ok;
                } else if (__fabs(compAngle(270.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0) {
                    if (*(f32 *)(mp + 0x5c) <= *(f32 *)(npc + 0x2a0)) goto skip_ok;
                    goto set_ok;
                } else {
                    if (*(f32 *)(mp + 0x64) <= *(f32 *)(npc + 0x2a8)) goto skip_ok;
                    goto set_ok;
                }
            } else {
                if (__fabs(compAngle(180.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0) {
                    if (*(f32 *)(mp + 0x64) <= *(f32 *)(npc + 0x2a8)) goto skip_ok;
                    goto set_ok;
                } else if (__fabs(compAngle(90.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0) {
                    if (*(f32 *)(mp + 0x5c) <= *(f32 *)(npc + 0x2a0)) goto skip_ok;
                    goto set_ok;
                } else if (__fabs(compAngle(270.0f, *(f32 *)((u8 *)camGetPtr(*(s32 *)(mp + 0x120)) + 0x180))) < 40.0) {
                    if (*(f32 *)(mp + 0x5c) >= *(f32 *)(npc + 0x2a0)) goto skip_ok;
                    goto set_ok;
                } else {
                    if (*(f32 *)(mp + 0x64) >= *(f32 *)(npc + 0x2a8)) goto skip_ok;
                    goto set_ok;
                }
            }
            set_ok:
                ok = 1;
            skip_ok:;
            if (ok == 0) {
                *(f32 *)(npc + 0x708) = 0.0f;
                continue;
            }
        }

        if (prevNpc == NULL) {
            minDist = dist;
            *(u8 **)((u8 *)lbl_805ae188 + 0x28) = npc;
        } else if (prevNpc == npc) {
            minDist = dist;
            *(u8 **)((u8 *)lbl_805ae188 + 0x28) = npc;
        }
    }

    if (prevNpc != *(u8 **)((u8 *)lbl_805ae188 + 0x28)) {
        if (prevNpc != NULL && *(s32 *)(prevNpc + 0x394) != 0) {
            evtStartID(*(s32 *)(prevNpc + 0x394));
            *(s32 *)(prevNpc + 0x508) = *(s32 *)(prevNpc + 0x50c);
        }
        if (*(u8 **)((u8 *)lbl_805ae188 + 0x28) != NULL) {
            if (*(s32 *)(*(u8 **)((u8 *)lbl_805ae188 + 0x28) + 0x394) != 0) {
                evtStopID(*(s32 *)(*(u8 **)((u8 *)lbl_805ae188 + 0x28) + 0x394));
            }
            if (!(*(u32 *)(*(u8 **)((u8 *)lbl_805ae188 + 0x28) + 0xc) & 0x40000000U)) {
                Vec3 right;
                Vec3 diff;
                Vec3 up = {0.0f, 1.0f, 0.0f};
                u8 *cam = (u8 *)camGetPtr(5);
                right.x = *(f32 *)(cam + 0x74);
                right.y = *(f32 *)(cam + 0x78);
                right.z = *(f32 *)(cam + 0x7c);
                PSVECCrossProduct(&right, &up, &right);
                right.x = __fabsf(right.x);
                right.y = __fabsf(right.y);
                right.z = __fabsf(right.z);
                PSVECSubtract((Vec3 *)(mp + 0x5c), (Vec3 *)(*(u8 **)((u8 *)lbl_805ae188 + 0x28) + 0x2a0), &diff);
                PSVECNormalize(&diff, &diff);
                *(s32 *)(*(u8 **)((u8 *)lbl_805ae188 + 0x28) + 0x50c) = *(s32 *)(*(u8 **)((u8 *)lbl_805ae188 + 0x28) + 0x508);
                *(s32 *)(*(u8 **)((u8 *)lbl_805ae188 + 0x28) + 0x508) = (PSVECDotProduct(&right, &diff) < 0.0f) ? -1 : 1;
            } else {
                u8 *cur = *(u8 **)((u8 *)lbl_805ae188 + 0x28);
                *(s32 *)(cur + 0x50c) = *(s32 *)(cur + 0x508);
            }
        }
    }

    if (*(u8 **)((u8 *)lbl_805ae188 + 0x28) != NULL &&
        func_801b0264(*(u8 **)((u8 *)lbl_805ae188 + 0x28)) != 0 &&
        *(void **)((u8 *)lbl_805ae188 + 0x30) == NULL &&
        *(f32 *)((u8 *)lbl_805ae188 + 0xb3c) <= 0.0f) {
        u8 *talkNpc = *(u8 **)((u8 *)lbl_805ae188 + 0x28);
        u8 *evt = (u8 *)evtEntry(*(void **)(talkNpc + 0x380), 0, 0);
        s32 j;
        u8 *p;
        u32 fl;
        u8 *wp = (u8 *)lbl_805ae188;
        for (j = 0, p = *(u8 **)(wp + 8); j < *(s32 *)(wp + 4); j++, p += 0x748) {
            fl = *(u32 *)(p + 8);
            if ((fl & 1U) && !(fl & 0x400000U)) {
                *(u32 *)(p + 0x46c) |= 0x80000000U;
            }
        }
        *(u8 **)(evt + 0x168) = talkNpc;
        *(u8 **)((u8 *)lbl_805ae188 + 0x30) = talkNpc;
        *(s32 *)((u8 *)lbl_805ae188 + 0x2c) = *(s32 *)(evt + 0x158);
        *(s32 *)(talkNpc + 0x2f0) = *(s32 *)(talkNpc + 0x2f8);
        *(s32 *)(talkNpc + 0x2f8) = 8;
        func_801432b8();
    }

    if (*(void **)((u8 *)lbl_805ae188 + 0x30) != NULL && evtCheckID(*(s32 *)((u8 *)lbl_805ae188 + 0x2c)) == 0) {
        u8 *t = *(u8 **)((u8 *)lbl_805ae188 + 0x30);
        s32 j;
        u8 *p;
        u32 fl;
        u8 *wp;
        *(s32 *)(t + 0x2f8) = *(s32 *)(t + 0x2f0);
        *(void **)((u8 *)lbl_805ae188 + 0x30) = NULL;
        *(f32 *)((u8 *)lbl_805ae188 + 0xb3c) = 0.01f;
        *(f32 *)(npc + 0x708) = 0.0f;
        func_80142c58();
        wp = (u8 *)lbl_805ae188;
        for (j = 0, p = *(u8 **)(wp + 8); j < *(s32 *)(wp + 4); j++, p += 0x748) {
            fl = *(u32 *)(p + 8);
            if ((fl & 1U) && !(fl & 0x400000U)) {
                *(u32 *)(p + 0x46c) &= ~0x80000000U;
            }
        }
    }
}


extern s8 lbl_80338ab8[];

static inline u8 *npcFindPartById_inl(u8 *npc, s32 partId) {
    u8 *part = *(u8 **)(npc + 0x714);
    while (part != NULL) {
        if (*(u16 *)part == partId) {
            return part;
        }
        part = *(u8 **)(part + 0x390);
    }
    return NULL;
}

static inline void npcGetPartDef_inl(u8 *npc, s32 partId, s32 type, s32 *outDef, u32 *outAttr) {
    u8 *part;
    *outDef = 0;
    *outAttr = 0;
    if (*(u8 **)(npc + 0x714) == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    part = npcFindPartById_inl(npc, partId);
    if (part == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    if (*(u8 **)(part + 0x4c) == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24);
        return;
    }
    npcGetDefense(*(u8 **)(part + 0x4c), type, outDef, outAttr);
}

static inline void npcGetPartWorldPos_inl(u8 *part, Vec3 *out) {
    Vec3 tmp = *(Vec3 *)(part + 8);
    u8 *owner = *(u8 **)(part + 0x388);
    u32 flags = *(u32 *)(part + 0x2c);
    u8 *anim = part + 0x54;
    s32 dir = (flags & 0x00200000U) ? *(s32 *)(owner + 0x508) : *(s32 *)(part + 0x48);
    if (flags & 0x01000000U) {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
    } else {
        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
    }
    tmp = *(Vec3 *)(anim + 0x138);
    *out = tmp;
}

s32 func_801b2928(u8 *npc1, u8 *npc2, void *part1_v, void *part2_v, u8 *outHit) {
    f32 rotMtx[3][4];
    Vec3 pos1, pos2, dir;
    s32 res;
    s32 dmg;
    s32 st1 = *(s32 *)(npc1 + 0x2f8);
    s32 st2 = *(s32 *)(npc2 + 0x2f8);
    s32 forceHit;

    if (st1 == 6 || st1 == 7 || (st1 == 2 && *(s32 *)(npc1 + 0x1c) == 6)) {
        st1 = 5;
    }
    if (st2 == 6 || st2 == 7 || (st2 == 2 && *(s32 *)(npc2 + 0x1c) == 6)) {
        st2 = 5;
    }

    if (st1 == 4 && (*(u32 *)(npc1 + 0x46c) & 4U)) {
        return 0;
    }
    if (st2 == 4 && (*(u32 *)(npc2 + 0x46c) & 4U)) {
        return 0;
    }

    if (st1 == 5) {
        s32 id2 = *(s32 *)npc2;
        if (id2 == *(s32 *)(npc1 + 0x4c0)) return 0;
        if (id2 == *(s32 *)(npc1 + 0x4c4)) return 0;
        if (id2 == *(s32 *)(npc1 + 0x4c8)) return 0;
        if (id2 == *(s32 *)(npc1 + 0x4cc)) return 0;
    }
    if (st2 == 5) {
        s32 id1 = *(s32 *)npc1;
        if (id1 == *(s32 *)(npc2 + 0x4c0)) return 0;
        if (id1 == *(s32 *)(npc2 + 0x4c4)) return 0;
        if (id1 == *(s32 *)(npc2 + 0x4c8)) return 0;
        if (id1 == *(s32 *)(npc2 + 0x4cc)) return 0;
    }

    if (*(s32 *)(npc2 + 0x304) == 2 && *(u8 **)(npc2 + 0x310) == npc1) {
        return 0;
    }

    if ((st2 == 3 || st2 == 5) && st1 == 1) {
        s32 (*cb)(u8 *, u8 *) = (s32 (*)(u8 *, u8 *))npcSearchTbl(*(s32 **)(npc1 + 0x718), 0xe);
        if (cb != NULL && cb(npc1, npc2) != 0) {
            return 0x15;
        }
    }

    if (st1 >= 0xe || st2 >= 0xe) {
        return 0;
    }

    *(u8 **)(outHit + 4) = npc1;
    res = lbl_80338ab8[st1 * 0xe + st2];

    {
        s32 def;
        u32 attr;
        npcGetPartDef_inl(npc1, *(u16 *)part1_v, res, &def, &attr);
        if (attr & 4U) {
            return 0;
        }
    }

    if (res == 6) {
        s32 def;
        u32 attr;
        npcGetPartDef_inl(npc2, *(u16 *)part2_v, 4, &def, &attr);
        if (attr & 4U) {
            return 0;
        }
    }

    if (res == -1) {
        if (*(s32 *)(npc2 + 0x49c) == 0x1f6) {
            res = -2;
        } else {
            s32 d1 = *(s32 *)(npc1 + 0x2ec);
            s32 d2 = *(s32 *)(npc2 + 0x2ec);
            if (!(*(f32 *)(npc1 + 0x3b8) <= 0.001f)) {
                f32 x1, x2, z1, z2;
                if (*(u32 *)(npc1 + 8) & 0x80000U) {
                    d1 = (*(s32 *)((u8 *)camGetPtr(*(s32 *)((u8 *)marioGetPtr() + 0x120)) + 0x158) != 1);
                }
                if (*(u32 *)(npc2 + 8) & 0x80000U) {
                    d2 = (*(s32 *)((u8 *)camGetPtr(*(s32 *)((u8 *)marioGetPtr() + 0x120)) + 0x158) != 1);
                }
                x1 = *(f32 *)(npc1 + 0x2a0);
                x2 = *(f32 *)(npc2 + 0x2a0);
                z1 = *(f32 *)(npc1 + 0x2a8);
                z2 = *(f32 *)(npc2 + 0x2a8);
                if (d1 == 0 && d2 == 0) {
                    z1 = 0.0f;
                    z2 = 0.0f;
                }
                PSMTXRotRad(rotMtx, 'z', 0.01745329238474369f * *(f32 *)(npc1 + 0x618));
                dir.x = (f32)sin((f64)(0.01745329238474369f * *(f32 *)(npc1 + 0x3b4)));
                dir.z = -(f32)cos((f64)(0.01745329238474369f * *(f32 *)(npc1 + 0x3b4)));
                dir.y = 0.0f;
                if (*(s32 *)(npc1 + 0x2ec) == 0) {
                    dir.z = 0.0f;
                }
                PSMTXMultVecSR(rotMtx, &dir, &dir);
                if (*(s32 *)(npc1 + 0x2ec) == 0) {
                    dir.z = 0.0f;
                } else {
                    dir.x = 0.0f;
                }
                if (!(PSVecMag(&dir) <= 0.0f)) {
                    f32 a1, a2;
                    PSVECNormalize(&dir, &dir);
                    a1 = angleABf(0.0f, 0.0f, dir.x, dir.z);
                    a2 = angleABf(x1, z1, x2, z2);
                    if (!((f32)__fabs(compAngle(a2, a1)) >= 90.0f) &&
                        !(*(f32 *)(npc1 + 0x668) > 0.0f) &&
                        !(*(f32 *)(npc1 + 0x680) > 0.0f) &&
                        !(*(f32 *)(npc1 + 0x698) > 0.0f) &&
                        !(*(f32 *)(npc2 + 0x668) > 0.0f) &&
                        !(*(f32 *)(npc2 + 0x680) > 0.0f) &&
                        !(*(f32 *)(npc2 + 0x698) > 0.0f) &&
                        !(*(u32 *)(npc1 + 0x10) & 0x400000U) &&
                        !(*(u32 *)(npc2 + 0x10) & 0x400000U)) {
                        return -1;
                    }
                }
            }
            res = 0;
        }
    }

    if (res == 0) {
        return res;
    }

    *(s32 *)(outHit + 0x34) = -1;
    switch (res) {
    case 5:
        switch (*(s32 *)(npc1 + 0x30c)) {
        case 0:
            *(s32 *)(outHit + 0x34) = *(s32 *)(*(u8 **)(npc1 + 0x310) + 0x18);
            break;
        case 1:
            *(s32 *)(outHit + 0x34) = 0;
            break;
        }
        break;
    case 4:
        *(s32 *)(outHit + 0x34) = *(s32 *)(npc2 + 0x33c);
        break;
    case 6:
        *(s32 *)(outHit + 0x34) = *(s32 *)(npc1 + 0x33c);
        break;
    }

    switch (st2) {
    case 3:
        dmg = *(s32 *)((u8 *)part2_v + 0x378);
        break;
    case 4:
    case 5:
        if (*(s32 *)(*(u8 **)((u8 *)part2_v + 0x388) + 0x49c) == 0x150 ||
            *(s32 *)(*(u8 **)((u8 *)part2_v + 0x388) + 0x49c) == 0x151) {
            dmg = *(s32 *)((u8 *)part2_v + 0x378);
        } else {
            dmg = marioCalcDamageToEnemy(0x14, *(s32 *)(npc1 + 0x49c));
        }
        break;
    case 12:
        dmg = *(s32 *)((u8 *)part2_v + 0x378);
        break;
    case -2:
        dmg = 0x63;
        break;
    default:
        dmg = marioCalcDamageToEnemy(0x14, -1);
        break;
    }

    if (res == 6) {
        dmg = marioCalcDamageToEnemy(0x14, *(s32 *)(npc1 + 0x49c));
    }
    if (st1 == 3 && st2 == 3) {
        dmg = 999;
        *(u32 *)(outHit + 0x38) |= 0x08000000U;
    }
    if (res == -2) {
        res = 8;
    }

    forceHit = 0;
    if (dmg <= 0 && (u8)(res - 4) <= 2) {
        forceHit = 1;
        if (res != 6) {
            res = 0x24;
        }
    }
    if (dmg <= 0 && forceHit == 0) {
        return res;
    }

    if (*(s32 *)(npc1 + 0x14) == 0) {
        *(s32 *)(outHit + 0) = 1;
        *(s32 *)(outHit + 8) = res;
        *(u8 **)(outHit + 0xc) = npc2;
        *(u32 *)(outHit + 0x10) = *(u32 *)npc2;
        *(f32 *)(outHit + 0x24) = 270.0f;
        if (res == 6 && (u32)(*(s32 *)(npc1 + 0x49c) - 0x13f) <= 3U) {
            *(f32 *)(outHit + 0x14) = reviseAngle(*(f32 *)(npc1 + 0x3b4));
        } else if (*(f32 *)(npc2 + 0x3b8)) {
            *(f32 *)(outHit + 0x14) = reviseAngle(*(f32 *)(npc2 + 0x3b4));
        } else {
            *(f32 *)(outHit + 0x14) = reviseAngle(180.0f + *(f32 *)(npc1 + 0x3b4));
        }
        *(s32 *)(outHit + 0x18) = *(u16 *)part1_v;
        *(s32 *)(outHit + 0x1c) = dmg;
        *(f32 *)(outHit + 0x20) = 140.0f;
        npcGetPartWorldPos_inl((u8 *)part1_v, &pos1);
        npcGetPartWorldPos_inl((u8 *)part1_v, &pos2);
        *(f32 *)(outHit + 0x28) = (pos1.x + pos2.x) * 0.5f;
        *(f32 *)(outHit + 0x2c) = (pos1.y + pos2.y) * 0.5f;
        *(f32 *)(outHit + 0x30) = (pos1.z + pos2.z) * 0.5f;
    }

    return res;
}

extern s32 func_80115970(void);
extern u8 *func_801159f4(void);
extern s32 func_801159a8(void);
extern void func_80115a48(void *, s32);

static inline s32 npcGetPartAttr3_b73cc(u8 *part) {
    s32 *p = *(s32 **)(part + 0x50);
    s32 i;
    if (p == NULL) {
        return 0;
    }
    for (i = 0; i < 100; i++, p += 2) {
        if (p[0] <= 0) {
            return 0;
        }
        if (p[0] == 3) {
            return p[1];
        }
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return 0;
}

static inline f32 npcGetPartHeight_b73cc(u8 *part) {
    f32 v = (f32)npcGetPartAttr3_b73cc(part);
    f32 h = *(f32 *)(part + 0x40);
    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabs(v) > 1.0) {
        h = v;
    }
    return h;
}

s32 func_801b73cc(void *, u8 *, void *, void *, s32 *, Vec3 *, s32 *);
static inline u8 *npcFindPartById_b73cc(u8 *npc, s32 partId) {
    u8 *part = *(u8 **)(npc + 0x714);
    while (part != NULL) {
        if (*(u16 *)part == partId) {
            return part;
        }
        part = *(u8 **)(part + 0x390);
    }
    return NULL;
}

static inline void npcGetPartDef_b73cc(u8 *npc, s32 partId, s32 type, s32 *outDef, u32 *outAttr) {
    u8 *p;
    *outDef = 0;
    *outAttr = 0;
    if (*(u8 **)(npc + 0x714) == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    p = npcFindPartById_b73cc(npc, partId);
    if (p == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    if (*(u8 **)(p + 0x4c) == NULL) {
        __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24);
        return;
    }
    npcGetDefense(*(u8 **)(p + 0x4c), type, outDef, outAttr);
}

s32 func_801b73cc(void *, u8 *npc, void *, void *, s32 *outDmg, Vec3 *outPos, s32 *outType) {
    u8 *entry;
    s32 i;
    u8 *part;
    s32 hitPartId;
    s32 is2d;
    s32 active;

    active = func_80115970();
    hitPartId = 0;
    *outType = 0;
    if (!active) {
        return 0;
    }

    {
        s32 is3d;
        if (*(u32 *)(npc + 8) & 0x80000U) {
            if (marioCheck3d()) {
                is3d = 1;
            } else {
                is3d = 0;
            }
        } else {
            is3d = *(s32 *)(npc + 0x2ec) != 0;
        }
        is2d = (is3d == 0);
    }

    entry = func_801159f4();
    for (i = 0; i < func_801159a8(); i++, entry += 0x30) {
        if (*(u32 *)entry & 1U) {
            part = *(u8 **)(npc + 0x714);
            while (part != NULL) {
                if (!(*(u32 *)(part + 0x2c) & 1U)) {
                    if (!(*(u32 *)(npc + 8) & 0x80000U) && !(*(u32 *)(npc + 0xc) & 0x10000U)) {
                        if (marioCheck3d() && *(s32 *)(npc + 0x2ec) == 0) {
                            goto next_part;
                        }
                        if (!marioCheck3d() && *(s32 *)(npc + 0x2ec) == 1) {
                            goto next_part;
                        }
                    }
                    if (is2d) {
                        if (*(u32 *)(part + 0x2c) & 2U) {
                            goto next_part;
                        }
                    } else {
                        if (*(u32 *)(part + 0x2c) & 4U) {
                            goto next_part;
                        }
                    }
                    if (*(s32 *)(part + 4) <= -1) {
                        goto next_part;
                    }
                    {
                        Vec3 pos;
                        f32 pw;
                        npcGetPartWorldPos_inl(part, &pos);
                        pw = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
                        if (*(f32 *)(entry + 8) + 0.5f * *(f32 *)(entry + 0x14) < pos.x - 0.5f * pw) {
                            goto next_part;
                        }
                        if (*(f32 *)(entry + 8) - 0.5f * *(f32 *)(entry + 0x14) > pos.x + 0.5f * pw) {
                            goto next_part;
                        }
                        {
                            f32 h = npcGetPartHeight_b73cc(part);
                            f32 ph = h * *(f32 *)(part + 0xf8);
                            if (*(f32 *)(entry + 0xc) + 0.5f * *(f32 *)(entry + 0x18) < pos.y - 0.5f * ph) {
                                goto next_part;
                            }
                        }
                        {
                            f32 h = npcGetPartHeight_b73cc(part);
                            f32 ph = h * *(f32 *)(part + 0xf8);
                            if (*(f32 *)(entry + 0xc) - 0.5f * *(f32 *)(entry + 0x18) > pos.y + 0.5f * ph) {
                                goto next_part;
                            }
                        }
                        if (!is2d) {
                            f32 pd = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);
                            if (*(f32 *)(entry + 0x10) + 0.5f * *(f32 *)(entry + 0x1c) < pos.z - 0.5f * pd) {
                                goto next_part;
                            }
                            if (*(f32 *)(entry + 0x10) - 0.5f * *(f32 *)(entry + 0x1c) > pos.z + 0.5f * pd) {
                                goto next_part;
                            }
                        }
                    }
                    {
                        s32 defVal;
                        u32 defAttr;
                        if (*(s8 *)(entry + 4) == 1) {
                            npcGetPartDef_b73cc(npc, *(u16 *)part, 0x20, &defVal, &defAttr);
                        } else {
                            npcGetPartDef_b73cc(npc, *(u16 *)part, 0x1f, &defVal, &defAttr);
                        }
                        if (defAttr & 4U) {
                            goto next_part;
                        }
                    }
                    hitPartId = *(u16 *)part;
                }
            next_part:
                part = *(u8 **)(part + 0x390);
            }
            if (hitPartId != 0) {
                *outDmg = (s32)(*(f32 *)(entry + 0x2c) + (f32)marioCalcDamageToEnemy(0xc, *(s32 *)(npc + 0x4a0)));
                outPos->x = *(f32 *)(entry + 8);
                outPos->y = *(f32 *)(entry + 0xc);
                outPos->z = *(f32 *)(entry + 0x10);
                *outType = *(s8 *)(entry + 4);
                func_80115a48(entry, 1);
                return hitPartId;
            }
        }
    }
    return 0;
}

extern void *evtGetPtrID(s32);
extern void func_801ceeac(u8 *, s32 *, s32 *);

void func_801af4fc(void);
void func_801af4fc(void) {
    f32 dt;
    s32 frameMs;
    s32 i;
    u8 *npc;
    s64 now;

    dt = 1.0e-6f * (f32)((*(s64 *)(gp + 0x108) * 8) / (s64)((*(u32 *)0x800000f8 >> 2) / 125000U));
    if (*(f32 *)((u8 *)lbl_805ae188 + 0xb3c) > 0.0f) {
        *(f32 *)((u8 *)lbl_805ae188 + 0xb3c) -= dt;
        if (*(f32 *)((u8 *)lbl_805ae188 + 0xb3c) <= 0.0f) {
            *(f32 *)((u8 *)lbl_805ae188 + 0xb3c) = 0.0f;
        }
    }
    if (*(f32 *)((u8 *)lbl_805ae188 + 0xb40) > 0.0f) {
        *(f32 *)((u8 *)lbl_805ae188 + 0xb40) -= dt;
        if (*(f32 *)((u8 *)lbl_805ae188 + 0xb40) <= 0.0f) {
            *(f32 *)((u8 *)lbl_805ae188 + 0xb40) = 0.0f;
        }
    }
    if (*(f32 *)((u8 *)lbl_805ae188 + 0xb44) > 0.0f) {
        *(f32 *)((u8 *)lbl_805ae188 + 0xb44) -= dt;
        if (*(f32 *)((u8 *)lbl_805ae188 + 0xb44) <= 0.0f) {
            *(f32 *)((u8 *)lbl_805ae188 + 0xb44) = 0.0f;
        }
    }

    now = *(s64 *)(gp + 0xf8);
    npc = *(u8 **)((u8 *)lbl_805ae188 + 8);
    for (i = 0; i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        s32 active;
        s32 var_c;
        s32 var_8;
        u8 *part;
        if (!(*(u32 *)(npc + 8) & 1U)) {
            continue;
        }
        if ((*(u32 *)(npc + 8) & 0x40000000U) ||
            (*(u32 *)(npc + 0x46c) & 0x20000U) ||
            (*(u32 *)(npc + 0xc) & 0x20U)) {
            *(s64 *)(npc + 0x430) = 0;
            *(f32 *)(npc + 0x444) = 0.0f;
            continue;
        }

        *(u32 *)(npc + 0x10) &= ~0x00800000U;
        *(s64 *)(npc + 0x430) = now - *(s64 *)(npc + 0x438);
        {
            frameMs = 1000 / *(s32 *)(gp + 4);
            u32 tpm = (*(u32 *)0x800000f8 >> 2) / 1000U;
            if ((f32)(*(s64 *)(npc + 0x430) / (s64)tpm) > 1.1f * (f32)frameMs) {
                *(s64 *)(npc + 0x430) = (s64)(u32)(frameMs * tpm);
            }
        }

        switch (spmarioGetSystemLevel()) {
        case 0:
            active = 1;
            if (*(u32 *)(npc + 0x10) & 0x20000U) {
                *(u32 *)(npc + 0x10) &= ~0x20000U;
                if (*(s32 *)(npc + 0x394) != 0 &&
                    evtGetPtrID(*(s32 *)(npc + 0x394)) != NULL &&
                    *(u8 *)((u8 *)evtGetPtrID(*(s32 *)(npc + 0x394)) + 0xc) == 0) {
                    *(u8 *)((u8 *)evtGetPtrID(*(s32 *)(npc + 0x394)) + 0xc) = 0xff;
                }
            }
            break;
        case 1:
            active = 0;
            if (*(s32 *)(npc + 0x394) != 0 &&
                evtGetPtrID(*(s32 *)(npc + 0x394)) != NULL &&
                *(u8 *)((u8 *)evtGetPtrID(*(s32 *)(npc + 0x394)) + 0xc) == 0) {
                active = 1;
            }
            if (*(u32 *)(npc + 0xc) & 0x00400000U) {
                active = 1;
            }
            break;
        default:
            active = 0;
            break;
        }

        {
            u8 *cam = (u8 *)camGetPtr(5);
            if (distABf(*(f32 *)(cam + 0x168), *(f32 *)(cam + 0x16c), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4)) > 1000.0f &&
                *(s32 *)(npc + 0x2f8) != 6 &&
                *(s32 *)(npc + 0x2f8) != 7 &&
                *(s32 *)(npc + 0x2f8) != 5 &&
                *(s32 *)(npc + 0x2f8) != 2 &&
                !(*(u32 *)(npc + 8) & 0x10000U)) {
                active = 0;
                *(u32 *)(npc + 0x10) |= 0x00800000U;
            }
        }

        if (*(s32 *)(npc + 0x2f8) != 6 &&
            *(s32 *)(npc + 0x2f8) != 7 &&
            *(s32 *)(npc + 0x2f8) != 5 &&
            *(s32 *)(npc + 0x2f8) != 2 &&
            !(*(u32 *)(npc + 8) & 0x80000000U) &&
            (*(u32 *)(npc + 0x654) & 2U) &&
            !(*(u32 *)(npc + 0xc) & 0x00800000U)) {
            active = 0;
        }
        if (*(u32 *)(npc + 0x46c) & 0x80000000U) {
            active = 0;
        }
        if (*(u32 *)(u8 *)lbl_805ae188 & 1U) {
            active = 0;
        }

        if (!active) {
            *(s64 *)(npc + 0x430) = 0;
        } else {
            *(s64 *)(npc + 0x430) = (s64)(u64)((f32)*(s64 *)(npc + 0x430) * *(f32 *)(npc + 0x650));
        }

        if (*(u32 *)(npc + 8) & 8U) {
            if ((*(u32 *)(npc + 0x10) & 3U) && *(s32 *)(npc + 0x2f8) == 3 && *(s32 *)(npc + 0x314) == 5) {
                var_c = 0;
            } else {
                var_c = 1;
            }
        } else {
            var_c = (*(s32 *)(npc + 0x2f8) == 5);
        }
        var_8 = 0;
        func_801ceeac(npc, &var_c, &var_8);
        if (var_c != 0) {
            *(s64 *)(npc + 0x418) += *(s64 *)(npc + 0x430);
        } else {
            *(s64 *)(npc + 0x418) = 0;
        }
        if ((*(u32 *)(npc + 0x46c) & 0x20U) && var_8 != 0) {
            *(s64 *)(npc + 0x418) = 0;
        }

        *(s64 *)(npc + 0x428) += *(s64 *)(npc + 0x430);
        *(s64 *)(npc + 0x438) = now;
        *(f32 *)(npc + 0x440) = (f32)((*(s64 *)(npc + 0x428) * 8) / (s64)((*(u32 *)0x800000f8 >> 2) / 125000U)) / 1000000.0f;
        *(f32 *)(npc + 0x420) = (f32)((*(s64 *)(npc + 0x418) * 8) / (s64)((*(u32 *)0x800000f8 >> 2) / 125000U)) / 1000000.0f;
        *(f32 *)(npc + 0x444) = (f32)((*(s64 *)(npc + 0x430) * 8) / (s64)((*(u32 *)0x800000f8 >> 2) / 125000U)) / 1000000.0f;
        *(f32 *)(npc + 0x448) = (f32)((*(s64 *)(npc + 0x438) * 8) / (s64)((*(u32 *)0x800000f8 >> 2) / 125000U)) / 1000000.0f;

        if (*(f32 *)(npc + 0x578) > 0.0f) {
            *(f32 *)(npc + 0x578) -= *(f32 *)(npc + 0x444);
            if (*(f32 *)(npc + 0x578) < 0.0f) {
                *(f32 *)(npc + 0x578) = 0.0f;
            }
        }
        if (*(f32 *)(npc + 0x308) > 0.0f) {
            *(f32 *)(npc + 0x308) -= *(f32 *)(npc + 0x444);
            if (*(f32 *)(npc + 0x308) <= 0.0f) {
                *(f32 *)(npc + 0x308) = 0.0f;
            }
        }
        if (*(s32 *)(npc + 0x300) != 0 && *(f32 *)(npc + 0x444) > 0.0f) {
            *(s32 *)(npc + 0x300) -= 1;
        }
        *(f32 *)(npc + 0x638) -= *(f32 *)(npc + 0x444);
        if (*(f32 *)(npc + 0x638) < 0.0f) {
            *(f32 *)(npc + 0x638) = 0.0f;
        }
        *(f32 *)(npc + 0x630) -= *(f32 *)(npc + 0x444);
        if (*(f32 *)(npc + 0x630) < 0.0f) {
            *(f32 *)(npc + 0x630) = 0.0f;
        }
        *(f32 *)(npc + 0x634) -= *(f32 *)(npc + 0x444);
        if (*(f32 *)(npc + 0x634) < 0.0f) {
            *(f32 *)(npc + 0x634) = 0.0f;
        }
        *(f32 *)(npc + 0x63c) -= *(f32 *)(npc + 0x444);
        if (*(f32 *)(npc + 0x63c) < 0.0f) {
            *(f32 *)(npc + 0x63c) = 0.0f;
        }
        {
            s32 k;
            for (k = 0; k < 4; k++) {
                *(f32 *)(npc + 0x44c + k * 4) += *(f32 *)(npc + 0x444);
                if (*(f32 *)(npc + 0x44c + k * 4) > *(f32 *)(npc + 0x45c + k * 4)) {
                    *(f32 *)(npc + 0x44c + k * 4) = *(f32 *)(npc + 0x45c + k * 4);
                }
            }
        }

        part = *(u8 **)(npc + 0x714);
        while (part != NULL) {
            if (*(u32 *)(part + 0x2c) & 0x01000000U) {
                u32 tpm;
                *(s64 *)(part + 0x2f0) = now - *(s64 *)(part + 0x2f8);
                tpm = (*(u32 *)0x800000f8 >> 2) / 1000U;
                if (*(s64 *)(part + 0x2f0) / (s64)tpm > 500) {
                    *(s64 *)(part + 0x2f0) = (s64)(u32)((1000 / *(s32 *)(gp + 4)) * tpm);
                }
                if (spmarioGetSystemLevel() != 0) {
                    *(s64 *)(part + 0x2f0) = 0;
                }
                if (*(u32 *)(part + 0x2c) & 0x02000000U) {
                    *(s64 *)(part + 0x308) += *(s64 *)(part + 0x2f0);
                } else {
                    *(s64 *)(part + 0x308) = 0;
                }
                *(s64 *)(part + 0x300) += *(s64 *)(part + 0x2f0);
                *(s64 *)(part + 0x2f8) = now;
                *(f32 *)(part + 0x310) = (f32)((*(s64 *)(part + 0x300) * 8) / (s64)((*(u32 *)0x800000f8 >> 2) / 125000U)) / 1000000.0f;
                *(f32 *)(part + 0x314) = (f32)((*(s64 *)(part + 0x308) * 8) / (s64)((*(u32 *)0x800000f8 >> 2) / 125000U)) / 1000000.0f;
                *(f32 *)(part + 0x318) = (f32)((*(s64 *)(part + 0x2f0) * 8) / (s64)((*(u32 *)0x800000f8 >> 2) / 125000U)) / 1000000.0f;
                *(f32 *)(part + 0x31c) = (f32)((*(s64 *)(part + 0x2f8) * 8) / (s64)((*(u32 *)0x800000f8 >> 2) / 125000U)) / 1000000.0f;
            }
            part = *(u8 **)(part + 0x390);
        }

        if (*(f32 *)(npc + 0x6f8) > 0.0f) {
            *(f32 *)(npc + 0x6f8) -= *(f32 *)(npc + 0x444);
            if (*(f32 *)(npc + 0x6f8) < 0.0f) {
                *(f32 *)(npc + 0x6f8) = 0.0f;
            }
        }
        if (*(f32 *)(npc + 0x6fc) > 0.0f) {
            *(f32 *)(npc + 0x6fc) -= *(f32 *)(npc + 0x444);
            if (*(f32 *)(npc + 0x6fc) <= 0.0f) {
                *(f32 *)(npc + 0x6fc) = 0.0f;
                *(f32 *)(npc + 0x700) = 0.0f;
                *(u8 *)(npc + 0x704) = 0;
            } else {
                *(f32 *)(npc + 0x700) += *(f32 *)(npc + 0x444);
                if (*(f32 *)(npc + 0x700) >= 0.25f) {
                    *(u8 *)(npc + 0x704) = 0;
                }
            }
        }
    }
}


extern s32 func_8012b090(void);
extern f32 PSVecMag(const Vec3 *v);
void func_801cab2c(u8 *selfNpc, Vec3 *posPtr, f32 radius);
void func_801c9ae4(u8 *selfNpc, s32 damage, f32 radius);

static inline f32 npcPartGetHeight_inl(u8 *part) {
    f32 v = (f32)npcSearchTbl(*(s32 **)(part + 0x50), 3);
    u8 *owner = *(u8 **)(part + 0x388);
    f32 h = *(f32 *)(part + 0x40);
    if ((*(u32 *)(owner + 0x10) & 3U) && __fabsf(v) > 1.0) {
        h = v;
    }
    return h;
}

static inline void npcGetDefense_inl(u8 *npc, s32 partId, s32 atkType, s32 *outDef, u32 *outAttr) {
    u8 *p = *(u8 **)(npc + 0x714);
    if (p == 0) {
        __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    while (p != 0) {
        if (*(u16 *)p == partId) {
            break;
        }
        p = *(u8 **)(p + 0x390);
    }
    if (p == 0) {
        __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    if (*(void **)(p + 0x4c) == 0) {
        __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24, partId);
        return;
    }
    npcGetDefense(*(u8 **)(p + 0x4c), atkType, outDef, outAttr);
}

static inline s32 isMarioInvincible_c9ae4(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (func_80149680() == 0) {
        return 0;
    }
    return *(s32 *)(mp + 0x1344) < 10;
}

void func_801c4afc(u8 *npc, Vec3 *minOut, Vec3 *maxOut) {
    if (*(u32 *)(npc + 0x5f8) != *(u32 *)(gp + 0x14)) {
        u32 mask = 0x10000001U;
        s32 onlyFirst = 0;
        s32 doRot = 1;
        s32 useAnim = 1;
        u8 *part;

        *(Vec3 *)(npc + 0x608) = *(Vec3 *)(npc + 0x2a0);
        *(Vec3 *)(npc + 0x5fc) = *(Vec3 *)(npc + 0x2a0);

        switch (*(s32 *)(npc + 0x49c)) {
            case 0x8e:
            case 0x90:
            case 0x92:
            case 0x94:
            case 0x118:
            case 0x11a:
            case 0x11c:
            case 0x1f8:
                onlyFirst = 1;
                useAnim = 1;
                break;
            case 0xa8:
            case 0xa9:
            case 0xaa:
            case 0xab:
            case 0xbc:
            case 0xbd:
            case 0xbe:
                mask |= 6U;
                useAnim = 1;
                break;
            case 0x24:
            case 0x25:
            case 0x26:
            case 0x1d8:
            case 0x1fe:
                useAnim = 1;
                break;
            case 0xc8:
            case 0xc9:
            case 0xca:
                mask |= 6U;
                doRot = 0;
                break;
            case 0x7a:
            case 0x7b:
            case 0xa3:
            case 0xa4:
            case 0xa5:
            case 0xa6:
            case 0xa7:
            case 0xaf:
            case 0xc2:
            case 0xc4:
            case 0xc6:
            case 0x105:
            case 0x144:
            case 0x145:
            case 0x146:
                mask |= 6U;
                break;
            case 0xb0:
            case 0xb1:
            case 0xb2:
            case 0xb3:
            case 0xc7:
                break;
            case 0xb6:
            case 0xb8:
            case 0xba:
                doRot = 0;
                break;
            case 0xdf:
            case 0xe0:
            case 0xe1:
            case 0xe2:
            case 0xe3:
            case 0xe4:
            case 0xe5:
            case 0xe6:
            case 0xe7:
            case 0xe8:
            case 0xe9:
                mask |= 6U;
                break;
        }

        for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
            u32 pflags = *(u32 *)(part + 0x2c);
            f32 w, h, d;
            f32 minX, maxX, minY, maxY, minZ, maxZ;

            if (pflags & 0x20000000U) {
                mask &= ~0x10000007U;
            }
            if (pflags & mask) {
                continue;
            }

            h = npcPartGetHeight_inl(part) * *(f32 *)(part + 0xf8);
            w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
            d = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);

            if (useAnim) {
                u8 *anim = part + 0x54;
                u8 *owner = *(u8 **)(part + 0x388);
                u32 pf = *(u32 *)(part + 0x2c);
                Vec3 tmpPos;
                Vec3 center;
                s32 dir;
                f32 tmpD = d;

                if (*(s32 *)(npc + 0x2ec) == 1) {
                    tmpD = w;
                    w = d;
                }
                tmpPos = *(Vec3 *)(part + 8);
                if (pf & 0x00200000U) {
                    dir = *(s32 *)(owner + 0x508);
                } else {
                    dir = *(s32 *)(part + 0x48);
                }
                if (pf & 0x01000000U) {
                    func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
                } else {
                    func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
                }
                tmpPos = *(Vec3 *)(anim + 0x138);
                center = tmpPos;
                minX = center.x - 0.5f * w;
                maxX = 0.5f * w + center.x;
                minY = center.y - 0.5f * h;
                maxY = 0.5f * h + center.y;
                minZ = center.z - 0.5f * tmpD;
                maxZ = 0.5f * tmpD + center.z;
            } else {
                switch (*(u16 *)(part + 2)) {
                    case 0:
                    case 2:
                        minY = *(f32 *)(part + 0xc);
                        maxY = minY + h;
                        break;
                    default:
                        minY = *(f32 *)(part + 0xc) - 0.5f * h;
                        maxY = 0.5f * h + *(f32 *)(part + 0xc);
                        break;
                }
                minX = *(f32 *)(part + 8) - 0.5f * w;
                maxX = 0.5f * w + *(f32 *)(part + 8);
                minZ = *(f32 *)(part + 0x10) - 0.5f * d;
                maxZ = 0.5f * d + *(f32 *)(part + 0x10);
            }

            if (minX < *(f32 *)(npc + 0x5fc)) {
                *(f32 *)(npc + 0x5fc) = minX;
            }
            if (maxX > *(f32 *)(npc + 0x608)) {
                *(f32 *)(npc + 0x608) = maxX;
            }
            if (minY < *(f32 *)(npc + 0x600)) {
                *(f32 *)(npc + 0x600) = minY;
            }
            if (maxY > *(f32 *)(npc + 0x60c)) {
                *(f32 *)(npc + 0x60c) = maxY;
            }
            if (minZ < *(f32 *)(npc + 0x604)) {
                *(f32 *)(npc + 0x604) = minZ;
            }
            if (maxZ > *(f32 *)(npc + 0x610)) {
                *(f32 *)(npc + 0x610) = maxZ;
            }
            if (onlyFirst) {
                break;
            }
        }

        if (doRot) {
            Mtx34 mtx;
            PSVECSubtract((Vec3 *)(npc + 0x5fc), (Vec3 *)(npc + 0x2a0), (Vec3 *)(npc + 0x5fc));
            PSVECSubtract((Vec3 *)(npc + 0x608), (Vec3 *)(npc + 0x2a0), (Vec3 *)(npc + 0x608));
            PSMTXRotRad(mtx, 'z', 0.017453292f * *(f32 *)(npc + 0x618));
            PSMTXMultVec(mtx, (Vec3 *)(npc + 0x5fc), (Vec3 *)(npc + 0x5fc));
            PSMTXMultVec(mtx, (Vec3 *)(npc + 0x608), (Vec3 *)(npc + 0x608));
            PSVECAdd((Vec3 *)(npc + 0x5fc), (Vec3 *)(npc + 0x2a0), (Vec3 *)(npc + 0x5fc));
            PSVECAdd((Vec3 *)(npc + 0x608), (Vec3 *)(npc + 0x2a0), (Vec3 *)(npc + 0x608));
            if (*(f32 *)(npc + 0x5fc) > *(f32 *)(npc + 0x608)) {
                f32 tmp = *(f32 *)(npc + 0x5fc);
                *(f32 *)(npc + 0x5fc) = *(f32 *)(npc + 0x608);
                *(f32 *)(npc + 0x608) = tmp;
            }
            if (*(f32 *)(npc + 0x600) > *(f32 *)(npc + 0x60c)) {
                f32 tmp = *(f32 *)(npc + 0x600);
                *(f32 *)(npc + 0x600) = *(f32 *)(npc + 0x60c);
                *(f32 *)(npc + 0x60c) = tmp;
            }
            if (*(f32 *)(npc + 0x604) > *(f32 *)(npc + 0x610)) {
                f32 tmp = *(f32 *)(npc + 0x604);
                *(f32 *)(npc + 0x604) = *(f32 *)(npc + 0x610);
                *(f32 *)(npc + 0x610) = tmp;
            }
        }
        *(u32 *)(npc + 0x5f8) = *(u32 *)(gp + 0x14);
    }

    *minOut = *(Vec3 *)(npc + 0x5fc);
    *maxOut = *(Vec3 *)(npc + 0x608);
}

static inline u8 *npcFindPart_cab2c(u8 *npc, s32 partId) {
    u8 *p = *(u8 **)(npc + 0x714);
    while (p != 0) {
        if (*(u16 *)p == partId) {
            return p;
        }
        p = *(u8 **)(p + 0x390);
    }
    return 0;
}

static inline void npcGetDefense_cab2c(u8 *npc, s32 partId, s32 atkType, s32 *outDef, u32 *outAttr) {
    u8 *p;
    if (*(u8 **)(npc + 0x714) == 0) {
        __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    p = npcFindPart_cab2c(npc, partId);
    if (p == 0) {
        __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
        return;
    }
    if (*(void **)(p + 0x4c) == 0) {
        __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24, partId);
        return;
    }
    npcGetDefense(*(u8 **)(p + 0x4c), atkType, outDef, outAttr);
}

void func_801cab2c(u8 *selfNpc, Vec3 *posPtr, f32 radius) {
    s32 is2d;
    Vec3 pos;
    s32 i;
    u8 *npc;
    Vec3 tmpPos;
    Vec3 center;

    (void)radius;
    if (selfNpc != 0) {
        is2d = (*(s32 *)(selfNpc + 0x2ec) == 0);
    } else {
        is2d = (marioCheck3d() == 0);
    }
    pos = *posPtr;

    npc = *(u8 **)((u8 *)lbl_805ae188 + 8);
    for (i = 0; i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        f32 rx, ry;
        u8 *part;
        s32 bestPartId;
        s32 bestPrio;
        s32 defVal;
        u32 defAttr;

        if (!(*(u32 *)(npc + 8) & 1U)) {
            continue;
        }
        if (*(u32 *)(npc + 8) & 0x40000000U) {
            continue;
        }
        if (*(u32 *)(npc + 0xc) & 0x20U) {
            continue;
        }
        if (*(u32 *)(npc + 0x46c) & 0x00020000U) {
            continue;
        }
        if (*(s32 *)(npc + 0x2f8) == 7 || *(s32 *)(npc + 0x2f8) == 6) {
            continue;
        }
        if (selfNpc != 0 && npc == selfNpc) {
            continue;
        }

        rx = (f32)npcSearchTbl(*(s32 **)(npc + 0x718), 0x11);
        if (rx <= 0.0f) {
            continue;
        }
        ry = (f32)npcSearchTbl(*(s32 **)(npc + 0x718), 0x12);
        if (ry <= 0.0f) {
            continue;
        }

        bestPartId = 0;
        bestPrio = -1;
        for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
            u32 pf = *(u32 *)(part + 0x2c);
            s32 ok;
            u8 *anim;
            u8 *owner;
            s32 dir;
            f32 w, h, d;

            if (pf & 1U) {
                continue;
            }
            ok = 0;
            if (*(u32 *)(npc + 8) & 0x00080000U) {
                ok = 1;
            } else {
                if (is2d) {
                    if (pf & 2U) goto not_ok;
                } else {
                    if (pf & 4U) goto not_ok;
                }
                ok = 1;
            not_ok: ;
            }
            if (!ok) {
                continue;
            }
            if (*(s32 *)(part + 4) <= bestPrio) {
                continue;
            }

            anim = part + 0x54;
            *(u32 *)&tmpPos.x = *(u32 *)(part + 8);
            *(u32 *)&tmpPos.y = *(u32 *)(part + 0xc);
            *(u32 *)&tmpPos.z = *(u32 *)(part + 0x10);
            owner = *(u8 **)(part + 0x388);
            if (pf & 0x00200000U) {
                dir = *(s32 *)(owner + 0x508);
            } else {
                dir = *(s32 *)(part + 0x48);
            }
            if (pf & 0x01000000U) {
                func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
            } else {
                func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
            }
            tmpPos = *(Vec3 *)(anim + 0x138);
            center = tmpPos;

            w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
            if (pos.x + rx < center.x - 0.5f * w) {
                continue;
            }
            if (pos.x - rx > 0.5f * w + center.x) {
                continue;
            }
            h = npcPartGetHeight_inl(part);
            h = h * *(f32 *)(part + 0xf8);
            if (pos.y + ry < center.y - 0.5f * h) {
                continue;
            }
            h = npcPartGetHeight_inl(part);
            h = h * *(f32 *)(part + 0xf8);
            if (pos.y - ry > 0.5f * h + center.y) {
                continue;
            }
            if (!is2d) {
                d = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);
                if (pos.z + rx < center.z - 0.5f * d) {
                    continue;
                }
                if (pos.z - rx > 0.5f * d + center.z) {
                    continue;
                }
            }

            defVal = 0;
            defAttr = 0;
            npcGetDefense_cab2c(npc, *(u16 *)part, 0x2e, &defVal, &defAttr);
            if (defAttr & 5U) {
                continue;
            }
            bestPartId = *(u16 *)part;
            bestPrio = *(s32 *)(part + 4);
        }

        if (bestPartId != 0) {
            defVal = 0;
            defAttr = 0;
            npcGetDefense_cab2c(npc, bestPartId, 0x2e, &defVal, &defAttr);
            if (irand(99) < defVal) {
                u8 *p = npcFindPart_cab2c(npc, bestPartId);
                func_801c65e8(0, (NpcPart *)p, 0x2e, 0, 0x00100000, 0);
            }
        }
    }
}

void func_801c9ae4(u8 *selfNpc, s32 damage, f32 radius) {
    Vec3 pos;
    pos.x = *(f32 *)(selfNpc + 0x2a0);
    pos.y = *(f32 *)(selfNpc + 0x2a4);
    pos.z = *(f32 *)(selfNpc + 0x2a8);
    s32 is2d;
    s32 i;
    u8 *npc;

    is2d = (*(s32 *)(selfNpc + 0x2ec) == 0);
    if (*(u32 *)(selfNpc + 8) & 0x00080000U) {
        is2d = (marioCheck3d() == 0);
    }

    npc = *(u8 **)((u8 *)lbl_805ae188 + 8);
    for (i = 0; i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        u8 *part;
        s32 bestPartId;
        s32 bestPrio;

        if (!(*(u32 *)(npc + 8) & 1U)) {
            continue;
        }
        if (*(u32 *)(npc + 8) & 0x40000000U) {
            continue;
        }
        if (*(u32 *)(npc + 0xc) & 0x20U) {
            continue;
        }
        if (*(u32 *)(npc + 0x46c) & 0x00020000U) {
            continue;
        }
        if (*(s32 *)(npc + 0x2f8) == 7 || *(s32 *)(npc + 0x2f8) == 6) {
            continue;
        }
        if (npc == selfNpc) {
            continue;
        }
        if (*(u32 *)(npc + 0xc) & 0x10U) {
            continue;
        }

        bestPartId = 0;
        bestPrio = -1;
        for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
            u32 pf = *(u32 *)(part + 0x2c);
            s32 ok;
            u8 *anim;
            u8 *owner;
            Vec3 tmpPos;
            Vec3 center;
            s32 dir;
            f32 w, h, d;
            s32 defVal;
            u32 defAttr;

            if (pf & 1U) {
                continue;
            }
            ok = 0;
            if (*(u32 *)(npc + 8) & 0x00080000U) {
                ok = 1;
            } else if (!(is2d ? (pf & 2U) : (pf & 4U))) {
                if (*(s32 *)(selfNpc + 0x2ec) == *(s32 *)(npc + 0x2ec)) {
                    ok = 1;
                }
            }
            if (!ok) {
                continue;
            }
            if (*(s32 *)(part + 4) <= bestPrio) {
                continue;
            }

            anim = part + 0x54;
            tmpPos = *(Vec3 *)(part + 8);
            owner = *(u8 **)(part + 0x388);
            if (pf & 0x00200000U) {
                dir = *(s32 *)(owner + 0x508);
            } else {
                dir = *(s32 *)(part + 0x48);
            }
            if (pf & 0x01000000U) {
                func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
            } else {
                func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
            }
            tmpPos = *(Vec3 *)(anim + 0x138);
            center = tmpPos;

            w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
            if (pos.x + radius < center.x - 0.5f * w) {
                continue;
            }
            if (pos.x - radius > 0.5f * w + center.x) {
                continue;
            }
            h = npcPartGetHeight_inl(part) * *(f32 *)(part + 0xf8);
            if (pos.y + radius < center.y - 0.5f * h) {
                continue;
            }
            h = npcPartGetHeight_inl(part) * *(f32 *)(part + 0xf8);
            if (pos.y - radius > 0.5f * h + center.y) {
                continue;
            }
            if (!is2d) {
                d = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);
                if (pos.z + radius < center.z - 0.5f * d) {
                    continue;
                }
                if (pos.z - radius > 0.5f * d + center.z) {
                    continue;
                }
            }

            defVal = 0;
            defAttr = 0;
            npcGetDefense_inl(npc, *(u16 *)part, 0x11, &defVal, &defAttr);
            if (defAttr & 4U) {
                continue;
            }
            bestPartId = *(u16 *)part;
            bestPrio = *(s32 *)(part + 4);
        }

        if (bestPartId != 0) {
            u32 atkFlags = 0;
            u8 *p = *(u8 **)(npc + 0x714);
            while (p != 0) {
                if (*(u16 *)p == bestPartId) {
                    break;
                }
                p = *(u8 **)(p + 0x390);
            }
            if (*(u32 *)(p + 0x30) & 0x10U) {
                atkFlags |= 8U;
            }
            func_801c65e8(0, (NpcPart *)p, 0x11, damage, (s32)(atkFlags | 0x400U), 0);
        }
    }

    func_801cab2c(selfNpc, &pos, radius);

    if (!marioKeyOffChk() && !marioCtrlOffChk()) {
        u8 *mp = (u8 *)marioGetPtr();
        if (mp != 0 && (*(u32 *)mp & 1U)) {
            if ((*(u32 *)(npc + 8) & 0x200U) || *(f32 *)(mp + 0x48) == 0.0f) {
                if (func_8012b090() != 0) {
                    Vec3 diff;
                    PSVECSubtract((Vec3 *)(mp + 0x5c), &pos, &diff);
                    if (is2d) {
                        diff.z = 0.0f;
                    }
                    if (PSVecMag(&diff) <= radius) {
                        if (func_80158930() == 0 && !isMarioInvincible_c9ae4()) {
                            marioTakeDamage(&pos, 0, damage);
                        }
                    }
                }
            }
        }
    }
}

}

#ifdef __cplusplus
extern "C" {
#endif
void func_801d0640(void **outList, s32 maxCount, s32 mode3d, Vec3 *minPos, Vec3 *maxPos, s32 atkType, u32 flags);
void func_801d0640(void **outList, s32 maxCount, s32 mode3d, Vec3 *minPos, Vec3 *maxPos, s32 atkType, u32 flags) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 count = 0;
    u8 **dst;
    u8 *npc;
    s32 i;

    if (outList == NULL) {
        return;
    }

    dst = (u8 **)outList;
    memset(dst, 0, (u32)(maxCount * 4));

    npc = *(u8 **)((u8 *)lbl_805ae188 + 8);
    for (i = 0; i < *(s32 *)((u8 *)lbl_805ae188 + 4); i++, npc += 0x748) {
        u32 f8 = *(u32 *)(npc + 8);
        u32 f46c;
        s32 state;
        u8 *part;
        u8 *bestPart;
        s32 bestPrio;

        if (!(f8 & 1U)) {
            continue;
        }
        if (f8 & 0x40000000U) {
            continue;
        }
        if (*(u32 *)(npc + 0xc) & 0x20U) {
            continue;
        }
        f46c = *(u32 *)(npc + 0x46c);
        if (f46c & 0x20000U) {
            continue;
        }
        state = *(s32 *)(npc + 0x2f8);
        if (state == 6 || state == 7 || state == 0) {
            continue;
        }
        if ((flags & 4U) && (f46c & 0x80U)) {
            continue;
        }
        if ((flags & 0x100U) && (f8 & 0x00400000U)) {
            continue;
        }
        if (flags & 0x20000U) {
            s32 tribe = *(s32 *)(npc + 0x49c);
            if (tribe == 0x14f || tribe == 0x14e) {
                continue;
            }
            if (*(u32 *)(npc + 0x10) & 0x40000U) {
                continue;
            }
        }
        if (*(u32 *)(npc + 0x10) & 0x02000000U) {
            continue;
        }
        if ((flags & 0x40000U) && state == 2 && *(s32 *)(npc + 0x1c) == 0x27) {
            continue;
        }
        if (flags & 0x100000U) {
            if (*(void **)(npc + 0x6c8) != NULL) {
                if (((s32 (*)(u8 *, s32))(*(void **)(npc + 0x6c8)))(npc, 0) == 0) {
                    continue;
                }
            } else {
                if (*(s32 *)(npc + 0x40c) == 0 || !(f8 & 8U)) {
                    continue;
                }
            }
        }
        if (flags & 1U) {
            if (*(s32 *)(npc + 0x40c) == 0 || !(*(u32 *)(npc + 8) & 8U)) {
                continue;
            }
        }

        part = *(u8 **)(npc + 0x714);
        bestPart = NULL;
        bestPrio = -1;
        while (part != NULL) {
            u32 pf = *(u32 *)(part + 0x2c);
            Vec3 p14;
            Vec3 boxMax;
            Vec3 boxMin;
            Vec3 p38;
            u8 *owner;
            u8 *anim;
            s32 ptype;

            if (pf & 1U) {
                goto next_part;
            }
            if ((flags & 8U) && !(pf & 0x100000U)) {
                goto next_part;
            }
            if ((flags & 0x20000U) && (*(u32 *)(part + 0x30) & 0x40000000U)) {
                goto next_part;
            }
            if ((flags & 0x10000U) && (pf & 0x10000U)) {
                goto next_part;
            }
            if (*(s32 *)(part + 4) <= bestPrio) {
                goto next_part;
            }
            if (mode3d == 0 && (pf & 2U)) {
                goto next_part;
            }
            if (mode3d == 1 && (pf & 4U)) {
                goto next_part;
            }
            if (!(*(u32 *)(npc + 8) & 0x80000U) && !(pf & 8U)) {
                if (mode3d == 0 && *(s32 *)(npc + 0x2ec) != 0) {
                    goto next_part;
                }
                if (mode3d == 1 && *(s32 *)(npc + 0x2ec) != 1) {
                    goto next_part;
                }
            }
            if (flags & 2U) {
                u16 partId = *(u16 *)part;
                s32 defVal = 0;
                u32 defFlags = 0;
                u8 *p = *(u8 **)(npc + 0x714);
                if (p == NULL) {
                    __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
                } else {
                    while (p != NULL) {
                        if (*(u16 *)p == partId) {
                            break;
                        }
                        p = *(u8 **)(p + 0x390);
                    }
                    if (p == NULL) {
                        __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
                    } else if (*(u8 **)(p + 0x4c) == NULL) {
                        __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24);
                    } else {
                        npcGetDefense(*(u8 **)(p + 0x4c), atkType, &defVal, &defFlags);
                    }
                }
                if (defFlags & 4U) {
                    goto next_part;
                }
            }

            pf = *(u32 *)(part + 0x2c);
            anim = part + 0x54;
            p14 = *(Vec3 *)(part + 8);
            owner = *(u8 **)(part + 0x388);
            if (pf & 0x200000U) {
                ptype = *(s32 *)(owner + 0x508);
            } else {
                ptype = *(s32 *)(part + 0x48);
            }
            if (pf & 0x01000000U) {
                func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, ptype, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
            } else {
                func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, ptype, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
            }

            p14 = *(Vec3 *)(anim + 0x138);
            p38 = p14;
            if (flags & 0x80000U) {
                f32 w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
                f32 d = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);
                boxMax.x = p14.x + 0.5f * w;
                boxMin.x = p14.x - 0.5f * w;
                boxMax.y = p14.y;
                boxMin.y = p14.y;
                boxMax.z = p14.z + 0.5f * d;
                boxMin.z = p14.z - 0.5f * d;
                switch (*(u16 *)(part + 2)) {
                    case 1:
                    case 3:
                        boxMin.y -= 0.5f * (npcPartGetHeight_inl(part) * *(f32 *)(part + 0xf8));
                        boxMax.y += 0.5f * (npcPartGetHeight_inl(part) * *(f32 *)(part + 0xf8));
                        break;
                    default:
                        boxMax.y += npcPartGetHeight_inl(part) * *(f32 *)(part + 0xf8);
                        break;
                }
            } else {
                boxMax = p14;
                boxMin = p14;
            }

            if (boxMax.x < minPos->x) {
                goto next_part;
            }
            if (boxMin.x > maxPos->x) {
                goto next_part;
            }
            if (boxMax.y < minPos->y) {
                goto next_part;
            }
            if (boxMin.y > maxPos->y) {
                goto next_part;
            }
            if (mode3d == 1) {
                if (boxMax.z < minPos->z) {
                    goto next_part;
                }
                if (boxMin.z > maxPos->z) {
                    goto next_part;
                }
            }
            bestPart = part;
            bestPrio = *(s32 *)(part + 4);
        next_part:
            part = *(u8 **)(part + 0x390);
        }

        if (bestPart == NULL) {
            continue;
        }

        if (flags & 0x10U) {
            s32 j;
            dst = (u8 **)outList;
            for (j = 0; j < maxCount; j++, dst++) {
                if (*dst == NULL) {
                    if (j < maxCount) {
                        *dst = bestPart;
                    }
                    break;
                }
                {
                    f32 d1, d2;
                    if (mode3d == 0) {
                        u8 *o1 = *(u8 **)(bestPart + 0x388);
                        u8 *o2;
                        d1 = distABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(o1 + 0x2a0), *(f32 *)(o1 + 0x2a4));
                        o2 = *(u8 **)(*dst + 0x388);
                        d2 = distABf(*(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(o2 + 0x2a0), *(f32 *)(o2 + 0x2a4));
                    } else {
                        u8 *o1 = *(u8 **)(bestPart + 0x388);
                        u8 *o2;
                        d1 = PSVECDistance((Vec3 *)(mp + 0x5c), (Vec3 *)(o1 + 0x2a0));
                        o2 = *(u8 **)(*dst + 0x388);
                        d2 = PSVECDistance((Vec3 *)(mp + 0x5c), (Vec3 *)(o2 + 0x2a0));
                    }
                    if (d1 < d2) {
                        while (j < maxCount) {
                            u8 *tmp = *dst;
                            *dst = bestPart;
                            bestPart = tmp;
                            j++;
                            dst++;
                        }
                        break;
                    }
                }
            }
        } else {
            *dst++ = bestPart;
        }
        count++;
        if (!(flags & 0x10U) && count >= maxCount) {
            break;
        }
    }
}

extern void *func_8014ab68(s32);
extern void func_800c7744(void *, f32 (*)[4]);
extern f32 func_800c7848(void *, s32, f32 (*)[4], f32 (*)[4]);
extern s32 func_8012b498(void);

static inline s32 getPartExtra_801b7a20(u8 *part, s32 type) {
    s32 *tbl = *(s32 **)(part + 0x50);
    s32 k;
    if (tbl == 0) {
        return 0;
    }
    for (k = 0; k < 100; k++, tbl += 2) {
        if (tbl[0] <= 0) {
            return 0;
        }
        if (tbl[0] == type) {
            return tbl[1];
        }
    }
    __assert2(lbl_80339c04 + 0x30, 0x3426, lbl_80339c04 + 0x39, lbl_80339c04 + 0x3b);
    return 0;
}

static inline f32 getPartHeight_801b7a20(u8 *part) {
    f32 extra = (f32)getPartExtra_801b7a20(part, 3);
    f32 radius = *(f32 *)(part + 0x40);
    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && (f64)__fabsf(extra) > 1.0) {
        radius = extra;
    }
    return radius;
}

static inline u8 *findPartById_801b7a20(u8 *npc, s32 partId) {
    u8 *p = *(u8 **)(npc + 0x714);
    while (p != 0) {
        if ((s32)*(u16 *)p == partId) {
            return p;
        }
        p = *(u8 **)(p + 0x390);
    }
    return 0;
}

s32 func_801b7a20(void *arg0, NpcEntry *npcArg, void *arg2, s32 *outArg3, s32 *outDmg, Vec3 *outPos);
s32 func_801b7a20(void *arg0, NpcEntry *npcArg, void *arg2, s32 *outArg3, s32 *outDmg, Vec3 *outPos) {
    u8 *npc = (u8 *)npcArg;
    u8 *sub;
    s32 bestId = 0;
    s32 bestPri;
    u8 *part;
    s32 j;
    u8 *obj;
    u8 *entry;
    s32 i;
    f32 m68[3][4];
    f32 m38[3][4];
    Vec3 partPos;
    Vec3 hitPos;
    Vec3 posCopy;
    s32 defVal;
    u32 defAttr;

    (void)arg0;
    (void)arg2;

    if (marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) {
        return 0;
    }
    if (!(*(u32 *)(npc + 8) & 0x00080000U)) {
        if (*(s32 *)(npc + 0x2ec) == 0) {
            if (marioCheck3d() != 0) {
                return 0;
            }
        } else {
            if (marioCheck3d() == 0) {
                return 0;
            }
        }
    }
    if (*(f32 *)(npc + 0x63c) > 0.0f) {
        return 0;
    }

    for (i = 0; i < 2; i++) {
        s32 is3d;
        s32 is2d;
        obj = (u8 *)func_8014ab68(i);

        if (obj == 0) {
            continue;
        }
        entry = *(u8 **)(obj + 0xc);
        *outDmg = 0;
        *outArg3 = 0;
        if (*(u32 *)(npc + 8) & 0x00080000U) {
            if (marioCheck3d() != 0) {
                is3d = 1;
            } else {
                is3d = 0;
            }
        } else {
            is3d = (*(s32 *)(npc + 0x2ec) != 0);
        }
        is2d = (is3d == 0);
        if (*(u8 **)(npc + 0x714) == 0) {
            return 0;
        }
        func_800c7744(obj, m68);
        for (j = 1, entry += 0x58; j < *(s32 *)(obj + 8); j++, entry += 0x58) {
            f32 thresh;
            f32 rad;
            f32 x, y, z;

            if (*(s16 *)(entry + 0x40) != 0) {
                continue;
            }
            if (*(s32 *)(entry + 0x38) <= 0x20) {
                continue;
            }
            thresh = 7.0f;
            rad = func_800c7848(obj, j, m68, m38);
            if (func_8012b498() != 0) {
                thresh *= 0.1f;
            }
            if (rad < thresh) {
                continue;
            }
            x = m38[0][3];
            bestPri = -1;
            y = m38[1][3];
            z = m38[2][3];
            for (part = *(u8 **)(npc + 0x714); part != 0; part = *(u8 **)(part + 0x390)) {
                u32 pflags = *(u32 *)(part + 0x2c);
                u8 *owner;
                s32 dir;
                f32 w;

                if (pflags & 1U) {
                    continue;
                }
                if (is2d) {
                    if (pflags & 2U) {
                        continue;
                    }
                } else {
                    if (pflags & 4U) {
                        continue;
                    }
                }
                if (*(s32 *)(part + 4) <= bestPri) {
                    continue;
                }
                ((u32 *)&posCopy)[0] = *(u32 *)(part + 8);
                ((u32 *)&posCopy)[1] = *(u32 *)(part + 0xc);
                ((u32 *)&posCopy)[2] = *(u32 *)(part + 0x10);
                sub = part + 0x54;
                owner = *(u8 **)(part + 0x388);
                if (pflags & 0x00200000U) {
                    dir = *(s32 *)(owner + 0x508);
                } else {
                    dir = *(s32 *)(part + 0x48);
                }
                if (pflags & 0x01000000U) {
                    func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)sub, dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
                } else {
                    func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)sub, dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
                }
                posCopy = *(Vec3 *)(sub + 0x138);
                partPos = posCopy;

                w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
                if (x + rad < partPos.x - 0.5f * w) {
                    continue;
                }
                if (x - rad > partPos.x + 0.5f * w) {
                    continue;
                }

                {
                    f32 h = getPartHeight_801b7a20(part);
                    if (y + rad < partPos.y - 0.5f * (h * *(f32 *)(part + 0xf8))) {
                        continue;
                    }
                }
                {
                    f32 h = getPartHeight_801b7a20(part);
                    if (y - rad > partPos.y + 0.5f * (h * *(f32 *)(part + 0xf8))) {
                        continue;
                    }
                }

                if (!is2d) {
                    f32 d = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);
                    if (z + rad < partPos.z - 0.5f * d) {
                        continue;
                    }
                    if (z - rad > partPos.z + 0.5f * d) {
                        continue;
                    }
                }

                {
                    s32 partId = *(u16 *)part;
                    u8 *p;
                    defVal = 0;
                    defAttr = 0;
                    if (*(u8 **)(npc + 0x714) == 0) {
                        __assert2(lbl_80339c04 + 0x30, 0x2ea9, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
                    } else {
                        p = findPartById_801b7a20(npc, partId);
                        if (p == 0) {
                            __assert2(lbl_80339c04 + 0x30, 0x2eae, lbl_80339c04 + 0x39, lbl_80339c04 + 0xa5);
                        } else if (*(u8 **)(p + 0x4c) == 0) {
                            __assert2(lbl_80339c04 + 0x30, 0x2eb2, lbl_80339c04 + 0x39, lbl_80339c04 + 0xd3, npc + 0x24);
                        } else {
                            npcGetDefense(*(u8 **)(p + 0x4c), 10, &defVal, &defAttr);
                        }
                    }
                    if (defAttr & 4U) {
                        continue;
                    }
                }

                bestId = *(u16 *)part;
                bestPri = *(s32 *)(part + 4);
                hitPos.x = x;
                hitPos.y = y;
                hitPos.z = z;
                *outPos = hitPos;
            }
            if (bestId != 0) {
                u8 *p = *(u8 **)(npc + 0x714);
                while (p != 0) {
                    if ((s32)*(u16 *)p == bestId) {
                        break;
                    }
                    p = *(u8 **)(p + 0x390);
                }
                *outDmg = marioCalcDamageToEnemy(8, *(s32 *)(npc + 0x4a0));
                return bestId;
            }
        }
    }
    return 0;
}

extern s32 func_801672cc(void);
extern void *fairyItemIdToPtr(s32 id);

static inline s32 npcCheckIs3d_801bba3c(u8 *npc) {
    if (*(u32 *)(npc + 8) & 0x80000U) {
        if (marioCheck3d()) {
            return 1;
        } else {
            return 0;
        }
    }
    return (*(s32 *)(npc + 0x2ec) != 0);
}

void *func_801bba3c(u8 *npc, u8 *targetPart, s32 ignoreTalkFlag, s32 checkAllParts, s32 checkDist, f32 *outDist);
void *func_801bba3c(u8 *npc, u8 *targetPart, s32 ignoreTalkFlag, s32 checkAllParts, s32 checkDist, f32 *outDist) {
    u8 *mp = (u8 *)marioGetPtr();
    s32 is3d;
    Vec3 diff;
    Vec3 partPos2;
    Vec3 marioPos;

    is3d = npcCheckIs3d_801bba3c(npc);
    if (*(u32 *)(npc + 8) & 0x80000U) {
        is3d = (marioCheck3d() != 0);
    }

    if (outDist != NULL) {
        *outDist = 1000.0f;
    }

    if (!(*(u32 *)(npc + 8) & 1U)) {
        return NULL;
    }
    if (*(u32 *)(npc + 8) & 0x40000000U) {
        return NULL;
    }
    if (*(u32 *)(npc + 0xc) & 0x20U) {
        return NULL;
    }
    if (*(u32 *)(npc + 0x46c) & 0x20000U) {
        return NULL;
    }
    if (*(u32 *)(npc + 8) & 0x80000000U) {
        return NULL;
    }
    if (*(u32 *)(npc + 8) & 0x8000U) {
        return NULL;
    }

    {
        s32 flippedOk;
        s32 mode = *(s32 *)(npc + 0x2ec);
        if (mode == 0 && *(f32 *)(npc + 0x3c4) != 0.0f) {
            flippedOk = 0;
        } else if (mode == 1 && *(f32 *)(npc + 0x3c4) != 270.0f) {
            flippedOk = 0;
        } else {
            flippedOk = (*(s32 *)(npc + 0x3cc) == 0);
        }
        if (!flippedOk) {
            return NULL;
        }
    }

    if (*(s32 *)(npc + 0x338) == *(s32 *)(mp + 0x18)) {
        return NULL;
    }
    if (*(s32 *)(npc + 0x2f8) == 2 && *(s32 *)(npc + 0x1c) == 0x27) {
        return NULL;
    }
    if (*(u8 **)(mp + 0x3b0) != NULL && *(u8 **)(*(u8 **)(mp + 0x3b0) + 0x388) == npc) {
        return NULL;
    }

    if (!(*(u32 *)(npc + 8) & 0x80000U)) {
        if (!((*(u32 *)(npc + 0x10) & 3U) && *(s32 *)(npc + 0x2f8) == 3)) {
            if (is3d == 0 && marioCheck3d()) {
                return NULL;
            }
            if (is3d == 1 && !marioCheck3d()) {
                return NULL;
            }
        }
    }

    if (!(*(u32 *)(npc + 8) & 0x00400000U)) {
        if (!ignoreTalkFlag) {
            if (!pouchCheckPixlSelected(0xdd)) {
                s32 st = *(s32 *)(npc + 0x2f8);
                if (st != 2 && st != 3 && st != 5 && !(*(u32 *)(npc + 0x10) & 0x00100000U)) {
                    return NULL;
                }
            } else {
                s32 st = *(s32 *)(npc + 0x2f8);
                if (st != 1 && st != 2 && st != 3 && st != 5 && !(*(u32 *)(npc + 0x10) & 0x00100000U)) {
                    return NULL;
                }
            }
        }
        if (*(s32 *)(npc + 0x2f8) == 0) {
            return NULL;
        }
    }

    marioPos.x = *(f32 *)(mp + 0x5c);
    marioPos.y = *(f32 *)(mp + 0x60);
    marioPos.z = *(f32 *)(mp + 0x64);
    marioPos.y += 0.5f * func_801318bc();

    if (func_801672cc()) {
        u8 *fairy = (u8 *)fairyItemIdToPtr(0xdd);
        if (fairy != NULL) {
            marioPos.x = *(f32 *)(fairy + 0x48);
            marioPos.y = *(f32 *)(fairy + 0x4c);
            marioPos.z = *(f32 *)(fairy + 0x50);
            switch (marioGetGravity()) {
                case 2: {
                    Mtx34 rotMtx;
                    Mtx34 transMtx;
                    Vec3 base = marioPos;
                    Vec3 off = { 0.0f, 10.0f, 0.0f };
                    PSMTXRotRad(rotMtx, 'z', 0.017453292f * reviseAngle(270.0f));
                    PSMTXTrans(transMtx, off.x, off.y, off.z);
                    PSMTXConcat(rotMtx, transMtx, transMtx);
                    off.x = transMtx[0][3];
                    off.y = transMtx[1][3];
                    off.z = transMtx[2][3];
                    PSVECAdd(&base, &off, &marioPos);
                    break;
                }
                case 3: {
                    Mtx34 rotMtx;
                    Mtx34 transMtx;
                    Vec3 base = marioPos;
                    Vec3 off = { 0.0f, 10.0f, 0.0f };
                    PSMTXRotRad(rotMtx, 'z', 0.017453292f * reviseAngle(90.0f));
                    PSMTXTrans(transMtx, off.x, off.y, off.z);
                    PSMTXConcat(rotMtx, transMtx, transMtx);
                    off.x = transMtx[0][3];
                    off.y = transMtx[1][3];
                    off.z = transMtx[2][3];
                    PSVECAdd(&base, &off, &marioPos);
                    break;
                }
                case 1: {
                    Mtx34 rotMtx;
                    Mtx34 transMtx;
                    Vec3 base = marioPos;
                    Vec3 off = { 0.0f, 10.0f, 0.0f };
                    PSMTXRotRad(rotMtx, 'z', 0.017453292f * reviseAngle(180.0f));
                    PSMTXTrans(transMtx, off.x, off.y, off.z);
                    PSMTXConcat(rotMtx, transMtx, transMtx);
                    off.x = transMtx[0][3];
                    off.y = transMtx[1][3];
                    off.z = transMtx[2][3];
                    PSVECAdd(&base, &off, &marioPos);
                    break;
                }
                default: {
                    Vec3 base = marioPos;
                    Vec3 off = { 0.0f, 10.0f, 0.0f };
                    PSVECAdd(&base, &off, &marioPos);
                    break;
                }
            }
        }
    }

    if (checkDist && targetPart == NULL && checkAllParts == 0) {
        f32 limit;
        f32 dist;
        PSVECSubtract(&marioPos, (Vec3 *)(npc + 0x2a0), &diff);
        if (__fabsf(diff.y) > 20.0f) {
            return NULL;
        }
        diff.y = 0.0f;
        if (!npcCheckIs3d_801bba3c(npc)) {
            limit = 0.5f * (*(f32 *)(npc + 0x3a0) * *(f32 *)(npc + 0xe4)) + 15.0f;
            dist = __fabsf(diff.x);
        } else {
            f32 hz = 0.5f * (*(f32 *)(npc + 0x3a4) * *(f32 *)(npc + 0xec)) + 15.0f;
            f32 hx = 0.5f * (*(f32 *)(npc + 0x3a0) * *(f32 *)(npc + 0xe4)) + 15.0f;
            limit = (f32)sqrt(hx * hx + hz * hz);
            dist = (f32)sqrt(diff.x * diff.x + diff.z * diff.z);
        }
        if (dist < limit) {
            if (outDist != NULL) {
                *outDist = dist;
            }
            return func_801c2480((NpcEntry *)npc, is3d);
        }
        return NULL;
    }

    if (targetPart == NULL && checkAllParts == 0) {
        if (outDist != NULL) {
            *outDist = distABf(marioPos.x, marioPos.z, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8));
        }
        return func_801c2480((NpcEntry *)npc, is3d);
    }

    {
        f32 bestDist = 1000.0f;
        u8 *bestPart = NULL;
        s32 bestPri = -1;
        u8 *part = *(u8 **)(npc + 0x714);

        while (part != NULL) {
            if (checkAllParts || part == targetPart) {
                if (*(s32 *)(part + 4) > bestPri) {
                    u32 pflags = *(u32 *)(part + 0x2c);
                    if (!(pflags & 0x1001U)) {
                        if (!(is3d == 0 && (pflags & 2U))) {
                            if (!(is3d == 1 && (pflags & 4U))) {
                                u8 *mp2 = (u8 *)marioGetPtr();
                                s32 isSide = 0;
                                u8 *anim;
                                Vec3 partPos;
                                f32 dist;

                                if (*(s32 *)(npc + 0x2ec) == 1 && !(*(u32 *)(npc + 8) & 0x80000U)) {
                                    if (!((*(u32 *)(npc + 0x10) & 3U) && *(s32 *)(npc + 0x2f8) == 3)) {
                                        if (!(*(u32 *)(part + 0x2c) & 8U)) {
                                            isSide = 1;
                                        }
                                    }
                                }

                                if (!camCheck3d(*(s32 *)(mp2 + 0x120))) {
                                    if (__fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp2 + 0x120)) + 0x180), 90.0f)) < 45.0f ||
                                        __fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp2 + 0x120)) + 0x180), 270.0f)) < 45.0f) {
                                        if (isSide) {
                                            isSide = 0;
                                        } else {
                                            isSide = 1;
                                        }
                                    }
                                } else {
                                    if (__fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp2 + 0x120)) + 0x180), 180.0f)) < 45.0f ||
                                        __fabsf(compAngle(*(f32 *)((u8 *)camGetPtr(*(s32 *)(mp2 + 0x120)) + 0x180), 0.0f)) < 45.0f) {
                                        isSide = !isSide;
                                    }
                                }

                                {
                                    u32 pf2 = *(u32 *)(part + 0x2c);
                                    u8 *owner = *(u8 **)(part + 0x388);
                                    s32 dir;
                                    anim = part + 0x54;
                                    partPos = *(Vec3 *)(part + 8);
                                    dir = (pf2 & 0x00200000U) ? *(s32 *)(owner + 0x508) : *(s32 *)(part + 0x48);
                                    if (pf2 & 0x01000000U) {
                                        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(part + 8), (Vec3 *)(owner + 0x2a0), 0);
                                    } else {
                                        func_801b4514((NpcEntry *)owner, (NpcPart *)part, (NpcAnim *)anim, dir, (Vec3 *)(owner + 0x2a0), (Vec3 *)(owner + 0x2a0), 0);
                                    }
                                }

                                partPos = *(Vec3 *)(anim + 0x138);
                                partPos2 = partPos;
                                if (is3d == 0) {
                                    if (isSide) {
                                        dist = __fabsf(marioPos.z - partPos.z);
                                    } else {
                                        dist = __fabsf(marioPos.x - partPos.x);
                                    }
                                } else {
                                    dist = distABf(marioPos.x, marioPos.z, partPos.x, partPos.z);
                                }

                                if (checkDist) {
                                    f32 defVal;
                                    f32 hVal;
                                    f32 limit;
                                    PSVECSubtract(&marioPos, &partPos2, &diff);
                                    defVal = (f32)npcSearchTbl(*(s32 **)(part + 0x50), 3);
                                    hVal = *(f32 *)(part + 0x40);
                                    if ((*(u32 *)(*(u8 **)(part + 0x388) + 0x10) & 3U) && __fabsf(defVal) > 1.0) {
                                        hVal = defVal;
                                    }
                                    if (__fabsf(diff.y) > 0.5f * (hVal * *(f32 *)(part + 0xf8)) + 15.0f) {
                                        goto next_part;
                                    }
                                    if (!npcCheckIs3d_801bba3c(npc)) {
                                        f32 w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
                                        limit = 0.5f * (15.0f + (f32)w) + 10.0f;
                                        if (isSide) {
                                            dist = __fabsf(diff.z);
                                        } else {
                                            dist = __fabsf(diff.x);
                                        }
                                    } else {
                                        f32 d = *(f32 *)(part + 0x44) * *(f32 *)(part + 0xfc);
                                        f32 w = *(f32 *)(part + 0x3c) * *(f32 *)(part + 0xf4);
                                        f32 hz = 0.5f * (15.0f + d);
                                        f32 hx = 0.5f * (15.0f + w);
                                        limit = 10.0f + (f32)sqrt(hx * hx + hz * hz);
                                        dist = (f32)sqrt(diff.x * diff.x + diff.z * diff.z);
                                    }
                                    if (dist > limit) {
                                        goto next_part;
                                    }
                                }

                                if (dist >= bestDist) {
                                    goto next_part;
                                }
                                bestDist = dist;
                                bestPri = *(s32 *)(part + 4);
                                bestPart = part;
                            }
                        }
                    }
                }
            }
        next_part:
            part = *(u8 **)(part + 0x390);
        }

        if (bestPart != NULL) {
            if (outDist != NULL) {
                *outDist = bestDist;
            }
            return bestPart;
        }
    }
    return NULL;
}

typedef struct NpcHitCheckCF {
    u8 unk_00[0x0c];
    Vec3 pos;
    Vec3 dir;
    Vec3 hitPos;
    Vec3 norm;
    f32 dist;
    void *userData;
} NpcHitCheckCF;

static inline void npc_cf_rot_z(Vec3 *v, f32 angle) {
    if (angle != 0.0f) {
        Mtx34 mRot, mTr;
        PSMTXRotRad(mRot, 'z', 0.01745329238474369f * reviseAngle(angle));
        PSMTXTrans(mTr, v->x, v->y, v->z);
        PSMTXConcat(mRot, mTr, mTr);
        v->x = mTr[0][3];
        v->y = mTr[1][3];
        v->z = mTr[2][3];
    }
}

static inline void npc_cf_add_rot(Vec3 *out, Vec3 base, Vec3 off, f32 angle) {
    npc_cf_rot_z(&off, angle);
    PSVECAdd(&base, &off, out);
}

#define NPC_CF_SET_START(val) do { \
    if (*(u32 *)(npc + 8) & 0x2000U) { \
        npc_cf_add_rot(&hc.pos, *(Vec3 *)(npc + 0x2a0), (Vec3){ 0.0f, -(val), 0.0f }, *(f32 *)(npc + 0x618)); \
    } else { \
        npc_cf_add_rot(&hc.pos, *(Vec3 *)(npc + 0x2a0), (Vec3){ 0.0f, (val), 0.0f }, *(f32 *)(npc + 0x618)); \
    } \
} while (0)

void *func_801cf16c(u8 *npc, Vec3 *outPos, Vec3 *vel, f32 *outSpd, f32 gravAng) {
    NpcHitCheckCF hc;
    Vec3 origPos;
    void *hit = NULL;
    f32 maxY;
    f32 y;
    f32 mag;
    f32 rayLen;
    f32 rad;
    f32 step;
    (void)gravAng;

    *outPos = *(Vec3 *)(npc + 0x2a0);
    origPos = *(Vec3 *)(npc + 0x2a0);

    mag = PSVecMag(vel);
    if (mag <= 0.0001f) {
        return NULL;
    }

    rad = 0.85f * (0.45f * (*(f32 *)(npc + 0x3a0) * *(f32 *)(npc + 0xe4)));
    rayLen = mag + rad;
    hc.dist = rayLen;
    hc.dir = *vel;
    PSVECNormalize(&hc.dir, &hc.dir);
    hc.userData = npc;

    if (*(u32 *)(npc + 0x598) & 0x10000000U) {
        y = 0.75f * (*(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8));
        if (y > *(f32 *)(npc + 0x5f4)) {
            y += *(f32 *)(npc + 0x3ac);
            NPC_CF_SET_START(y);
            hc.dist = rayLen;
            hit = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
            if (hit != NULL) {
                goto hit_check;
            }
        }
    }

    if (*(u32 *)(npc + 0x598) & 0x20000000U) {
        y = 0.4f * (*(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8));
        hc.dist = rayLen;
        if (y > *(f32 *)(npc + 0x5f4)) {
            y += *(f32 *)(npc + 0x3ac);
            NPC_CF_SET_START(y);
            hit = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
            if (hit != NULL) {
                goto hit_check;
            }
        }
    }

    if (*(u32 *)(npc + 0x598) & 1U) {
        y = 0.1f;
        if (y > *(f32 *)(npc + 0x5f4)) {
            y += *(f32 *)(npc + 0x3ac);
            NPC_CF_SET_START(y);
            hit = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
            if (hit != NULL) {
                goto hit_check;
            }
        }
    }

    if (*(u32 *)(npc + 0x598) & 2U) {
        y = 0.2f * (*(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8));
        if (y > 10.0f) {
            y = 10.0f;
        }
        if (y < *(f32 *)(npc + 0x5f4)) {
            y = *(f32 *)(npc + 0x5f4);
        }
        y += *(f32 *)(npc + 0x3ac);
        NPC_CF_SET_START(y);
        hit = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
        if (hit != NULL) {
            goto hit_check;
        }
    }

    if (*(u32 *)(npc + 0x598) & 4U) {
        y = 0.4f * (*(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8));
        hc.dist = rayLen;
        if (y > *(f32 *)(npc + 0x5f4)) {
            y += *(f32 *)(npc + 0x3ac);
            NPC_CF_SET_START(y);
            hit = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
            if (hit != NULL) {
                f32 xz = (f32)sqrt(hc.norm.x * hc.norm.x + hc.norm.z * hc.norm.z);
                if (angleABf(0.0f, 0.0f, xz, -hc.norm.y) >= 45.0f) {
                    goto hit_check;
                }
            }
        }
    }

    if (*(u32 *)(npc + 0x598) & 8U) {
        y = 0.75f * (*(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8));
        if (y > *(f32 *)(npc + 0x5f4)) {
            y += *(f32 *)(npc + 0x3ac);
            NPC_CF_SET_START(y);
            hc.dist = rayLen;
            hit = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
        }
    }

hit_check:
    {
        s32 validHit;
        if (*(f32 *)(npc + 0x618) == 0.0f) {
            if (hit != NULL && angleABf(0.0f, 0.0f, (f32)sqrt(hc.norm.x * hc.norm.x + hc.norm.z * hc.norm.z), -hc.norm.y) >= 45.0f) {
                validHit = 1;
            } else {
                validHit = 0;
            }
        } else {
            validHit = (hit != NULL) ? 1 : 0;
        }

        if (validHit) {
            Vec3 dCopy = hc.dir;
            Vec3 nCopy;
            Vec3 refl;
            Vec3 delta;
            Mtx34 mTr, mRot;

            nCopy.x = hc.norm.x;
            nCopy.y = hc.norm.y;
            nCopy.z = hc.norm.z;
            ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))VECReflect)(&dCopy, &nCopy, &refl);
            PSVECNormalize(&refl, &refl);
            PSMTXRotRad(mRot, 'z', 0.01745329238474369f * reviseAngle(-*(f32 *)(npc + 0x618)));
            PSMTXTrans(mTr, refl.x, refl.y, refl.z);
            PSMTXConcat(mRot, mTr, mTr);
            *outSpd = angleABf(mTr[0][3], mTr[2][3], 0.0f, 0.0f);

            outPos->x = (hc.hitPos.x - (hc.pos.x - *(f32 *)(npc + 0x2a0))) + rad * refl.x;
            outPos->y = (hc.hitPos.y - (hc.pos.y - *(f32 *)(npc + 0x2a4))) + rad * refl.y;
            outPos->z = (hc.hitPos.z - (hc.pos.z - *(f32 *)(npc + 0x2a8))) + rad * refl.z;

            PSVECSubtract(outPos, &origPos, &delta);
            {
                f32 vmag = PSVecMag(vel);
                f32 dmag = PSVecMag(&delta);
                if (vmag > 0.0f && dmag > vmag) {
                    PSVECNormalize(&delta, &delta);
                    PSVECScale(&delta, &delta, vmag);
                    outPos->x = origPos.x + delta.x;
                    outPos->y = origPos.y + delta.y;
                    outPos->z = origPos.z + delta.z;
                }
            }
            return hit;
        }
    }

    if (*(u32 *)(npc + 0x10) & 0x04000000U) {
        f32 y2 = -12.5f;
        maxY = 0.9f * (*(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8));
        while (1) {
            void *hit2;
            step = 25.0f;
            y2 += step;
            if (y2 > maxY) {
                break;
            }
            y += *(f32 *)(npc + 0x3ac);
            NPC_CF_SET_START(y2);
            hc.dist = rayLen;
            hit2 = hitCheckVecFilter(&hc, *(void **)(npc + 0x6d0));
            if (hit2 != NULL) {
                Vec3 dCopy = hc.dir;
                Vec3 nCopy;
                Vec3 refl;
                Mtx34 mTr, mRot;
                nCopy.x = hc.norm.x;
                nCopy.y = hc.norm.y;
                nCopy.z = hc.norm.z;
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))VECReflect)(&dCopy, &nCopy, &refl);
                PSVECNormalize(&refl, &refl);
                PSMTXRotRad(mRot, 'z', 0.01745329238474369f * reviseAngle(-*(f32 *)(npc + 0x618)));
                PSMTXTrans(mTr, refl.x, refl.y, refl.z);
                PSMTXConcat(mRot, mTr, mTr);
                *outSpd = angleABf(mTr[0][3], mTr[2][3], 0.0f, 0.0f);

                outPos->x += refl.x * (rayLen - hc.dist);
                outPos->y += refl.y * (rayLen - hc.dist);
                outPos->z += refl.z * (rayLen - hc.dist);
                return hit2;
            }
        }
    }

    outPos->x += vel->x;
    outPos->y += vel->y;
    outPos->z += vel->z;
    return NULL;
}
#undef NPC_CF_SET_START

#ifdef __cplusplus
}
#endif
