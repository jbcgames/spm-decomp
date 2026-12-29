#define PSVECSubtract _orig_PSVECSubtract
#define PSMTXRotRad _orig_PSMTXRotRad
#define PSMTXMultVecSR _orig_PSMTXMultVecSR
#include <common.h>
#include <evt_cmd.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#undef PSVECSubtract
#undef PSMTXRotRad
#undef PSMTXMultVecSR

#ifdef __cplusplus
extern "C" {
extern const char lbl_80330f4c[];
#endif

#define NPC_NULLPTR (-270000000)

extern int strcmp(const char * s1, const char * s2);
extern char * strstr(const char * s1, const char * s2);
extern void __assert2(const char * file, s32 line, const char * expr, const char * msg, ...);

extern u8 * gp;
extern u8 npcEnemyTemplates[];
extern u8 lbl_8043bf30[];

extern u8 * evtNpcNameToPtr(EvtEntry * entry, const char * name);
extern u8 * evtNpcNameToPtr_NoAssert(EvtEntry * entry, const char * name);

extern u8 * marioGetPtr(void);
extern u8 * pouchGetPtr(void);
extern s32 pouchCheckPixlSelected(s32 id);
extern void pouchAddXp(s32 xp);
extern s32 spmarioGetSystemLevel(void);
extern s32 irand(s32 max);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 compAngle(f32 a, f32 b);
extern f32 reviseAngle(f32 a);
extern f32 func_80126e6c(void);

extern u8 * npcGetWorkPtr(void);
extern u8 * npcIdToPtr(s32 id);
extern u8 * npcGetPartById(u8 * npc, s32 partId);
extern u8 * npcGetTribe(s32 tribeId);
extern u8 * npcEntry(const char * name, const char * animName, s32 instanceId, s32 flags);
extern u8 * npcAddPart(u8 * npc, void * partDef);
extern s32 npcSetAnim(u8 * npc, s32 animId, s32 flag);
extern s32 npcSearchAnimDefs(void * defs, s32 animId);
extern s32 npcCheckFlipFinished(u8 * npc);
extern void npcFinishFlipInstant(u8 * npc);
extern void npcFreezeAll(void);
extern void npcFlag2On(void);
extern s32 npcTryCatchCard(u8 * npc, s32 arg);
extern s16 npcGetKillXp(u8 * npc);
extern s32 npcHandleHitXp(u8 * mario, u8 * npc, s32 xp, s32 arg);

extern void marioTakeDamage(Vec3 * pos, s32 arg1, s32 arg2);
extern void spsndSFXOn_3D(const char * name, Vec3 * pos);
extern void effSoftDelete(void * eff);

extern s32 animGroupBaseAsync(const char * name, s32 arg1, s32 arg2);
extern void animPoseSetDispCallback(s32 poseId, void * cb, void * param);
extern void animPoseSetDispCallBack2(s32 poseId, void * cb, void * param);
extern void animPoseSetLocalTimeRate(s32 poseId, f32 rate);
extern void animPoseSetFlagF0On(s32 poseId, u32 flag);
extern void animPoseSetFlagF0Off(s32 poseId, u32 flag);
extern void animPoseSetFlagF4On(s32 poseId, u32 flag);
extern void animPoseSetFlagF4Off(s32 poseId, u32 flag);
extern void animPoseSetMaterialLightFlagOn(s32 poseId, u32 flag);
extern void animPoseSetMaterialLightFlagOff(s32 poseId, u32 flag);

extern void func_801b4fcc(u8 * part, Vec3 * out);
extern void func_801aaca4(u8 * npc);
extern void func_801c24cc(u8 * npc, s32 arg);
extern void func_801c018c(u8 * part, s32 arg1, s32 arg2);
extern s32 func_801c01c0(u8 * npc, s32 arg1, s32 arg2, s32 arg3);
extern void func_801c3694(char * name, s32 arg);
extern void func_801c3720(char * name, s32 arg);
extern void func_801c37e4(s32 arg);
extern void func_801c3848(s32 arg);
extern void func_801c35fc(u8 * npc, s32 arg);
extern s32 func_801c360c(u8 * npc, s32 arg);
extern void func_801c38b4(u8 * npc);
extern void * func_8009738c(s32 arg, f32 x, f32 y, f32 z, f32 scale);
extern void func_800974f0(void * eff, s32 evtId, const char * name);
extern void func_801ca2d8(u8 * npc);
extern void func_801c8b7c(u8 * npc);
extern f32 func_801c99b0(u8 * npc);
extern f32 func_801c9a24(u8 * npc, s32 arg);
extern void func_801ca238(u8 * npc, s32 * poseIdPtr);
extern void func_801ca1a4(u8 * npc, s32 * poseIdPtr);
extern s32 func_80158930(void);
extern s32 func_80149680(void);
extern s32 func_801c213c(void);
extern void func_801ca310(s32 * poseIdPtr);
extern void func_801ca3b8(s32 * poseIdPtr);
extern void func_801cab20(void * ptr, s32 arg1, s32 arg2);
extern void func_801caab4(u8 * npc, void * ptr);
extern void func_801cbf84(u8 * npc);
extern void func_801cc0a0(u8 * npc, s32 arg);
extern void func_801cc0cc(u8 * npc);
extern void func_801c4afc(u8 * npc, Vec3 * a, Vec3 * b);
extern s32 func_801c9874(u8 * npc);
extern s32 func_801c98f0(u8 * npc, u8 * part);
extern void func_801cd82c(u8 * npc, f32 val);
extern void func_801d1058(u8 * npc);
extern s32 func_801b24c0(u8 * npc);
extern s32 func_801d2208(u8 * npc, s32 * a, s32 * b);
extern s32 func_801d2304(void);
extern void func_801d2384(void);
extern void func_801d2554(u8 * npc);

// ============================================================
// Batch 3: [0..79]
// ============================================================


/* Forward prototypes */
s32 evt_npc_get_position(EvtEntry * entry, bool firstRun);
s32 func_800fe338(EvtEntry * entry, bool firstRun);
s32 func_800fe404(EvtEntry * entry, bool firstRun);
s32 func_800fe4e8(EvtEntry * entry, bool firstRun);
s32 evt_npc_get_rotation(EvtEntry * entry, bool firstRun);
s32 evt_npc_rotate(EvtEntry * entry, bool firstRun);
s32 func_800fe760(EvtEntry * entry, bool firstRun);
s32 func_800fe82c(EvtEntry * entry, bool firstRun);
s32 func_800fea70(EvtEntry * entry, bool firstRun);
s32 func_800feb54(EvtEntry * entry, bool firstRun);
s32 func_800fec04(EvtEntry * entry, bool firstRun);
s32 func_800fecd0(EvtEntry * entry, bool firstRun);
s32 func_800fed9c(EvtEntry * entry, bool firstRun);
s32 func_800fee80(EvtEntry * entry, bool firstRun);
s32 evt_npc_set_scale(EvtEntry * entry, bool firstRun);
s32 func_800feffc(EvtEntry * entry, bool firstRun);
s32 func_800ff100(EvtEntry * entry, bool firstRun);
s32 func_800ff1cc(EvtEntry * entry, bool firstRun);
s32 func_800ff3ec(EvtEntry * entry, bool firstRun);
s32 func_800ff86c(EvtEntry * entry, bool firstRun);
s32 func_800ff8f8(EvtEntry * entry, bool firstRun);
s32 evt_npc_restart_evt_id(EvtEntry * entry, bool firstRun);
s32 evt_npc_get_hp(EvtEntry * entry, bool firstRun);
s32 evt_npc_get_max_hp(EvtEntry * entry, bool firstRun);
s32 evt_npc_set_hp(EvtEntry * entry, bool firstRun);
s32 evt_npc_delete(EvtEntry * entry, bool firstRun);
s32 func_80102eb8(EvtEntry * entry, bool firstRun);
s32 evt_npc_entry(EvtEntry * entry, bool firstRun);
s32 func_80102fe4(EvtEntry * entry, bool firstRun);
s32 evt_npc_set_anim(EvtEntry * entry, bool firstRun);
s32 func_801031a0(EvtEntry * entry, bool firstRun);
s32 func_80103268(EvtEntry * entry, bool firstRun);
s32 evt_npc_get_cur_anim(EvtEntry * entry, bool firstRun);
s32 evt_npc_search_anim_defs(EvtEntry * entry, bool firstRun);
s32 evt_npc_flag8_onoff(EvtEntry * entry, bool firstRun);
s32 evt_npc_flagC_onoff(EvtEntry * entry, bool firstRun);
s32 evt_npc_flag46C_onoff(EvtEntry * entry, bool firstRun);
s32 evt_npc_flag10_onoff(EvtEntry * entry, bool firstRun);
s32 evt_npc_part_flag_onoff(EvtEntry * entry, bool firstRun);
s32 evt_npc_animflag_onoff(EvtEntry * entry, bool firstRun);
s32 func_80103a44(EvtEntry * entry, bool firstRun);
s32 func_80103b40(EvtEntry * entry, bool firstRun);
s32 func_80103c24(EvtEntry * entry, bool firstRun);
s32 func_80103d20(EvtEntry * entry, bool firstRun);
s32 evt_npc_get_unitwork(EvtEntry * entry, bool firstRun);
s32 evt_npc_set_unitwork(EvtEntry * entry, bool firstRun);
s32 evt_npc_get_partswork(EvtEntry * entry, bool firstRun);
s32 evt_npc_set_partswork(EvtEntry * entry, bool firstRun);
s32 func_80104174(EvtEntry * entry, bool firstRun);
s32 func_80104230(EvtEntry * entry, bool firstRun);
s32 func_80104304(EvtEntry * entry, bool firstRun);
s32 func_801043c0(EvtEntry * entry, bool firstRun);
s32 func_80104494(EvtEntry * entry, bool firstRun);
s32 func_80104508(EvtEntry * entry, bool firstRun);
s32 func_8010457c(EvtEntry * entry, bool firstRun);
s32 func_801045ac(EvtEntry * entry, bool firstRun);
s32 func_801045dc(EvtEntry * entry, bool firstRun);
s32 func_80104638(EvtEntry * entry, bool firstRun);
s32 evt_npc_set_move_mode(EvtEntry * entry, bool firstRun);
s32 func_801046f4(EvtEntry * entry, bool firstRun);
s32 func_80104750(EvtEntry * entry, bool firstRun);
s32 func_801047ac(EvtEntry * entry, bool firstRun);
s32 func_8010480c(EvtEntry * entry, bool firstRun);
s32 func_8010486c(EvtEntry * entry, bool firstRun);
s32 func_801048cc(EvtEntry * entry, bool firstRun);
s32 func_8010495c(EvtEntry * entry, bool firstRun);
s32 func_801049ec(EvtEntry * entry, bool firstRun);
s32 func_80104a3c(EvtEntry * entry, bool firstRun);
s32 func_80104a94(EvtEntry * entry, bool firstRun);
s32 func_80104af0(EvtEntry * entry, bool firstRun);
s32 func_80104b4c(EvtEntry * entry, bool firstRun);
s32 func_80104ba8(EvtEntry * entry, bool firstRun);
s32 func_80104c10(EvtEntry * entry, bool firstRun);
s32 func_80105548(void);
s32 evt_npc_wait_flip_finished(EvtEntry * entry, bool firstRun);
s32 evt_npc_finish_flip_instant(EvtEntry * entry, bool firstRun);
s32 evt_npc_flip_to(EvtEntry * entry, bool firstRun);
s32 evt_npc_flip(EvtEntry * entry, bool firstRun);
s32 func_801057cc(EvtEntry * entry, bool firstRun);
s32 func_80105828(EvtEntry * entry, bool firstRun);
s32 func_801058c8(EvtEntry * entry, bool firstRun);
s32 evt_npc_get_axis_movement_unit(EvtEntry * entry, bool firstRun);
s32 evt_npc_set_axis_movement_unit(EvtEntry * entry, bool firstRun);
s32 func_80105a30(EvtEntry * entry, bool firstRun);
s32 func_80105b00(EvtEntry * entry, bool firstRun);
s32 func_80105b94(EvtEntry * entry, bool firstRun);
s32 func_8010611c(EvtEntry * entry, bool firstRun);
s32 func_801061c8(EvtEntry * entry, bool firstRun);
s32 func_80106260(EvtEntry * entry, bool firstRun);
s32 func_801062b0(EvtEntry * entry, bool firstRun);
s32 func_80106f78(EvtEntry * entry, bool firstRun);
s32 func_80106ffc(EvtEntry * entry, bool firstRun);
s32 func_80107044(EvtEntry * entry, bool firstRun);
s32 func_801070a4(EvtEntry * entry, bool firstRun);
s32 func_8010712c(EvtEntry * entry, bool firstRun);
s32 func_80107190(EvtEntry * entry, bool firstRun);
s32 func_801071f4(EvtEntry * entry, bool firstRun);
s32 func_801072a4(EvtEntry * entry, bool firstRun);
s32 func_801072f8(EvtEntry * entry, bool firstRun);
s32 evt_npc_get_coin_drop_count(EvtEntry * entry, bool firstRun);
s32 evt_npc_get_drop_item_type(EvtEntry * entry, bool firstRun);
s32 evt_npc_id_to_name(EvtEntry * entry, bool firstRun);
s32 func_801075b8(EvtEntry * entry, bool firstRun);
s32 func_80107600(EvtEntry * entry, bool firstRun);
s32 func_80107648(EvtEntry * entry, bool firstRun);
s32 evt_npc_get_timer_start(EvtEntry * entry, bool firstRun);
s32 func_8010781c(EvtEntry * entry, bool firstRun);
s32 func_80107910(EvtEntry * entry, bool firstRun);
s32 func_801079f0(EvtEntry * entry, bool firstRun);
s32 func_80107a5c(EvtEntry * entry, bool firstRun);
s32 func_80107ac8(EvtEntry * entry, bool firstRun);
s32 func_80107b34(EvtEntry * entry, bool firstRun);
s32 func_80107b80(EvtEntry * entry, bool firstRun);
s32 evt_npc_set_camid(EvtEntry * entry, bool firstRun);
s32 func_80107c38(EvtEntry * entry, bool firstRun);
s32 evt_npc_freeze_all(EvtEntry * entry, bool firstRun);
s32 evt_npc_unfreeze_all(EvtEntry * entry, bool firstRun);
s32 func_80107d44(EvtEntry * entry, bool firstRun);
s32 func_80107d90(EvtEntry * entry, bool firstRun);
s32 func_80107ddc(EvtEntry * entry, bool firstRun);
s32 func_80107e40(EvtEntry * entry, bool firstRun);
s32 func_80107ec0(EvtEntry * entry, bool firstRun);
s32 func_80107f78(EvtEntry * entry, bool firstRun);
s32 func_80108194(EvtEntry * entry, bool firstRun);
s32 func_80108224(EvtEntry * entry, bool firstRun);
s32 func_801082f0(EvtEntry * entry, bool firstRun);
s32 func_801083d8(EvtEntry * entry, bool firstRun);
s32 func_80108440(EvtEntry * entry, bool firstRun);
s32 func_801084fc(EvtEntry * entry, bool firstRun);
s32 evt_npc_get_active_count(EvtEntry * entry, bool firstRun);
s32 func_8010874c(EvtEntry * entry, bool firstRun);
s32 func_80108930(EvtEntry * entry, bool firstRun);
s32 func_801089d0(EvtEntry * entry, bool firstRun);
s32 func_80108a2c(EvtEntry * entry, bool firstRun);
s32 func_80108ac0(EvtEntry * entry, bool firstRun);
s32 func_80108b8c(EvtEntry * entry, bool firstRun);
s32 func_80108bd4(EvtEntry * entry, bool firstRun);
s32 func_80108cc0(EvtEntry * entry, bool firstRun);
s32 func_80108ebc(EvtEntry * entry, bool firstRun);
s32 func_80108f50(EvtEntry * entry, bool firstRun);
s32 func_80108fe4(EvtEntry * entry, bool firstRun);
s32 func_80109078(EvtEntry * entry, bool firstRun);
s32 func_801090f4(EvtEntry * entry, bool firstRun);
s32 func_801091e0(EvtEntry * entry, bool firstRun);
s32 func_80109250(EvtEntry * entry, bool firstRun);
s32 func_801092c0(EvtEntry * entry, bool firstRun);
s32 func_80109370(EvtEntry * entry, bool firstRun);
s32 func_801093e0(EvtEntry * entry, bool firstRun);
s32 func_80109434(EvtEntry * entry, bool firstRun);
s32 func_801094b4(EvtEntry * entry, bool firstRun);
s32 func_80109548(EvtEntry * entry, bool firstRun);
s32 func_801095b8(EvtEntry * entry, bool firstRun);
s32 func_80109628(EvtEntry * entry, bool firstRun);
void func_801097b0(s32 * poseIdPtr, s32 type, s32 on, u32 flag);
s32 func_8010982c(EvtEntry * entry, bool firstRun);
s32 evt_npc_set_disp_callback(EvtEntry * entry, bool firstRun);
s32 func_80109e18(EvtEntry * entry, bool firstRun);
s32 func_80109e94(EvtEntry * entry, bool firstRun);
s32 func_80109f18(EvtEntry * entry, bool firstRun);
s32 func_8010a008(EvtEntry * entry, bool firstRun);
s32 func_8010a060(EvtEntry * entry, bool firstRun);
s32 func_8010a0e8(EvtEntry * entry, bool firstRun);
s32 func_8010a148(EvtEntry * entry, bool firstRun);
s32 func_8010a1c4(EvtEntry * entry, bool firstRun);
s32 func_8010a1e8(EvtEntry * entry, bool firstRun);
s32 func_8010a298(EvtEntry * entry, bool firstRun);
s32 evt_npc_try_catch_card(EvtEntry * entry, bool firstRun);
s32 func_8010a37c(EvtEntry * entry, bool firstRun);
s32 func_8010a418(EvtEntry * entry, bool firstRun);
s32 func_8010a4ec(EvtEntry * entry, bool firstRun);
s32 func_8010a788(EvtEntry * entry, bool firstRun);
s32 func_8010aadc(EvtEntry * entry, bool firstRun);
s32 func_8010ab58(EvtEntry * entry, bool firstRun);
s32 func_8010abd4(EvtEntry * entry, bool firstRun);
s32 func_8010bc44(EvtEntry * entry, bool firstRun);
s32 evt_npc_agb_async(EvtEntry * entry, bool firstRun);
s32 evt_npc_tribe_agb_async(EvtEntry * entry, bool firstRun);
s32 func_8010bf5c(EvtEntry * entry, bool firstRun);
s32 func_8010bfa8(EvtEntry * entry, bool firstRun);
s32 evt_npc_handle_hit_xp(EvtEntry * entry, bool firstRun);
s32 func_8010c088(EvtEntry * entry, bool firstRun);
s32 func_8010c110(EvtEntry * entry, bool firstRun);
s32 func_8010c16c(EvtEntry * entry, bool firstRun);
s32 func_8010c1e8(EvtEntry * entry, bool firstRun);
s32 func_8010c264(EvtEntry * entry, bool firstRun);
s32 func_8010c2e0(EvtEntry * entry, bool firstRun);
s32 func_8010c35c(EvtEntry * entry, bool firstRun);
s32 func_8010c3e8(EvtEntry * entry, bool firstRun);
s32 func_8010c440(EvtEntry * entry, bool firstRun);

s32 evt_npc_get_position(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, *args++);
    EvtVar xVar = *args++;
    EvtVar yVar = *args++;
    EvtVar zVar = *args++;

    (void)firstRun;
    if (strcmp(name, lbl_80330f4c + 3) == 0 || strcmp(name, lbl_80330f4c + 0x31) == 0) {
        u8 * mario = marioGetPtr();
        evtSetFloat(entry, xVar, *(f32 *)(mario + 0x5c));
        evtSetFloat(entry, yVar, *(f32 *)(mario + 0x60));
        evtSetFloat(entry, zVar, *(f32 *)(mario + 0x64));
    } else {
        u8 * npc = evtNpcNameToPtr(entry, name);
        evtSetFloat(entry, xVar, *(f32 *)(npc + 0x2a0));
        evtSetFloat(entry, yVar, *(f32 *)(npc + 0x2a4));
        evtSetFloat(entry, zVar, *(f32 *)(npc + 0x2a8));
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fe338(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    EvtVar xVar = args[2];
    EvtVar yVar = args[3];
    EvtVar zVar = args[4];
    u8 * part = npcGetPartById(evtNpcNameToPtr(entry, name), partId);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        evtSetFloat(entry, xVar, *(f32 *)(part + 0x8));
    }
    if (yVar != NPC_NULLPTR) {
        evtSetFloat(entry, yVar, *(f32 *)(part + 0xc));
    }
    if (zVar != NPC_NULLPTR) {
        evtSetFloat(entry, zVar, *(f32 *)(part + 0x10));
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fe404(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    EvtVar xVar = args[2];
    f32 x = evtGetFloat(entry, xVar);
    EvtVar yVar = args[3];
    f32 y = evtGetFloat(entry, yVar);
    EvtVar zVar = args[4];
    f32 z = evtGetFloat(entry, zVar);
    u8 * part = npcGetPartById(evtNpcNameToPtr(entry, name), partId);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        *(f32 *)(part + 0x8) = x;
    }
    if (yVar != NPC_NULLPTR) {
        *(f32 *)(part + 0xc) = y;
    }
    if (zVar != NPC_NULLPTR) {
        *(f32 *)(part + 0x10) = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fe4e8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    EvtVar xVar = args[2];
    EvtVar yVar = args[3];
    EvtVar zVar = args[4];
    Vec3 pos;
    u8 * part = npcGetPartById(evtNpcNameToPtr(entry, name), partId);

    (void)firstRun;
    func_801b4fcc(part, &pos);
    if (xVar != NPC_NULLPTR) {
        evtSetFloat(entry, xVar, pos.x);
    }
    if (yVar != NPC_NULLPTR) {
        evtSetFloat(entry, yVar, pos.y);
    }
    if (zVar != NPC_NULLPTR) {
        evtSetFloat(entry, zVar, pos.z);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_rotation(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar xVar = args[1];
    EvtVar yVar = args[2];
    EvtVar zVar = args[3];
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        evtSetFloat(entry, xVar, *(f32 *)(npc + 0xb4));
    }
    if (yVar != NPC_NULLPTR) {
        evtSetFloat(entry, yVar, *(f32 *)(npc + 0xb8));
    }
    if (zVar != NPC_NULLPTR) {
        evtSetFloat(entry, zVar, *(f32 *)(npc + 0xbc));
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_rotate(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar xVar = args[1];
    f32 x = evtGetFloat(entry, xVar);
    EvtVar yVar = args[2];
    f32 y = evtGetFloat(entry, yVar);
    EvtVar zVar = args[3];
    f32 z = evtGetFloat(entry, zVar);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    if (xVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xb4) = reviseAngle(x);
    }
    if (yVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xb8) = reviseAngle(y);
    }
    if (zVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xbc) = reviseAngle(z);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fe760(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    EvtVar xVar = args[2];
    EvtVar yVar = args[3];
    EvtVar zVar = args[4];
    u8 * part = npcGetPartById(evtNpcNameToPtr(entry, name), partId);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        evtSetFloat(entry, xVar, *(f32 *)(part + 0xc4));
    }
    if (yVar != NPC_NULLPTR) {
        evtSetFloat(entry, yVar, *(f32 *)(part + 0xc8));
    }
    if (zVar != NPC_NULLPTR) {
        evtSetFloat(entry, zVar, *(f32 *)(part + 0xcc));
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fe82c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    EvtVar xVar = args[2];
    f32 x = evtGetFloat(entry, xVar);
    EvtVar yVar = args[3];
    f32 y = evtGetFloat(entry, yVar);
    EvtVar zVar = args[4];
    f32 z = evtGetFloat(entry, zVar);
    u8 * part = npcGetPartById(evtNpcNameToPtr(entry, name), partId);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        *(f32 *)(part + 0xc4) = reviseAngle(x);
    }
    if (yVar != NPC_NULLPTR) {
        *(f32 *)(part + 0xc8) = reviseAngle(y);
    }
    if (zVar != NPC_NULLPTR) {
        *(f32 *)(part + 0xcc) = reviseAngle(z);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fea70(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    EvtVar xVar = args[2];
    f32 x = evtGetFloat(entry, xVar);
    EvtVar yVar = args[3];
    f32 y = evtGetFloat(entry, yVar);
    EvtVar zVar = args[4];
    f32 z = evtGetFloat(entry, zVar);
    u8 * part = npcGetPartById(evtNpcNameToPtr(entry, name), partId);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        *(f32 *)(part + 0xe8) = x;
    }
    if (yVar != NPC_NULLPTR) {
        *(f32 *)(part + 0xec) = y;
    }
    if (zVar != NPC_NULLPTR) {
        *(f32 *)(part + 0xf0) = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800feb54(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar xVar = args[1];
    EvtVar yVar = args[2];
    EvtVar zVar = args[3];
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        evtSetFloat(entry, xVar, *(f32 *)(npc + 0x90));
    }
    if (yVar != NPC_NULLPTR) {
        evtSetFloat(entry, yVar, *(f32 *)(npc + 0x94));
    }
    if (zVar != NPC_NULLPTR) {
        evtSetFloat(entry, zVar, *(f32 *)(npc + 0x98));
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fec04(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar xVar = args[1];
    f32 x = evtGetFloat(entry, xVar);
    EvtVar yVar = args[2];
    f32 y = evtGetFloat(entry, yVar);
    EvtVar zVar = args[3];
    f32 z = evtGetFloat(entry, zVar);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0x90) = x;
    }
    if (yVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0x94) = y;
    }
    if (zVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0x98) = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fecd0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    EvtVar xVar = args[2];
    EvtVar yVar = args[3];
    EvtVar zVar = args[4];
    u8 * part = npcGetPartById(evtNpcNameToPtr(entry, name), partId);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        evtSetFloat(entry, xVar, *(f32 *)(part + 0xa0));
    }
    if (yVar != NPC_NULLPTR) {
        evtSetFloat(entry, yVar, *(f32 *)(part + 0xa4));
    }
    if (zVar != NPC_NULLPTR) {
        evtSetFloat(entry, zVar, *(f32 *)(part + 0xa8));
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fed9c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    EvtVar xVar = args[2];
    f32 x = evtGetFloat(entry, xVar);
    EvtVar yVar = args[3];
    f32 y = evtGetFloat(entry, yVar);
    EvtVar zVar = args[4];
    f32 z = evtGetFloat(entry, zVar);
    u8 * part = npcGetPartById(evtNpcNameToPtr(entry, name), partId);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        *(f32 *)(part + 0xa0) = x;
    }
    if (yVar != NPC_NULLPTR) {
        *(f32 *)(part + 0xa4) = y;
    }
    if (zVar != NPC_NULLPTR) {
        *(f32 *)(part + 0xa8) = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fee80(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar xVar = args[1];
    EvtVar yVar = args[2];
    EvtVar zVar = args[3];
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        evtSetFloat(entry, xVar, *(f32 *)(npc + 0xe4));
    }
    if (yVar != NPC_NULLPTR) {
        evtSetFloat(entry, yVar, *(f32 *)(npc + 0xe8));
    }
    if (zVar != NPC_NULLPTR) {
        evtSetFloat(entry, zVar, *(f32 *)(npc + 0xec));
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_scale(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar xVar = args[1];
    f32 x = evtGetFloat(entry, xVar);
    EvtVar yVar = args[2];
    f32 y = evtGetFloat(entry, yVar);
    EvtVar zVar = args[3];
    f32 z = evtGetFloat(entry, zVar);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xe4) = x;
    }
    if (yVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xe8) = y;
    }
    if (zVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xec) = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800feffc(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar xVar = args[1];
    f32 x = evtGetFloat(entry, xVar);
    EvtVar yVar = args[2];
    f32 y = evtGetFloat(entry, yVar);
    EvtVar zVar = args[3];
    f32 z = evtGetFloat(entry, zVar);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xe4) += x;
    }
    if (yVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xe8) += y;
    }
    if (zVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xec) += z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ff100(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar xVar = args[1];
    f32 x = evtGetFloat(entry, xVar);
    EvtVar yVar = args[2];
    f32 y = evtGetFloat(entry, yVar);
    EvtVar zVar = args[3];
    f32 z = evtGetFloat(entry, zVar);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xf0) = x;
    }
    if (yVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xf4) = y;
    }
    if (zVar != NPC_NULLPTR) {
        *(f32 *)(npc + 0xf8) = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ff1cc(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    EvtVar xVar = args[2];
    EvtVar yVar = args[3];
    EvtVar zVar = args[4];
    u8 * npc = evtNpcNameToPtr(entry, name);
    u8 * part;

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    part = npcGetPartById(npc, partId);
    if (xVar != NPC_NULLPTR) {
        evtSetFloat(entry, xVar, *(f32 *)(part + 0xf4));
    }
    if (yVar != NPC_NULLPTR) {
        evtSetFloat(entry, yVar, *(f32 *)(part + 0xf8));
    }
    if (zVar != NPC_NULLPTR) {
        evtSetFloat(entry, zVar, *(f32 *)(part + 0xfc));
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ff3ec(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 partId = evtGetValue(entry, args[1]);
    u8 * part = npcGetPartById(npc, partId);

    (void)firstRun;
    *(u8 *)(part + 0x120) = (u8)evtGetValue(entry, args[2]);
    return EVT_RET_CONTINUE;
}

s32 func_800ff86c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar xVar = args[1];
    EvtVar yVar = args[2];
    EvtVar zVar = args[3];
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    evtSetFloat(entry, xVar, *(f32 *)(npc + 0x2e0));
    evtSetFloat(entry, yVar, *(f32 *)(npc + 0x2e4));
    evtSetFloat(entry, zVar, *(f32 *)(npc + 0x2e8));
    return EVT_RET_CONTINUE;
}

s32 func_800ff8f8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    *(f32 *)(npc + 0x2e0) = x;
    *(f32 *)(npc + 0x2e4) = y;
    *(f32 *)(npc + 0x2e8) = z;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_restart_evt_id(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    if (firstRun) {
        *(u32 *)(npc + 0x10) &= ~3u;
        *(u32 *)(npc + 0x398) |= 1u;
    }
    if (npc == (u8 *)entry->ownerNPC) {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_hp(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];

    (void)firstRun;
    if (strcmp(name, lbl_80330f4c + 0x31) == 0 || strcmp(name, lbl_80330f4c + 3) == 0) {
        u8 * pouch = pouchGetPtr();
        evtSetValue(entry, outVar, *(s32 *)(pouch + 0xc));
    } else {
        u8 * npc = evtNpcNameToPtr(entry, name);
        evtSetValue(entry, outVar, *(s32 *)(npc + 0x4f0));
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_max_hp(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];

    (void)firstRun;
    if (strcmp(name, lbl_80330f4c + 0x31) == 0 || strcmp(name, lbl_80330f4c + 3) == 0) {
        u8 * pouch = pouchGetPtr();
        evtSetValue(entry, outVar, *(s32 *)(pouch + 0x10));
    } else {
        u8 * npc = evtNpcNameToPtr(entry, name);
        evtSetValue(entry, outVar, *(s32 *)(npc + 0x4ec));
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_hp(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 hp = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    *(s32 *)(npc + 0x4f0) = hp;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_delete(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    *(u32 *)(npc + 8) |= 0x80000000u;
    return EVT_RET_CONTINUE;
}

s32 func_80102eb8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 templateId = evtGetValue(entry, args[0]);
    s32 flag = evtGetValue(entry, args[1]);
    u8 * wp = npcGetWorkPtr();
    s32 i;
    u8 * npc = *(u8 **)(wp + 8);

    (void)firstRun;
    for (i = 0; i < *(s32 *)(wp + 4); i++, npc += 0x748) {
        u32 f8 = *(u32 *)(npc + 8);
        if ((f8 & 1) && (flag != 0 || !(f8 & 0x40000000u)) && *(s32 *)(npc + 0x4a0) == templateId) {
            func_801aaca4(npc);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_entry(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    const char * animName = (const char *)evtGetValue(entry, args[1]);
    s32 instanceId = evtGetValue(entry, args[2]);
    u8 * npc = npcEntry(name, animName, instanceId, 0);

    (void)firstRun;
    *(u32 *)(npc + 8) |= 0x40000u;
    return EVT_RET_CONTINUE;
}

s32 func_80102fe4(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    void * partDef = (void *)evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    npcAddPart(npc, partDef);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_anim(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 animId = evtGetValue(entry, args[1]);
    s32 flag = evtGetValue(entry, args[2]);

    (void)firstRun;
    if (npcSetAnim(npc, animId, flag) != 0) {
        func_801c24cc(npc, 1);
    }
    return EVT_RET_CONTINUE;
}

s32 func_801031a0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 partId = evtGetValue(entry, args[1]);
    s32 animId = evtGetValue(entry, args[2]);
    s32 flag = evtGetValue(entry, args[3]);
    u8 * part = npcGetPartById(npc, partId);
    void (*cb)(u8 *, s32);

    (void)firstRun;
    func_801c018c(part, animId, flag);
    cb = *(void (**)(u8 *, s32))(part + 0x384);
    if (cb != NULL) {
        cb(part, 1);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80103268(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 arg1 = evtGetValue(entry, args[1]);
    s32 arg2 = evtGetValue(entry, args[2]);
    s32 arg3 = args[3];

    (void)firstRun;
    if (func_801c01c0(npc, arg1, arg2, arg3) != 0) {
        func_801c24cc(npc, 1);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_cur_anim(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    evtSetValue(entry, args[1], *(s32 *)(npc + 0x10c));
    return EVT_RET_CONTINUE;
}

s32 evt_npc_search_anim_defs(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 animId = evtGetValue(entry, args[1]);
    EvtVar outVar = args[2];

    (void)firstRun;
    evtSetValue(entry, outVar, 0);
    if (npcSearchAnimDefs(*(void **)(npc + 0x8c), animId) != 0) {
        evtSetValue(entry, outVar, 1);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flag8_onoff(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 on = evtGetValue(entry, args[1]);
    u32 mask = (u32)args[2];

    (void)firstRun;
    if (on != 0) {
        *(u32 *)(npc + 8) |= mask;
    } else {
        *(u32 *)(npc + 8) &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flagC_onoff(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 on = evtGetValue(entry, args[1]);
    u32 mask = (u32)args[2];

    (void)firstRun;
    if (on != 0) {
        *(u32 *)(npc + 0xc) |= mask;
    } else {
        *(u32 *)(npc + 0xc) &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flag46C_onoff(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 on = evtGetValue(entry, args[1]);
    u32 mask = (u32)args[2];

    (void)firstRun;
    if (on != 0) {
        *(u32 *)(npc + 0x46c) |= mask;
    } else {
        *(u32 *)(npc + 0x46c) &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flag10_onoff(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 on = evtGetValue(entry, args[1]);
    u32 mask = (u32)args[2];

    (void)firstRun;
    if (on != 0) {
        *(u32 *)(npc + 0x10) |= mask;
    } else {
        *(u32 *)(npc + 0x10) &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_part_flag_onoff(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 partId = evtGetValue(entry, args[1]);
    s32 on = evtGetValue(entry, args[2]);
    u32 mask = (u32)args[3];

    (void)firstRun;
    if (partId == -1) {
        u8 * part = *(u8 **)(npc + 0x714);
        while (part != NULL) {
            if (on != 0) {
                *(u32 *)(part + 0x2c) |= mask;
            } else {
                *(u32 *)(part + 0x2c) &= ~mask;
            }
            part = *(u8 **)(part + 0x390);
        }
    } else {
        u8 * part = npcGetPartById(npc, partId);
        if (on != 0) {
            *(u32 *)(part + 0x2c) |= mask;
        } else {
            *(u32 *)(part + 0x2c) &= ~mask;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_animflag_onoff(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 on = evtGetValue(entry, args[1]);
    u32 mask = (u32)args[2];

    (void)firstRun;
    if (on != 0) {
        *(u32 *)(npc + 0x88) |= mask;
    } else {
        *(u32 *)(npc + 0x88) &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80103a44(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 partId = evtGetValue(entry, args[1]);
    s32 on = evtGetValue(entry, args[2]);
    u32 mask = (u32)args[3];

    (void)firstRun;
    if (partId != -1) {
        u8 * part = npcGetPartById(npc, partId);
        if (on != 0) {
            *(u32 *)(part + 0x98) |= mask;
        } else {
            *(u32 *)(part + 0x98) &= ~mask;
        }
    } else {
        u8 * part = *(u8 **)(npc + 0x714);
        while (part != NULL) {
            if (on != 0) {
                *(u32 *)(part + 0x98) |= mask;
            } else {
                *(u32 *)(part + 0x98) &= ~mask;
            }
            part = *(u8 **)(part + 0x390);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80103b40(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 on = evtGetValue(entry, args[1]);
    u32 mask = (u32)args[2];

    (void)firstRun;
    if (on != 0) {
        *(u32 *)(npc + 0x88) |= mask;
    } else {
        *(u32 *)(npc + 0x88) &= ~mask;
    }
    if (*(u8 *)(npc + 0x111) != 0) {
        u8 * part = *(u8 **)(npc + 0x714);
        while (part != NULL) {
            if (*(u8 *)(part + 0x121) & *(u8 *)(npc + 0x111)) {
                if (on != 0) {
                    *(u32 *)(part + 0x98) |= mask;
                } else {
                    *(u32 *)(part + 0x98) &= ~mask;
                }
            }
            part = *(u8 **)(part + 0x390);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80103c24(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 partId = evtGetValue(entry, args[1]);
    s32 on = evtGetValue(entry, args[2]);
    u32 mask = (u32)args[3];
    u8 * part = npcGetPartById(npc, partId);

    (void)firstRun;
    if (partId == -1) {
        part = *(u8 **)(npc + 0x714);
        while (part != NULL) {
            if (on != 0) {
                *(u32 *)(part + 0x30) |= mask;
            } else {
                *(u32 *)(part + 0x30) &= ~mask;
            }
            part = *(u8 **)(part + 0x390);
        }
    } else {
        if (on != 0) {
            *(u32 *)(part + 0x30) |= mask;
        } else {
            *(u32 *)(part + 0x30) &= ~mask;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80103d20(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    u32 mask = (u32)args[1];
    EvtVar outVar = args[2];
    s32 flagSel = evtGetValue(entry, args[3]);
    u32 flags;

    (void)firstRun;
    if (flagSel != 0) {
        flags = *(u32 *)(npc + 0xc);
    } else {
        flags = *(u32 *)(npc + 8);
    }
    if (flags & mask) {
        evtSetValue(entry, outVar, 1);
    } else {
        evtSetValue(entry, outVar, 0);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_unitwork(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 index = evtGetValue(entry, args[1]);
    EvtVar outVar = args[2];

    (void)firstRun;
    if (!(index >= 0)) {
        __assert2((lbl_80330f4c + 0x37), 0xf8f, (lbl_80330f4c + 0xfc),
                  (lbl_80330f4c + 0x105),
                  (char *)(npc + 0x24), index);
    }
    if (!(index < 16)) {
        __assert2((lbl_80330f4c + 0x37), 0xf90, (lbl_80330f4c + 0x12e),
                  (lbl_80330f4c + 0x105),
                  (char *)(npc + 0x24), index);
    }
    evtSetValue(entry, outVar, ((s32 *)(npc + 0x510))[index]);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_unitwork(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 index = evtGetValue(entry, args[1]);
    s32 val = evtGetValue(entry, args[2]);

    (void)firstRun;
    if (!(index >= 0)) {
        __assert2((lbl_80330f4c + 0x37), 0xf9e, (lbl_80330f4c + 0xfc),
                  (lbl_80330f4c + 0x105),
                  (char *)(npc + 0x24), index);
    }
    if (!(index < 16)) {
        __assert2((lbl_80330f4c + 0x37), 0xf9f, (lbl_80330f4c + 0x12e),
                  (lbl_80330f4c + 0x105),
                  (char *)(npc + 0x24), index);
    }
    ((s32 *)(npc + 0x510))[index] = val;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_partswork(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 partId = evtGetValue(entry, args[1]);
    s32 index = evtGetValue(entry, args[2]);
    EvtVar outVar = args[3];
    u8 * part;

    (void)firstRun;
    if (!(index >= 0)) {
        __assert2((lbl_80330f4c + 0x37), 0xfb3, (lbl_80330f4c + 0xfc),
                  (lbl_80330f4c + 0x141),
                  (char *)(npc + 0x24), index);
    }
    if (!(index < 16)) {
        __assert2((lbl_80330f4c + 0x37), 0xfb4, (lbl_80330f4c + 0x168),
                  (lbl_80330f4c + 0x141),
                  (char *)(npc + 0x24), index);
    }
    part = npcGetPartById(npc, partId);
    evtSetValue(entry, outVar, ((s32 *)(part + 0x2a8))[index]);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_partswork(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 partId = evtGetValue(entry, args[1]);
    s32 index = evtGetValue(entry, args[2]);
    s32 val = evtGetValue(entry, args[3]);
    u8 * part;

    (void)firstRun;
    if (!(index >= 0)) {
        __assert2((lbl_80330f4c + 0x37), 0xfc6, (lbl_80330f4c + 0xfc),
                  (lbl_80330f4c + 0x141),
                  (char *)(npc + 0x24), index);
    }
    if (!(index < 16)) {
        __assert2((lbl_80330f4c + 0x37), 0xfc7, (lbl_80330f4c + 0x168),
                  (lbl_80330f4c + 0x141),
                  (char *)(npc + 0x24), index);
    }
    part = npcGetPartById(npc, partId);
    ((s32 *)(part + 0x2a8))[index] = val;
    return EVT_RET_CONTINUE;
}

s32 func_80104174(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    EvtVar xVar = args[1];
    EvtVar yVar = args[2];
    EvtVar zVar = args[3];

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        evtSetFloat(entry, xVar, *(f32 *)(npc + 0x550));
    }
    if (yVar != NPC_NULLPTR) {
        evtSetFloat(entry, yVar, *(f32 *)(npc + 0x554));
    }
    if (zVar != NPC_NULLPTR) {
        evtSetFloat(entry, zVar, *(f32 *)(npc + 0x558));
    }
    return EVT_RET_CONTINUE;
}

s32 func_80104230(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);

    (void)firstRun;
    if (x != -270000000.0f) {
        *(f32 *)(npc + 0x550) = x;
    }
    if (y != -270000000.0f) {
        *(f32 *)(npc + 0x554) = y;
    }
    if (z != -270000000.0f) {
        *(f32 *)(npc + 0x558) = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80104304(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    EvtVar xVar = args[1];
    EvtVar yVar = args[2];
    EvtVar zVar = args[3];

    (void)firstRun;
    if (xVar != NPC_NULLPTR) {
        evtSetFloat(entry, xVar, *(f32 *)(npc + 0x55c));
    }
    if (yVar != NPC_NULLPTR) {
        evtSetFloat(entry, yVar, *(f32 *)(npc + 0x560));
    }
    if (zVar != NPC_NULLPTR) {
        evtSetFloat(entry, zVar, *(f32 *)(npc + 0x564));
    }
    return EVT_RET_CONTINUE;
}

s32 func_801043c0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);

    (void)firstRun;
    if (x != -270000000.0f) {
        *(f32 *)(npc + 0x55c) = x;
    }
    if (y != -270000000.0f) {
        *(f32 *)(npc + 0x560) = y;
    }
    if (z != -270000000.0f) {
        *(f32 *)(npc + 0x564) = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80104494(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 arg1 = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    func_801c3694((char *)(npc + 0x24), arg1);
    return EVT_RET_CONTINUE;
}

s32 func_80104508(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 arg1 = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    func_801c3720((char *)(npc + 0x24), arg1);
    return EVT_RET_CONTINUE;
}

// ============================================================
// Batch 1: [80..159]
// ============================================================

s32 func_8010457c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;

    (void)firstRun;
    func_801c37e4(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_801045ac(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;

    (void)firstRun;
    func_801c3848(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_801045dc(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    evtSetValue(entry, args[1], *(s32 *)(npc + 0x2f8));
    return EVT_RET_CONTINUE;
}

s32 func_80104638(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    evtSetValue(entry, args[1], *(s32 *)(npc + 0x2f4));
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_move_mode(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(s32 *)(npc + 0x2f8) = evtGetValue(entry, args[1]);
    return EVT_RET_CONTINUE;
}

s32 func_801046f4(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    evtSetValue(entry, args[1], *(s32 *)(npc + 0x18));
    return EVT_RET_CONTINUE;
}

s32 func_80104750(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    evtSetValue(entry, args[1], *(s32 *)(npc + 0x1c));
    return EVT_RET_CONTINUE;
}

s32 func_801047ac(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(s32 *)(npc + 0x18) = evtGetValue(entry, args[1]);
    return EVT_RET_CONTINUE;
}

s32 func_8010480c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(s32 *)(npc + 0x1c) = evtGetValue(entry, args[1]);
    return EVT_RET_CONTINUE;
}

s32 func_8010486c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(s32 *)(npc + 0x14) = evtGetValue(entry, args[1]);
    return EVT_RET_CONTINUE;
}

s32 func_801048cc(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    u32 mask = (u32)evtGetValue(entry, args[1]);

    (void)firstRun;
    {
        EvtVar out = args[2];
        if (*(u32 *)(npc + 0x10) & mask) {
            evtSetValue(entry, out, 1);
        } else {
            evtSetValue(entry, out, 0);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_8010495c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    u32 mask = (u32)evtGetValue(entry, args[1]);

    (void)firstRun;
    {
        EvtVar out = args[2];
        if (*(u32 *)(npc + 0x46c) & mask) {
            evtSetValue(entry, out, 1);
        } else {
            evtSetValue(entry, out, 0);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_801049ec(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(f32 *)(npc + 0x3b8) = 0.0f;
    *(f32 *)(npc + 0x3bc) = 0.0f;
    return EVT_RET_CONTINUE;
}

s32 func_80104a3c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(s32 *)(npc + 0x41c) = 0;
    *(s32 *)(npc + 0x418) = 0;
    *(f32 *)(npc + 0x420) = 0.0f;
    return EVT_RET_CONTINUE;
}

s32 func_80104a94(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    evtSetValue(entry, args[1], *(s32 *)(npc + 0x4f4));
    return EVT_RET_CONTINUE;
}

s32 func_80104af0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    evtSetValue(entry, args[1], *(s32 *)(npc + 0x4fc));
    return EVT_RET_CONTINUE;
}

s32 func_80104b4c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    evtSetValue(entry, args[1], *(s32 *)(npc + 0x4f8));
    return EVT_RET_CONTINUE;
}

s32 func_80104ba8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    func_801c35fc(npc, evtGetValue(entry, args[1]));
    return EVT_RET_CONTINUE;
}

s32 func_80104c10(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    s32 arg1 = evtGetValue(entry, args[1]);
    EvtVar outVar = args[2];

    (void)firstRun;
    evtSetValue(entry, outVar, func_801c360c(npc, arg1));
    return EVT_RET_CONTINUE;
}

s32 func_80105548(void)
{
    return 0;
}

s32 evt_npc_wait_flip_finished(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    return npcCheckFlipFinished(npc) ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 evt_npc_finish_flip_instant(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    npcFinishFlipInstant(npc);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flip_to(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(s32 *)(npc + 0x2ec) = evtGetValue(entry, args[1]);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flip(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(s32 *)(npc + 0x2ec) = 1;
    } else {
        *(s32 *)(npc + 0x2ec) = 0;
    }
    return EVT_RET_CONTINUE;
}

s32 func_801057cc(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    evtSetValue(entry, args[1], *(s32 *)(npc + 0x568));
    return EVT_RET_CONTINUE;
}

s32 func_80105828(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    evtGetValue(entry, args[1]);
    func_801c38b4(npc);
    if (!(*(u32 *)(npc + 0xc) & 0x80000000u)) {
        void * eff = func_8009738c(0, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8), 1.0f);
        func_800974f0(eff, entry->id, name);
    }
    return EVT_RET_CONTINUE;
}

s32 func_801058c8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    evtSetFloat(entry, args[1], *(f32 *)(npc + 0x3b4));
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_axis_movement_unit(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    s32 unit;

    (void)firstRun;
    if (strcmp(name, lbl_80330f4c + 3) == 0) {
        if (compAngle(func_80126e6c(), 0.0f) < 90.0f) {
            unit = -1;
        } else {
            unit = 1;
        }
    } else {
        u8 * npc = evtNpcNameToPtr(entry, name);
        unit = *(s32 *)(npc + 0x508);
    }
    evtSetValue(entry, outVar, unit);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_axis_movement_unit(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(s32 *)(npc + 0x508) = evtGetValue(entry, args[1]);
    return EVT_RET_CONTINUE;
}

s32 func_80105a30(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    EvtVar outVar = args[2];
    s32 unit;

    (void)firstRun;
    if (strcmp(name, lbl_80330f4c + 3) == 0) {
        if (compAngle(func_80126e6c(), 0.0f) < 90.0f) {
            unit = -1;
        } else {
            unit = 1;
        }
    } else {
        u8 * part = npcGetPartById(evtNpcNameToPtr(entry, name), partId);
        unit = *(s32 *)(part + 0x48);
    }
    evtSetValue(entry, outVar, unit);
    return EVT_RET_CONTINUE;
}

s32 func_80105b00(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 val = evtGetValue(entry, args[2]);
    u8 * part = npcGetPartById(npc, partId);

    (void)firstRun;
    *(s32 *)(part + 0x48) = val;
    return EVT_RET_CONTINUE;
}

s32 func_80105b94(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    func_801ca2d8(npc);
    return EVT_RET_CONTINUE;
}

s32 func_8010611c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    f32 x1 = evtGetFloat(entry, args[0]);
    f32 y1 = evtGetFloat(entry, args[1]);
    f32 x2 = evtGetFloat(entry, args[2]);
    f32 y2 = evtGetFloat(entry, args[3]);
    EvtVar outVar = args[4];

    (void)firstRun;
    evtSetFloat(entry, outVar, distABf(x1, y1, x2, y2));
    return EVT_RET_CONTINUE;
}

s32 func_801061c8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);

    evtGetValue(entry, args[1]);
    if (firstRun) {
        u8 * npc = evtNpcNameToPtr(entry, name);
        s32 mode = *(s32 *)(npc + 0x2f8);
        if (mode != 6 && mode != 7) {
            *(s32 *)(npc + 0x2f8) = 6;
        }
        *(u32 *)(npc + 0x398) |= 0x80000000u;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_80106260(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(u32 *)(npc + 0x398) |= 0x20000u;
    return EVT_RET_BLOCK_WEAK;
}

s32 func_801062b0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(u32 *)(npc + 0x398) |= 0x10000u;
    return EVT_RET_BLOCK_WEAK;
}

s32 func_80106f78(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    if (firstRun) {
        return EVT_RET_BLOCK_WEAK;
    }
    if (*(s32 *)(npc + 0x4d4) != 0 && *(f32 *)(npc + 0x4e4) > 0.0f) {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80106ffc(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    func_801c8b7c(npc);
    return EVT_RET_CONTINUE;
}

s32 func_80107044(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    evtSetFloat(entry, outVar, func_801c99b0(npc));
    return EVT_RET_CONTINUE;
}

s32 func_801070a4(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 arg1 = evtGetValue(entry, args[1]);
    EvtVar outVar = args[2];
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    evtSetFloat(entry, outVar, func_801c9a24(npc, arg1));
    return EVT_RET_CONTINUE;
}

s32 func_8010712c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    evtSetValue(entry, outVar, *(s32 *)(npc + 0x57c));
    return EVT_RET_CONTINUE;
}

s32 func_80107190(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    evtSetValue(entry, outVar, *(s32 *)(npc + 0x580));
    return EVT_RET_CONTINUE;
}

s32 func_801071f4(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 id = *(s32 *)(npc + 0x584);
    s32 valid = 0;

    (void)firstRun;
    if (id != 0) {
        u8 * other = npcIdToPtr(id);
        if (other != NULL && !(*(u32 *)(other + 0x10) & 0x02000000u)) {
            valid = 1;
        }
    }
    if (valid != 0) {
        evtSetValue(entry, outVar, 1);
    } else {
        evtSetValue(entry, outVar, 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_801072a4(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    return *(s32 *)(npc + 0x40c) ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 func_801072f8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];

    (void)firstRun;
    if (strcmp(name, lbl_80330f4c + 3) == 0) {
        u8 * mario = marioGetPtr();
        if (*(s32 *)(mario + 0x1c4) != 0) {
            evtSetValue(entry, outVar, 1);
        } else {
            evtSetValue(entry, outVar, 0);
        }
    } else {
        u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);
        if (npc == NULL) {
            evtSetValue(entry, outVar, 0);
            return EVT_RET_CONTINUE;
        }
        if (*(s32 *)(npc + 0x40c) != 0) {
            evtSetValue(entry, outVar, 1);
        } else {
            evtSetValue(entry, outVar, 0);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_coin_drop_count(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, *args++);
    EvtVar outVar = *args++;
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 count;
    u8 * tmpl;

    (void)firstRun;
    marioGetPtr();
    tmpl = lbl_8043bf30 + *(s32 *)(npc + 0x4a0) * 0x68;
    count = 0;
    if (irand(99) < *(u16 *)(tmpl + 0x46)) {
        s32 extra;
        count = *(u16 *)(tmpl + 0x48);
        extra = *(u16 *)(tmpl + 0x4c);
        while (extra > 0) {
            if (irand(100) < *(u16 *)(tmpl + 0x4a)) {
                count++;
            }
            extra--;
        }
    }
    evtSetValue(entry, outVar, count);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_drop_item_type(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    evtSetValue(entry, outVar, 0);
    if (npc != NULL && *(s32 *)(npc + 0x1c) != 8) {
        evtSetValue(entry, outVar, *(s32 *)(npc + 0x574));
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_id_to_name(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 id = evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc = npcIdToPtr(id);

    (void)firstRun;
    if (npc != NULL) {
        evtSetValue(entry, outVar, (s32)(npc + 0x24));
    } else {
        evtSetValue(entry, outVar, 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_801075b8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * owner = (u8 *)entry->ownerNPC;

    (void)firstRun;
    {
        EvtVar out = args[0];
        if (owner != NULL) {
            evtSetValue(entry, out, *(s32 *)owner);
        } else {
            evtSetValue(entry, out, 0);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80107600(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * owner = (u8 *)entry->ownerNPC;

    (void)firstRun;
    {
        EvtVar out = args[0];
        if (owner != NULL) {
            evtSetValue(entry, out, (s32)(owner + 0x24));
        } else {
            evtSetValue(entry, out, 0);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80107648(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 timerId = evtGetValue(entry, args[1]);
    s32 ms = evtGetValue(entry, args[2]);
    u8 * npc;

    (void)firstRun;
    if (!((timerId >= 0 && timerId < 4) ? 1 : 0)) {
        __assert2(lbl_80330f4c + 0x37, 0x19b4, lbl_80330f4c + 0x1b3, lbl_80330f4c + 0x1de);
    }
    npc = evtNpcNameToPtr(entry, name);
    ((f32 *)(npc + 0x44c))[timerId] = (f32)ms / 1000.0f;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_timer_start(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 timerId = evtGetValue(entry, args[1]);
    EvtVar outVar = args[2];
    u8 * npc;

    (void)firstRun;
    if (!((timerId >= 0 && timerId < 4) ? 1 : 0)) {
        __assert2(lbl_80330f4c + 0x37, 0x19c4, lbl_80330f4c + 0x1b3, lbl_80330f4c + 0x1de);
    }
    npc = evtNpcNameToPtr(entry, name);
    evtSetValue(entry, outVar, (s32)(1000.0f * ((f32 *)(npc + 0x44c))[timerId]));
    return EVT_RET_CONTINUE;
}

s32 func_8010781c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 timerId = evtGetValue(entry, args[1]);
    s32 ms = evtGetValue(entry, args[2]);
    u8 * npc;

    (void)firstRun;
    if (!((timerId >= 0 && timerId < 4) ? 1 : 0)) {
        __assert2(lbl_80330f4c + 0x37, 0x19d7, lbl_80330f4c + 0x1b3, lbl_80330f4c + 0x1de);
    }
    npc = evtNpcNameToPtr(entry, name);
    ((f32 *)(npc + 0x45c))[timerId] = (f32)ms / 1000.0f;
    return EVT_RET_CONTINUE;
}

s32 func_80107910(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 timerId = evtGetValue(entry, args[1]);
    EvtVar outVar = args[2];
    u8 * npc;

    (void)firstRun;
    if (!((timerId >= 0 && timerId < 4) ? 1 : 0)) {
        __assert2(lbl_80330f4c + 0x37, 0x19e7, lbl_80330f4c + 0x1b3, lbl_80330f4c + 0x1de);
    }
    npc = evtNpcNameToPtr(entry, name);
    evtSetValue(entry, outVar, (s32)(1000.0f * ((f32 *)(npc + 0x45c))[timerId]));
    return EVT_RET_CONTINUE;
}

s32 func_801079f0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 val = evtGetFloat(entry, args[1]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    *(f32 *)(npc + 0x5a0) = val;
    return EVT_RET_CONTINUE;
}

s32 func_80107a5c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    *(s32 *)(npc + 0x5a4) = val;
    return EVT_RET_CONTINUE;
}

s32 func_80107ac8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 val = evtGetFloat(entry, args[1]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    *(f32 *)(npc + 0x5a8) = val;
    return EVT_RET_CONTINUE;
}

s32 func_80107b34(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(s32 *)(npc + 0x59c) = 1;
    return EVT_RET_CONTINUE;
}

s32 func_80107b80(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    *(s32 *)(npc + 0x59c) = 0;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_camid(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 camId = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    *(s32 *)(npc + 0x298) = camId;
    return EVT_RET_CONTINUE;
}

s32 func_80107c38(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtScriptCode * script = (EvtScriptCode *)evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    evtDeleteID(*(s32 *)(npc + 0x394));
    *(s32 *)(npc + 0x394) = 0;
    *(u32 *)(npc + 0x398) &= ~1u;
    if (script != NULL) {
        EvtEntry * child = evtEntry(script, 0, 0);
        child->ownerNPC = (struct _NPCEntry *)npc;
        *(s32 *)(npc + 0x394) = child->id;
        *(s32 *)(npc + 0x38c) = 3;
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(s32 *)(npc + 0x41c) = 0;
        *(s32 *)(npc + 0x418) = 0;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_freeze_all(EvtEntry * entry, bool firstRun)
{
    (void)entry;
    (void)firstRun;
    npcFreezeAll();
    return EVT_RET_CONTINUE;
}

s32 evt_npc_unfreeze_all(EvtEntry * entry, bool firstRun)
{
    (void)entry;
    (void)firstRun;
    func_801d2384();
    return EVT_RET_CONTINUE;
}

s32 func_80107d44(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * str = (const char *)evtGetValue(entry, args[0]);

    (void)firstRun;
    if (str != NULL && strstr(str, (const char *)(gp + 0x44)) == NULL) {
        npcFreezeAll();
    }
    return EVT_RET_CONTINUE;
}

s32 func_80107d90(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * str = (const char *)evtGetValue(entry, args[0]);

    (void)firstRun;
    if (str != NULL && strstr(str, (const char *)(gp + 0x44)) == NULL) {
        func_801d2384();
    }
    return EVT_RET_CONTINUE;
}

s32 func_80107ddc(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    evtSetValue(entry, outVar, *(s32 *)(npc + 0x584));
    return EVT_RET_CONTINUE;
}

// ============================================================
// Batch 2: [160..246]
// ============================================================

s32 func_80107e40(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc != NULL) {
        evtSetValue(entry, outVar, (s32)(npc + 0x24));
    } else {
        evtSetValue(entry, outVar, 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80107ec0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 tribeId = evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    s32 count = 0;
    u8 * wp = npcGetWorkPtr();
    s32 i;
    u8 * npc;

    (void)firstRun;
    evtSetValue(entry, outVar, 0);
    npc = *(u8 **)(wp + 8);
    for (i = 0; i < *(s32 *)(wp + 4); i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1) && *(s32 *)(npc + 0x2f8) != 7 && *(s32 *)(npc + 0x2f8) != 6 &&
            *(s32 *)(npc + 0x49c) == tribeId) {
            count++;
        }
    }
    evtSetValue(entry, outVar, count);
    return EVT_RET_CONTINUE;
}

s32 func_80107f78(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 bit = evtGetValue(entry, args[1]);
    s32 on = evtGetValue(entry, args[2]);
    u8 * npc;

    (void)firstRun;
    if (bit == 0) {
        return EVT_RET_CONTINUE;
    }
    npc = evtNpcNameToPtr_NoAssert(entry, name);
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    if (on != 0) {
        *(u8 *)(npc + 0x111) |= (1 << (bit - 1));
    } else {
        *(u8 *)(npc + 0x111) &= ~(1 << (bit - 1));
    }
    return EVT_RET_CONTINUE;
}

s32 func_80108194(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 on = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    {
        s32 * anim = (s32 *)(npc + 0x44);
        if (on != 0) {
            func_801ca238(npc, anim);
        } else {
            func_801ca1a4(npc, anim);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80108224(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    s32 on = evtGetValue(entry, args[2]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);
    u8 * part;

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    part = npcGetPartById(npc, partId);
    if (part == NULL) {
        return EVT_RET_CONTINUE;
    }
    {
        s32 * anim = (s32 *)(part + 0x54);
        if (on != 0) {
            func_801ca238(npc, anim);
        } else {
            func_801ca1a4(npc, anim);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_801082f0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar var = args[1];
    s32 cur = evtGetValue(entry, var);
    s32 delta = evtGetValue(entry, args[2]);
    s32 dir;

    (void)firstRun;
    if (strcmp(name, lbl_80330f4c + 3) == 0) {
        if (compAngle(func_80126e6c(), 0.0f) < 90.0f) {
            dir = -1;
        } else {
            dir = 1;
        }
    } else {
        u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);
        if (npc == NULL) {
            return EVT_RET_CONTINUE;
        }
        dir = *(s32 *)(npc + 0x508);
    }
    if (dir >= 0) {
        cur += delta;
    } else {
        cur -= delta;
    }
    evtSetValue(entry, var, cur);
    return EVT_RET_CONTINUE;
}

s32 func_801083d8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 arg1;
    s32 arg2;

    (void)firstRun;
    evtGetValue(entry, args[0]);
    arg1 = args[1];
    arg2 = evtGetValue(entry, args[2]);
    marioTakeDamage(NULL, arg1, arg2);
    return EVT_RET_CONTINUE;
}

s32 func_80108440(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 arg1;
    s32 arg2;
    f32 x, y, z;

    (void)firstRun;
    evtGetValue(entry, args[0]);
    arg1 = args[1];
    arg2 = evtGetValue(entry, args[2]);
    x = evtGetFloat(entry, args[3]);
    y = evtGetFloat(entry, args[4]);
    z = evtGetFloat(entry, args[5]);
    {
        Vec3 pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        marioTakeDamage(&pos, arg1, arg2);
    }
    return EVT_RET_CONTINUE;
}

s32 func_801084fc(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 arg1;
    s32 arg2;
    f32 x, y, z;

    (void)firstRun;
    evtGetValue(entry, args[0]);
    arg1 = args[1];
    arg2 = evtGetValue(entry, args[2]);
    x = evtGetFloat(entry, args[3]);
    y = evtGetFloat(entry, args[4]);
    z = evtGetFloat(entry, args[5]);
    if (func_80158930() != 0 || func_80149680() != 0) {
        return EVT_RET_CONTINUE;
    }
    {
        Vec3 pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        marioTakeDamage(&pos, arg1, arg2);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_active_count(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    EvtVar outVar = args[0];

    (void)firstRun;
    evtSetValue(entry, outVar, func_801c213c());
    return EVT_RET_CONTINUE;
}

s32 func_8010874c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 on = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc != NULL) {
        if (on != 0) {
            func_801ca310((s32 *)(npc + 0x44));
        } else {
            func_801ca3b8((s32 *)(npc + 0x44));
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80108930(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 arg1 = evtGetValue(entry, args[1]);
    s32 arg2 = evtGetValue(entry, args[2]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    func_801cab20(npc + 0x5ac, arg1, arg2);
    return EVT_RET_CONTINUE;
}

s32 func_801089d0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    func_801caab4(npc, npc + 0x5ac);
    return EVT_RET_CONTINUE;
}

s32 func_80108a2c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    u32 mask = (u32)args[1];
    s32 on = evtGetValue(entry, args[2]);

    (void)firstRun;
    if (on != 0) {
        *(u32 *)(npc + 0x598) |= mask;
    } else {
        *(u32 *)(npc + 0x598) &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80108ac0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    EvtVar outVar = args[1];
    u8 * mario = marioGetPtr();
    u8 * grabPart;

    (void)firstRun;
    evtSetValue(entry, outVar, 0);
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    if (mario == NULL) {
        return EVT_RET_CONTINUE;
    }
    grabPart = *(u8 **)(mario + 0x3b0);
    if (grabPart == NULL) {
        return EVT_RET_CONTINUE;
    }
    if (*(u8 **)(grabPart + 0x388) == npc) {
        evtSetValue(entry, outVar, 1);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80108b8c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    func_801cbf84(npc);
    return EVT_RET_CONTINUE;
}

s32 func_80108bd4(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 arg1 = args[1];
    u8 * npc;
    u8 * wp;
    s32 i;

    (void)firstRun;
    if (strcmp(name, lbl_80330f4c + 0x1f7) != 0) {
        npc = evtNpcNameToPtr(entry, name);
        if (npc != NULL) {
            func_801cc0a0(npc, arg1);
        }
    } else {
        wp = npcGetWorkPtr();
        npc = *(u8 **)(wp + 8);
        for (i = 0; i < *(s32 *)(wp + 4); i++, npc += 0x748) {
            u32 f8 = *(u32 *)(npc + 8);
            if ((f8 & 1) && !(f8 & 0x40000000u) && *(s32 *)(npc + 0x2f8) != 7 && *(s32 *)(npc + 0x2f8) != 6) {
                func_801cc0a0(npc, arg1);
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80108cc0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * wp;
    s32 i;

    (void)firstRun;
    if (strcmp(name, lbl_80330f4c + 0x1f7) != 0) {
        npc = evtNpcNameToPtr(entry, name);
        if (npc != NULL) {
            func_801cc0cc(npc);
        }
    } else {
        wp = npcGetWorkPtr();
        npc = *(u8 **)(wp + 8);
        for (i = 0; i < *(s32 *)(wp + 4); i++, npc += 0x748) {
            u32 f8 = *(u32 *)(npc + 8);
            if ((f8 & 1) && !(f8 & 0x40000000u) && *(s32 *)(npc + 0x2f8) != 7 && *(s32 *)(npc + 0x2f8) != 6) {
                func_801cc0cc(npc);
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80108ebc(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 a1 = evtGetValue(entry, args[1]);
    s32 a2 = evtGetValue(entry, args[2]);
    s32 a3 = evtGetValue(entry, args[3]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x66c) = a1;
    *(s32 *)(npc + 0x670) = a2;
    *(s32 *)(npc + 0x350) = a3;
    return EVT_RET_CONTINUE;
}

s32 func_80108f50(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 a1 = evtGetValue(entry, args[1]);
    s32 a2 = evtGetValue(entry, args[2]);
    s32 a3 = evtGetValue(entry, args[3]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x684) = a1;
    *(s32 *)(npc + 0x688) = a2;
    *(s32 *)(npc + 0x354) = a3;
    return EVT_RET_CONTINUE;
}

s32 func_80108fe4(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 a1 = evtGetValue(entry, args[1]);
    s32 a2 = evtGetValue(entry, args[2]);
    s32 a3 = evtGetValue(entry, args[3]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x69c) = a1;
    *(s32 *)(npc + 0x6a0) = a2;
    *(s32 *)(npc + 0x358) = a3;
    return EVT_RET_CONTINUE;
}

s32 func_80109078(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 val = evtGetFloat(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(f32 *)(npc + 0x5f4) = val;
    return EVT_RET_CONTINUE;
}

s32 func_801090f4(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    EvtVar xVar = args[1];
    EvtVar yVar = args[2];
    EvtVar zVar = args[3];
    Vec3 a, b;

    (void)firstRun;
    func_801c4afc(npc, &a, &b);
    if (xVar != NPC_NULLPTR) {
        evtSetFloat(entry, xVar, __fabsf(a.x - b.x));
    }
    if (yVar != NPC_NULLPTR) {
        evtSetFloat(entry, yVar, __fabsf(a.y - b.y));
    }
    if (zVar != NPC_NULLPTR) {
        evtSetFloat(entry, zVar, __fabsf(a.z - b.z));
    }
    return EVT_RET_CONTINUE;
}

s32 func_801091e0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    s32 val = evtGetValue(entry, args[1]);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6a4) = val;
    return EVT_RET_CONTINUE;
}

s32 func_80109250(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    s32 val = evtGetValue(entry, args[1]);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6a8) = val;
    return EVT_RET_CONTINUE;
}

s32 func_801092c0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 (*cb)(u8 *);

    (void)firstRun;
    evtSetValue(entry, outVar, 1);
    cb = *(s32 (**)(u8 *))(npc + 0x6a8);
    if (cb != NULL) {
        if (cb(npc) != 0) {
            evtSetValue(entry, outVar, 1);
        } else {
            evtSetValue(entry, outVar, 0);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80109370(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    f32 val = evtGetFloat(entry, args[1]);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(f32 *)(npc + 0x4bc) = val;
    return EVT_RET_CONTINUE;
}

s32 func_801093e0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    return func_801c9874(npc) ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 func_80109434(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    s32 partId = evtGetValue(entry, args[1]);
    u8 * part = npcGetPartById(npc, partId);

    (void)firstRun;
    return func_801c98f0(npc, part) ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 func_801094b4(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    f32 ms = (f32)evtGetValue(entry, args[1]);

    (void)firstRun;
    if (npc != NULL) {
        func_801cd82c(npc, 0.001f * ms);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80109548(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    s32 val = evtGetValue(entry, args[1]);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6bc) = val;
    return EVT_RET_CONTINUE;
}

s32 func_801095b8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    s32 val = evtGetValue(entry, args[1]);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6ac) = val;
    return EVT_RET_CONTINUE;
}

s32 func_80109628(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    s32 val = evtGetValue(entry, args[1]);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6dc) = val;
    return EVT_RET_CONTINUE;
}

void func_801097b0(s32 * poseIdPtr, s32 type, s32 on, u32 flag)
{
    s32 poseId = *poseIdPtr;
    if (poseId == -1) {
        return;
    }
    switch (type) {
        case 0:
            if (on != 0) {
                animPoseSetFlagF0On(poseId, flag);
            } else {
                animPoseSetFlagF0Off(poseId, flag);
            }
            break;
        case 1:
            if (on != 0) {
                animPoseSetFlagF4On(poseId, flag);
            } else {
                animPoseSetFlagF4Off(poseId, flag);
            }
            break;
        case 2:
            if (on != 0) {
                animPoseSetMaterialLightFlagOn(poseId, flag);
            } else {
                animPoseSetMaterialLightFlagOff(poseId, flag);
            }
            break;
    }
}

s32 func_8010982c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 on = evtGetValue(entry, args[0]);
    s32 type = evtGetValue(entry, args[1]);
    const char * name = (const char *)evtGetValue(entry, args[2]);
    s32 partId = evtGetValue(entry, args[3]);
    u32 flag = (u32)args[4];
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    if (npc != NULL) {
        if (partId == -1) {
            u8 * part = *(u8 **)(npc + 0x714);
            while (part != NULL) {
                func_801097b0((s32 *)(part + 0x54), type, on, flag);
                part = *(u8 **)(part + 0x390);
            }
        } else {
            u8 * part = npcGetPartById(npc, partId);
            func_801097b0((s32 *)(part + 0x54), type, on, flag);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_disp_callback(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    void * cb = (void *)evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    animPoseSetDispCallback(*(s32 *)(npc + 0x44), cb, npc);
    return EVT_RET_CONTINUE;
}

s32 func_80109e18(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6c0) = val;
    return EVT_RET_CONTINUE;
}

s32 func_80109e94(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 rate = evtGetFloat(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    animPoseSetLocalTimeRate(*(s32 *)(npc + 0x44), rate);
    return EVT_RET_CONTINUE;
}

s32 func_80109f18(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 partId = evtGetValue(entry, args[1]);
    f32 rate = evtGetFloat(entry, args[2]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    if (partId == -1) {
        u8 * part = *(u8 **)(npc + 0x714);
        while (part != NULL) {
            if (part != NULL && *(s32 *)(part + 0x54) != -1) {
                animPoseSetLocalTimeRate(*(s32 *)(part + 0x54), rate);
            }
            part = *(u8 **)(part + 0x390);
        }
    } else {
        u8 * part = npcGetPartById(npc, partId);
        if (part != NULL && *(s32 *)(part + 0x54) != -1) {
            animPoseSetLocalTimeRate(*(s32 *)(part + 0x54), rate);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_8010a008(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    func_801d1058(npc);
    return EVT_RET_CONTINUE;
}

s32 func_8010a060(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    evtSetValue(entry, outVar, (s32)(1000.0f * *(f32 *)(npc + 0x624)));
    return EVT_RET_CONTINUE;
}

s32 func_8010a0e8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(u32 *)(npc + 0x46c) |= 0x20u;
    return EVT_RET_CONTINUE;
}

s32 func_8010a148(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6e0) = val;
    return EVT_RET_CONTINUE;
}

s32 func_8010a1c4(EvtEntry * entry, bool firstRun)
{
    (void)entry;
    (void)firstRun;
    npcFlag2On();
    return EVT_RET_CONTINUE;
}

s32 func_8010a1e8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    const char * sfx = (const char *)evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    if (pouchCheckPixlSelected(0xe5) != 0) {
        spsndSFXOn_3D((lbl_80330f4c + 0x1fb), (Vec3 *)(npc + 0x2a0));
    } else {
        spsndSFXOn_3D(sfx, (Vec3 *)(npc + 0x2a0));
    }
    return EVT_RET_CONTINUE;
}

s32 func_8010a298(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    evtSetValue(entry, args[1], func_801b24c0(npc));
    return EVT_RET_CONTINUE;
}

s32 evt_npc_try_catch_card(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, *args++));
    s32 arg1 = *args++;
    EvtVar outVar = *args++;

    (void)firstRun;
    if (npcTryCatchCard(npc, arg1) != 0) {
        evtSetValue(entry, outVar, 1);
    } else {
        evtSetValue(entry, outVar, 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_8010a37c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    void * cb = (void *)evtGetValue(entry, args[1]);
    void * param = (void *)evtGetValue(entry, args[2]);
    u8 * npc = evtNpcNameToPtr(entry, name);

    (void)firstRun;
    if (param == NULL) {
        param = entry;
    }
    animPoseSetDispCallBack2(*(s32 *)(npc + 0x44), cb, param);
    return EVT_RET_CONTINUE;
}

s32 func_8010a418(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    s32 ms = evtGetValue(entry, args[1]);

    if (npc == NULL) {
        return 1;
    }
    if (firstRun) {
        *(f32 *)&entry->tempS[0] = 0.001f * (f32)ms;
    }
    *(f32 *)&entry->tempS[0] -= *(f32 *)(npc + 0x444);
    if (*(f32 *)&entry->tempS[0] <= 0.0f) {
        return 1;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_8010a4ec(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    s32 ms = evtGetValue(entry, args[1]);

    if (npc == NULL) {
        return 1;
    }
    if (firstRun) {
        *(f32 *)&entry->tempS[0] = 0.001f * (f32)ms;
    }
    if (!(*(u32 *)(npc + 8) & 0x40000000u) && !(*(u32 *)(npc + 0xc) & 0x20u) &&
        !(*(u32 *)(npc + 0x46c) & 0x20000u) && spmarioGetSystemLevel() == 0) {
        *(f32 *)&entry->tempS[0] -= *(f32 *)(npc + 0x444);
    }
    return (*(f32 *)&entry->tempS[0] <= 0.0f);
}

s32 func_8010a788(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 on = evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[1]));

    (void)firstRun;
    if (on != 0) {
        *(u32 *)(npc + 0xc) |= 0x200u;
    } else {
        *(u32 *)(npc + 0xc) &= ~0x200u;
    }
    return EVT_RET_CONTINUE;
}

s32 func_8010aadc(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6b0) = val;
    return EVT_RET_CONTINUE;
}

s32 func_8010ab58(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6b4) = val;
    return EVT_RET_CONTINUE;
}

s32 func_8010abd4(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6b8) = val;
    return EVT_RET_CONTINUE;
}

s32 func_8010bc44(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc = evtNpcNameToPtr(entry, name);
    s32 a = 1;
    s32 b = 0;

    (void)firstRun;
    evtSetValue(entry, outVar, 0);
    if (npc != NULL && func_801d2208(npc, &a, &b) != 0) {
        evtSetValue(entry, outVar, 1);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_agb_async(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];

    (void)firstRun;
    if (animGroupBaseAsync(name, 0, 0) == 0) {
        evtSetValue(entry, outVar, 0);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(entry, outVar, 1);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_tribe_agb_async(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    s32 templateId = evtGetValue(entry, args[0]);
    u8 * tribe = npcGetTribe(*(s32 *)(npcEnemyTemplates + templateId * 0x68 + 0x14));
    s32 i;

    (void)firstRun;
    if (*(const char **)tribe != NULL) {
        if (animGroupBaseAsync(*(const char **)tribe, 0, 0) == 0) {
            return EVT_RET_BLOCK_WEAK;
        }
    }
    for (i = 0; i < *(u8 *)(tribe + 0x19); i++) {
        const char * animName = *(const char **)(*(u8 **)(tribe + 0x1c) + i * 0x48 + 0x34);
        if (animName != NULL) {
            if (animGroupBaseAsync(animName, 0, 0) == 0) {
                return EVT_RET_BLOCK_WEAK;
            }
        }
    }
    return 1;
}

s32 func_8010bf5c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;

    (void)firstRun;
    evtSetValue(entry, args[0], func_801d2304());
    return EVT_RET_CONTINUE;
}

s32 func_8010bfa8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));
    s32 val = evtGetValue(entry, args[1]);

    (void)firstRun;
    if (npc != NULL) {
        if (val != 0) {
            *(s32 *)(npc + 0x6e4) = 1;
        } else {
            *(s32 *)(npc + 0x6e4) = 0;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_handle_hit_xp(EvtEntry * entry, bool firstRun)
{
    s32 xp = npcGetKillXp((u8 *)entry->ownerNPC);
    s32 gained = npcHandleHitXp(marioGetPtr(), (u8 *)entry->ownerNPC, xp, 0);

    (void)firstRun;
    if (gained != 0) {
        pouchAddXp(gained);
    }
    return EVT_RET_CONTINUE;
}

s32 func_8010c088(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    if (npc != NULL && *(f32 *)(npc + 0x624) > 0.0f) {
        *(f32 *)(npc + 0x624) = 0.0f;
        *(s32 *)(npc + 0x620) = 0;
        if (*(void **)(npc + 0x628) != NULL) {
            effSoftDelete(*(void **)(npc + 0x628));
            *(void **)(npc + 0x628) = NULL;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_8010c110(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    u8 * npc = evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[0]));

    (void)firstRun;
    evtSetValue(entry, args[1], *(s32 *)(npc + 0x620));
    return EVT_RET_CONTINUE;
}

s32 func_8010c16c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    f32 val = evtGetFloat(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(f32 *)(npc + 0x650) = val;
    return EVT_RET_CONTINUE;
}

s32 func_8010c1e8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6cc) = val;
    return EVT_RET_CONTINUE;
}

s32 func_8010c264(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6c4) = val;
    return EVT_RET_CONTINUE;
}

s32 func_8010c2e0(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 val = evtGetValue(entry, args[1]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    *(s32 *)(npc + 0x6c8) = val;
    return EVT_RET_CONTINUE;
}

s32 func_8010c35c(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar outVar = args[1];
    u8 * npc;

    (void)firstRun;
    evtSetValue(entry, outVar, 0);
    npc = evtNpcNameToPtr_NoAssert(entry, name);
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    evtSetValue(entry, outVar, *(s32 *)(npc + 0x334));
    return EVT_RET_CONTINUE;
}

s32 func_8010c3e8(EvtEntry * entry, bool firstRun)
{
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * npc = evtNpcNameToPtr_NoAssert(entry, name);

    (void)firstRun;
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    func_801d2554(npc);
    return EVT_RET_CONTINUE;
}

s32 func_8010c440(EvtEntry * entry, bool firstRun)
{
    u8 * mario = marioGetPtr();

    (void)entry;
    (void)firstRun;
    if (spmarioGetSystemLevel() != 0) {
        return EVT_RET_BLOCK_WEAK;
    }
    switch ((s32)*(u16 *)(mario + 0x2c)) {
        case 0x47:
        case 0x48:
        case 0x49:
            return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}


/* === Added clean functions batch === */
extern const char* lbl_8041bd00[];
extern const char* lbl_8041bd20[];
extern const char* lbl_8041bda8[];
extern const char* lbl_8041bdc8[];
extern const char* lbl_8041bdd8[];

extern s32 animPoseGetGroupIdx(s32 id, const char* name);
extern void modifyPartProperty(u8* part, s32 prop, s32 ival, f32 fval);
extern u8* npcGetPartById(u8* npc, s32 id);
extern u8* camGetPtr(s32 id);
extern void sincosf(f32 angle, f32* s, f32* c);

s32 evt_npc_modify_part(EvtEntry* entry, bool isFirstCall);
s32 marioLuigiNpcDispCb(u8* npc, s32 groupIdx);
s32 func_80109980(u8* npc, s32 groupIdx);
s32 func_80109c20(u8* npc, s32 groupIdx);
s32 func_80109ca0(u8* npc, s32 groupIdx);
s32 func_80109d20(u8* npc, s32 groupIdx);
s32 func_8010a808(EvtEntry* entry, bool isFirstCall);

s32 evt_npc_modify_part(EvtEntry* entry, bool isFirstCall) {
    EvtScriptCode* args = entry->pCurData;
    u8* npc = evtNpcNameToPtr(entry, (const char*)evtGetValue(entry, args[0]));
    s32 partId = evtGetValue(entry, args[1]);
    s32 prop = evtGetValue(entry, args[2]);
    s32 ival = evtGetValue(entry, args[3]);
    f32 fval = evtGetFloat(entry, args[3]);
    (void)isFirstCall;
    if (partId == -1) {
        u8* part = *(u8**)(npc + 0x714);
        while (part != 0) {
            modifyPartProperty(part, prop, ival, fval);
            part = *(u8**)(part + 0x390);
        }
    } else {
        modifyPartProperty(npcGetPartById(npc, partId), prop, ival, fval);
    }
    return 2;
}

s32 marioLuigiNpcDispCb(u8* npc, s32 groupIdx) {
    u32 i;
    for (i = 0; i < 7; i++) {
        if (groupIdx == animPoseGetGroupIdx(*(s32*)(npc + 0x44), lbl_8041bd00[i])) {
            return 1;
        }
    }
    return 0;
}

s32 func_80109980(u8* npc, s32 groupIdx) {
    u32 i;
    for (i = 0; i < 4U; i++) {
        if (groupIdx == animPoseGetGroupIdx(*(s32*)(npc + 0x44), lbl_8041bd20[i])) {
            return 1;
        }
    }
    return 0;
}

s32 func_80109c20(u8* npc, s32 groupIdx) {
    u32 i;
    for (i = 0; i < 7; i++) {
        if (groupIdx == animPoseGetGroupIdx(*(s32*)(npc + 0x44), lbl_8041bda8[i])) {
            return 1;
        }
    }
    return 0;
}

s32 func_80109ca0(u8* npc, s32 groupIdx) {
    u32 i;
    for (i = 0; i < 4U; i++) {
        if (groupIdx == animPoseGetGroupIdx(*(s32*)(npc + 0x44), lbl_8041bdc8[i])) {
            return 1;
        }
    }
    return 0;
}

s32 func_80109d20(u8* npc, s32 groupIdx) {
    u32 i;
    for (i = 0; i < 3; i++) {
        if (groupIdx == animPoseGetGroupIdx(*(s32*)(npc + 0x44), lbl_8041bdd8[i])) {
            return 1;
        }
    }
    return 0;
}

s32 func_8010a808(EvtEntry* entry, bool isFirstCall) {
    EvtScriptCode* args = entry->pCurData;
    s32 type = evtGetValue(entry, args[0]);
    f32 dist;
    f32 y;
    f32 s, c;
    (void)isFirstCall;
    switch (type) {
        case 0:
            y = 30.0f;
            dist = 10.0f;
            break;
        case 1:
            y = 20.0f;
            dist = 15.0f;
            break;
        case 2:
            y = 20.0f;
            dist = 20.0f;
            break;
        default:
            y = 30.0f;
            dist = 25.0f;
            break;
    }
    sincosf(*(f32*)(camGetPtr(5) + 0x180), &s, &c);
    evtSetFloat(entry, args[1], dist * -s);
    evtSetFloat(entry, args[2], y);
    evtSetFloat(entry, args[3], dist * -c);
    return 2;
}


extern const char * lbl_8041bd30[];
extern const char * lbl_8041bd60[];
extern const char * lbl_8041bd70[];
extern const char * lbl_8041bd98[];
extern void PSVECSubtract(const void * a, const void * b, void * ab);
extern void PSMTXRotRad(f32 mtx[3][4], char axis, f32 rad);
extern void PSMTXMultVecSR(const f32 mtx[3][4], const void * src, void * dst);
extern u8 * animPoseGetAnimDataPtr(s32 id);
extern f32 animPoseGetLoopTimes(s32 id);
extern void func_801c65e8(void * npc, void * part, s32 a2, s32 a3, s32 a4, s32 a5);
extern f64 sin(f64 x);
extern f64 cos(f64 x);

s32 func_80109a00(u8 * npc, s32 groupIdx);
s32 func_80109b10(u8 * npc, s32 groupIdx);
s32 func_8010bcf0(EvtEntry * evt, s32 isFirstCall);
s32 func_80103574(EvtEntry * evt, s32 isFirstCall);
s32 func_801085e4(EvtEntry * evt, s32 isFirstCall);
s32 func_80109698(EvtEntry * evt, s32 isFirstCall);
s32 func_800ffab4(EvtEntry * evt, s32 isFirstCall);
s32 func_800ff470(EvtEntry * evt, s32 isFirstCall);
s32 func_80108054(EvtEntry * evt, s32 isFirstCall);
s32 func_800ff2a8(EvtEntry * evt, s32 isFirstCall);

s32 func_80109a00(u8 * npc, s32 groupIdx) {
    s32 i;
    if (*(u32 *)(marioGetPtr() + 8) & 0x08000000U) {
        for (i = 4; i < 12U; i++) {
            if (i != 8 && groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8041bd30[i])) {
                return 1;
            }
        }
        for (i = 0; i < 4U; i++) {
            if (groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8041bd60[i])) {
                return 1;
            }
        }
    } else {
        for (i = 0; i < 12U; i++) {
            if (groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8041bd30[i])) {
                return 1;
            }
        }
    }
    return 0;
}

s32 func_80109b10(u8 * npc, s32 groupIdx) {
    s32 i;
    if (*(u32 *)(marioGetPtr() + 8) & 0x08000000U) {
        for (i = 4; i < 9U; i++) {
            if (i != 8 && groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8041bd70[i])) {
                return 1;
            }
        }
        for (i = 0; i < 4U; i++) {
            if (groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8041bd98[i])) {
                return 1;
            }
        }
    } else {
        for (i = 0; i < 9U; i++) {
            if (groupIdx == animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_8041bd70[i])) {
                return 1;
            }
        }
    }
    return 0;
}

s32 func_8010bcf0(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    u8 * npc = (u8 *)evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, args[0]));
    s32 flag = evtGetValue(evt, args[1]);
    f32 diff[3];
    f32 mtx[3][4];
    PSVECSubtract(marioGetPtr() + 0x5c, npc + 0x2a0, diff);
    PSMTXRotRad(mtx, 'z', 0.017453292f * -*(f32 *)(npc + 0x618));
    PSMTXMultVecSR(mtx, diff, diff);
    if (*(s32 *)(npc + 0x2ec) == 0) {
        if (diff[0] < 0.0f) {
            *(s32 *)(npc + 0x508) = -1;
        } else {
            *(s32 *)(npc + 0x508) = 1;
        }
    } else {
        if (diff[2] < 0.0f) {
            *(s32 *)(npc + 0x508) = -1;
        } else {
            *(s32 *)(npc + 0x508) = 1;
        }
    }
    if (flag != 0) {
        func_801ca2d8(npc);
    }
    return 2;
}

s32 func_80103574(EvtEntry * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    u8 * npc = (u8 *)evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, args[0]));
    u8 * part = (u8 *)npcGetPartById(npc, evtGetValue(evt, args[1]));
    if (isFirstCall != 0) {
        *(s32 *)((u8 *)evt + 0x74) = 1;
        if ((s32)*(f32 *)(*(u8 **)(animPoseGetAnimDataPtr(*(s32 *)(part + 0x54)) + 0x24) + 8) <= 0) {
            return 2;
        }
    }
    if (*(s32 *)((u8 *)evt + 0x74) > 0) {
        *(s32 *)((u8 *)evt + 0x74) -= 1;
        return 0;
    }
    if ((s32)*(f32 *)(*(u8 **)(animPoseGetAnimDataPtr(*(s32 *)(part + 0x54)) + 0x24) + 8) <= 0) {
        return 2;
    }
    if (animPoseGetLoopTimes(*(s32 *)(part + 0x54)) < 1.0f) {
        return 0;
    }
    return 2;
}

s32 func_801085e4(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    const char * name1 = (const char *)evtGetValue(evt, args[0]);
    const char * name2 = (const char *)evtGetValue(evt, args[1]);
    s32 partId = evtGetValue(evt, args[2]);
    evtGetValue(evt, args[3]);
    s32 a2 = evtGetValue(evt, args[4]);
    s32 a3 = evtGetValue(evt, args[5]);
    s32 a4 = evtGetValue(evt, args[6]);
    s32 a5 = evtGetValue(evt, args[7]);
    void * npc1 = evtNpcNameToPtr_NoAssert(evt, name1);
    void * npc2;
    void * part;
    if (npc1 == NULL) {
        return 2;
    }
    npc2 = evtNpcNameToPtr_NoAssert(evt, name2);
    if (npc2 == NULL) {
        return 2;
    }
    part = npcGetPartById((u8 *)npc2, partId);
    if (part == NULL) {
        return 2;
    }
    func_801c65e8(npc1, part, a2, a3, a4, a5);
    return 2;
}

s32 func_80109698(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    s32 on = evtGetValue(evt, args[0]);
    s32 kind = evtGetValue(evt, args[1]);
    const char * name = (const char *)evtGetValue(evt, args[2]);
    u32 flag = (u32)args[3];
    u8 * npc = (u8 *)evtNpcNameToPtr(evt, name);
    switch (kind) {
        case 0:
            if (on != 0) {
                animPoseSetFlagF0On(*(s32 *)(npc + 0x44), flag);
            } else {
                animPoseSetFlagF0Off(*(s32 *)(npc + 0x44), flag);
            }
            break;
        case 1:
            if (on != 0) {
                animPoseSetFlagF4On(*(s32 *)(npc + 0x44), flag);
            } else {
                animPoseSetFlagF4Off(*(s32 *)(npc + 0x44), flag);
            }
            break;
        case 2:
            if (on != 0) {
                animPoseSetMaterialLightFlagOn(*(s32 *)(npc + 0x44), flag);
            } else {
                animPoseSetMaterialLightFlagOff(*(s32 *)(npc + 0x44), flag);
            }
            break;
    }
    return 2;
}

s32 func_800ffab4(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    s32 varX = args[0];
    s32 varZ = args[1];
    f32 ang = reviseAngle(evtGetFloat(evt, args[2]));
    f32 dist = evtGetFloat(evt, args[3]);
    f32 x = evtGetFloat(evt, varX);
    f32 z = evtGetFloat(evt, varZ);
    f32 s;
    f32 c;
    f32 rad = 0.017453292f * ang;
    s = (f32)sin(rad);
    c = (f32)cos(rad);
    f32 xOut = x + dist * s;
    f32 zOut = z - dist * c;
    evtSetFloat(evt, varX, xOut);
    evtSetFloat(evt, varZ, zOut);
    return 2;
}

s32 func_800ff470(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    u8 * npc = (u8 *)evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, args[0]));
    s32 argR = args[1];
    s32 r = evtGetValue(evt, argR);
    s32 argG = args[2];
    s32 g = evtGetValue(evt, argG);
    s32 argB = args[3];
    s32 b = evtGetValue(evt, argB);
    s32 argA = args[4];
    s32 a = evtGetValue(evt, argA);
    if (argR != -270000000) {
        if (r < 0) r = 0;
        if (r > 255) r = 255;
        npc[0xfc] = (u8)r;
    }
    if (argG != -270000000) {
        if (g < 0) g = 0;
        if (g > 255) g = 255;
        npc[0xfd] = (u8)g;
    }
    if (argB != -270000000) {
        if (b < 0) b = 0;
        if (b > 255) b = 255;
        npc[0xfe] = (u8)b;
    }
    if (argA != -270000000) {
        if (a < 0) a = 0;
        if (a > 255) a = 255;
        npc[0xff] = (u8)a;
    }
    return 2;
}

s32 func_80108054(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    const char * name = (const char *)evtGetValue(evt, args[0]);
    s32 partId = evtGetValue(evt, args[1]);
    s32 bit = evtGetValue(evt, args[2]);
    s32 on = evtGetValue(evt, args[3]);
    u8 * npc;
    if (bit == 0) {
        return 2;
    }
    npc = (u8 *)evtNpcNameToPtr_NoAssert(evt, name);
    if (npc == NULL) {
        return 2;
    }
    if (partId != -1) {
        u8 * part = (u8 *)npcGetPartById(npc, partId);
        if (part == NULL) {
            return 2;
        }
        if (on != 0) {
            part[0x121] |= (1 << (bit - 1));
        } else {
            part[0x121] &= ~(1 << (bit - 1));
        }
    } else {
        u32 mask = 1U << (bit - 1);
        u8 * part = *(u8 **)(npc + 0x714);
        while (part != NULL) {
            if (on != 0) {
                part[0x121] |= mask;
            } else {
                part[0x121] &= ~mask;
            }
            part = *(u8 **)(part + 0x390);
        }
    }
    return 2;
}

s32 func_800ff2a8(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    const char * name = (const char *)evtGetValue(evt, args[0]);
    s32 partId = evtGetValue(evt, args[1]);
    s32 argX = args[2];
    f32 x = evtGetFloat(evt, argX);
    s32 argY = args[3];
    f32 y = evtGetFloat(evt, argY);
    s32 argZ = args[4];
    f32 z = evtGetFloat(evt, argZ);
    u8 * npc = (u8 *)evtNpcNameToPtr(evt, name);
    if (npc == NULL) {
        return 2;
    }
    if (partId == -1) {
        u8 * part = *(u8 **)(npc + 0x714);
        while (part != NULL) {
            if (argX != -270000000) *(f32 *)(part + 0xf4) = x;
            if (argY != -270000000) *(f32 *)(part + 0xf8) = y;
            if (argZ != -270000000) *(f32 *)(part + 0xfc) = z;
            part = *(u8 **)(part + 0x390);
        }
    } else {
        u8 * part = (u8 *)npcGetPartById(npc, partId);
        if (argX != -270000000) *(f32 *)(part + 0xf4) = x;
        if (argY != -270000000) *(f32 *)(part + 0xf8) = y;
        if (argZ != -270000000) *(f32 *)(part + 0xfc) = z;
    }
    return 2;
}

#ifdef __cplusplus
}
#endif


#ifdef __cplusplus
extern "C" {
#endif

extern f64 sqrt(f64);
extern void * hitCheckAttr(u32, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32, f32, f32, f32);
extern s32 func_800ff470(EvtEntry *, s32);

s32 func_80106300(EvtEntry * evt, s32 isFirstCall);
s32 func_80101e60(u8 * npc, s32 * outReason, f32 f1, f32 f2);
s32 func_800ff5a4(EvtEntry * evt, s32 isFirstCall);
s32 func_80102424(EvtEntry * evt, s32 isFirstCall);
s32 func_800ff6f4(EvtEntry * evt, s32 isFirstCall);

s32 func_80106300(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    const char * name = (const char *)evtGetValue(evt, *args++);
    u8 * npc = (u8 *)evtNpcNameToPtr(evt, name);
    s32 outVar = *args++;
    s64 ticks = *(s64 *)(npc + 0x430);
    u32 busClock = *(u32 *)0x800000f8;
    s32 ms = (s32)(ticks / (s64)((busClock / 4) / 1000));
    evtSetValue(evt, outVar, ms);
    return 2;
}

#pragma dont_inline on
s32 func_80101e60(u8 * npc, s32 * outReason, f32 a1, f32 a2) {
    s32 ret = 0;
    f32 diff[3];
    PSVECSubtract(npc + 0x488, npc + 0x2a0, diff);
    sqrt((f64)(diff[0] * diff[0] + diff[2] * diff[2]));
    f32 v = *(f32 *)(npc + 0x494);
    if (v && v <= *(f32 *)(npc + 0x440)) {
        *outReason = 6;
        ret = 1;
    } else if (a1 > 0.0f && a2 > a1) {
        *outReason = 7;
        ret = 1;
    }
    return ret != 0;
}
#pragma dont_inline off

s32 func_800ff5a4(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    const char * name = (const char *)evtGetValue(evt, args[0]);
    u8 * npc = (u8 *)evtNpcNameToPtr(evt, name);
    s32 partId = evtGetValue(evt, args[1]);
    u8 * part = (u8 *)npcGetPartById(npc, partId);
    s32 aR = args[2];
    s32 r = evtGetValue(evt, aR);
    s32 aG = args[3];
    s32 g = evtGetValue(evt, aG);
    s32 aB = args[4];
    s32 b = evtGetValue(evt, aB);
    s32 aA = args[5];
    s32 a = evtGetValue(evt, aA);
    if (aR != -270000000) {
        if (r < 0) r = 0;
        if (r > 255) r = 255;
        *(u8 *)(part + 0x10c) = (u8)r;
    }
    if (aG != -270000000) {
        if (g < 0) g = 0;
        if (g > 255) g = 255;
        *(u8 *)(part + 0x10d) = (u8)g;
    }
    if (aB != -270000000) {
        if (b < 0) b = 0;
        if (b > 255) b = 255;
        *(u8 *)(part + 0x10e) = (u8)b;
    }
    if (aA != -270000000) {
        if (a < 0) a = 0;
        if (a > 255) a = 255;
        *(u8 *)(part + 0x10f) = (u8)a;
    }
    return 2;
}

s32 func_80102424(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    s32 aX = args[0];
    f32 x = evtGetFloat(evt, aX);
    s32 aY = args[1];
    f32 y = evtGetFloat(evt, aY);
    s32 aZ = args[2];
    f32 z = evtGetFloat(evt, aZ);
    f32 yOff = evtGetFloat(evt, args[3]);
    f32 hx, hy, hz, dist, nx, ny, nz;
    dist = evtGetFloat(evt, args[4]);
    if (hitCheckAttr(0x20000000U, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, 1.0f + y, z, 0.0f, -1.0f, 0.0f) != NULL) {
        y = hy + yOff;
    }
    evtSetFloat(evt, aX, x);
    evtSetFloat(evt, aY, y);
    evtSetFloat(evt, aZ, z);
    return 2;
}

s32 func_800ff6f4(EvtEntry * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    const char * name = (const char *)evtGetValue(evt, args[0]);
    u8 * npc = (u8 *)evtNpcNameToPtr(evt, name);
    s32 aR = args[1];
    s32 r = evtGetValue(evt, aR);
    s32 aG = args[2];
    s32 g = evtGetValue(evt, aG);
    s32 aB = args[3];
    s32 b = evtGetValue(evt, aB);
    s32 aA = args[4];
    s32 a = evtGetValue(evt, aA);
    func_800ff470(evt, isFirstCall);
    if (*(u8 *)(npc + 0x111) != 0) {
        u8 * part = *(u8 **)(npc + 0x714);
        while (part != NULL) {
            if (*(u8 *)(part + 0x121) & *(u8 *)(npc + 0x111)) {
                if (aR != -270000000) {
                    if (r < 0) r = 0;
                    if (r > 255) r = 255;
                    *(u8 *)(part + 0x10c) = (u8)r;
                }
                if (aG != -270000000) {
                    if (g < 0) g = 0;
                    if (g > 255) g = 255;
                    *(u8 *)(part + 0x10d) = (u8)g;
                }
                if (aB != -270000000) {
                    if (b < 0) b = 0;
                    if (b > 255) b = 255;
                    *(u8 *)(part + 0x10e) = (u8)b;
                }
                if (aA != -270000000) {
                    if (a < 0) a = 0;
                    if (a > 255) a = 255;
                    *(u8 *)(part + 0x10f) = (u8)a;
                }
            }
            part = *(u8 **)(part + 0x390);
        }
    }
    return 2;
}


extern f64 sqrt(f64 x);
extern s32 camCheck3d(s32 id);
s32 func_8010159c(u8 * npc, const Vec3 * pos, s32 * outType, u32 flags, f32 radius, f32 dist);

s32 func_8010159c(u8 * npc, const Vec3 * pos, s32 * outType, u32 flags, f32 radius, f32 dist) {
    Vec3 diff;
    s32 hit = 0;
    PSVECSubtract(pos, (const Vec3 *)(npc + 0x2a0), &diff);
    sqrt(diff.x * diff.x + diff.z * diff.z);
    if (*(f32 *)(npc + 0x494) && *(f32 *)(npc + 0x494) <= *(f32 *)(npc + 0x440)) {
        *outType = 6;
        hit = 1;
    } else if (radius > 0.0f) {
        s32 inRange;
        if ((flags & 0x10U) && camCheck3d(5)) {
            if (dist < 0.2f * radius) {
                inRange = 1;
            } else {
                inRange = 0;
            }
        } else {
            inRange = (dist < radius);
        }
        if (inRange) {
            if (flags & 0x10U) {
                if (camCheck3d(5)) {
                    Vec3 tmp;
                    tmp.x = *(f32 *)(npc + 0x2a0);
                    tmp.y = *(f32 *)(npc + 0x2a4);
                    tmp.z = *(f32 *)(npc + 0x2a8);
                    tmp.z += 0.7f * radius;
                    PSVECSubtract(pos, &tmp, &diff);
                    if ((f32)sqrt(diff.x * diff.x + diff.z * diff.z) < 0.3f * radius) {
                        *outType = 7;
                        hit = 1;
                    } else {
                        tmp.z = tmp.z - 0.7f * radius;
                        PSVECSubtract(pos, &tmp, &diff);
                        if ((f32)sqrt(diff.x * diff.x + diff.z * diff.z) < 0.3f * radius) {
                            *outType = 7;
                            hit = 1;
                        }
                    }
                } else if (flags & 0x20U) {
                    *outType = 7;
                    hit = 1;
                }
            } else {
                *outType = 7;
                hit = 1;
            }
        }
    }
    return hit != 0;
}



extern void func_801cab08(void *ptr, s32 a1, s32 a2, f32 f1, f32 f2, f32 f3);
extern s32 rand(void);

typedef struct EvtNpcVec3 {
    f32 x, y, z;
} EvtNpcVec3;

static inline EvtNpcVec3 makeEvtNpcVec(f32 x, f32 y, f32 z) {
    EvtNpcVec3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

s32 func_801087d8(EvtEntry *evt, BOOL isFirstCall);
s32 func_801087d8(EvtEntry *evt, BOOL isFirstCall) {
    s32 *args = evt->pCurData;
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    s32 a2 = evtGetValue(evt, args[2]);
    f32 f1 = (f32)evtGetValue(evt, args[3]) / 1000.0f;
    f32 f2 = (f32)evtGetValue(evt, args[4]) / 1000.0f;
    f32 f3 = (f32)evtGetValue(evt, args[5]) / 1000.0f;
    u8 *npc = (u8 *)evtNpcNameToPtr_NoAssert(evt, name);
    (void)isFirstCall;
    if (!npc) {
        return 2;
    }
    func_801cab08(npc + 0x5ac, a1, a2, f1, f2, f3);
    return 2;
}

s32 evt_npc_jump_to(EvtEntry *evt, BOOL isFirstCall);
s32 evt_npc_jump_to(EvtEntry *evt, BOOL isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *npc = (u8 *)evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, args[0]));
    f32 tx = evtGetFloat(evt, args[1]);
    f32 ty = evtGetFloat(evt, args[2]);
    f32 tz = evtGetFloat(evt, args[3]);
    f32 height = evtGetFloat(evt, args[4]);
    s32 duration = evtGetValue(evt, args[5]);
    s32 elapsed;

    if (isFirstCall) {
        f32 a;
        *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
        *(u64 *)((u8 *)evt + 0x190) = *(u64 *)((u8 *)evt + 0);
        a = -4.0f * height;
        *(f32 *)((u8 *)evt + 0x78) = a;
        *(f32 *)((u8 *)evt + 0x7c) = (ty - *(f32 *)(npc + 0x480)) - a;
        *(u32 *)((u8 *)evt + 0x80) = *(u32 *)(npc + 8) & 8U;
        *(u32 *)(npc + 8) &= ~8U;
    }

    elapsed = (s32)((*(u32 *)((u8 *)evt + 4) - *(u32 *)((u8 *)evt + 0x194)) / ((*(u32 *)0x800000f8 >> 2) / 1000U));
    if (elapsed < duration) {
        f32 inv;
        f32 t = (f32)elapsed / (f32)duration;
        inv = 1.0f - t;
        *(f32 *)(npc + 0x2a0) = *(f32 *)(npc + 0x47c) * inv + tx * t;
        *(f32 *)(npc + 0x2a8) = *(f32 *)(npc + 0x484) * inv + tz * t;
        *(f32 *)(npc + 0x2a4) = *(f32 *)(npc + 0x480) + t * (*(f32 *)((u8 *)evt + 0x78) * t + *(f32 *)((u8 *)evt + 0x7c));
        *(u32 *)(npc + 8) |= *(u32 *)((u8 *)evt + 0x80);
        return 0;
    }
    {
        EvtNpcVec3 pos;
        pos.x = tx;
        pos.y = ty;
        pos.z = tz;
        *(EvtNpcVec3 *)(npc + 0x2a0) = pos;
    }
    return 2;
}

s32 func_800ff9a4(EvtEntry *evt, BOOL isFirstCall);
s32 func_800ff9a4(EvtEntry *evt, BOOL isFirstCall) {
    s32 *args = evt->pCurData;
    s32 var = args[0];
    f32 minA = evtGetFloat(evt, args[1]);
    f32 maxA = evtGetFloat(evt, args[2]);
    f32 cur = evtGetFloat(evt, var);
    f32 diff = maxA - minA;
    f32 res;
    (void)isFirstCall;
    if (diff <= 0.0f) {
        res = cur + minA;
    } else {
        res = cur + (minA + (f32)(rand() % (s32)diff));
    }
    evtSetFloat(evt, var, reviseAngle(res));
    return 2;
}


typedef struct SetupEnemy96 {
    u32 w0, w1, w2, w3;
    u32 p[16];
    u32 w20, w21, w22;
    f32 f23;
} SetupEnemy96;

extern void *memset(void *dst, s32 val, u32 n);
extern u8 *npcEntryFromSetupEnemy(s32 a0, EvtNpcVec3 *pos, s32 a2, void *setup);
extern void *npcGetScript(u8 *npc, s32 type);

s32 func_80106904(EvtEntry *evt, BOOL isFirstCall);
s32 func_80106904(EvtEntry *evt, BOOL isFirstCall) {
    s32 *args = evt->pCurData;
    s32 id = evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    f32 x = (f32)evtGetValue(evt, args[2]);
    f32 y = (f32)evtGetValue(evt, args[3]);
    f32 z = (f32)evtGetValue(evt, args[4]);
    SetupEnemy96 *src = (SetupEnemy96 *)evtGetValue(evt, args[5]);
    u8 *npc;
    u8 *newEvt;

    if (isFirstCall) {
        SetupEnemy96 setup;
        EvtNpcVec3 pos2;
        EvtNpcVec3 pos1;
        pos1.x = x;
        pos1.y = y;
        pos1.z = z;
        pos2 = pos1;
        memset(&setup, 0, sizeof(setup));
        setup = *src;
        if (setup.w0 == 0 && id != 0) {
            setup.w0 = (u32)(id + 0x10000000);
        }
        npc = npcEntryFromSetupEnemy(0, &pos2, a1, &setup);
        *(u8 **)((u8 *)evt + 0x74) = npc;
        *(s32 *)((u8 *)evt + 0x78) = *(s32 *)(npc + 0x390);
    }

    if (evtCheckID(*(s32 *)((u8 *)evt + 0x78))) {
        return 0;
    }

    npc = *(u8 **)((u8 *)evt + 0x74);
    newEvt = (u8 *)evtEntry((s32 *)npcGetScript(npc, 1), 0, 0x20);
    *(u8 **)(newEvt + 0x168) = npc;
    *(u32 *)(npc + 0x394) = *(u32 *)(newEvt + 0x158);
    *(s32 *)(npc + 0x42c) = 0;
    *(s32 *)(npc + 0x428) = 0;
    return 2;
}


extern u8 lbl_8042a988[];
extern void *memcpy(void *dst, const void *src, u32 n);

s32 evt_npc_entry_from_template(EvtEntry *evt, s32 isFirstCall);
s32 evt_npc_entry_from_template(EvtEntry *evt, s32 isFirstCall) {
    s32 *args = evt->pCurData;
    s32 id = evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    f32 x = (f32)evtGetValue(evt, args[2]);
    f32 y = (f32)evtGetValue(evt, args[3]);
    f32 z = (f32)evtGetValue(evt, args[4]);
    s32 arg5 = args[5];
    s32 arg6 = args[6];
    u8 *npc;
    u8 *newEvt;

    if (isFirstCall) {
        SetupEnemy96 setup;
        EvtNpcVec3 pos2;
        EvtNpcVec3 pos1;
        pos1.x = x;
        pos1.y = y;
        pos1.z = z;
        pos2 = pos1;
        memcpy(&setup, lbl_8042a988, sizeof(setup));
        if (id != 0) {
            setup.w0 = (u32)(id + 0x10000000);
        }
        npc = npcEntryFromSetupEnemy(0, &pos2, a1, &setup);
        *(u8 **)((u8 *)evt + 0x74) = npc;
        *(s32 *)((u8 *)evt + 0x78) = *(s32 *)(npc + 0x390);
        *(u32 *)((u8 *)evt + 0x7c) = *(u32 *)(npc + 0);
        if (arg6 != NPC_NULLPTR) {
            evtSetValue(evt, arg6, *(s32 *)(npc + 0));
        }
    }

    if (evtCheckID(*(s32 *)((u8 *)evt + 0x78))) {
        return 0;
    }

    npc = *(u8 **)((u8 *)evt + 0x74);
    newEvt = (u8 *)evtEntry((s32 *)npcGetScript(npc, 1), 0, 0x20);
    *(u8 **)(newEvt + 0x168) = npc;
    *(u32 *)(npc + 0x394) = *(u32 *)(newEvt + 0x158);
    *(s32 *)(npc + 0x42c) = 0;
    *(s32 *)(npc + 0x428) = 0;
    if (arg5 != 0) {
        evtSetValue(evt, arg5, (s32)(npc + 0x24));
    }
    return 2;
}


extern u8 *npcGetTribe(s32 id);

s32 evt_npc_set_property(EvtEntry *evt, s32 isFirstCall);
s32 evt_npc_set_property(EvtEntry *evt, s32 isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *npc = evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, args[0]));
    s32 prop = evtGetValue(evt, args[1]);
    s32 val = evtGetValue(evt, args[2]);
    f32 fval = evtGetFloat(evt, args[2]);
    (void)isFirstCall;

    switch (prop) {
        case 1: *(s32 *)(npc + 0x360) = val; break;
        case 2: *(s32 *)(npc + 0x364) = val; break;
        case 3: *(s32 *)(npc + 0x368) = val; break;
        case 4: *(s32 *)(npc + 0x36c) = val; break;
        case 5: *(s32 *)(npc + 0x370) = val; break;
        case 6: *(s32 *)(npc + 0x374) = val; break;
        case 7: *(s32 *)(npc + 0x378) = val; break;
        case 8: *(s32 *)(npc + 0x37c) = val; break;
        case 9: *(s32 *)(npc + 0x380) = val; break;
        case 10: *(f32 *)(npc + 0x39c) = (f32)val; break;
        case 11: *(f32 *)(npc + 0x3a0) = (f32)val; break;
        case 12: *(f32 *)(npc + 0x3a4) = (f32)val; break;
        case 36: *(f32 *)(npc + 0x3ac) = fval; break;
        case 13:
            *(s32 *)(npc + 0x49c) = val;
            *(s32 *)(npc + 0x478) = *(s32 *)(lbl_8043bf30 + val * 0x68 + 0x54);
            break;
        case 14: *(s32 *)(npc + 0x8c) = val; break;
        case 18: *(f32 *)(npc + 0xe4) = fval; break;
        case 19: *(f32 *)(npc + 0xe8) = fval; break;
        case 20: *(f32 *)(npc + 0xec) = fval; break;
        case 21: *(f32 *)(npc + 0xf0) = fval; break;
        case 22: *(f32 *)(npc + 0xf4) = fval; break;
        case 23: *(f32 *)(npc + 0xf8) = fval; break;
        case 24: *(f32 *)(npc + 0x90) = fval; break;
        case 25: *(f32 *)(npc + 0x94) = fval; break;
        case 26: *(f32 *)(npc + 0x98) = fval; break;
        case 27: *(f32 *)(npc + 0xa8) = fval; break;
        case 28: *(f32 *)(npc + 0xac) = fval; break;
        case 29: *(f32 *)(npc + 0xb0) = fval; break;
        case 33: *(f32 *)(npc + 0x4a4) = fval; break;
        case 34: *(f32 *)(npc + 0x4a8) = fval; break;
        case 37: *(f32 *)(npc + 0x470) = fval; break;
        case 38: *(f32 *)(npc + 0x498) = fval; break;
        case 39: *(s32 *)(npc + 0x478) = val; break;
        case 41: *(f32 *)(npc + 0x640) = fval; break;
        case 42: *(f32 *)(npc + 0x290) = fval; break;
        case 16: *(s32 *)(npc + 0x6f4) = val; break;
        case 44: *(u8 *)(npc + 0x705) = (u8)val; break;
        case 45: *(f32 *)(npc + 0x474) = fval; break;
    }
    return 2;
}

s32 evt_npc_get_property(EvtEntry *evt, s32 isFirstCall);
s32 evt_npc_get_property(EvtEntry *evt, s32 isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *npc = evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, args[0]));
    s32 prop = evtGetValue(evt, args[1]);
    s32 outArg = args[2];
    s32 isFloat = 0;
    s32 val;
    f32 fval;
    (void)isFirstCall;

    switch (prop) {
        case 1: val = *(s32 *)(npc + 0x360); break;
        case 2: val = *(s32 *)(npc + 0x364); break;
        case 3: val = *(s32 *)(npc + 0x368); break;
        case 4: val = *(s32 *)(npc + 0x36c); break;
        case 5: val = *(s32 *)(npc + 0x370); break;
        case 6: val = *(s32 *)(npc + 0x374); break;
        case 7: val = *(s32 *)(npc + 0x378); break;
        case 8: val = *(s32 *)(npc + 0x37c); break;
        case 9: val = *(s32 *)(npc + 0x380); break;
        case 10: val = (s32)*(f32 *)(npc + 0x39c); break;
        case 11: val = (s32)*(f32 *)(npc + 0x3a0); break;
        case 12: val = (s32)*(f32 *)(npc + 0x3a4); break;
        case 13: val = *(s32 *)(npc + 0x49c); break;
        case 14: val = *(s32 *)(npc + 0x8c); break;
        case 35: val = *(s32 *)(npc + 0); break;
        case 21: fval = *(f32 *)(npc + 0xf0); isFloat = 1; break;
        case 22: fval = *(f32 *)(npc + 0xf4); isFloat = 1; break;
        case 23: fval = *(f32 *)(npc + 0xf8); isFloat = 1; break;
        case 33: fval = *(f32 *)(npc + 0x4a4); isFloat = 1; break;
        case 34: fval = *(f32 *)(npc + 0x4a8); isFloat = 1; break;
        case 39: val = *(s32 *)(npc + 0x478); break;
        case 42: fval = *(f32 *)(npc + 0x290); isFloat = 1; break;
        case 43: val = *(s32 *)(npcGetTribe(*(s32 *)(npc + 0x49c)) + 8); break;
        case 36: fval = *(f32 *)(npc + 0x3ac); isFloat = 1; break;
    }

    if (isFloat) {
        evtSetFloat(evt, outArg, fval);
    } else {
        evtSetValue(evt, outArg, val);
    }
    return 2;
}

s32 func_801053b4(EvtEntry *evt, s32 isFirstCall);
s32 func_801053b4(EvtEntry *evt, s32 isFirstCall) {
    s32 *args = evt->pCurData;
    s32 id1 = evtGetValue(evt, args[0]);
    s32 id2 = evtGetValue(evt, args[1]);
    s32 prop = evtGetValue(evt, args[2]);
    s32 outArg = args[3];
    u8 *tribe = lbl_8043bf30 + id2 * 0x68;
    u8 *tmpl = npcEnemyTemplates + id1 * 0x68;
    (void)isFirstCall;

    switch (prop) {
        case 1: id2 = *(s32 *)(tmpl + 0x38); break;
        case 2: id2 = *(s32 *)(tmpl + 0x3c); break;
        case 3: id2 = *(s32 *)(tmpl + 0x40); break;
        case 4: id2 = *(s32 *)(tmpl + 0x44); break;
        case 5: id2 = *(s32 *)(tmpl + 0x54); break;
        case 6: id2 = *(s32 *)(tmpl + 0x48); break;
        case 7: id2 = *(s32 *)(tmpl + 0x4c); break;
        case 8: id2 = *(s32 *)(tmpl + 0x50); break;
        case 10: id2 = *(s16 *)(tribe + 0xe); break;
        case 11: id2 = *(s16 *)(tribe + 0x10); break;
        case 12: id2 = *(s16 *)(tribe + 0x12); break;
        case 13: break;
        case 14: id2 = *(s32 *)(tribe + 4); break;
        case 39: id2 = *(s32 *)(tribe + 0x54); break;
        case 33:
            evtSetFloat(evt, outArg, (f32)*(s16 *)(tribe + 0x14));
            return 2;
        case 34:
            evtSetFloat(evt, outArg, (f32)*(s16 *)(tribe + 0x16));
            return 2;
    }
done_1053b4:
    evtSetValue(evt, outArg, id2);
    return 2;
}


extern f64 sin(f64 x);
extern u8 *npcGetPartById(u8 *npc, s32 id);
f32 _intplGetFloat(s32 mode, f32 t);
s32 func_80105248(EvtEntry *evt, s32 isFirstCall);

f32 _intplGetFloat(s32 mode, f32 t) {
    if (t > 1.0f) {
        t = 1.0f;
    }
    switch (mode) {
        case 0:
            t = t;
            break;
        case 1:
            t = t * t;
            break;
        case 2:
            t = t * (t * t);
            break;
        case 3:
            t = t * (t * (t * t));
            break;
        case 7: {
            f32 c = (f32)cos(4.0f * (t / 3.1415927f));
            f32 d = 1.0f - t;
            t = 1.0f - d * (d * c);
            break;
        }
        case 8: {
            f32 c = (f32)cos((4.0f * ((t * t) / 3.1415927f)) / 15.0f);
            f32 d = 1.0f - t;
            t = 1.0f - d * (d * c);
            break;
        }
        case 4: {
            f32 d = 1.0f - t;
            t = 1.0f - d * d;
            break;
        }
        case 5: {
            f32 d = 1.0f - t;
            t = 1.0f - d * (d * d);
            break;
        }
        case 6: {
            f32 d = 1.0f - t;
            t = 1.0f - d * (d * (d * d));
            break;
        }
        case 10: {
            f32 c = (f32)cos((4.0f * ((t * t) / 3.1415927f)) / 40.0f);
            f32 d = 1.0f - t;
            f32 v = d * (d * c);
            if (v < 0.0f) {
                v = -v;
            }
            t = 1.0f - v;
            break;
        }
        case 11:
            t = (1.0f - (f32)cos(3.1415927f * t)) / 2.0f;
            break;
        case 12:
            t = (f32)sin(1.5707964f * t);
            break;
        case 13:
            t = 1.0f - (f32)cos(1.5707964f * t);
            break;
        case 9:
        default:
            t = 0.0f;
            break;
    }
    return t;
}

s32 func_80105248(EvtEntry *evt, s32 isFirstCall) {
    s32 *args = evt->pCurData;
    u8 *npc = evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, args[0]));
    s32 partId = evtGetValue(evt, args[1]);
    s32 prop = evtGetValue(evt, args[2]);
    s32 outArg = args[3];
    f32 fVal = 0.0f;
    s32 iVal = 0;
    s32 isFloat = 0;
    u8 *part = npcGetPartById(npc, partId);
    (void)isFirstCall;

    switch (prop) {
        case 10:
            fVal = *(f32 *)(part + 0x40);
            isFloat = 1;
            break;
        case 11:
            fVal = *(f32 *)(part + 0x3c);
            isFloat = 1;
            break;
        case 12:
            fVal = *(f32 *)(part + 0x44);
            isFloat = 1;
            break;
        case 30:
            fVal = *(f32 *)(part + 0x20);
            isFloat = 1;
            break;
        case 31:
            fVal = *(f32 *)(part + 0x24);
            isFloat = 1;
            break;
        case 32:
            fVal = *(f32 *)(part + 0x28);
            isFloat = 1;
            break;
        case 15:
            iVal = *(s32 *)(part + 0x4c);
            isFloat = 0;
            break;
        case 42:
            fVal = *(f32 *)(part + 0x2a0);
            isFloat = 1;
            break;
        case 18:
            fVal = *(f32 *)(part + 0xf4);
            isFloat = 1;
            break;
        case 19:
            fVal = *(f32 *)(part + 0xf8);
            isFloat = 1;
            break;
        case 20:
            fVal = *(f32 *)(part + 0xfc);
            isFloat = 1;
            break;
    }

    if (isFloat) {
        evtSetFloat(evt, outArg, fVal);
    } else {
        evtSetValue(evt, outArg, iVal);
    }
    return 2;
}




void modifyPartProperty(u8 *part, s32 prop, s32 intVal, f32 fltVal);
s32 evt_npc_set_part_attack_power(_EvtEntry *evt, s32 isFirstCall);
s32 evt_npc_spawn_sammer_guy(_EvtEntry *evt, s32 isFirstCall);

void modifyPartProperty(u8 *part, s32 prop, s32 intVal, f32 fltVal) {
    switch (prop) {
    case 0xe:
        *(s32 *)(part + 0x9c) = intVal;
        break;
    case 0xf:
        *(s32 *)(part + 0x4c) = intVal;
        break;
    case 0x10:
        *(s32 *)(*(u8 **)(part + 0x388) + 0x6f4) = intVal;
        break;
    case 0x11:
        *(s32 *)(part + 0x384) = intVal;
        break;
    case 0x12:
        *(f32 *)(part + 0xf4) = fltVal;
        break;
    case 0x13:
        *(f32 *)(part + 0xf8) = fltVal;
        break;
    case 0x14:
        *(f32 *)(part + 0xfc) = fltVal;
        break;
    case 0x15:
        *(f32 *)(part + 0x100) = fltVal;
        break;
    case 0x16:
        *(f32 *)(part + 0x104) = fltVal;
        break;
    case 0x17:
        *(f32 *)(part + 0x108) = fltVal;
        break;
    case 0x18:
        *(f32 *)(part + 0xa0) = fltVal;
        break;
    case 0x19:
        *(f32 *)(part + 0xa4) = fltVal;
        break;
    case 0x1a:
        *(f32 *)(part + 0xa8) = fltVal;
        break;
    case 0x1e:
        *(f32 *)(part + 0x20) = fltVal;
        break;
    case 0x1f:
        *(f32 *)(part + 0x24) = fltVal;
        break;
    case 0x20:
        *(f32 *)(part + 0x28) = fltVal;
        break;
    case 0xa:
        *(f32 *)(part + 0x40) = fltVal;
        break;
    case 0xb:
        *(f32 *)(part + 0x3c) = fltVal;
        break;
    case 0xc:
        *(f32 *)(part + 0x44) = fltVal;
        break;
    case 0x28:
        *(s32 *)(part + 0x378) = intVal;
        break;
    case 0x2a:
        *(f32 *)(part + 0x2a0) = fltVal;
        break;
    }
}

s32 evt_npc_set_part_attack_power(_EvtEntry *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 partId = evtGetValue(evt, args[1]);
    s32 val = evtGetValue(evt, args[2]);
    u8 *npc = (u8 *)evtNpcNameToPtr_NoAssert(evt, name);
    (void)isFirstCall;

    if (npc == NULL) {
        return 2;
    }
    if (partId == -1) {
        u8 *part = *(u8 **)(npc + 0x714);
        while (part != NULL) {
            modifyPartProperty(part, 0x28, val, (f32)val);
            part = *(u8 **)(part + 0x390);
        }
    } else {
        modifyPartProperty((u8 *)npcGetPartById(npc, partId), 0x28, val, (f32)val);
    }
    return 2;
}

s32 evt_npc_spawn_sammer_guy(_EvtEntry *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    s32 a0 = evtGetValue(evt, args[0]);
    s32 a1 = evtGetValue(evt, args[1]);
    f32 x = (f32)evtGetValue(evt, args[2]);
    f32 y = (f32)evtGetValue(evt, args[3]);
    f32 z = (f32)evtGetValue(evt, args[4]);
    u8 *npc;

    if (isFirstCall) {
        u8 setup[0x60];
        EvtNpcVec3 pos;
        EvtNpcVec3 tmp;
        tmp.x = x; tmp.y = y; tmp.z = z;
        pos = tmp;
        memcpy(setup, lbl_8042a988, 0x60);
        if (a0 != 0) {
            *(s32 *)(setup + 0) = a0 + 0x10000000;
        }
        *(s32 *)(setup + 0x10) = a1;
        npc = (u8 *)npcEntryFromSetupEnemy(0, &pos, 0xb1, setup);
        *(u32 *)(npc + 8) |= 0x10000;
        *(u8 **)((u8 *)evt + 0x74) = npc;
        *(s32 *)((u8 *)evt + 0x78) = *(s32 *)(npc + 0x390);
    }

    if (evtCheckID(*(s32 *)((u8 *)evt + 0x78))) {
        return 0;
    }

    npc = *(u8 **)((u8 *)evt + 0x74);
    {
        u8 *e = (u8 *)evtEntry((s32 *)npcGetScript(npc, 1), 0, 0x20);
        *(u8 **)(e + 0x168) = npc;
        *(s32 *)(npc + 0x394) = *(s32 *)(e + 0x158);
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
    }

    if (args[5] != 0) {
        evtSetValue(evt, args[5], (s32)(npc + 0x24));
    }
    return 2;
}



extern double sqrt(double x);
extern double sin(double x);
extern double cos(double x);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void PSVECSubtract(const void *a, const void *b, void *out);
extern void func_801ca748(u8 *npc, void *arg1, u8 anim);
extern void func_801ca768(u8 *npc, void *arg1, void *pos);
extern void func_801caab4(u8 *npc, void *arg1);
extern f32 func_801c38a4(u8 *npc);
extern f32 func_801c38c4(u8 *npc);
extern s32 func_801bcc8c(void *a, void *b);
extern s32 hitCheckVecFilter(void *param, s32 (*filter)(void *, void *));
extern s32 func_80176a10(void);

typedef struct HitCheckVecParam {
    u8 unk_0x00[0xc];
    Vec3 pos;
    Vec3 dir;
    u8 unk_0x24[0x18];
    f32 dist;
    void *userData;
} HitCheckVecParam;

s32 evt_npc_walk_to(EvtEntry *entry, bool isFirstCall);
s32 evt_npc_walk_to(EvtEntry *entry, bool isFirstCall) {
    EvtScriptCode *args = entry->pCurData;
    const char *name = (const char *)evtGetValue(entry, args[0]);
    f32 tx = evtGetFloat(entry, args[1]);
    f32 tz = evtGetFloat(entry, args[2]);
    f32 time = (f32)evtGetValue(entry, args[3]) / 1000.0f;
    f32 spd = evtGetFloat(entry, args[4]);
    u32 flags = (u32)args[5];
    u8 anim = (u8)evtGetValue(entry, args[6]);
    s32 (*cb)(EvtEntry *, bool, s32 *) = (s32 (*)(EvtEntry *, bool, s32 *))args[7];
    u8 *npc = evtNpcNameToPtr(entry, name);
    Vec3 diff;

    if (flags & 2U) {
        *(u32 *)(npc + 0x46c) |= 0x10U;
    }

    if (isFirstCall) {
        f32 dist;
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(f32 *)(npc + 0x440) = 0.0f;
        *(s32 *)(npc + 0x568) = 0;
        *(f32 *)(npc + 0x488) = tx;
        *(f32 *)(npc + 0x48c) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x490) = tz;
        *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
        PSVECSubtract(npc + 0x488, npc + 0x47c, &diff);
        dist = (f32)sqrt(diff.x * diff.x + diff.z * diff.z);
        *(f32 *)(npc + 0x3b4) = angleABf(0.0f, 0.0f, diff.x, diff.z);
        *(f32 *)(npc + 0x3b8) = spd;
        *(f32 *)(npc + 0x494) = time;
        *(f32 *)(npc + 0x3f4) = 0.0f;
        if (spd <= 0.1f && *(f32 *)(npc + 0x494) == 0.0f) {
            *(f32 *)(npc + 0x3b8) = 1.0f;
        }
        if (*(f32 *)(npc + 0x3b8) <= 0.1f) {
            *(f32 *)(npc + 0x3b8) = dist / *(f32 *)(npc + 0x494);
            *(f32 *)(npc + 0x494) = 0.0f;
        }
        *(s32 *)((u8 *)entry + 0x74) = 0;
        *(s32 *)((u8 *)entry + 0x78) = 1;
        if (flags & 0x1000U) {
            *(s32 *)((u8 *)entry + 0x78) = 0;
        }
        func_801ca748(npc, npc + 0x5ac, anim);
    }

    *(s32 *)((u8 *)entry + 0x74) += 1;
    func_801ca768(npc, npc + 0x5ac, npc + 0x2a0);

    if (flags & 0x10U) {
        if (*(u32 *)(npc + 0x46c) & 8U) {
            *(u32 *)(npc + 0x46c) &= ~8U;
            if (*(s32 *)((u8 *)entry + 0x74) > 5) {
                *(s32 *)(npc + 0x568) = 4;
                func_801caab4(npc, npc + 0x5ac);
                *(u32 *)(npc + 0x46c) &= ~0x10U;
                return 2;
            }
        }
    } else if ((*(u32 *)(npc + 0x46c) & 8U) && !(flags & 0x100U)) {
        *(u32 *)(npc + 0x46c) &= ~8U;
        *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
    }

    if (flags & 4U) {
        if (*(s32 *)(npc + 0x408) != 0) {
            if (*(s32 *)((u8 *)entry + 0x74) > 5) {
                *(s32 *)(npc + 0x568) = 1;
                func_801caab4(npc, npc + 0x5ac);
                *(u32 *)(npc + 0x46c) &= ~0x10U;
                return isFirstCall ? 1 : 2;
            }
            return 0;
        }
    }

    if (flags & 8U) {
        Vec3 pos = *(Vec3 *)(npc + 0x2a0);
        HitCheckVecParam param;
        if (*(u32 *)(npc + 8) & 0x2000U) {
            f32 zero = 0.0f;
            f32 s = (f32)sin(0.017453292f * *(f32 *)(npc + 0x3b4));
            f32 c;
            func_801c38a4(npc);
            pos.x += (*(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444) - zero) * s;
            c = (f32)cos(0.017453292f * *(f32 *)(npc + 0x3b4));
            func_801c38c4(npc);
            pos.z += (*(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444) - zero) * -c;
            pos.y -= 5.0f;
            {
                Vec3 dir = {0.0f, 1.0f, 0.0f};
                param.pos = pos;
                param.dir = dir;
                param.dist = 7.0f;
                param.userData = npc;
            }
            if (!hitCheckVecFilter(&param, func_801bcc8c)) {
                *(s32 *)(npc + 0x568) = 3;
                func_801caab4(npc, npc + 0x5ac);
                *(u32 *)(npc + 0x46c) &= ~0x10U;
                return isFirstCall ? 1 : 2;
            }
        } else {
            f32 zero = 0.0f;
            f32 s = (f32)sin(0.017453292f * *(f32 *)(npc + 0x3b4));
            f32 c;
            func_801c38a4(npc);
            pos.x += (*(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444) - zero) * s;
            c = (f32)cos(0.017453292f * *(f32 *)(npc + 0x3b4));
            func_801c38c4(npc);
            pos.z += (*(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444) - zero) * -c;
            pos.y += 5.0f;
            {
                Vec3 dir = {0.0f, -1.0f, 0.0f};
                param.pos = pos;
                param.dir = dir;
                param.dist = 9.0f;
                param.userData = npc;
            }
            if (!hitCheckVecFilter(&param, func_801bcc8c)) {
                pos.x = *(f32 *)(npc + 0x2a0);
                pos.y = *(f32 *)(npc + 0x2a4);
                pos.z = *(f32 *)(npc + 0x2a8);
                s = (f32)sin(0.017453292f * *(f32 *)(npc + 0x3b4));
                pos.x += 0.45f * func_801c38a4(npc) * s;
                c = (f32)cos(0.017453292f * *(f32 *)(npc + 0x3b4));
                pos.z += 0.45f * func_801c38c4(npc) * -c;
                pos.y += 5.0f;
                {
                    Vec3 dir = {0.0f, -1.0f, 0.0f};
                    param.pos = pos;
                    param.dir = dir;
                    param.dist = 9.0f;
                    param.userData = npc;
                }
                if (!hitCheckVecFilter(&param, func_801bcc8c)) {
                    *(s32 *)(npc + 0x568) = 3;
                    func_801caab4(npc, npc + 0x5ac);
                    *(u32 *)(npc + 0x46c) &= ~0x10U;
                    return isFirstCall ? 1 : 2;
                }
            }
        }
    }

    if (flags & 0x1200U) {
        if (!(*(u32 *)(npc + 0x10) & 0x10000000U) && *(s32 *)(npc + 0x58c) == 0 && *(s32 *)(npc + 0x590) == 0) {
            *(s32 *)((u8 *)entry + 0x78) = 0;
        }
        if (!func_80176a10() && *(s32 *)((u8 *)entry + 0x78) == 0) {
            if ((*(u32 *)(npc + 0x10) & 0x10000000U) || *(s32 *)(npc + 0x58c) != 0 || *(s32 *)(npc + 0x590) != 0) {
                *(s32 *)(npc + 0x568) = 9;
                func_801caab4(npc, npc + 0x5ac);
                *(u32 *)(npc + 0x46c) &= ~0x10U;
                return isFirstCall ? 1 : 2;
            }
        }
    }

    if (cb != NULL) {
        if (cb(entry, isFirstCall, (s32 *)(npc + 0x568))) {
            func_801caab4(npc, npc + 0x5ac);
            *(u32 *)(npc + 0x46c) &= ~0x10U;
            return isFirstCall ? 1 : 2;
        }
    }

    {
        f32 dist;
        f32 step;
        PSVECSubtract(npc + 0x488, npc + 0x2a0, &diff);
        dist = (f32)sqrt(diff.x * diff.x + diff.z * diff.z);
        step = *(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444);
        if (*(f32 *)(npc + 0x494) != 0.0f) {
            if (*(f32 *)(npc + 0x494) <= *(f32 *)(npc + 0x440)) {
                *(f32 *)(npc + 0x3b8) = 0.0f;
                func_801caab4(npc, npc + 0x5ac);
                *(u32 *)(npc + 0x46c) &= ~0x10U;
                return 2;
            }
        } else {
            if (dist <= step) {
                *(f32 *)(npc + 0x3b8) = 0.0f;
                func_801caab4(npc, npc + 0x5ac);
                *(u32 *)(npc + 0x46c) &= ~0x10U;
                return 2;
            }
            if (dist < 0.0005f) {
                *(f32 *)(npc + 0x3b8) = 0.0f;
                func_801caab4(npc, npc + 0x5ac);
                *(u32 *)(npc + 0x46c) &= ~0x10U;
                return 2;
            }
        }

        if (flags & 1U) {
            *(f32 *)(npc + 0x3b4) = angleABf(0.0f, 0.0f, diff.x, diff.z);
        }
        {
            f32 s = (f32)sin(0.017453292f * *(f32 *)(npc + 0x3b4));
            f32 c;
            *(f32 *)(npc + 0x3f0) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * s);
            c = (f32)cos(0.017453292f * *(f32 *)(npc + 0x3b4));
            *(f32 *)(npc + 0x3f8) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * -c);
        }
    }
    return 0;
}


extern u8 lbl_8042a988[];

s32 evt_npc_wait_anim_end(EvtEntry *evt, bool isFirstCall);
s32 someEvtNpcTemplateSpawn2(EvtEntry *evt, bool isFirstCall);

s32 evt_npc_wait_anim_end(EvtEntry *evt, bool isFirstCall) {
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    u8 *npc = (u8 *)evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, args[0]));
    s32 flag = evtGetValue(evt, args[1]);
    s32 poseId = *(s32 *)(npc + 0x44);

    if (poseId == -1) {
        return 2;
    }

    if (isFirstCall) {
        *(f32 *)((u8 *)evt + 0x74) = 1.0f;
        if (flag & 2) {
            f32 loops = animPoseGetLoopTimes(*(s32 *)(npc + 0x44));
            u8 *ad = (u8 *)animPoseGetAnimDataPtr(*(s32 *)(npc + 0x44));
            s32 frames = (s32)*(f32 *)(*(u8 **)(ad + 0x24) + 8);
            *(f32 *)((u8 *)evt + 0x74) = (f32)(s32)(0.99f + loops);
            if (frames <= 0) {
                return 2;
            }
        }
        return 0;
    }

    if ((s32)*(f32 *)(*(u8 **)((u8 *)animPoseGetAnimDataPtr(poseId) + 0x24) + 8) <= 0) {
        return 2;
    }

    if (animPoseGetLoopTimes(*(s32 *)(npc + 0x44)) < *(f32 *)((u8 *)evt + 0x74)) {
        return 0;
    }
    return 2;
}

s32 someEvtNpcTemplateSpawn2(EvtEntry *evt, bool isFirstCall) {
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    s32 id = evtGetValue(evt, args[0]);
    s32 templateId = evtGetValue(evt, args[1]);
    f32 x = (f32)evtGetValue(evt, args[2]);
    f32 y = (f32)evtGetValue(evt, args[3]);
    f32 z = (f32)evtGetValue(evt, args[4]);
    s32 nameOut = args[5];
    s32 idOut = args[6];
    u8 *npc;

    if (isFirstCall) {
        Vec3 v2;
        Vec3 v1;
        u8 setup[0x60];
        v1.x = x;
        v1.y = y;
        v1.z = z;
        v2 = v1;
        memcpy(setup, lbl_8042a988, 0x60);
        if (id != 0) {
            *(s32 *)setup = id + 0x10000000;
        }
        npc = (u8 *)npcEntryFromSetupEnemy(0, (EvtNpcVec3 *)&v2, templateId, setup);
        *(u8 **)((u8 *)evt + 0x74) = npc;
        *(u32 *)((u8 *)evt + 0x78) = *(u32 *)(npc + 0x390);
        *(u32 *)((u8 *)evt + 0x7c) = *(u32 *)npc;
        if (idOut != NPC_NULLPTR) {
            evtSetValue(evt, idOut, *(s32 *)npc);
        }
    }

    if (npcIdToPtr(*(s32 *)((u8 *)evt + 0x7c)) == NULL) {
        if (idOut != NPC_NULLPTR) {
            evtSetValue(evt, idOut, 0);
        }
        if (nameOut != 0) {
            evtSetValue(evt, nameOut, (s32)(npc + 0x24));
        }
        return 2;
    }

    if (evtCheckID(*(s32 *)((u8 *)evt + 0x78))) {
        return 0;
    }

    npc = *(u8 **)((u8 *)evt + 0x74);
    {
        u8 *newEvt = (u8 *)evtEntry((s32 *)npcGetScript(npc, 1), 0, 0x20);
        *(u8 **)(newEvt + 0x168) = npc;
        *(u32 *)(npc + 0x394) = *(u32 *)(newEvt + 0x158);
        *(u32 *)(npc + 0x42c) = 0;
        *(u32 *)(npc + 0x428) = 0;
    }
    if (nameOut != 0) {
        evtSetValue(evt, nameOut, (s32)(npc + 0x24));
    }
    return 2;
}


extern const u8 lbl_80330d58[];
extern s32 npcReadSetupFile(const char *mapName, s32 isFirst);
extern s32 npcAreOnSpawnEvtsDone(void);
extern void func_801be6cc(void);


s32 evt_read_setup_file(u8 *evt, s32 isFirstCall);

s32 evt_read_setup_file(u8 *evt, s32 isFirstCall) {
    const u8 *vecBase = lbl_80330d58;
    const char *mapName = (const char *)(gp + 0x44);
    if (*(u32 *)gp & 8U) {
        return 2;
    }
    if (strstr(mapName, lbl_80330f4c + 0x183) != NULL ||
        strstr(mapName, lbl_80330f4c + 0x188) != NULL ||
        strstr(mapName, lbl_80330f4c + 0x18d) != NULL ||
        strstr(mapName, lbl_80330f4c + 0x192) != NULL) {
        if (evtGetValue((_EvtEntry *)evt, -170000000) < 0x167) {
            return 2;
        }
    }
    if (isFirstCall != 0) {
        *(s8 *)(evt + 0xd) = 1;
        if (!(*(u32 *)gp & 8U)) {
            if (strcmp(mapName, lbl_80330f4c + 0x197) == 0) {
                EvtNpcVec3 v1 = *(const EvtNpcVec3 *)(vecBase + 0x90);
                npcEntryFromSetupEnemy(0, &v1, 8, lbl_8042a988);
                {
                    EvtNpcVec3 v2 = *(const EvtNpcVec3 *)(vecBase + 0x9c);
                    npcEntryFromSetupEnemy(0, &v2, 3, lbl_8042a988);
                }
            }
            if (strcmp(mapName, lbl_80330f4c + 0x19e) == 0) {
                EvtNpcVec3 v3 = *(const EvtNpcVec3 *)(vecBase + 0xa8);
                npcEntryFromSetupEnemy(0, &v3, 0xe, lbl_8042a988);
            }
            if (strcmp(mapName, lbl_80330f4c + 0x1a5) == 0) {
                EvtNpcVec3 v4 = *(const EvtNpcVec3 *)(vecBase + 0xb4);
                npcEntryFromSetupEnemy(0, &v4, 9, lbl_8042a988);
                {
                    EvtNpcVec3 v5 = *(const EvtNpcVec3 *)(vecBase + 0xc0);
                    npcEntryFromSetupEnemy(0, &v5, 0xe, lbl_8042a988);
                }
                {
                    EvtNpcVec3 v6 = *(const EvtNpcVec3 *)(vecBase + 0xcc);
                    npcEntryFromSetupEnemy(0, &v6, 0xf, lbl_8042a988);
                }
                {
                    EvtNpcVec3 v7 = *(const EvtNpcVec3 *)(vecBase + 0xd8);
                    npcEntryFromSetupEnemy(0, &v7, 0xa, lbl_8042a988);
                }
            }
            if (strcmp(mapName, lbl_80330f4c + 0x1ac) == 0) {
                EvtNpcVec3 v8 = *(const EvtNpcVec3 *)(vecBase + 0xe4);
                npcEntryFromSetupEnemy(0, &v8, 0x22, lbl_8042a988);
            }
        }
    }
    switch (*(s8 *)(evt + 0xd)) {
        case 1:
            if (*(u32 *)gp & 8U) {
                *(s8 *)(evt + 0xd) = 3;
                break;
            }
            *(s8 *)(evt + 0xd) += 1;
            if (npcReadSetupFile(mapName, 1) != 0) {
                *(s8 *)(evt + 0xd) = 3;
            }
            break;
        case 2:
            if (npcReadSetupFile(mapName, 0) != 0) {
                *(s8 *)(evt + 0xd) = 3;
            }
            break;
        case 3:
            if (npcAreOnSpawnEvtsDone() != 0) {
                func_801be6cc();
                return 2;
            }
            break;
    }
    return 0;
}


extern void *npcNameToPtr(const char *name);
extern void *npcNameToPtr_NoAssert(const char *name);

u8 *evtNpcNameToPtr(EvtEntry *evt, const char *name);
u8 *evtNpcNameToPtr(EvtEntry *evt, const char *name) {
    if (strcmp(name, lbl_80330f4c) == 0) {
        return *(u8 **)((u8 *)evt + 0x168);
    }
    if (strcmp(name, lbl_80330f4c + 3) == 0) {
        return (u8 *)marioGetPtr();
    }
    if (strcmp(name, lbl_80330f4c + 0xa) == 0) {
        return *(u8 **)(*(u8 **)((u8 *)evt + 0x168) + 0x730);
    }
    if (strcmp(name, lbl_80330f4c + 0x11) == 0) {
        return *(u8 **)(*(u8 **)((u8 *)evt + 0x168) + 0x734);
    }
    if (strcmp(name, lbl_80330f4c + 0x19) == 0) {
        return *(u8 **)(*(u8 **)((u8 *)evt + 0x168) + 0x738);
    }
    if (strcmp(name, lbl_80330f4c + 0x21) == 0) {
        return *(u8 **)(*(u8 **)((u8 *)evt + 0x168) + 0x73c);
    }
    if (strcmp(name, lbl_80330f4c + 0x29) == 0) {
        return *(u8 **)(*(u8 **)((u8 *)evt + 0x168) + 0x740);
    }
    if (strcmp(name, lbl_80330f4c + 0x31) != 0) {
        return (u8 *)npcNameToPtr(name);
    }
    return (u8 *)marioGetPtr();
}

u8 *evtNpcNameToPtr_NoAssert(EvtEntry *evt, const char *name);
u8 *evtNpcNameToPtr_NoAssert(EvtEntry *evt, const char *name) {
    if (name == NULL) {
        return NULL;
    }
    if (strcmp(name, lbl_80330f4c) == 0) {
        return *(u8 **)((u8 *)evt + 0x168);
    }
    if (strcmp(name, lbl_80330f4c + 3) == 0) {
        return (u8 *)marioGetPtr();
    }
    if (strcmp(name, lbl_80330f4c + 0x31) == 0) {
        return (u8 *)marioGetPtr();
    }
    if (strcmp(name, lbl_80330f4c + 0xa) == 0) {
        return *(u8 **)(*(u8 **)((u8 *)evt + 0x168) + 0x730);
    }
    if (strcmp(name, lbl_80330f4c + 0x11) == 0) {
        return *(u8 **)(*(u8 **)((u8 *)evt + 0x168) + 0x734);
    }
    if (strcmp(name, lbl_80330f4c + 0x19) == 0) {
        return *(u8 **)(*(u8 **)((u8 *)evt + 0x168) + 0x738);
    }
    if (strcmp(name, lbl_80330f4c + 0x21) == 0) {
        return *(u8 **)(*(u8 **)((u8 *)evt + 0x168) + 0x73c);
    }
    if (strcmp(name, lbl_80330f4c + 0x29) != 0) {
        return (u8 *)npcNameToPtr_NoAssert(name);
    }
    return *(u8 **)(*(u8 **)((u8 *)evt + 0x168) + 0x740);
}


extern s16 func_801cc134(void *npc);
extern void npcSfxOn(void *npc, const char *name, void *pos);
s32 func_8010a5ec(EvtEntry *evt, s32 isFirstCall);
s32 func_8010a5ec(EvtEntry *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    u8 *npc = (u8 *)evtNpcNameToPtr(evt, (const char *)evtGetValue(evt, args[0]));
    u8 *tribe;
    (void)isFirstCall;
    if (npc == NULL) {
        return 2;
    }
    tribe = (u8 *)npcGetTribe(*(s32 *)(npc + 0x49c));
    if (tribe == NULL) {
        return 2;
    }
    if (func_801cc134(npc) < 0 || npcGetKillXp(npc) < 0) {
        npcSfxOn(npc, lbl_80330f4c + 0x213, npc + 0x2a0);
    }
    switch (*(s32 *)(npc + 0x1c)) {
        case 7:
            if (*(const char **)(tribe + 0x20) != NULL) {
                npcSfxOn(npc, *(const char **)(tribe + 0x20), npc + 0x2a0);
            }
            break;
        case 10:
            if (*(const char **)(tribe + 0x24) != NULL) {
                npcSfxOn(npc, *(const char **)(tribe + 0x24), npc + 0x2a0);
            }
            break;
        case 11:
        case 12:
        case 13:
        case 15:
            if (*(const char **)(tribe + 0x34) != NULL) {
                npcSfxOn(npc, *(const char **)(tribe + 0x34), npc + 0x2a0);
            }
            break;
        case 17:
            if (*(const char **)(tribe + 0x28) != NULL) {
                npcSfxOn(npc, *(const char **)(tribe + 0x28), npc + 0x2a0);
            }
            break;
        case 29:
            if (*(const char **)(tribe + 0x2c) != NULL) {
                npcSfxOn(npc, *(const char **)(tribe + 0x2c), npc + 0x2a0);
            }
            break;
        case 4:
            if (*(const char **)(tribe + 0x30) != NULL) {
                npcSfxOn(npc, *(const char **)(tribe + 0x30), npc + 0x2a0);
            }
            break;
        case 31:
            npcSfxOn(npc, lbl_80330f4c + 0x225, npc + 0x2a0);
            break;
    }
    return 2;
}

extern s32 marioCheck3d(void);

s32 evt_npc_check_3d(EvtEntry *evt, s32 isFirstCall);
s32 evt_npc_check_3d(EvtEntry *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    const char *name = (const char *)evtGetValue(evt, args[0]);
    s32 outVar = args[1];
    (void)isFirstCall;
    if (strcmp(name, lbl_80330f4c + 3) == 0) {
        evtNpcNameToPtr(evt, name);
        s32 val;
        switch (marioCheck3d()) {
            case 1:
                val = 1;
                break;
            case 0:
            default:
                val = 0;
                break;
        }
        evtSetValue(evt, outVar, val);
    } else if (strcmp(name, lbl_80330f4c + 0x17c) == 0) {
        if (*(s32 *)((u8 *)camGetPtr(5) + 0x158) == 1) {
            evtSetValue(evt, outVar, 0);
        } else {
            evtSetValue(evt, outVar, 1);
        }
    } else {
        u8 *npc = (u8 *)evtNpcNameToPtr(evt, name);
        evtSetValue(evt, outVar, *(s32 *)(npc + 0x2ec));
    }
    return 2;
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern f32 func_80053cc8(void *);
extern void func_801d2028(void);
extern u8 lbl_80330da0[];

s32 evt_npc_set_position(EvtEntry *entry, bool firstRun);
s32 evt_npc_add_flip_part(EvtEntry *entry, bool firstRun);

s32 evt_npc_set_position(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtVar *args = entry->pCurData;
    const char *name = (const char *)evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    if (strcmp(name, lbl_80330f4c + 3) == 0 || strcmp(name, lbl_80330f4c + 0x31) == 0) {
        u8 *npc = evtNpcNameToPtr(entry, name);
        *(f32 *)(npc + 0x5c) = x;
        *(f32 *)(npc + 0x60) = y;
        *(f32 *)(npc + 0x64) = z;
    } else {
        u8 *npc = evtNpcNameToPtr(entry, name);
        *(f32 *)(npc + 0x2a0) = x;
        *(f32 *)(npc + 0x2a4) = y;
        *(f32 *)(npc + 0x2a8) = z;
        if (*(u32 *)(npc + 0x10) & 0x4000U) {
            *(u32 *)(npc + 0x10) &= ~0x4000U;
            *(f32 *)(npc + 0x3c8) = func_80053cc8(npc + 0x2a0);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_add_flip_part(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtVar *args = entry->pCurData;
    const char *name = (const char *)evtGetValue(entry, args[0]);
    u8 *npc = evtNpcNameToPtr(entry, name);
    u8 *part;
    *(void **)(npc + 0x6b0) = (void *)func_801d2028;
    part = (u8 *)npcAddPart(npc, (void *)lbl_80330da0);
    *(f32 *)(part + 0x37c) = 2.0f;
    *(f32 *)(part + 0x380) = 0.0f;
    *(u32 *)(npc + 0x6f4) = *(u32 *)(part + 0x4c);
    *(f32 *)(part + 0x3c) = *(f32 *)(npc + 0x3a0);
    *(f32 *)(part + 0x40) = *(f32 *)(npc + 0x39c);
    *(f32 *)(part + 0x44) = *(f32 *)(npc + 0x3a4);
    *(u32 *)(npc + 0x10) |= 0x4000U;
    *(u32 *)(npc + 8) |= 0x10000U;
    *(u32 *)(npc + 0xc) |= 0x04000000U;
    return EVT_RET_CONTINUE;
}

}

extern "C" {
extern f32 angleABf(f32, f32, f32, f32);
s32 func_80101328(EvtEntry *entry, bool firstRun);

s32 func_80101328(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    EvtVar *args = entry->pCurData;
    const char *n1 = (const char *)evtGetValue(entry, args[0]);
    const char *n2 = (const char *)evtGetValue(entry, args[1]);
    EvtVar outVar = args[2];
    u8 *npc1 = evtNpcNameToPtr(entry, n1);
    Vec3 diff, p1, p2;
    if (strcmp(n2, lbl_80330f4c + 0x31) == 0 || strcmp(n2, lbl_80330f4c + 3) == 0) {
        u8 *mp = (u8 *)marioGetPtr();
        p2.x = *(f32 *)(mp + 0x5c);
        p2.y = *(f32 *)(mp + 0x60);
        p2.z = *(f32 *)(mp + 0x64);
    } else {
        u8 *npc2 = evtNpcNameToPtr(entry, n2);
        p2.x = *(f32 *)(npc2 + 0x2a0);
        p2.y = *(f32 *)(npc2 + 0x2a4);
        p2.z = *(f32 *)(npc2 + 0x2a8);
    }
    p1.x = *(f32 *)(npc1 + 0x2a0);
    p1.y = *(f32 *)(npc1 + 0x2a4);
    p1.z = *(f32 *)(npc1 + 0x2a8);
    PSVECSubtract(&p2, &p1, &diff);
    evtSetFloat(entry, outVar, angleABf(0.0f, 0.0f, diff.x, diff.z));
    return EVT_RET_CONTINUE;
}

extern u8 * guideGetWork(void);
extern u8 * fairyIdToPtr(s32 id);
extern u8 lbl_8041be58[];
extern u8 lbl_8041c090[];
extern s32 func_8014abf8(void);

s32 func_800fe92c(EvtEntry * entry, bool firstRun);
void func_8010144c(EvtEntry * entry, u32 flags, u8 * npc, const char * targetName, f32 * outDx, f32 * outDz, s32 * outSameDir);
s32 evt_npc_teleport_effect(EvtEntry * entry, bool firstRun);
s32 func_80101f48(EvtEntry * entry, bool firstRun);
s32 func_80100df8(EvtEntry * entry, bool firstRun);

s32 func_800fe92c(EvtEntry * entry, bool firstRun) {
    (void)firstRun;
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    EvtVar a1 = args[1];
    f32 x = evtGetFloat(entry, a1);
    EvtVar a2 = args[2];
    f32 y = evtGetFloat(entry, a2);
    EvtVar a3 = args[3];
    f32 z = evtGetFloat(entry, a3);
    if (strcmp(name, lbl_80330f4c + 0x31) == 0 || strcmp(name, lbl_80330f4c + 3) == 0) {
        u8 * mp = marioGetPtr();
        if (a1 != NPC_NULLPTR) *(f32 *)(mp + 0xa4) = x;
        if (a2 != NPC_NULLPTR) *(f32 *)(mp + 0xa8) = y;
        if (a3 != NPC_NULLPTR) *(f32 *)(mp + 0xac) = z;
    } else {
        u8 * npc = evtNpcNameToPtr(entry, name);
        if (npc == NULL) {
            return 2;
        }
        if (a1 != NPC_NULLPTR) *(f32 *)(npc + 0xd8) = x;
        if (a2 != NPC_NULLPTR) *(f32 *)(npc + 0xdc) = y;
        if (a3 != NPC_NULLPTR) *(f32 *)(npc + 0xe0) = z;
    }
    return 2;
}

#pragma dont_inline on
void func_8010144c(EvtEntry * entry, u32 flags, u8 * npc, const char * targetName, f32 * outDx, f32 * outDz, s32 * outSameDir) {
    f32 dx, dz;
    s32 dir, cur;
    if (strcmp(targetName, lbl_80330f4c + 0x31) == 0 || strcmp(targetName, lbl_80330f4c + 3) == 0) {
        u8 * mp;
        *(s32 *)((u8 *)entry + 0x74) = 0;
        mp = marioGetPtr();
        *(void **)((u8 *)entry + 0x78) = mp;
        dx = *(f32 *)(mp + 0x5c) - *(f32 *)(npc + 0x2a0);
        dz = *(f32 *)(mp + 0x64) - *(f32 *)(npc + 0x2a8);
    } else {
        u8 * t;
        *(s32 *)((u8 *)entry + 0x74) = 1;
        t = evtNpcNameToPtr(entry, targetName);
        *(void **)((u8 *)entry + 0x78) = t;
        dx = *(f32 *)(t + 0x2a0) - *(f32 *)(npc + 0x2a0);
        dz = *(f32 *)(t + 0x2a8) - *(f32 *)(npc + 0x2a8);
    }
    if (*(s32 *)(npc + 0x2ec) == 0) {
        dir = (dx >= 0.0f) ? 1 : -1;
    } else {
        dir = (dz >= 0.0f) ? 1 : -1;
    }
    cur = *(s32 *)(npc + 0x508);
    if (flags & 4U) cur = -1;
    if (flags & 8U) cur = 1;
    *outDx = dx;
    *outDz = dz;
    *outSameDir = (cur == dir);
}
#pragma dont_inline off

s32 evt_npc_teleport_effect(EvtEntry * entry, bool firstRun) {
    EvtVar * args = entry->pCurData;
    s32 mode = evtGetValue(entry, args[0]);
    const char * name = (const char *)evtGetValue(entry, args[1]);
    u8 * mp = NULL;
    u8 * guide = NULL;
    u8 * fairy = NULL;
    u8 * npc = NULL;
    s32 kind;

    if (strcmp(name, lbl_80330f4c + 0x31) == 0) {
        mp = marioGetPtr();
        kind = 0;
    } else if (strcmp(name, lbl_80330f4c + 0x23d) == 0) {
        guide = guideGetWork();
        kind = 1;
    } else if (strcmp(name, lbl_80330f4c + 0x243) == 0) {
        fairy = fairyIdToPtr(0);
        kind = 2;
    } else {
        npc = evtNpcNameToPtr(entry, name);
        kind = 3;
    }

    if (firstRun) {
        if (mp == NULL && npc == NULL && guide == NULL && fairy == NULL) {
            return 2;
        }
        if (mode != 0) {
            u8 * ev = (u8 *)evtEntry((EvtScriptCode *)lbl_8041be58, 0, 0);
            *(const char **)(ev + 0x98) = name;
            *(s32 *)(ev + 0x9c) = kind;
            *(s32 *)((u8 *)entry + 0x74) = *(s32 *)(ev + 0x158);
            if (mp != NULL) *(f32 *)(mp + 0xbc) = 0.0f;
            if (guide != NULL) *(f32 *)(guide + 0x64) = 0.0f;
            if (fairy != NULL) *(f32 *)(fairy + 0x80) = 0.0f;
            if (npc != NULL) *(f32 *)(npc + 0xe4) = 0.0f;
        } else {
            u8 * ev = (u8 *)evtEntry((EvtScriptCode *)lbl_8041c090, 0, 0);
            *(const char **)(ev + 0x98) = name;
            *(s32 *)(ev + 0x9c) = kind;
            *(s32 *)((u8 *)entry + 0x74) = *(s32 *)(ev + 0x158);
        }
    }
    return evtCheckID(*(s32 *)((u8 *)entry + 0x74)) ? 0 : 2;
}

s32 func_80101f48(EvtEntry * entry, bool firstRun) {
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    const char * targetName = (const char *)evtGetValue(entry, args[1]);
    f32 timeSec = (f32)evtGetValue(entry, args[2]) / 1000.0f;
    f32 speed = evtGetFloat(entry, args[3]);
    f32 stopDist = evtGetFloat(entry, args[4]);
    f32 turnRate = evtGetFloat(entry, args[5]);
    u32 flags = (u32)args[6];
    u8 flagByte = (u8)evtGetValue(entry, args[7]);
    u8 * npc = evtNpcNameToPtr(entry, name);
    Vec3 diff;
    f32 dx, dz;
    s32 sameDir;

    if (firstRun) {
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(s32 *)(npc + 0x568) = 0;
        func_8010144c(entry, flags, npc, targetName, &dx, &dz, &sameDir);
        *(f32 *)(npc + 0x3b4) = angleABf(dx, dz, 0.0f, 0.0f);
        *(f32 *)(npc + 0x3b8) = speed;
        if (speed == 0.0f) {
            return 2;
        }
        *(f32 *)(npc + 0x494) = timeSec;
        if (func_80101e60(npc, (s32 *)(npc + 0x568), stopDist, (f32)sqrt(dx * dx + dz * dz)) != 0) {
            *(f32 *)(npc + 0x3b8) = 0.0f;
            return 1;
        }
        func_801ca748(npc, npc + 0x5ac, flagByte);
        func_801ca768(npc, npc + 0x5ac, npc + 0x2a0);
        return 0;
    }

    func_801ca768(npc, npc + 0x5ac, npc + 0x2a0);
    {
        f32 dist = 1000.0f;
        if (!(*(u32 *)(npc + 0x46c) & 1U)) {
            if (*(s32 *)((u8 *)entry + 0x74) == 0) {
                u8 * mp = *(u8 **)((u8 *)entry + 0x78);
                *(f32 *)(npc + 0x488) = *(f32 *)(mp + 0x5c);
                *(f32 *)(npc + 0x48c) = *(f32 *)(mp + 0x60);
                *(f32 *)(npc + 0x490) = *(f32 *)(mp + 0x64);
            } else {
                u8 * t = *(u8 **)((u8 *)entry + 0x78);
                *(f32 *)(npc + 0x488) = *(f32 *)(t + 0x2a0);
                *(f32 *)(npc + 0x48c) = *(f32 *)(t + 0x2a4);
                *(f32 *)(npc + 0x490) = *(f32 *)(t + 0x2a8);
            }
            *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
            *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
            *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
            PSVECSubtract((Vec3 *)(npc + 0x488), (Vec3 *)(npc + 0x47c), &diff);
            dist = (f32)sqrt(diff.x * diff.x + diff.z * diff.z);
            {
                f32 targetAng = angleABf(diff.x, diff.z, 0.0f, 0.0f);
                f32 delta = compAngle(*(f32 *)(npc + 0x3b4), targetAng);
                if ((f32)__fabs(delta) <= turnRate * *(f32 *)(npc + 0x444)) {
                    *(f32 *)(npc + 0x3b4) = targetAng;
                } else {
                    if (delta > 0.0f) {
                        *(f32 *)(npc + 0x3b4) += turnRate * *(f32 *)(npc + 0x444);
                    } else {
                        *(f32 *)(npc + 0x3b4) -= turnRate * *(f32 *)(npc + 0x444);
                    }
                    *(f32 *)(npc + 0x3b4) = reviseAngle(*(f32 *)(npc + 0x3b4));
                }
            }
        }
        if (func_80101e60(npc, (s32 *)(npc + 0x568), stopDist, dist) != 0) {
            *(f32 *)(npc + 0x3b8) = 0.0f;
            func_801caab4(npc, npc + 0x5ac);
            return 1;
        }
        if (flags & 0x10000000U) {
            if (strcmp(targetName, lbl_80330f4c + 0x31) == 0 || strcmp(targetName, lbl_80330f4c + 3) == 0) {
                if (*(void **)(marioGetPtr() + 0x1c4) != NULL) {
                    *(s32 *)(npc + 0x568) = 11;
                    *(f32 *)(npc + 0x3b8) = 0.0f;
                    func_801caab4(npc, npc + 0x5ac);
                    return 1;
                }
            } else {
                if (*(void **)(*(u8 **)((u8 *)entry + 0x78) + 0x40c) != NULL) {
                    *(s32 *)(npc + 0x568) = 11;
                    *(f32 *)(npc + 0x3b8) = 0.0f;
                    func_801caab4(npc, npc + 0x5ac);
                    return 1;
                }
            }
        }
        if (flags & 0x20000000U) {
            if (func_8014abf8() == 0) {
                *(s32 *)(npc + 0x568) = 12;
                *(f32 *)(npc + 0x3b8) = 0.0f;
                func_801caab4(npc, npc + 0x5ac);
                return 1;
            }
            if (flags & 0x40000000U) {
                if (*(s32 *)(npc + 0x2ec) == 0) {
                    if (__fabsf(*(f32 *)(npc + 0x2a0) - *(f32 *)(marioGetPtr() + 0x5c)) >= 240.0f) {
                        *(s32 *)(npc + 0x568) = 13;
                        *(f32 *)(npc + 0x3b8) = 0.0f;
                        func_801caab4(npc, npc + 0x5ac);
                        return 1;
                    }
                }
            }
        }
        *(f32 *)(npc + 0x3f0) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * (f32)sin(0.01745329238474369f * *(f32 *)(npc + 0x3b4)));
        *(f32 *)(npc + 0x3f8) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * -(f32)cos(0.01745329238474369f * *(f32 *)(npc + 0x3b4)));
    }
    return 0;
}

s32 func_80100df8(EvtEntry * entry, bool firstRun) {
    EvtVar * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, *args++);
    s32 partId = evtGetValue(entry, *args++);
    f32 tx = evtGetFloat(entry, *args++);
    f32 ty = evtGetFloat(entry, *args++);
    f32 tz = evtGetFloat(entry, *args++);
    f32 timeSec = (f32)evtGetValue(entry, *args++) / 1000.0f;
    f32 speed = evtGetFloat(entry, *args++);
    f32 height = evtGetFloat(entry, *args++);
    s32 mode = evtGetValue(entry, *args++);
    u32 flags = (u32)*args++;
    u8 * part = npcGetPartById(evtNpcNameToPtr(entry, name), partId);
    f32 peakH = height;
    Vec3 diff;

    if (firstRun) {
        f32 dist, dy;
        *(s32 *)(part + 0x2e8) = 0;
        *(s32 *)(part + 0x304) = 0;
        *(s32 *)(part + 0x300) = 0;
        *(s32 *)(part + 0x30c) = 0;
        *(s32 *)(part + 0x308) = 0;
        *(f32 *)(part + 0x344) = tx;
        *(f32 *)(part + 0x348) = ty;
        *(f32 *)(part + 0x34c) = tz;
        *(f32 *)(part + 0x338) = *(f32 *)(part + 8);
        *(f32 *)(part + 0x33c) = *(f32 *)(part + 0xc);
        *(f32 *)(part + 0x340) = *(f32 *)(part + 0x10);
        PSVECSubtract((Vec3 *)(part + 0x344), (Vec3 *)(part + 0x338), &diff);
        dist = (f32)sqrt(diff.x * diff.x + diff.z * diff.z);
        *(f32 *)(part + 0x320) = angleABf(0.0f, 0.0f, diff.x, diff.z);
        *(f32 *)(part + 0x324) = speed;
        *(f32 *)(part + 0x328) = 0.0f;
        *(f32 *)(part + 0x330) = 0.0f;
        *(f32 *)(part + 0x350) = 0.0f;
        *(f32 *)(part + 0x354) = 1.0f;
        dy = *(f32 *)(part + 0x348) - *(f32 *)(part + 0x33c);
        if (height) {
            if (dy > 0.0f) {
                peakH = height + dy;
            }
            *(f32 *)(part + 0x350) = 0.0f;
            switch (mode) {
                case 0:
                    if (timeSec == 0.0f) {
                        *(f32 *)(part + 0x350) = height;
                    } else {
                        f32 t;
                        if (*(f32 *)(part + 0x324) > 0.1) {
                            t = dist / *(f32 *)(part + 0x324);
                            if (t == 0.0f) {
                                t = timeSec;
                            }
                        } else {
                            *(f32 *)(part + 0x324) = dist / timeSec;
                            t = timeSec;
                        }
                        if (t == 0.0f) {
                            t = 1.0f;
                        }
                        {
                            f32 halfT = 0.5f * t;
                            *(f32 *)(part + 0x350) = -((-686.0f * *(f32 *)(part + 0x358)) * t * t) / t;
                            {
                                f32 h = *(f32 *)(part + 0x350) * halfT + ((-686.0f * *(f32 *)(part + 0x358)) * halfT * halfT);
                                if (h != 0.0f) {
                                    *(f32 *)(part + 0x354) = peakH / h;
                                }
                            }
                        }
                    }
                    break;
                case 1:
                    if (timeSec == 0.0f) {
                        *(f32 *)(part + 0x350) = height;
                    } else {
                        f32 halfT = 0.5f * timeSec;
                        *(f32 *)(part + 0x350) = -((-686.0f * *(f32 *)(part + 0x358)) * timeSec * timeSec) / timeSec;
                        {
                            f32 h = *(f32 *)(part + 0x350) * halfT + ((-686.0f * *(f32 *)(part + 0x358)) * halfT * halfT);
                            if (h != 0.0f) {
                                *(f32 *)(part + 0x354) = peakH / h;
                            }
                        }
                    }
                    break;
                default:
                    __assert2(lbl_80330f4c + 0x37, 0x7c4, lbl_80330f4c + 0x41, lbl_80330f4c + 0x43);
                    return 1;
            }
        } else {
            if (dy >= 0.0f) {
                return 1;
            }
            switch (mode) {
                case 0:
                    if (*(f32 *)(part + 0x324) > 0.1) {
                        if (timeSec > 0.0f) {
                            timeSec = timeSec;
                        } else {
                            timeSec = dist / *(f32 *)(part + 0x324);
                        }
                        if (timeSec > 0.0f) {
                            *(f32 *)(part + 0x354) = dy / (timeSec * ((-686.0f * *(f32 *)(part + 0x358)) * timeSec));
                        } else {
                            *(f32 *)(part + 0x354) = 1.0f;
                        }
                    } else if (timeSec > 0.0f) {
                        *(f32 *)(part + 0x358) = (dy / (timeSec * timeSec)) / -686.0f;
                    }
                    break;
                case 1:
                    break;
                default:
                    __assert2(lbl_80330f4c + 0x37, 0x7f1, lbl_80330f4c + 0x41, lbl_80330f4c + 0x43);
                    return 1;
            }
        }
        return 0;
    }

    if ((flags & 0x10U) && *(s32 *)(part + 0x360) != 0) {
        *(f32 *)(part + 0x320) = reviseAngle(180.0f + *(f32 *)(part + 0x320));
    }
    *(f32 *)(part + 0x32c) += *(f32 *)(part + 0x318) * (*(f32 *)(part + 0x324) * (f32)sin(0.01745329238474369f * *(f32 *)(part + 0x320)));
    *(f32 *)(part + 0x334) += *(f32 *)(part + 0x318) * (*(f32 *)(part + 0x324) * -(f32)cos(0.01745329238474369f * *(f32 *)(part + 0x320)));
    if ((flags & 4U) && *(s32 *)(part + 0x360) != 0) {
        *(s32 *)(part + 0x2e8) = 1;
    }
    if (*(u32 *)(part + 0x38) & 1U) {
        return 0;
    }
    *(f32 *)(part + 0x324) = 0.0f;
    *(f32 *)(part + 0x350) = 0.0f;
    *(f32 *)(part + 0x354) = 1.0f;
    *(f32 *)(part + 0x358) = 1.0f;
    return 1;
}



s32 func_80105bdc(EvtEntry * evt, s32 isFirstCall);
s32 evt_npc_glide_to(EvtEntry * evt, s32 isFirstCall);
s32 func_8010b550(EvtEntry * evt, s32 isFirstCall);

s32 func_80105bdc(EvtEntry * evt, s32 isFirstCall) {
    (void)isFirstCall;
    s32 * args = evt->pCurData;
    s32 mode = evtGetValue(evt, args[0]);
    const char * name1 = (const char *)evtGetValue(evt, args[1]);
    f32 arg1f = evtGetFloat(evt, args[1]);
    evtGetValue(evt, args[1]);
    f32 arg2f = evtGetFloat(evt, args[2]);
    s32 part1 = evtGetValue(evt, args[2]);
    const char * name2 = (const char *)evtGetValue(evt, args[3]);
    f32 arg3f = evtGetFloat(evt, args[3]);
    evtGetValue(evt, args[3]);
    f32 arg4f = evtGetFloat(evt, args[4]);
    s32 part2 = evtGetValue(evt, args[4]);
    s32 outVar = args[5];
    f32 x1 = 0.0f;
    f32 y1 = 0.0f;
    f32 x2 = 0.0f;
    f32 y2 = 0.0f;
    s32 is3d = 0;
    u8 * ptr;

    switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
        case 7:
            ptr = (u8 *)evtNpcNameToPtr(evt, name1);
            if (strcmp(name1, lbl_80330f4c + 3) == 0) {
                if (marioCheck3d() == 1) {
                    is3d = 1;
                }
            } else {
                is3d = *(s32 *)(ptr + 0x2ec);
            }
            break;
    }

    switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
            ptr = (u8 *)evtNpcNameToPtr(evt, name1);
            if (part1 == 0) {
                if (strcmp(name1, lbl_80330f4c + 3) == 0) {
                    x1 = *(f32 *)(ptr + 0x5c);
                    y1 = *(f32 *)(ptr + 0x64);
                } else {
                    x1 = *(f32 *)(ptr + 0x2a0);
                    y1 = *(f32 *)(ptr + 0x2a8);
                }
            } else {
                u8 * p = (u8 *)npcGetPartById(ptr, part1);
                x1 = *(f32 *)(p + 8);
                y1 = *(f32 *)(p + 0x10);
            }
            break;
        case 6:
            ptr = (u8 *)evtNpcNameToPtr(evt, name1);
            if (part1 == 0) {
                if (strcmp(name1, lbl_80330f4c + 3) == 0) {
                    x1 = *(f32 *)(ptr + 0x5c);
                    y1 = *(f32 *)(ptr + 0x60);
                } else {
                    x1 = *(f32 *)(ptr + 0x2a0);
                    y1 = *(f32 *)(ptr + 0x2a4);
                }
            } else {
                u8 * p = (u8 *)npcGetPartById(ptr, part1);
                x1 = *(f32 *)(p + 8);
                y1 = *(f32 *)(p + 0xc);
            }
            break;
        case 7:
            ptr = (u8 *)evtNpcNameToPtr(evt, name1);
            if (part1 == 0) {
                if (strcmp(name1, lbl_80330f4c + 3) == 0) {
                    x1 = *(f32 *)(ptr + 0x64);
                    y1 = *(f32 *)(ptr + 0x60);
                } else {
                    x1 = *(f32 *)(ptr + 0x2a8);
                    y1 = *(f32 *)(ptr + 0x2a4);
                }
            } else {
                u8 * p = (u8 *)npcGetPartById(ptr, part1);
                x1 = *(f32 *)(p + 0x10);
                y1 = *(f32 *)(p + 0xc);
            }
            break;
        case 4:
        case 5:
            x1 = arg1f;
            y1 = arg2f;
            break;
        case 8:
        case 9:
            x1 = arg1f;
            y1 = arg2f;
            break;
    }

    switch (mode) {
        case 0:
        case 2:
        case 4: {
            u8 * ptr2 = (u8 *)evtNpcNameToPtr(evt, name2);
            if (part2 == 0) {
                if (strcmp(name2, lbl_80330f4c + 3) == 0) {
                    x2 = *(f32 *)(ptr2 + 0x5c);
                    y2 = *(f32 *)(ptr2 + 0x64);
                } else {
                    x2 = *(f32 *)(ptr2 + 0x2a0);
                    y2 = *(f32 *)(ptr2 + 0x2a8);
                }
            } else {
                u8 * p = (u8 *)npcGetPartById(ptr2, part2);
                x2 = *(f32 *)(p + 8);
                y2 = *(f32 *)(p + 0x10);
            }
            break;
        }
        case 6:
        case 8:
            ptr = (u8 *)evtNpcNameToPtr(evt, name2);
            if (part2 == 0) {
                if (strcmp(name2, lbl_80330f4c + 3) == 0) {
                    x2 = *(f32 *)(ptr + 0x5c);
                    y2 = *(f32 *)(ptr + 0x60);
                } else {
                    x2 = *(f32 *)(ptr + 0x2a0);
                    y2 = *(f32 *)(ptr + 0x2a4);
                }
            } else {
                u8 * p = (u8 *)npcGetPartById(ptr, part2);
                x2 = *(f32 *)(p + 8);
                y2 = *(f32 *)(p + 0xc);
            }
            break;
        case 7:
        case 9:
            ptr = (u8 *)evtNpcNameToPtr(evt, name2);
            if (part2 == 0) {
                if (strcmp(name2, lbl_80330f4c + 3) == 0) {
                    x2 = *(f32 *)(ptr + 0x64);
                    y2 = *(f32 *)(ptr + 0x60);
                } else {
                    x2 = *(f32 *)(ptr + 0x2a8);
                    y2 = *(f32 *)(ptr + 0x2a4);
                }
            } else {
                u8 * p = (u8 *)npcGetPartById(ptr, part2);
                x2 = *(f32 *)(p + 0x10);
                y2 = *(f32 *)(p + 0xc);
            }
            break;
        case 1:
        case 3:
        case 5:
            x2 = arg3f;
            y2 = arg4f;
            break;
    }

    switch (mode) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            evtSetFloat(evt, outVar, angleABf(x1, y1, x2, y2));
            break;
        case 2:
        case 3:
            if (is3d == 0) {
                if (x2 >= x1) {
                    evtSetValue(evt, outVar, 1);
                } else {
                    evtSetValue(evt, outVar, -1);
                }
            } else {
                if (y2 >= y1) {
                    evtSetValue(evt, outVar, 1);
                } else {
                    evtSetValue(evt, outVar, -1);
                }
            }
            break;
    }

    return 2;
}

s32 evt_npc_glide_to(EvtEntry * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    const char * name = (const char *)evtGetValue(evt, args[0]);
    f32 x = evtGetFloat(evt, args[1]);
    f32 y = evtGetFloat(evt, args[2]);
    f32 z = evtGetFloat(evt, args[3]);
    f32 timeSec = (f32)evtGetValue(evt, args[4]) / 1000.0f;
    f32 speed = evtGetFloat(evt, args[5]);
    f32 arcHeight = evtGetFloat(evt, args[6]);
    s32 intplType = evtGetValue(evt, args[7]);
    u32 flags = (u32)args[8];
    u8 flagByte = (u8)evtGetValue(evt, args[9]);
    u8 * npc = (u8 *)evtNpcNameToPtr(evt, name);

    if (isFirstCall != 0) {
        f32 diff[3];
        f32 dist;
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(f32 *)(npc + 0x440) = 0.0f;
        *(s32 *)((u8 *)evt + 0x74) = 0;
        *(s32 *)((u8 *)evt + 0x78) = 1;
        *(s32 *)(npc + 0x568) = 0;
        *(f32 *)(npc + 0x488) = x;
        *(f32 *)(npc + 0x48c) = y;
        *(f32 *)(npc + 0x490) = z;
        *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
        ((void (*)(const void *, const void *, void *))PSVECSubtract)((const Vec3 *)(npc + 0x488), (const Vec3 *)(npc + 0x47c), (Vec3 *)diff);
        dist = (f32)sqrt((f64)(diff[2] * diff[2] + (diff[0] * diff[0] + diff[1] * diff[1])));
        if (timeSec <= 0.0f) {
            if (speed == 0.0f) {
                return 1;
            }
            if (dist == 0.0f) {
                return 1;
            }
            timeSec = dist / speed;
        } else if (speed <= 0.0f) {
            timeSec = timeSec;
        } else {
            if (dist == 0.0f) {
                return 1;
            }
            ((void (*)(const void *, void *))PSVECNormalize)((const Vec3 *)diff, (Vec3 *)diff);
            ((void (*)(const void *, void *, f32))PSVECScale)((const Vec3 *)diff, (Vec3 *)diff, timeSec * speed);
            ((void (*)(const void *, const void *, void *))PSVECAdd)((const Vec3 *)(npc + 0x47c), (const Vec3 *)diff, (Vec3 *)(npc + 0x488));
        }
        *(f32 *)(npc + 0x494) = timeSec;
        if (0.0f == *(f32 *)(npc + 0x494)) {
            __assert2(lbl_80330f4c + 0x37, 0xb50, lbl_80330f4c + 0x5b, lbl_80330f4c + 0x6a);
        }
        *(f32 *)(npc + 0x3b8) = 0.0f;
        func_801ca748(npc, npc + 0x5ac, flagByte);
        return 0;
    }

    if (*(f32 *)(npc + 0x444) > 0.0f) {
        *(s32 *)((u8 *)evt + 0x74) += 1;
    }
    func_801ca768(npc, npc + 0x5ac, npc + 0x2a0);

    if ((flags & 1U) && *(s32 *)(npc + 0x408) != 0) {
        *(s32 *)(npc + 0x568) = 1;
        func_801caab4(npc, npc + 0x5ac);
        return 2;
    }
    if ((flags & 4U) && *(s32 *)(npc + 0x40c) != 0) {
        *(s32 *)(npc + 0x568) = 2;
        func_801caab4(npc, npc + 0x5ac);
        return 2;
    }
    if (flags & 8U) {
        if (!(*(u32 *)(npc + 0x10) & 0x10000000U) && *(s32 *)(npc + 0x58c) == 0 && *(s32 *)(npc + 0x590) == 0) {
            *(s32 *)((u8 *)evt + 0x78) = 0;
        }
        if (func_80176a10() == 0 && *(f32 *)(marioGetPtr() + 0x48) == 0.0f) {
            if ((*(u32 *)(npc + 0x10) & 0x10000000U) ||
                (*(s32 *)(npc + 0x58c) != 0 && *(s32 *)((u8 *)evt + 0x78) == 0) ||
                (*(s32 *)(npc + 0x590) != 0 && *(s32 *)((u8 *)evt + 0x78) == 0)) {
                *(s32 *)(npc + 0x568) = 9;
                func_801caab4(npc, npc + 0x5ac);
                return 2;
            }
        }
    }
    if ((flags & 0x10U) && *(s32 *)(npc + 0x410) != 0) {
        *(s32 *)(npc + 0x568) = 10;
        func_801caab4(npc, npc + 0x5ac);
        return 2;
    }
    if ((flags & 0x2000U) && *(s32 *)(npc + 0x2ec) == 0 && *(s32 *)(camGetPtr(5) + 0x158) == 1) {
        if (*(u32 *)(npc + 0x46c) & 0x400U) {
            *(u32 *)(npc + 0x46c) &= ~0x400U;
            if (*(s32 *)((u8 *)evt + 0x74) > 5) {
                *(s32 *)(npc + 0x568) = 5;
                func_801caab4(npc, npc + 0x5ac);
                return 2;
            }
        }
    }

    {
        f32 elapsed = *(f32 *)(npc + 0x440);
        s32 done = 0;
        f32 limit = *(f32 *)(npc + 0x494);
        f32 dt = *(f32 *)(npc + 0x444);
        f32 t1, t0, p1, p0, dp;

        if (elapsed >= limit) {
            done = 1;
            if (elapsed > limit) {
                dt += (limit - elapsed);
                if (dt <= 0.0f) {
                    func_801caab4(npc, npc + 0x5ac);
                    return 2;
                }
            }
        }

        t1 = elapsed / *(f32 *)(npc + 0x494);
        t0 = (elapsed - dt) / *(f32 *)(npc + 0x494);
        if (t1 < 0.0f || t0 < 0.0f) {
            return 0;
        }
        p1 = _intplGetFloat(intplType, t1);
        p0 = _intplGetFloat(intplType, t0);
        dp = p1 - p0;
        if (!(dp >= 0.0f)) {
            __assert2(lbl_80330f4c + 0x37, 0xbbc, lbl_80330f4c + 0x88, lbl_80330f4c + 0x9b,
                      (f64)p1, (f64)p0, (f64)elapsed, (f64)dt, (f64)*(f32 *)(npc + 0x494),
                      (f64)t1, (f64)p1, (f64)t0, (f64)p0);
        }
        {
            f32 ddx = *(f32 *)(npc + 0x488) - *(f32 *)(npc + 0x47c);
            f32 ddz = *(f32 *)(npc + 0x490) - *(f32 *)(npc + 0x484);
            f32 ddy;
            *(f32 *)(npc + 0x3f0) += ddx * dp;
            *(f32 *)(npc + 0x3f8) += ddz * dp;
            ddy = *(f32 *)(npc + 0x48c) - *(f32 *)(npc + 0x480);
            if (*(f32 *)(npc + 0x3b8) <= 0.0f) {
                *(f32 *)(npc + 0x3f4) += ddy * dp;
        } else {
            f32 dir[3];
            ((void (*)(const void *, const void *, void *))PSVECSubtract)((const Vec3 *)(npc + 0x488), (const Vec3 *)(npc + 0x47c), (Vec3 *)dir);
            ((void (*)(const void *, void *))PSVECNormalize)((const Vec3 *)dir, (Vec3 *)dir);
            *(f32 *)(npc + 0x3f4) += dir[1] * (*(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444));
        }
        }
        {
            f32 s0 = (f32)sin((f64)(3.1415927410125732f * p0));
            f32 s1 = (f32)sin((f64)(3.1415927410125732f * p1));
            *(f32 *)(npc + 0x3f4) += arcHeight * s1 - arcHeight * s0;
        }
        if (done != 0) {
            func_801caab4(npc, npc + 0x5ac);
            return 1;
        }
    }
    return 0;
}

s32 func_8010b550(EvtEntry * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    const char * name = (const char *)evtGetValue(evt, args[0]);
    f32 dx = evtGetFloat(evt, args[1]);
    f32 dy = evtGetFloat(evt, args[2]);
    f32 dz = evtGetFloat(evt, args[3]);
    f32 timeSec = (f32)evtGetValue(evt, args[4]) / 1000.0f;
    f32 speed = evtGetFloat(evt, args[5]);
    f32 height = evtGetFloat(evt, args[6]);
    s32 mode = evtGetValue(evt, args[7]);
    u32 flags = (u32)args[8];
    u8 flagByte = (u8)evtGetValue(evt, args[9]);
    u8 * npc = (u8 *)evtNpcNameToPtr(evt, name);
    f32 peakH = height;
    f32 vec[3];
    f32 mtx[3][4];

    if (npc == NULL) {
        return 2;
    }

    ((void (*)(void *, char, f32))PSMTXRotRad)(mtx, 'z', 0.01745329238474369f * *(f32 *)(npc + 0x618));

    if (isFirstCall != 0) {
        f32 dist;
        f32 yDiff;
        *(s32 *)((u8 *)evt + 0x78) = 1;
        *(s32 *)(npc + 0x568) = 0;
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(s32 *)(npc + 0x41c) = 0;
        *(s32 *)(npc + 0x418) = 0;
        *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
        vec[0] = dx;
        vec[1] = dy;
        vec[2] = dz;
        ((void (*)(const void *, const void *, void *))PSVECAdd)((const Vec3 *)(npc + 0x47c), (const Vec3 *)vec, (Vec3 *)(npc + 0x488));
        dist = (f32)sqrt((f64)(vec[0] * vec[0] + vec[2] * vec[2]));
        *(f32 *)(npc + 0x3b4) = angleABf(0.0f, 0.0f, vec[0], vec[2]);
        *(f32 *)(npc + 0x3b8) = speed;
        *(f32 *)(npc + 0x494) = 0.0f;
        *(f32 *)(npc + 0x3f4) = 0.0f;
        *(f32 *)(npc + 0x3bc) = 0.0f;
        *(f32 *)(npc + 0x498) = 1.0f;
        yDiff = *(f32 *)(npc + 0x48c) - *(f32 *)(npc + 0x480);

        if (height) {
            if (yDiff > 0.0f) {
                peakH = height + yDiff;
            }
            *(f32 *)(npc + 0x3bc) = 0.0f;
            switch (mode) {
                case 0:
                    if (timeSec == 0.0f) {
                        *(f32 *)(npc + 0x3bc) = height;
                    } else {
                        f32 t;
                        if (*(f32 *)(npc + 0x3b8) > 0.1) {
                            t = dist / *(f32 *)(npc + 0x3b8);
                            if (t == 0.0f) {
                                t = timeSec;
                            }
                        } else {
                            *(f32 *)(npc + 0x3b8) = dist / timeSec;
                            t = timeSec;
                        }
                        if (t == 0.0f) {
                            t = 1.0f;
                        }
                        {
                            f32 halfT = 0.5f * t;
                            *(f32 *)(npc + 0x3bc) = -((-686.0f * *(f32 *)(npc + 0x470)) * t * t) / t;
                            {
                                f32 h = *(f32 *)(npc + 0x3bc) * halfT + ((-686.0f * *(f32 *)(npc + 0x470)) * halfT * halfT);
                                if (h != 0.0f) {
                                    *(f32 *)(npc + 0x498) = peakH / h;
                                }
                            }
                        }
                    }
                    break;
                case 1:
                    if (timeSec == 0.0f) {
                        *(f32 *)(npc + 0x3bc) = height;
                    } else {
                        f32 halfT = 0.5f * timeSec;
                        *(f32 *)(npc + 0x3bc) = -((-686.0f * *(f32 *)(npc + 0x470)) * timeSec * timeSec) / timeSec;
                        {
                            f32 h = *(f32 *)(npc + 0x3bc) * halfT + ((-686.0f * *(f32 *)(npc + 0x470)) * halfT * halfT);
                            if (h != 0.0f) {
                                *(f32 *)(npc + 0x498) = peakH / h;
                            }
                        }
                    }
                    break;
                default:
                    __assert2(lbl_80330f4c + 0x37, 0x249e, lbl_80330f4c + 0x41, lbl_80330f4c + 0x43);
                    return 1;
            }
        } else {
            if (yDiff >= 0.0f) {
                return 1;
            }
            switch (mode) {
                case 0:
                    if (*(f32 *)(npc + 0x3b8) > 0.1) {
                        if (timeSec > 0.0f) {
                            timeSec = timeSec;
                        } else {
                            timeSec = dist / *(f32 *)(npc + 0x3b8);
                        }
                        if (timeSec > 0.0f) {
                            *(f32 *)(npc + 0x498) = yDiff / (timeSec * ((-686.0f * *(f32 *)(npc + 0x470)) * timeSec));
                        } else {
                            *(f32 *)(npc + 0x498) = 1.0f;
                        }
                    } else if (timeSec > 0.0f) {
                        *(f32 *)(npc + 0x470) = (yDiff / (timeSec * timeSec)) / -686.0f;
                    }
                    break;
                case 1:
                    break;
                default:
                    __assert2(lbl_80330f4c + 0x37, 0x24cb, lbl_80330f4c + 0x41, lbl_80330f4c + 0x43);
                    return 1;
            }
        }
        func_801ca748(npc, npc + 0x5ac, flagByte);
        func_801ca768(npc, npc + 0x5ac, npc + 0x2a0);
        if (flags & 0x1000U) {
            *(u32 *)(npc + 0x46c) |= 0x100U;
        }
        return 0;
    }

    func_801ca768(npc, npc + 0x5ac, npc + 0x2a0);
    if ((flags & 0x10U) && *(s32 *)(npc + 0x408) != 0) {
        *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
    }
    if (*(u32 *)(npc + 0x46c) & 8U) {
        *(u32 *)(npc + 0x46c) &= ~8U;
        if (!(flags & 0x100U)) {
            *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
        }
    }
    if (flags & 0x10000U) {
        if (!(*(u32 *)(npc + 0x10) & 0x10000000U) && *(s32 *)(npc + 0x58c) == 0 && *(s32 *)(npc + 0x590) == 0) {
            *(s32 *)((u8 *)evt + 0x78) = 0;
        }
        if (func_80176a10() == 0) {
            if ((*(f32 *)(marioGetPtr() + 0x48) == 0.0f && (*(u32 *)(npc + 0x10) & 0x10000000U)) ||
                (*(s32 *)(npc + 0x58c) != 0 && *(s32 *)((u8 *)evt + 0x78) == 0) ||
                (*(s32 *)(npc + 0x590) != 0 && *(s32 *)((u8 *)evt + 0x78) == 0)) {
                *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
            }
        }
    }
    {
        f32 rad = 0.01745329238474369f * *(f32 *)(npc + 0x3b4);
        f32 s = (f32)sin((f64)rad);
        vec[0] = *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * s);
        vec[1] = 0.0f;
        vec[2] = *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * -(f32)cos((f64)rad));
        ((void (*)(const void *, const void *, void *))PSMTXMultVecSR)(mtx, (const Vec3 *)vec, (Vec3 *)vec);
        ((void (*)(const void *, const void *, void *))PSVECAdd)((const Vec3 *)(npc + 0x3f0), (const Vec3 *)vec, (Vec3 *)(npc + 0x3f0));
    }
    if ((flags & 4U) && *(s32 *)(npc + 0x408) != 0) {
        *(s32 *)(npc + 0x568) = 1;
        return 1;
    }
    if (*(u32 *)(npc + 0x46c) & 1U) {
        return 0;
    }
    *(f32 *)(npc + 0x3b8) = 0.0f;
    *(f32 *)(npc + 0x3bc) = 0.0f;
    *(f32 *)(npc + 0x498) = 1.0f;
    *(f32 *)(npc + 0x470) = 1.0f;
    func_801caab4(npc, npc + 0x5ac);
    if (*(s32 *)(npc + 0x568) != 1 && !(*(u32 *)(npc + 0x46c) & 0x80000000U)) {
        if (*(s64 *)(npc + 0x430) > 0 && *(const char **)(npc + 0x5ec) != NULL) {
            spsndSFXOn_3D(*(const char **)(npc + 0x5ec), (Vec3 *)(npc + 0x2a0));
        }
    }
    return 1;
}


s32 func_801006fc(EvtEntry * evt, s32 isFirstCall);
s32 func_801017b8(EvtEntry * evt, s32 isFirstCall);
s32 func_8010ac50(EvtEntry * evt, s32 isFirstCall);

s32 func_801006fc(EvtEntry * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    const char * name = (const char *)evtGetValue(evt, *args++);
    f32 x = evtGetFloat(evt, *args++);
    f32 y = evtGetFloat(evt, *args++);
    f32 z = evtGetFloat(evt, *args++);
    f32 timeSec = (f32)evtGetValue(evt, *args++) / 1000.0f;
    f32 speed = evtGetFloat(evt, *args++);
    f32 height = evtGetFloat(evt, *args++);
    s32 mode = evtGetValue(evt, *args++);
    u32 flags = (u32)*args++;
    u8 flagByte = (u8)evtGetValue(evt, *args++);
    u8 * npc = (u8 *)evtNpcNameToPtr_NoAssert(evt, name);
    f32 peakH = height;

    if (npc == NULL) {
        return 2;
    }

    if (isFirstCall != 0) {
        f32 delta[3];
        f32 dist;
        f32 yDiff;
        *(s32 *)((u8 *)evt + 0x78) = 1;
        *(s32 *)(npc + 0x568) = 0;
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(s32 *)(npc + 0x41c) = 0;
        *(s32 *)(npc + 0x418) = 0;
        *(f32 *)(npc + 0x488) = x;
        *(f32 *)(npc + 0x48c) = y;
        *(f32 *)(npc + 0x490) = z;
        *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
        ((void (*)(const void *, const void *, void *))PSVECSubtract)(npc + 0x488, npc + 0x47c, delta);
        dist = (f32)sqrt((f64)(delta[0] * delta[0] + delta[2] * delta[2]));
        *(f32 *)(npc + 0x3b4) = angleABf(0.0f, 0.0f, delta[0], delta[2]);
        *(f32 *)(npc + 0x3b8) = speed;
        *(f32 *)(npc + 0x494) = 0.0f;
        *(f32 *)(npc + 0x3f4) = 0.0f;
        *(f32 *)(npc + 0x3bc) = 0.0f;
        *(f32 *)(npc + 0x498) = 1.0f;
        yDiff = *(f32 *)(npc + 0x48c) - *(f32 *)(npc + 0x480);

        if (height) {
            if (yDiff > 0.0f) {
                peakH = height + yDiff;
            }
            *(f32 *)(npc + 0x3bc) = 0.0f;
            switch (mode) {
                case 0:
                    if (timeSec == 0.0f) {
                        *(f32 *)(npc + 0x3bc) = height;
                    } else {
                        f32 t;
                        if (*(f32 *)(npc + 0x3b8) > 0.1) {
                            t = dist / *(f32 *)(npc + 0x3b8);
                            if (t == 0.0f) {
                                t = timeSec;
                            }
                        } else {
                            *(f32 *)(npc + 0x3b8) = dist / timeSec;
                            t = timeSec;
                        }
                        if (t == 0.0f) {
                            t = 1.0f;
                        }
                        {
                            f32 halfT = 0.5f * t;
                            *(f32 *)(npc + 0x3bc) = -((-686.0f * *(f32 *)(npc + 0x470)) * t * t) / t;
                            {
                                f32 h = *(f32 *)(npc + 0x3bc) * halfT + ((-686.0f * *(f32 *)(npc + 0x470)) * halfT * halfT);
                                if (h != 0.0f) {
                                    *(f32 *)(npc + 0x498) = peakH / h;
                                }
                            }
                        }
                    }
                    break;
                case 1:
                    if (timeSec == 0.0f) {
                        *(f32 *)(npc + 0x3bc) = height;
                    } else {
                        f32 halfT = 0.5f * timeSec;
                        *(f32 *)(npc + 0x3bc) = -((-686.0f * *(f32 *)(npc + 0x470)) * timeSec * timeSec) / timeSec;
                        {
                            f32 h = *(f32 *)(npc + 0x3bc) * halfT + ((-686.0f * *(f32 *)(npc + 0x470)) * halfT * halfT);
                            if (h != 0.0f) {
                                *(f32 *)(npc + 0x498) = peakH / h;
                            }
                        }
                    }
                    break;
                default:
                    __assert2(lbl_80330f4c + 0x37, 0x6b7, lbl_80330f4c + 0x41, lbl_80330f4c + 0x43);
                    return 1;
            }
        } else {
            if (yDiff >= 0.0f) {
                return 1;
            }
            switch (mode) {
                case 0:
                    if (*(f32 *)(npc + 0x3b8) > 0.1) {
                        f32 t;
                        if (timeSec > 0.0f) {
                            t = timeSec;
                        } else {
                            t = dist / *(f32 *)(npc + 0x3b8);
                        }
                        if (t > 0.0f) {
                            *(f32 *)(npc + 0x498) = yDiff / (t * ((-686.0f * *(f32 *)(npc + 0x470)) * t));
                        } else {
                            *(f32 *)(npc + 0x498) = 1.0f;
                        }
                    } else if (timeSec > 0.0f) {
                        *(f32 *)(npc + 0x470) = (yDiff / (timeSec * timeSec)) / -686.0f;
                    }
                    break;
                case 1:
                    break;
                default:
                    __assert2(lbl_80330f4c + 0x37, 0x6e4, lbl_80330f4c + 0x41, lbl_80330f4c + 0x43);
                    return 1;
            }
        }
        func_801ca748(npc, npc + 0x5ac, flagByte);
        func_801ca768(npc, npc + 0x5ac, npc + 0x2a0);
        if (flags & 0x1000U) {
            *(u32 *)(npc + 0x46c) |= 0x100U;
        }
        if (flags & 0x100000U) {
            *(f32 *)(npc + 0x494) = timeSec;
        }
        return 0;
    }

    func_801ca768(npc, npc + 0x5ac, npc + 0x2a0);
    if ((flags & 0x10U) && *(s32 *)(npc + 0x408) != 0) {
        *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
    }
    if (*(u32 *)(npc + 0x46c) & 8U) {
        *(u32 *)(npc + 0x46c) &= ~8U;
        if (!(flags & 0x100U)) {
            *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
        }
    }
    if (flags & 0x10000U) {
        if (!(*(u32 *)(npc + 0x10) & 0x10000000U) && *(s32 *)(npc + 0x58c) == 0 && *(s32 *)(npc + 0x590) == 0) {
            *(s32 *)((u8 *)evt + 0x78) = 0;
        }
        if (func_80176a10() == 0) {
            if ((*(f32 *)(marioGetPtr() + 0x48) == 0.0f && (*(u32 *)(npc + 0x10) & 0x10000000U)) ||
                (*(s32 *)(npc + 0x58c) != 0 && *(s32 *)((u8 *)evt + 0x78) == 0) ||
                (*(s32 *)(npc + 0x590) != 0 && *(s32 *)((u8 *)evt + 0x78) == 0)) {
                *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
            }
        }
    }
    *(f32 *)(npc + 0x3f0) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * (f32)sin((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4))));
    *(f32 *)(npc + 0x3f8) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * -(f32)cos((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4))));
    if ((flags & 4U) && *(s32 *)(npc + 0x408) != 0) {
        *(s32 *)(npc + 0x568) = 1;
        return 1;
    }
    if (*(f32 *)(npc + 0x494) > 0.0f && *(f32 *)(npc + 0x420) >= *(f32 *)(npc + 0x494)) {
        *(s32 *)(npc + 0x568) = 6;
        return 1;
    }
    if (*(u32 *)(npc + 0x46c) & 1U) {
        return 0;
    }
    *(f32 *)(npc + 0x3b8) = 0.0f;
    *(f32 *)(npc + 0x3bc) = 0.0f;
    *(f32 *)(npc + 0x498) = 1.0f;
    *(f32 *)(npc + 0x470) = 1.0f;
    func_801caab4(npc, npc + 0x5ac);
    if (*(s32 *)(npc + 0x568) != 1 && !(*(u32 *)(npc + 0x46c) & 0x80000000U)) {
        if (*(s64 *)(npc + 0x430) < 0 && *(const char **)(npc + 0x5ec) != NULL) {
            spsndSFXOn_3D(*(const char **)(npc + 0x5ec), (Vec3 *)(npc + 0x2a0));
        }
    }
    return 1;
}

s32 func_801017b8(EvtEntry * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    const char * name = (const char *)evtGetValue(evt, args[0]);
    const char * targetName = (const char *)evtGetValue(evt, args[1]);
    f32 timeSec = (f32)evtGetValue(evt, args[2]) / 1000.0f;
    f32 speed = evtGetFloat(evt, args[3]);
    f32 stopRadius = evtGetFloat(evt, args[4]);
    f32 turnRate = evtGetFloat(evt, args[5]);
    u32 flags = (u32)args[6];
    u8 flagByte = (u8)evtGetValue(evt, args[7]);
    u8 * npc = (u8 *)evtNpcNameToPtr(evt, name);
    Vec3 diff;
    Vec3 targetPos = {0.0f, 0.0f, 0.0f};
    s32 found;
    f32 dx;
    f32 dz;

    if (isFirstCall != 0) {
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(s32 *)(npc + 0x568) = 0;
        func_8010144c(evt, flags, npc, targetName, &dx, &dz, &found);
        if ((flags & 3U) && found == 0) {
            if (!(flags & 2U) || *(s32 *)(npc + 0x40c) != 0) {
                *(s32 *)(npc + 0x568) = 8;
                return 1;
            }
        }
        *(f32 *)(npc + 0x3b4) = angleABf(0.0f, 0.0f, dx, dz);
        *(f32 *)(npc + 0x3b8) = speed;
        if (speed == 0.0f) {
            return 2;
        }
        *(f32 *)(npc + 0x494) = timeSec;
        targetPos.x = dx;
        targetPos.z = dz;
        {
            f32 dist = (f32)sqrt((f64)(dx * dx + dz * dz));
            if (((s32 (*)(u8 *, Vec3, s32 *, u32, f32, f32))func_8010159c)(npc, targetPos, (s32 *)(npc + 0x568), flags, stopRadius, dist) != 0) {
                *(f32 *)(npc + 0x3b8) = 0.0f;
                return 1;
            }
        }
        func_801ca748(npc, npc + 0x5ac, flagByte);
        func_801ca768(npc, npc + 0x5ac, npc + 0x2a0);
        return 0;
    }

    if (flags & 3U) {
        func_8010144c(evt, flags, npc, targetName, &dx, &dz, &found);
        if (found == 0 && (!(flags & 2U) || *(s32 *)(npc + 0x40c) != 0)) {
            *(s32 *)(npc + 0x568) = 8;
            return 2;
        }
    }

    func_801ca768(npc, npc + 0x5ac, npc + 0x2a0);
    {
        f32 dist = 1000.0f;
        if (!(*(u32 *)(npc + 0x46c) & 1U)) {
            if (*(s32 *)((u8 *)evt + 0x74) == 0) {
                u8 * t = *(u8 **)((u8 *)evt + 0x78);
                *(f32 *)(npc + 0x488) = *(f32 *)(t + 0x5c);
                *(f32 *)(npc + 0x48c) = *(f32 *)(t + 0x60);
                *(f32 *)(npc + 0x490) = *(f32 *)(t + 0x64);
            } else {
                u8 * t = *(u8 **)((u8 *)evt + 0x78);
                *(f32 *)(npc + 0x488) = *(f32 *)(t + 0x2a0);
                *(f32 *)(npc + 0x48c) = *(f32 *)(t + 0x2a4);
                *(f32 *)(npc + 0x490) = *(f32 *)(t + 0x2a8);
            }
            targetPos.x = *(f32 *)(npc + 0x488);
            targetPos.y = *(f32 *)(npc + 0x48c);
            targetPos.z = *(f32 *)(npc + 0x490);
            if ((flags & 0x10U) && camCheck3d(5) != 0) {
                Vec3 pPlus = targetPos;
                Vec3 pMinus = targetPos;
                Vec3 sub;
                f32 d1, d2;
                pPlus.z = 0.699999988079071f * stopRadius + pPlus.z;
                pMinus.z = -(0.699999988079071f * stopRadius - pMinus.z);
                ((void (*)(const void *, const void *, void *))PSVECSubtract)(&pPlus, npc + 0x2a0, &sub);
                d1 = (f32)sqrt((f64)(sub.x * sub.x + sub.z * sub.z));
                ((void (*)(const void *, const void *, void *))PSVECSubtract)(&pMinus, npc + 0x2a0, &sub);
                d2 = (f32)sqrt((f64)(sub.x * sub.x + sub.z * sub.z));
                if (d1 < d2) {
                    *(f32 *)(npc + 0x488) = pPlus.x;
                    *(f32 *)(npc + 0x48c) = pPlus.y;
                    *(f32 *)(npc + 0x490) = pPlus.z;
                } else {
                    *(f32 *)(npc + 0x488) = pMinus.x;
                    *(f32 *)(npc + 0x48c) = pMinus.y;
                    *(f32 *)(npc + 0x490) = pMinus.z;
                }
            }
            if ((flags & 0x1000U) && *(s32 *)(npc + 0x408) != 0) {
                turnRate = 360.0f;
            }
            *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
            *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
            *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
            ((void (*)(const void *, const void *, void *))PSVECSubtract)(npc + 0x488, npc + 0x47c, &diff);
            dist = (f32)sqrt((f64)(diff.x * diff.x + diff.z * diff.z));
            {
                f32 targetAng = angleABf(0.0f, 0.0f, diff.x, diff.z);
                f32 delta = compAngle(*(f32 *)(npc + 0x3b4), targetAng);
                if ((f32)__fabs(delta) <= turnRate * *(f32 *)(npc + 0x444)) {
                    *(f32 *)(npc + 0x3b4) = targetAng;
                } else {
                    if (delta > 0.0f) {
                        *(f32 *)(npc + 0x3b4) += turnRate * *(f32 *)(npc + 0x444);
                    } else {
                        *(f32 *)(npc + 0x3b4) -= turnRate * *(f32 *)(npc + 0x444);
                    }
                    *(f32 *)(npc + 0x3b4) = reviseAngle(*(f32 *)(npc + 0x3b4));
                }
            }
        }
        {
            if (((s32 (*)(u8 *, Vec3, s32 *, u32, f32, f32))func_8010159c)(npc, targetPos, (s32 *)(npc + 0x568), flags, stopRadius, dist) != 0) {
                *(f32 *)(npc + 0x3b8) = 0.0f;
                func_801caab4(npc, npc + 0x5ac);
                return 1;
            }
        }
        *(f32 *)(npc + 0x3b8) = speed;
        {
            f32 move[3];
            move[0] = *(f32 *)(npc + 0x444) * ((f32)sin((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4))) * *(f32 *)(npc + 0x3b8));
            move[2] = *(f32 *)(npc + 0x444) * (-(f32)cos((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4))) * *(f32 *)(npc + 0x3b8));
            if (flags & 0x100000U) {
                f32 sc = 1.0f;
                if (*(f32 *)(npc + 0xe4) < 1.0f) {
                    sc = *(f32 *)(npc + 0xe4);
                }
                if (move[0] > 0.0f) {
                    if (*(f32 *)(npc + 0x2a0) >= 790.0f - 40.0f * sc) {
                        move[0] = 0.0f;
                    }
                } else if (*(f32 *)(npc + 0x2a0) <= -(790.0f - 40.0f * sc)) {
                    move[0] = 0.0f;
                }
                if (move[2] > 0.0f) {
                    if (*(f32 *)(npc + 0x2a8) >= 190.0f - 15.0f * sc) {
                        move[2] = 0.0f;
                    }
                } else if (*(f32 *)(npc + 0x2a8) <= -(190.0f - 15.0f * sc)) {
                    move[2] = 0.0f;
                }
            }
            *(f32 *)(npc + 0x3f0) += move[0];
            *(f32 *)(npc + 0x3f8) += move[2];
        }
    }
    return 0;
}

s32 func_8010ac50(EvtEntry * evt, s32 isFirstCall) {
    s32 * args = evt->pCurData;
    u8 * npc = (u8 *)evtNpcNameToPtr_NoAssert(evt, (const char *)evtGetValue(evt, args[0]));
    f32 dist;
    f32 dx = evtGetFloat(evt, args[1]);
    f32 dz = evtGetFloat(evt, args[2]);
    f32 timeSec = (f32)evtGetValue(evt, args[3]) / 1000.0f;
    f32 speed = evtGetFloat(evt, args[4]);
    u32 flags = (u32)args[5];
    f32 mtx[3][4];
    f32 vec[3];

    if (npc == NULL) {
        return 2;
    }

    ((void (*)(void *, char, f32))PSMTXRotRad)(mtx, 'z', 0.01745329238474369f * *(f32 *)(npc + 0x618));

    if (isFirstCall != 0) {
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(f32 *)(npc + 0x440) = 0.0f;
        *(s32 *)(npc + 0x568) = 0;
        *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
        vec[0] = dx;
        vec[1] = 0.0f;
        vec[2] = dz;
        ((void (*)(const void *, const void *, void *))PSMTXMultVecSR)(mtx, vec, vec);
        ((void (*)(const void *, const void *, void *))PSVECAdd)(npc + 0x47c, vec, npc + 0x488);
        dist = (f32)sqrt((f64)(dx * dx + dz * dz));
        *(f32 *)(npc + 0x3b4) = angleABf(0.0f, 0.0f, dx, dz);
        *(f32 *)(npc + 0x3b8) = speed;
        *(f32 *)(npc + 0x494) = timeSec;
        if (speed <= 0.1f && *(f32 *)(npc + 0x494) == 0.0f) {
            *(f32 *)(npc + 0x3b8) = 1.0f;
        }
        if (*(f32 *)(npc + 0x3b8) <= 0.1f) {
            *(f32 *)(npc + 0x3b8) = dist / *(f32 *)(npc + 0x494);
            *(f32 *)(npc + 0x494) = 0.0f;
        }
        *(s32 *)((u8 *)evt + 0x74) = 0;
        *(s32 *)((u8 *)evt + 0x78) = 1;
        func_801ca748(npc, npc + 0x5ac, 0);
    }

    *(s32 *)((u8 *)evt + 0x74) += 1;
    func_801ca768(npc, npc + 0x5ac, npc + 0x2a0);

    if (flags & 0x10U) {
        if (*(u32 *)(npc + 0x46c) & 8U) {
            *(u32 *)(npc + 0x46c) &= ~8U;
            if (*(s32 *)((u8 *)evt + 0x74) > 5) {
                *(s32 *)(npc + 0x568) = 4;
                func_801caab4(npc, npc + 0x5ac);
                *(u32 *)(npc + 0x46c) &= ~0x10U;
                return 2;
            }
        }
    } else if ((*(u32 *)(npc + 0x46c) & 8U) && !(flags & 0x100U)) {
        *(u32 *)(npc + 0x46c) &= ~8U;
        *(f32 *)(npc + 0x3b4) = reviseAngle(180.0f + *(f32 *)(npc + 0x3b4));
    }

    if ((flags & 4U) && *(s32 *)(npc + 0x408) != 0) {
        if (*(s32 *)((u8 *)evt + 0x74) > 5) {
            *(s32 *)(npc + 0x568) = 1;
            func_801caab4(npc, npc + 0x5ac);
            *(u32 *)(npc + 0x46c) &= ~0x10U;
            return isFirstCall ? 1 : 2;
        }
        return 0;
    }

    if (flags & 8U) {
        f32 probe[3];
        u8 check[0x48];
        if (*(u32 *)(npc + 8) & 0x2000U) {
            f32 zero = 0.0f;
            f32 s = (f32)sin((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4)));
            f32 c;
            func_801c38a4(npc);
            probe[0] = (*(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444) - zero) * s;
            c = (f32)cos((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4)));
            func_801c38c4(npc);
            probe[1] = -5.0f;
            probe[2] = (*(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444) - zero) * -c;
            ((void (*)(const void *, const void *, void *))PSMTXMultVecSR)(mtx, probe, probe);
            ((void (*)(const void *, const void *, void *))PSVECAdd)(probe, npc + 0x2a0, probe);
            {
                Vec3 dir = {0.0f, 1.0f, 0.0f};
                *(f32 *)(check + 0x3c) = 7.0f;
                *(f32 *)(check + 0x0c) = probe[0];
                *(f32 *)(check + 0x10) = probe[1];
                *(f32 *)(check + 0x14) = probe[2];
                *(f32 *)(check + 0x18) = dir.x;
                *(f32 *)(check + 0x1c) = dir.y;
                *(f32 *)(check + 0x20) = dir.z;
                *(u8 **)(check + 0x40) = npc;
                ((void (*)(const void *, const void *, void *))PSMTXMultVecSR)(mtx, check + 0x18, check + 0x18);
                if (hitCheckVecFilter(check, func_801bcc8c) == 0) {
                    *(s32 *)(npc + 0x568) = 3;
                    func_801caab4(npc, npc + 0x5ac);
                    *(u32 *)(npc + 0x46c) &= ~0x10U;
                    return isFirstCall ? 1 : 2;
                }
            }
        } else {
            f32 zero = 0.0f;
            f32 s = (f32)sin((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4)));
            f32 c;
            func_801c38a4(npc);
            probe[0] = (*(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444) - zero) * s;
            c = (f32)cos((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4)));
            func_801c38c4(npc);
            probe[1] = 5.0f;
            probe[2] = (*(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444) - zero) * -c;
            ((void (*)(const void *, const void *, void *))PSMTXMultVecSR)(mtx, probe, probe);
            ((void (*)(const void *, const void *, void *))PSVECAdd)(probe, npc + 0x2a0, probe);
            {
                Vec3 dir = {0.0f, -1.0f, 0.0f};
                *(f32 *)(check + 0x3c) = 7.0f;
                *(f32 *)(check + 0x0c) = probe[0];
                *(f32 *)(check + 0x10) = probe[1];
                *(f32 *)(check + 0x14) = probe[2];
                *(f32 *)(check + 0x18) = dir.x;
                *(f32 *)(check + 0x1c) = dir.y;
                *(f32 *)(check + 0x20) = dir.z;
                *(u8 **)(check + 0x40) = npc;
                ((void (*)(const void *, const void *, void *))PSMTXMultVecSR)(mtx, check + 0x18, check + 0x18);
                if (hitCheckVecFilter(check, func_801bcc8c) == 0) {
                    f32 s2 = (f32)sin((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4)));
                    f32 w = func_801c38a4(npc);
                    f32 c2, d;
                    probe[0] = (0.44999998807907104f * w) * s2;
                    c2 = (f32)cos((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4)));
                    d = func_801c38c4(npc);
                    probe[1] = 5.0f;
                    probe[2] = (0.44999998807907104f * d) * -c2;
                    ((void (*)(const void *, const void *, void *))PSMTXMultVecSR)(mtx, probe, probe);
                    ((void (*)(const void *, const void *, void *))PSVECAdd)(probe, npc + 0x2a0, probe);
                    {
                        Vec3 dir2 = {0.0f, -1.0f, 0.0f};
                        *(f32 *)(check + 0x3c) = 7.0f;
                        *(f32 *)(check + 0x0c) = probe[0];
                        *(f32 *)(check + 0x10) = probe[1];
                        *(f32 *)(check + 0x14) = probe[2];
                        *(f32 *)(check + 0x18) = dir2.x;
                        *(f32 *)(check + 0x1c) = dir2.y;
                        *(f32 *)(check + 0x20) = dir2.z;
                        *(u8 **)(check + 0x40) = npc;
                        ((void (*)(const void *, const void *, void *))PSMTXMultVecSR)(mtx, check + 0x18, check + 0x18);
                        if (hitCheckVecFilter(check, func_801bcc8c) == 0) {
                            *(s32 *)(npc + 0x568) = 3;
                            func_801caab4(npc, npc + 0x5ac);
                            *(u32 *)(npc + 0x46c) &= ~0x10U;
                            return isFirstCall ? 1 : 2;
                        }
                    }
                }
            }
        }
    }

    if (flags & 0x200U) {
        if (!(*(u32 *)(npc + 0x10) & 0x10000000U) && *(s32 *)(npc + 0x58c) == 0 && *(s32 *)(npc + 0x590) == 0) {
            *(s32 *)((u8 *)evt + 0x78) = 0;
        }
        if (func_80176a10() == 0 && *(s32 *)((u8 *)evt + 0x78) == 0) {
            if ((*(u32 *)(npc + 0x10) & 0x10000000U) || *(s32 *)(npc + 0x58c) != 0 || *(s32 *)(npc + 0x590) != 0) {
                *(s32 *)(npc + 0x568) = 9;
                func_801caab4(npc, npc + 0x5ac);
                *(u32 *)(npc + 0x46c) &= ~0x10U;
                return isFirstCall ? 1 : 2;
            }
        }
    }

    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        f32 rem, thresh;
        ((void (*)(const void *, const void *, void *))PSVECSubtract)(npc + 0x488, npc + 0x2a0, vec);
        rem = ((f32 (*)(const void *, const void *))PSVECDistance)(&zero, vec);
        thresh = (20.0f * *(f32 *)(npc + 0x3b8)) / 1000.0f;
        if (0.0f != *(f32 *)(npc + 0x494)) {
            if (*(f32 *)(npc + 0x494) <= *(f32 *)(npc + 0x440)) {
                *(f32 *)(npc + 0x3b8) = 0.0f;
                func_801caab4(npc, npc + 0x5ac);
                *(u32 *)(npc + 0x46c) &= ~0x10U;
                return 2;
            }
        } else if (rem <= thresh) {
            *(f32 *)(npc + 0x3b8) = 0.0f;
            func_801caab4(npc, npc + 0x5ac);
            *(u32 *)(npc + 0x46c) &= ~0x10U;
            return 2;
        } else if (rem < 0.0005000000237487257f) {
            *(f32 *)(npc + 0x3b8) = 0.0f;
            func_801caab4(npc, npc + 0x5ac);
            *(u32 *)(npc + 0x46c) &= ~0x10U;
            return 2;
        }
    }

    if (flags & 1U) {
        *(f32 *)(npc + 0x3b4) = angleABf(0.0f, 0.0f, vec[0], vec[2]);
    }
    vec[0] = *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * (f32)sin((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4))));
    vec[2] = *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x3b8) * -(f32)cos((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3b4))));
    vec[1] = 0.0f;
    ((void (*)(const void *, const void *, void *))PSMTXMultVecSR)(mtx, vec, vec);
    ((void (*)(const void *, const void *, void *))PSVECAdd)(npc + 0x3f0, vec, npc + 0x3f0);
    return 0;
}

}
