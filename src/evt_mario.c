#include <common.h>
#include <evt_cmd.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

// External functions
void * marioGetPtr(void);
void marioCtrlOn(void);
void marioCtrlOff(void);
s32 marioCtrlOnChk(void);
s32 marioCtrlOffChk(void);
void marioKeyOn(void);
void marioKeyOff(void);
s32 marioKeyOffChk(void);
void marioBgModeOn(void);
void marioBgModeOff(void);
void marioChangeCharacter(s32 character);
f32 func_801318f8(void);
void func_80150478(void);
void func_801504b0(void);
f32 reviseAngle(f32 angle);
f32 func_801504e8(f32 angle);
f32 func_80150688(f32 angle);
f32 func_8015051c(f32 angle);
f32 marioGameGetSpeedScale(void);
void * evtNpcNameToPtr(EvtEntry * entry, const char * name);
f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);
void func_801502bc(void);
s32 marioCheck3d(void);
void marioLockFacingDir(Vec3 * dir);
void marioUnlockFacing(void);
void func_80150b44(f32 a, f32 b, f32 c);
void marioGravityDotProduct(Vec3 * in, Vec3 * out);
void marioApplyGravity(Vec3 * in, Vec3 * out);
void * func_80134dd8(Vec3 * outPos, Vec3 * outNormal, Vec3 * outUnk, f32 a, f32 b);
void marioClearJumpPara(void * jumpPara);
s32 func_8016e3b8(void);
s32 marioIsAnimFinished(void);
void marioChgMot(s32 mot);
s32 func_80176a10(void);
s32 seqGetSeq(void);
void func_80176918(void);
void func_80176880(void);
s32 func_801768b4(void);
void func_8016c608(void);
void func_8012244c(s32 arg);
void func_8016ccc0(void);
s32 func_80166968(void);
void func_801669ac(void);
s32 func_8016e434(void);
void func_8016e478(void);
void func_801528d4(void * mp);
void func_80152900(s32 arg);
void func_80130c80(s32 arg);
void func_80130d64(s32 a, s32 b);
void func_801560f0(s32 arg);
void npcDropFromCatch(s32 arg);
void func_801bcc00(void * npc, s32 arg);
void func_801299f8(void);
void marioDropCatch(void);
s32 func_801817b8(void);
s32 func_80182a74(void);
const char * hitGetName(void * hit);
void marioSetGravity(s32 grav);
s32 marioGetGravity(void);
void func_801173b4(void);
void func_8011730c(void);
void func_801174ec(void);
void func_80150288(f32 val);
void func_80150250(void);
void mapObjGetPos(const char * name, Vec3 * pos);
f32 func_801669e0(void);
f32 func_80166a7c(void);
s32 func_8012b090(void);
void marioTakeDamage(Vec3 * pos, s32 flags, s32 dmg);
void marioAddTamara(void);
void marioRemoveTamara(void);
void * fairyGetExtra(void);
void func_8012d8b4(void * fairy);
void fairyEnterRunMode(void * fairy, s32 mode);
s32 fairyGetNum(void * fairy);
void func_80114af0(void);
void marioAddAngeko(void);
void marioRemoveAngeko(void);
void func_8015affc(f32 x, f32 y, f32 z);
void func_8015b0bc(s32 flag);
void func_8015eff4(void);
void func_8012cf20(void);
void func_8012cf44(s32 val);
void marioLockRespawnPos(Vec3 * pos, s32 arg);
void marioUnlockRespawnPos(void);
void marioSetPaneBoundaries(void * ptr);
s32 marioGetPaneForPos(Vec3 * pos);
void func_8012d98c(void);
void func_8012d9fc(s32 val);
void sincosf(f32 angle, f32 * s, f32 * c);
s32 marioCalcDamageToEnemy(s32 a, s32 b);
void __assert2(const char * file, s32 line, const char * cond, const char * msg, ...);

// Prototypes for all functions in this TU
s32 evt_mario_flag0_onoff(EvtEntry * entry, bool firstRun);
s32 evt_mario_flag4_onoff(EvtEntry * entry, bool firstRun);
s32 evt_mario_disp_flag_onoff(EvtEntry * entry, bool firstRun);
s32 func_800ef53c(EvtEntry * entry, bool firstRun);
s32 evt_mario_cont_onoff(EvtEntry * entry, bool firstRun);
s32 evt_mario_key_on(EvtEntry * entry, bool firstRun);
s32 evt_mario_key_off(EvtEntry * entry, bool firstRun);
s32 evt_mario_key_off2(EvtEntry * entry, bool firstRun);
s32 func_800ef814(EvtEntry * entry, bool firstRun);
s32 func_800ef8c8(EvtEntry * entry, bool firstRun);
s32 evt_mario_get_character(EvtEntry * entry, bool firstRun);
s32 evt_mario_set_character(EvtEntry * entry, bool firstRun);
s32 evt_mario_set_pos(EvtEntry * entry, bool firstRun);
s32 evt_mario_get_pos(EvtEntry * entry, bool firstRun);
s32 func_800efac4(EvtEntry * entry, bool firstRun);
s32 func_800efb50(EvtEntry * entry, bool firstRun);
s32 func_800efbdc(EvtEntry * entry, bool firstRun);
s32 func_800efc54(EvtEntry * entry, bool firstRun);
s32 evt_mario_get_height(EvtEntry * entry, bool firstRun);
s32 evt_mario_direction_reset(EvtEntry * entry, bool firstRun);
s32 func_800efd58(EvtEntry * entry, bool firstRun);
s32 evt_mario_direction_face(EvtEntry * entry, bool firstRun);
s32 func_800eff6c(EvtEntry * entry, bool firstRun);
s32 evt_mario_face_npc(EvtEntry * entry, bool firstRun);
s32 evt_mario_face_coords(EvtEntry * entry, bool firstRun);
s32 func_800f013c(EvtEntry * entry, bool firstRun);
s32 func_800f0160(EvtEntry * entry, bool firstRun);
s32 func_800f01ac(EvtEntry * entry, bool firstRun);
s32 func_800f0210(EvtEntry * entry, bool firstRun);
s32 evt_mario_face(EvtEntry * entry, bool firstRun);
s32 evt_mario_face_free(EvtEntry * entry, bool firstRun);
s32 func_800f0304(EvtEntry * entry, bool firstRun);
s32 func_800f046c(EvtEntry * entry, bool firstRun);
s32 func_800f05b0(EvtEntry * entry, bool firstRun);
s32 func_800f0c28(f32 scale);
s32 evt_mario_wait_grounded(EvtEntry * entry, bool firstRun);
s32 func_800f1778(EvtEntry * entry, bool firstRun);
s32 func_800f1810(EvtEntry * entry, bool firstRun);
s32 func_800f1858(EvtEntry * entry, bool firstRun);
s32 evt_mario_set_pose(EvtEntry * entry, bool firstRun);
s32 evt_mario_wait_anim(EvtEntry * entry, bool firstRun);
s32 func_800f1a08(EvtEntry * entry, bool firstRun);
s32 func_800f1a4c(EvtEntry * entry, bool firstRun);
s32 func_800f1abc(EvtEntry * entry, bool firstRun);
s32 func_800f1b08(u8 * mp, EvtEntry * entry);
s32 func_800f1ba8(u8 * mp, EvtEntry * entry);
s32 func_800f1c1c(u8 * mp, EvtEntry * entry);
s32 func_800f1c88(u8 * mp, EvtEntry * entry);
s32 func_800f1d0c(u8 * mp, EvtEntry * entry);
s32 func_800f1d80(u8 * mp, EvtEntry * entry);
s32 func_800f1e30(u8 * mp, EvtEntry * entry);
s32 func_800f1eb0(u8 * mp, EvtEntry * entry);
s32 func_800f1f30(u8 * mp, EvtEntry * entry);
s32 func_800f1f9c(u8 * mp, EvtEntry * entry);
s32 func_800f2008(u8 * mp, EvtEntry * entry);
s32 func_800f2074(u8 * mp, EvtEntry * entry);
s32 func_800f2124(u8 * mp, EvtEntry * entry);
s32 func_800f212c(u8 * mp, EvtEntry * entry);
s32 func_800f2144(u8 * mp, EvtEntry * entry);
s32 func_800f2310(EvtEntry * entry, bool firstRun);
s32 func_800f23e4(EvtEntry * entry, bool firstRun);
s32 func_800f240c(EvtEntry * entry, bool firstRun);
s32 evt_mario_fairy_reset(EvtEntry * entry, bool firstRun);
s32 evt_mario_swim_onoff(EvtEntry * entry, bool firstRun);
s32 func_800f24d8(EvtEntry * entry, bool firstRun);
s32 func_800f2544(EvtEntry * entry, bool firstRun);
s32 evt_set_gravity(EvtEntry * entry, bool firstRun);
s32 evt_get_gravity(EvtEntry * entry, bool firstRun);
s32 func_800f262c(EvtEntry * entry, bool firstRun);
s32 func_800f267c(EvtEntry * entry, bool firstRun);
s32 func_800f26c0(EvtEntry * entry, bool firstRun);
s32 func_800f27f4(EvtEntry * entry, bool firstRun);
s32 func_800f2974(EvtEntry * entry, bool firstRun);
s32 func_800f29c8(EvtEntry * entry, bool firstRun);
s32 evt_mario_tamara_onoff(EvtEntry * entry, bool firstRun);
extern const char lbl_8032ff90[];
s32 evt_mario_tamara_chg_mode(EvtEntry * entry, bool firstRun);
s32 func_800f2c00(EvtEntry * entry, bool firstRun);
s32 func_800f2c98(EvtEntry * entry, bool firstRun);
s32 func_800f2cbc(EvtEntry * entry, bool firstRun);
s32 func_800f2cfc(EvtEntry * entry, bool firstRun);
s32 func_800f2d74(EvtEntry * entry, bool firstRun);
s32 func_800f2df4(EvtEntry * entry, bool firstRun);
s32 func_800f2e30(EvtEntry * entry, bool firstRun);
s32 func_800f2e54(EvtEntry * entry, bool firstRun);
s32 evt_mario_set_bottomless_cb(EvtEntry * entry, bool firstRun);
s32 evt_mario_get_bottomless_cb(EvtEntry * entry, bool firstRun);
s32 evt_mario_set_anim_change_handler(EvtEntry * entry, bool firstRun);
s32 func_800f2fa8(EvtEntry * entry, bool firstRun);
s32 func_800f2fec(EvtEntry * entry, bool firstRun);
s32 func_800f3074(EvtEntry * entry, bool firstRun);
s32 func_800f30bc(EvtEntry * entry, bool firstRun);
s32 func_800f315c(EvtEntry * entry, bool firstRun);
s32 evt_mario_set_pane_boundaries(EvtEntry * entry, bool firstRun);
s32 evt_mario_get_pane_for_pos(EvtEntry * entry, bool firstRun);
s32 evt_mario_set_pane(EvtEntry * entry, bool firstRun);
s32 evt_mario_pane_change_func(EvtEntry * entry, bool firstRun);
s32 evt_mario_get_pane_change_func(EvtEntry * entry, bool firstRun);
s32 func_800f3310(EvtEntry * entry, bool firstRun);
s32 func_800f3334(EvtEntry * entry, bool firstRun);
s32 evt_mario_check_3d(EvtEntry * entry, bool firstRun);
s32 func_800f33b0(EvtEntry * entry, bool firstRun);
s32 evt_mario_calc_damage_to_enemy(EvtEntry * entry, bool firstRun);

#define MP_U32(mp, off) (*(u32 *)((u8 *)(mp) + (off)))
#define MP_S32(mp, off) (*(s32 *)((u8 *)(mp) + (off)))
#define MP_U16(mp, off) (*(u16 *)((u8 *)(mp) + (off)))
#define MP_S16(mp, off) (*(s16 *)((u8 *)(mp) + (off)))
#define MP_S8(mp, off)  (*(s8 *)((u8 *)(mp) + (off)))
#define MP_F32(mp, off) (*(f32 *)((u8 *)(mp) + (off)))
#define MP_PTR(mp, off) (*(void **)((u8 *)(mp) + (off)))
#define MP_VEC(mp, off) (*(Vec3 *)((u8 *)(mp) + (off)))

s32 evt_mario_flag0_onoff(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 onOff = evtGetValue(entry, args[0]);
    u32 mask = (u32)evtGetValue(entry, args[1]);
    u8 * mp = (u8 *)marioGetPtr();
    if (onOff != 0) {
        MP_U32(mp, 0x0) |= mask;
    } else {
        MP_U32(mp, 0x0) &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_flag4_onoff(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 onOff = evtGetValue(entry, args[0]);
    u32 mask = (u32)evtGetValue(entry, args[1]);
    u8 * mp = (u8 *)marioGetPtr();
    if (onOff != 0) {
        MP_U32(mp, 0x4) |= mask;
    } else {
        MP_U32(mp, 0x4) &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_disp_flag_onoff(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 onOff = evtGetValue(entry, args[0]);
    u32 mask = (u32)evtGetValue(entry, args[1]);
    u8 * mp = (u8 *)marioGetPtr();
    if (onOff != 0) {
        MP_U32(mp, 0x8) |= mask;
    } else {
        MP_U32(mp, 0x8) &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ef53c(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 idx = evtGetValue(entry, args[0]);
    u8 * mp = (u8 *)marioGetPtr();
    switch (idx) {
        case 0:
            evtSetValue(entry, args[1], (s32)MP_U32(mp, 0x0));
            break;
        case 1:
            evtSetValue(entry, args[1], (s32)MP_U32(mp, 0x4));
            break;
        case 2:
            evtSetValue(entry, args[1], (s32)MP_U32(mp, 0x8));
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_cont_onoff(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    if (evtGetValue(entry, args[0]) != 0) {
        marioCtrlOn();
    } else {
        marioCtrlOff();
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_key_on(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    marioKeyOn();
    return EVT_RET_CONTINUE;
}

s32 evt_mario_key_off(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    u8 * mp = (u8 *)marioGetPtr();
    EvtScriptCode * args = entry->pCurData;
    s32 type = evtGetValue(entry, args[0]);

    if (firstRun) {
        marioKeyOff();
        if (type != 2) {
            func_80130c80(9);
        } else {
            func_80130c80(10);
        }
        func_801560f0(3);
        if (MP_PTR(mp, 0x3a4) != NULL && type != 2) {
            switch (MP_S32(mp, 0x3a8)) {
                case 1: {
                    u8 * npc = (u8 *)MP_PTR(mp, 0x3a4);
                    switch (MP_S32(npc, 0x49c)) {
                        case 0x104:
                        case 0x105:
                            npcDropFromCatch(0);
                            break;
                        default:
                            func_801bcc00(npc, 0x1b);
                            break;
                    }
                    MP_PTR(mp, 0x3a4) = NULL;
                    MP_U32(mp, 0x3ac) = 0;
                    func_801299f8();
                    break;
                }
                case 3:
                    marioDropCatch();
                    func_801299f8();
                    break;
            }
        }
    }

    if (func_801817b8() != 0) {
        return EVT_RET_BLOCK_WEAK;
    }
    if (func_80182a74() != 0) {
        return EVT_RET_BLOCK_WEAK;
    }

    switch (type) {
        case 0:
            if (seqGetSeq() == 3) {
                if (MP_U32(mp, 0x4) & 0x4000) {
                    func_80130d64(2, 0xb);
                }
                return EVT_RET_CONTINUE;
            }
            break;
        case 1:
            if (MP_U32(mp, 0x4) & 0x4000) {
                return EVT_RET_CONTINUE;
            }
            break;
    }

    return func_800f2310(entry, firstRun);
}

s32 evt_mario_key_off2(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    marioKeyOff();
    return EVT_RET_CONTINUE;
}

s32 func_800ef814(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 mask = evtGetValue(entry, args[0]);
    u8 * mp = (u8 *)marioGetPtr();

    MP_U32(mp, 0xc) &= ~0x0f000000;
    MP_U32(mp, 0x358) = 0;

    if (!(mask & 0x80000000)) {
        MP_U32(mp, 0xc) |= 0x08000000;
    }
    if (!(mask & 0x40000000)) {
        MP_U32(mp, 0xc) |= 0x04000000;
    }
    {
        s32 btn = mask & 0x9f1f;
        if (btn != 0x9f1f) {
            MP_U32(mp, 0x358) = (u32)btn;
            if (btn == 0) {
                MP_U32(mp, 0x358) |= 0x80000000;
            }
            if (!(mask & 0xc00)) {
                MP_U32(mp, 0xc) |= 0x01000000;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ef8c8(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    if (evtGetValue(entry, args[0]) != 0) {
        marioBgModeOn();
    } else {
        marioBgModeOff();
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_character(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    evtSetValue(entry, args[0], MP_S8((u8 *)marioGetPtr(), 0x38));
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_character(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    marioChangeCharacter(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_pos(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    u8 * mp = (u8 *)marioGetPtr();
    if (mp != NULL) {
        Vec3 pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        MP_VEC(mp, 0x5c) = pos;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_pos(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    evtSetFloat(entry, args[0], MP_F32(mp, 0x5c));
    evtSetFloat(entry, args[1], MP_F32(mp, 0x60));
    evtSetFloat(entry, args[2], MP_F32(mp, 0x64));
    return EVT_RET_CONTINUE;
}

s32 func_800efac4(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    u8 * mp = (u8 *)marioGetPtr();
    MP_F32(mp, 0x134) = x;
    MP_F32(mp, 0x138) = y;
    MP_F32(mp, 0x13c) = z;
    return EVT_RET_CONTINUE;
}

s32 func_800efb50(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    u8 * mp = (u8 *)marioGetPtr();
    MP_F32(mp, 0xbc) = x;
    MP_F32(mp, 0xc0) = y;
    MP_F32(mp, 0xc4) = z;
    return EVT_RET_CONTINUE;
}

s32 func_800efbdc(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    evtSetFloat(entry, args[0], MP_F32(mp, 0xbc));
    evtSetFloat(entry, args[1], MP_F32(mp, 0xc0));
    evtSetFloat(entry, args[2], MP_F32(mp, 0xc4));
    return EVT_RET_CONTINUE;
}

s32 func_800efc54(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    u8 * mp = (u8 *)marioGetPtr();
    MP_F32(mp, 0xb0) = x;
    MP_F32(mp, 0xb4) = y;
    MP_F32(mp, 0xb8) = z;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_height(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    evtSetFloat(entry, args[0], func_801318f8());
    return EVT_RET_CONTINUE;
}

s32 evt_mario_direction_reset(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    if (marioGetPtr() != NULL) {
        func_80150478();
    }
    return EVT_RET_CONTINUE;
}

s32 func_800efd58(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    if (marioGetPtr() != NULL) {
        func_801504b0();
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_direction_face(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 dir = evtGetFloat(entry, args[0]);
    s32 msec = evtGetValue(entry, args[1]);
    u8 * mp = (u8 *)marioGetPtr();
    f32 frames = (60.0f * (f32)msec) / 1000.0f;

    if (firstRun) {
        (*(f32 *)&entry->tempS[0]) = reviseAngle(MP_F32(mp, 0x180));
        (*(f32 *)&entry->tempS[1]) = 0.0f;
        if (frames <= 0.0f) {
            f32 a = func_801504e8(270.0f - dir);
            MP_F32(mp, 0x180) = a;
            a = (f32)(f64)a;
            MP_F32(mp, 0x184) = a;
            a = func_80150688(a);
            MP_F32(mp, 0x178) = a;
            MP_F32(mp, 0x174) = (f32)(f64)a;
            return EVT_RET_CONTINUE;
        }
    }

    s32 ret = EVT_RET_BLOCK_WEAK;
    f32 target = func_801504e8(270.0f - dir);
    f32 step = ((target - (*(f32 *)&entry->tempS[0])) / frames) * marioGameGetSpeedScale();
    MP_F32(mp, 0x180) = func_801504e8(MP_F32(mp, 0x180) + step);
    (*(f32 *)&entry->tempS[1]) += marioGameGetSpeedScale();

    if ((*(f32 *)&entry->tempS[1]) >= frames) {
        MP_F32(mp, 0x180) = target;
        ret = EVT_RET_CONTINUE;
    } else if (step == 0.0f || (step > 0.0f && MP_F32(mp, 0x180) >= target) || (step < 0.0f && MP_F32(mp, 0x180) <= target)) {
        MP_F32(mp, 0x180) = target;
    }

    MP_F32(mp, 0x184) = MP_F32(mp, 0x180);
    {
        f32 a = func_80150688(MP_F32(mp, 0x180));
        MP_F32(mp, 0x178) = a;
        MP_F32(mp, 0x174) = (f32)(f64)a;
    }
    return ret;
}

s32 func_800eff6c(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    evtSetFloat(entry, args[0], MP_F32(mp, 0x178));
    return EVT_RET_CONTINUE;
}

s32 evt_mario_face_npc(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    u8 * mp = (u8 *)marioGetPtr();
    u8 * npc = (u8 *)evtNpcNameToPtr(entry, name);
    if (npc == NULL) {
        return EVT_RET_CONTINUE;
    }
    f32 angle = angleABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), MP_F32(npc, 0x2a0), MP_F32(npc, 0x2a8));
    angle = func_801504e8(angle - MP_F32(mp, 0x170));
    f32 target = (angle < 180.0f) ? 180.0f : 0.0f;
    MP_F32(mp, 0x184) = target;
    MP_F32(mp, 0x174) = func_80150688((f32)(f64)target); MP_F32(mp, 0x178) = MP_F32(mp, 0x174);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_face_coords(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 z = evtGetFloat(entry, args[1]);
    u8 * mp = (u8 *)marioGetPtr();
    f32 angle = angleABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), x, z);
    angle = func_801504e8(angle - MP_F32(mp, 0x170));
    f32 target = (angle < 180.0f) ? 180.0f : 0.0f;
    MP_F32(mp, 0x184) = target;
    MP_F32(mp, 0x174) = func_80150688((f32)(f64)target); MP_F32(mp, 0x178) = MP_F32(mp, 0x174);
    return EVT_RET_CONTINUE;
}

s32 func_800f013c(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    func_801502bc();
    return EVT_RET_CONTINUE;
}

s32 func_800f0160(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    u8 * mp = (u8 *)marioGetPtr();
    if (marioCheck3d() == 1) {
        func_801502bc();
        MP_F32(mp, 0x178) = 90.0f;
        MP_F32(mp, 0x174) = 90.0f;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f01ac(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 angle = evtGetFloat(entry, args[0]);
    u8 * mp = (u8 *)marioGetPtr();
    f32 r = reviseAngle(angle);
    MP_F32(mp, 0x184) = r;
    MP_F32(mp, 0x180) = (f32)(f64)r;
    return EVT_RET_CONTINUE;
}

s32 func_800f0210(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    evtSetFloat(entry, args[0], MP_F32(mp, 0x180));
    return EVT_RET_CONTINUE;
}

s32 evt_mario_face(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    marioLockFacingDir(&pos);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_face_free(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    marioUnlockFacing();
    return EVT_RET_CONTINUE;
}

s32 func_800f0304(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 z = evtGetFloat(entry, args[1]);
    s32 msec = evtGetValue(entry, args[2]);
    u8 * mp = (u8 *)marioGetPtr();
    if (firstRun) {
        f32 frames = (60.0f * (f32)msec) / 1000.0f;
        f32 dist = distABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), x, z);
        f32 angle = angleABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), x, z);
        if (msec <= 0) {
            __assert2("evt_mario.c", 0x2b1, "msec > 0", "MARIO_MOVE_POS() \x82\xcc\x8e\x9e\x8a\xd4\x82\xaa\x82\xa8\x82\xa9\x82\xb5\x82\xa2");
        }
        func_80150b44(frames, angle, dist / frames);
    }
    if (MP_U32(mp, 0x0) & 0x10) {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f046c(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 z = evtGetFloat(entry, args[1]);
    f32 speed = evtGetFloat(entry, args[2]);
    u8 * mp = (u8 *)marioGetPtr();
    if (firstRun) {
        f32 dist = distABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), x, z);
        f32 angle = angleABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), x, z);
        f32 v = speed / 60.0f;
        if (!(v > 0.0f)) {
            __assert2("evt_mario.c", 0x2ca, "v > 0.0f", "MARIO_MOVE_POS2() \x82\xcc\x91\xac\x93x\x82\xaa\x82\xa8\x82\xa9\x82\xb5\x82\xa2");
        }
        func_80150b44(dist / v, angle, v);
    }
    if (MP_U32(mp, 0x0) & 0x10) {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

typedef struct {
    u32 flags;
    u8 pad_04[0x4c];
    f32 f50;
    f32 f54;
    u8 pad_58[0x4];
    Vec3 pos;
    u8 pad_68[0x90];
    Vec3 f98;
    u8 pad_104[0xc];
    f32 f110;
    u8 pad_114[0xb0];
    void * hit;
    u8 pad_1c8[0xb10];
    u8 jumpPara[0x4];
    u8 pad_cdc[0x694];
    Vec3 gravVec;
} MarioPosView;

s32 func_800f05b0(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    f32 speed = evtGetFloat(entry, args[3]);
    MarioPosView * mp = (MarioPosView *)marioGetPtr();
    if (firstRun) {
        Vec3 target, curDot, tgtDot;
        target.x = x;
        target.y = y;
        target.z = z;
        distABf(mp->pos.x, mp->pos.z, x, z);
        angleABf(mp->pos.x, mp->pos.z, x, z);
        f32 v = speed / 60.0f;
        if (!(v > 0.0f)) {
            __assert2("evt_mario.c", 0x308, "v > 0.0f", "MARIO_MOVE_POS2() \x82\xcc\x91\xac\x93x\x82\xaa\x82\xa8\x82\xa9\x82\xb5\x82\xa2");
        }
        marioGravityDotProduct(&mp->pos, &curDot);
        marioGravityDotProduct(&target, &tgtDot);
        f32 dist = distABf(curDot.x, curDot.z, tgtDot.x, tgtDot.z);
        f32 angle = angleABf(curDot.x, curDot.z, tgtDot.x, tgtDot.z);
        func_80150b44(dist / v, angle, v);
    }
    if (mp->flags & 0x10) {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f0c28(f32 scale) {
    MarioPosView * mp = (MarioPosView *)marioGetPtr();
    Vec3 curDot, hitDot, unkDot;
    Vec3 hitPos, delta;
    f32 hitNormal, hitUnk;
    void * hit = ((void *(*)(Vec3 *, f32 *, f32 *, f32, f32))func_80134dd8)(&hitPos, &hitNormal, &hitUnk, scale, scale);
    if (hit != NULL) {
        marioGravityDotProduct(&mp->pos, &curDot);
        marioGravityDotProduct(&hitPos, &hitDot);
        if (curDot.y + scale <= hitDot.y) {
            marioClearJumpPara(mp->jumpPara);
            mp->hit = hit;
            curDot.y = hitDot.y;
            marioApplyGravity(&curDot, &mp->pos);
            mp->flags &= ~0x000f0000;
            marioGravityDotProduct(&mp->f98, &unkDot);
            mp->f110 = distABf(curDot.x, curDot.z, unkDot.x, unkDot.z);
            mp->f50 = 0.0f;
            mp->f54 = 0.0f;
            mp->flags &= ~0x80;
            return 1;
        }
    } else {
        ((void (*)(Vec3 *, Vec3 *, f32))PSVECScale)(&mp->gravVec, &delta, scale);
        ((void (*)(Vec3 *, Vec3 *, Vec3 *))PSVECAdd)(&mp->pos, &delta, &mp->pos);
    }
    return 0;
}

s32 evt_mario_wait_grounded(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    u8 * mp = (u8 *)marioGetPtr();
    if (firstRun) {
        entry->tempS[0] = 0;
    }
    if (MP_PTR(mp, 0x1c4) != NULL) {
        s32 ok;
        u16 mot = MP_U16(mp, 0x2c);
        if (mot <= 2) {
            ok = 1;
        } else if (mot == 0x12 && !MP_F32(mp, 0x50)) {
            ok = 1;
        } else if (mot == 4 && !MP_F32(mp, 0x50)) {
            ok = 1;
        } else {
            ok = 0;
        }
        if (ok) {
            return EVT_RET_CONTINUE;
        }
    }
    if (MP_U16(mp, 0x2c) == 0xd) {
        return EVT_RET_CONTINUE;
    }
    entry->tempS[0]++;
    if (entry->tempS[0] > 300) {
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800f1778(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    u8 * mp = (u8 *)marioGetPtr();
    if (firstRun) {
        (*(f32 *)&entry->tempS[0]) = 0.0f;
    }
    if (!(MP_U32(mp, 0xc) & 0x100) && MP_F32(mp, 0x180) == MP_F32(mp, 0x184)) {
        return EVT_RET_CONTINUE;
    }
    (*(f32 *)&entry->tempS[0]) += marioGameGetSpeedScale();
    if ((*(f32 *)&entry->tempS[0]) >= 180.0f) {
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800f1810(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    if (marioKeyOffChk() != 0) {
        return EVT_RET_BLOCK_WEAK;
    }
    if (marioCtrlOffChk() != 0) {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f1858(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 mode = evtGetValue(entry, args[0]);
    if (firstRun) {
        entry->tempS[0] = 0;
    }
    switch (entry->tempS[0]) {
        case 0:
            if (func_8016e3b8() == 2) {
                if (mode == 0) {
                    return EVT_RET_CONTINUE;
                }
                entry->tempS[0] = 1;
            }
            break;
        case 1:
            if (func_8016e3b8() != 2) {
                if (func_8016e3b8() != 3) {
                    entry->tempS[0] = 0;
                } else {
                    if (mode == 1) {
                        return EVT_RET_CONTINUE;
                    }
                    entry->tempS[0] = 2;
                }
            }
            break;
        case 2:
            if (func_8016e3b8() == 0) {
                return EVT_RET_CONTINUE;
            }
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 evt_mario_set_pose(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    const char * name = (const char *)evtGetValue(entry, args[0]);
    s32 time = evtGetValue(entry, args[1]);
    u8 * mp = (u8 *)marioGetPtr();
    MP_PTR(mp, 0x1c) = (void *)name;
    MP_S16(mp, 0x24) = (s16)time;
    MP_U32(mp, 0xc) |= 0x1000;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_wait_anim(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    u8 * mp = (u8 *)marioGetPtr();
    if (MP_U32(mp, 0xc) & 0x1000) {
        return EVT_RET_BLOCK_WEAK;
    }
    return marioIsAnimFinished() ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 func_800f1a08(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 mot = evtGetValue(entry, args[0]);
    marioGetPtr();
    marioChgMot(mot);
    return EVT_RET_CONTINUE;
}

s32 func_800f1a4c(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    if (MP_U32(mp, 0xc) & 1) {
        evtSetValue(entry, args[0], MP_U16(mp, 0x2e));
    } else {
        evtSetValue(entry, args[0], MP_U16(mp, 0x2c));
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f1abc(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    evtSetValue(entry, args[0], func_80176a10());
    return EVT_RET_CONTINUE;
}

s32 func_800f1b08(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            if (MP_U32(mp, 0x0) & 0x00100000) {
                if (seqGetSeq() != 2) {
                    func_80176918();
                    marioChgMot(0);
                    ret = EVT_RET_CONTINUE;
                } else {
                    func_80176880();
                    entry->tempS[0] = 1;
                }
            }
            break;
        case 1:
            if (func_801768b4() == 0) {
                ret = EVT_RET_CONTINUE;
            }
            break;
    }
    return ret;
}

s32 func_800f1ba8(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            func_8016c608();
            entry->tempS[0] = 1;
            break;
        case 1:
            if (MP_U16(mp, 0x2c) != 0x2b) {
                ret = EVT_RET_CONTINUE;
            }
            break;
    }
    return ret;
}

s32 func_800f1c1c(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            func_8012244c(0);
            entry->tempS[0] = 1;
            break;
        case 1:
            ret = EVT_RET_CONTINUE;
            break;
    }
    return ret;
}

s32 func_800f1c88(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            if (MP_U16(mp, 0x2c) != 0x28) {
                marioChgMot(0x28);
            }
            entry->tempS[0] = 1;
            break;
        case 1:
            if (!(MP_U32(mp, 0x4) & 0x4000)) {
                ret = EVT_RET_CONTINUE;
            }
            break;
    }
    return ret;
}

s32 func_800f1d0c(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            func_8016ccc0();
            entry->tempS[0] = 1;
            break;
        case 1:
            if (!(MP_U32(mp, 0x4) & 0x00800000)) {
                ret = EVT_RET_CONTINUE;
            }
            break;
    }
    return ret;
}

s32 func_800f1d80(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            if (MP_U32(mp, 0x4) & 0x00400000) {
                marioChgMot(0x46);
            } else if (MP_U32(mp, 0x4) & 0x100) {
                if (MP_PTR(mp, 0x1c4) != NULL) {
                    marioChgMot(0);
                } else {
                    marioChgMot(0x45);
                }
            } else {
                marioChgMot(0);
            }
            entry->tempS[0] = 1;
            break;
        case 1:
            ret = EVT_RET_CONTINUE;
            break;
    }
    return ret;
}

s32 func_800f1e30(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            if (func_80166968() != 0) {
                func_801669ac();
                entry->tempS[0] = 1;
            }
            break;
        case 1:
            if (MP_U16(mp, 0x2c) != 0x26) {
                ret = EVT_RET_CONTINUE;
            }
            break;
    }
    return ret;
}

s32 func_800f1eb0(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            if (func_8016e434() != 0) {
                func_8016e478();
                entry->tempS[0] = 1;
            }
            break;
        case 1:
            if (MP_U16(mp, 0x2c) != 0x29) {
                ret = EVT_RET_CONTINUE;
            }
            break;
    }
    return ret;
}

s32 func_800f1f30(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            marioChgMot(0);
            entry->tempS[0] = 1;
            break;
        case 1:
            ret = EVT_RET_CONTINUE;
            break;
    }
    return ret;
}

s32 func_800f1f9c(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            marioChgMot(0);
            entry->tempS[0] = 1;
            break;
        case 1:
            ret = EVT_RET_CONTINUE;
            break;
    }
    return ret;
}

s32 func_800f2008(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            marioChgMot(0);
            entry->tempS[0] = 1;
            break;
        case 1:
            ret = EVT_RET_CONTINUE;
            break;
    }
    return ret;
}

s32 func_800f2074(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_BLOCK_WEAK;
    switch (entry->tempS[0]) {
        case 0:
            if (MP_U32(mp, 0x4) & 0x00400000) {
                marioChgMot(0x46);
            } else if (MP_U32(mp, 0x4) & 0x100) {
                if (MP_PTR(mp, 0x1c4) != NULL) {
                    marioChgMot(0);
                } else {
                    marioChgMot(0x45);
                }
            } else {
                marioChgMot(0);
            }
            entry->tempS[0] = 1;
            break;
        case 1:
            ret = EVT_RET_CONTINUE;
            break;
    }
    return ret;
}

s32 func_800f2124(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    return EVT_RET_BLOCK_WEAK;
}

s32 func_800f212c(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    if (MP_U32(mp, 0x8) & 0x01000000) {
        return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f2144(u8 * mp, EvtEntry * entry) { (void)entry; (void)mp;
    s32 ret = EVT_RET_CONTINUE;
    s32 (*fn)(u8 *, EvtEntry *);
    s32 id;
    u16 mot = MP_U16(mp, 0x2c);

    if (mot == 8) {
        fn = func_800f2124;
        id = 10;
    } else if (mot == 0x12) {
        fn = func_800f1b08;
        id = 1;
    } else if (mot == 0x2b) {
        fn = func_800f1ba8;
        id = 2;
    } else if (mot == 0x24) {
        fn = func_800f1d80;
        id = 3;
    } else if (mot == 0x26) {
        fn = func_800f1e30;
        id = 4;
    } else if (mot == 0x29) {
        fn = func_800f1eb0;
        id = 5;
    } else if (mot == 0x25) {
        fn = func_800f1f30;
        id = 6;
    } else if (mot == 0x27) {
        fn = func_800f1f9c;
        id = 7;
    } else if (mot == 0x2c) {
        fn = func_800f2008;
        id = 8;
    } else if (mot == 0x11) {
        fn = func_800f2074;
        id = 9;
    } else if (mot == 0x15 || mot == 0x47 || mot == 0x48 || mot == 0x49) {
        fn = func_800f2124;
        id = 10;
    } else if (MP_U32(mp, 0x0) & 0x40000000) {
        fn = func_800f1c1c;
        id = 11;
    } else if (MP_U32(mp, 0x4) & 0x4000) {
        fn = func_800f1c88;
        id = 12;
    } else if (MP_U32(mp, 0x4) & 0x00800000) {
        fn = func_800f1d0c;
        id = 13;
    } else {
        fn = func_800f212c;
        id = 14;
    }

    if (entry->tempS[2] != id) {
        entry->tempS[0] = 0;
    }
    entry->tempS[2] = id;
    if (fn != NULL) {
        ret = fn(mp, entry);
    }
    return ret;
}

s32 func_800f2310(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    u8 * mp = (u8 *)marioGetPtr();
    if (firstRun) {
        MP_U32(mp, 0xc) |= 0x80000000;
        entry->tempS[1] = 0;
        if (marioCtrlOnChk() == 0) {
            marioCtrlOn();
            entry->tempS[1] = 1;
        }
        entry->tempS[0] = 0;
        entry->tempS[2] = 0;
    }
    s32 ret = func_800f2144(mp, entry);
    if (ret == EVT_RET_CONTINUE) {
        MP_U32(mp, 0xc) &= ~0x80000000;
        if (entry->tempS[1] != 0) {
            marioCtrlOff();
            if (MP_S8(mp, 0x34) == 0) {
                MP_U32(mp, 0x0) &= ~2;
            }
        }
    }
    return ret;
}

s32 func_800f23e4(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    func_801528d4(marioGetPtr());
    return EVT_RET_CONTINUE;
}

s32 func_800f240c(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 val = evtGetValue(entry, args[0]);
    marioGetPtr();
    func_80152900(val);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_fairy_reset(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    func_80130c80(4);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_swim_onoff(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 onOff = evtGetValue(entry, args[0]);
    u8 * mp = (u8 *)marioGetPtr();
    if (onOff != 0) {
        MP_U32(mp, 0x4) |= 0x100;
    } else {
        MP_U32(mp, 0x4) &= ~0x100;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f24d8(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    const char * name = NULL;
    u8 * mp = (u8 *)marioGetPtr();
    if (MP_PTR(mp, 0x1c4) != NULL) {
        name = hitGetName(MP_PTR(mp, 0x1c4));
    }
    evtSetValue(entry, args[0], (s32)name);
    return EVT_RET_CONTINUE;
}

s32 func_800f2544(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    const char * name = NULL;
    u8 * mp = (u8 *)marioGetPtr();
    if (MP_PTR(mp, 0x1d8) != NULL) {
        name = hitGetName(MP_PTR(mp, 0x1d8));
    }
    evtSetValue(entry, args[0], (s32)name);
    return EVT_RET_CONTINUE;
}

s32 evt_set_gravity(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    marioSetGravity(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_get_gravity(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    evtSetValue(entry, args[0], marioGetGravity());
    return EVT_RET_CONTINUE;
}

s32 func_800f262c(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 val = evtGetValue(entry, args[0]);
    if (val == 2) {
        func_801173b4();
    } else if (val == 1) {
        func_8011730c();
    } else {
        func_801174ec();
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f267c(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    if (evtGetValue(entry, args[0]) != 0) {
        func_80150288(0.8f);
    } else {
        func_80150250();
    }
    return EVT_RET_CONTINUE;
}

typedef struct MarioReverseEvt {
    Vec3 pos;
    s32 script;
    s32 unk_10;
    s32 unk_14;
} MarioReverseEvt;

s32 func_800f26c0(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 type = evtGetValue(entry, args[0]);
    u8 * mp = (u8 *)marioGetPtr();
    Vec3 pos;
    if (type == 0) {
        pos.x = evtGetFloat(entry, args[1]);
        pos.y = evtGetFloat(entry, args[2]);
        pos.z = evtGetFloat(entry, (args += 4)[-1]);
    } else {
        const char * name = (const char *)evtGetValue(entry, (args += 2)[-1]);
        mapObjGetPos(name, &pos);
    }
    s32 script = evtGetValue(entry, args[0]);
    s32 i;
    u8 * p = mp;
    for (i = 0; i < 10; p += 0x18, i++) {
        if (*(s32 *)(p + 0x1394) == 0) {
            *(Vec3 *)(mp + 0x1388 + i * 0x18) = pos;
            *(s32 *)(mp + 0x1394 + i * 0x18) = script;
            *(s32 *)(mp + 0x1398 + i * 0x18) = 0;
            break;
        }
    }
    if (i >= 10) {
        __assert2(lbl_8032ff90, 0x9d0, lbl_8032ff90 + 0xd2, lbl_8032ff90 + 0xeb);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f27f4(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x1 = evtGetFloat(entry, args[0]);
    f32 y1 = evtGetFloat(entry, args[1]);
    f32 w1 = evtGetFloat(entry, args[2]);
    f32 h1 = evtGetFloat(entry, args[3]);
    f32 x2 = evtGetFloat(entry, args[4]);
    f32 y2 = evtGetFloat(entry, args[5]);
    f32 w2 = func_801669e0();
    f32 h2 = func_80166a7c();
    s32 hit = 1;
    if (x1 - 0.5f * w1 > x2 + 0.5f * w2) {
        hit = 0;
    }
    if (x1 + 0.5f * w1 < x2 - 0.5f * w2) {
        hit = 0;
    }
    if (y1 - 0.5f * h1 > y2 + 0.5f * h2) {
        hit = 0;
    }
    if (y1 + 0.5f * h1 < y2 - 0.5f * h2) {
        hit = 0;
    }
    evtSetValue(entry, args[6], hit);
    return EVT_RET_CONTINUE;
}

s32 func_800f2974(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    evtSetValue(entry, args[0], func_8012b090() != 0);
    return EVT_RET_CONTINUE;
}

s32 func_800f29c8(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 type = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    s32 flags = evtGetValue(entry, args[4]);
    s32 dmg = evtGetValue(entry, args[5]);
    marioGetPtr();
    switch (type) {
        case 1:
            marioTakeDamage(NULL, 0, 1);
            break;
        case 2:
            marioTakeDamage(NULL, flags, dmg);
            break;
        case 3: {
            Vec3 pos;
            pos.x = x;
            pos.y = y;
            pos.z = z;
            marioTakeDamage(&pos, flags, dmg);
            break;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_tamara_onoff(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    if (evtGetValue(entry, args[0]) != 0) {
        marioAddTamara();
    } else {
        marioRemoveTamara();
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_tamara_chg_mode(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 mode = evtGetValue(entry, args[0]);
    u8 * mp = (u8 *)marioGetPtr();
    if (!(MP_U32(mp, 0x4) & 0x00200000)) {
        return EVT_RET_CONTINUE;
    }
    u8 * fairy = (u8 *)fairyGetExtra();
    if (fairy == NULL) {
        return EVT_RET_CONTINUE;
    }
    switch (mode) {
        case 0:
            func_8012d8b4(fairy);
            break;
        case 1:
            MP_U32(fairy, 0xcc) = 0;
            fairyEnterRunMode(fairy, 2);
            break;
        case 2:
            MP_U32(fairy, 0xcc) = 0;
            fairyEnterRunMode(fairy, 1);
            break;
        default:
            __assert2(lbl_8032ff90, 0xa53, lbl_8032ff90 + 0x121, lbl_8032ff90 + 0x123, mode);
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f2c00(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    if (!(MP_U32(mp, 0x4) & 0x00200000)) {
        evtSetValue(entry, args[0], -1);
        return EVT_RET_CONTINUE;
    }
    void * fairy = fairyGetExtra();
    if (fairy == NULL) {
        evtSetValue(entry, args[0], -1);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(entry, args[0], fairyGetNum(fairy));
    return EVT_RET_CONTINUE;
}

s32 func_800f2c98(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    func_80114af0();
    return EVT_RET_CONTINUE;
}

s32 func_800f2cbc(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    if (evtGetValue(entry, args[0]) != 0) {
        marioAddAngeko();
    } else {
        marioRemoveAngeko();
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f2cfc(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    if (!(MP_U32(mp, 0x4) & 0x00080000)) {
        return EVT_RET_CONTINUE;
    }
    void * fairy = fairyGetExtra();
    if (fairy == NULL) {
        return EVT_RET_CONTINUE;
    }
    evtSetValue(entry, args[0], fairyGetNum(fairy));
    return EVT_RET_CONTINUE;
}

s32 func_800f2d74(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    func_8015affc(x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_800f2df4(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    func_8015b0bc(evtGetValue(entry, args[0]) != 0);
    return EVT_RET_CONTINUE;
}

s32 func_800f2e30(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    func_8015eff4();
    return EVT_RET_CONTINUE;
}

s32 func_800f2e54(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    evtSetValue(entry, args[0], (s32)MP_U32(mp, 0x10));
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_bottomless_cb(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u32 cb = (u32)evtGetValue(entry, args[0]);
    u32 arg = (u32)evtGetValue(entry, args[1]);
    u8 * mp = (u8 *)marioGetPtr();
    MP_U32(mp, 0x14f4) = cb;
    MP_U32(mp, 0x14f8) = arg;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_bottomless_cb(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    evtSetValue(entry, args[0], (s32)MP_U32(mp, 0x14f4));
    evtSetValue(entry, args[1], (s32)MP_U32(mp, 0x14f8));
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_anim_change_handler(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u32 handler = (u32)evtGetValue(entry, args[0]);
    u8 * mp = (u8 *)marioGetPtr();
    MP_U32(mp, 0x28) = handler;
    return EVT_RET_CONTINUE;
}

s32 func_800f2fa8(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 z = evtGetFloat(entry, args[0]);
    func_8012cf20();
    u8 * mp = (u8 *)marioGetPtr();
    MP_F32(mp, 0x64) = z;
    return EVT_RET_CONTINUE;
}

s32 func_800f2fec(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 idx = evtGetValue(entry, args[0]);
    f32 val = evtGetFloat(entry, args[1]);
    u8 * mp = (u8 *)marioGetPtr();
    if (!(MP_U32(mp, 0x0) & 0x00400000)) {
        return EVT_RET_CONTINUE;
    }
    if (idx == 0) {
        MP_F32(mp, 0x1500) = val;
    } else {
        MP_F32(mp, 0x1504) = val;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f3074(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    if (evtGetValue(entry, args[0]) == 0) {
        func_8012cf44(0);
    } else {
        func_8012cf44(1);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f30bc(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    s32 arg = evtGetValue(entry, args[3]);
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    marioLockRespawnPos(&pos, arg);
    return EVT_RET_CONTINUE;
}

s32 func_800f315c(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    marioUnlockRespawnPos();
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_pane_boundaries(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    marioSetPaneBoundaries((void *)evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_pane_for_pos(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    s32 pane = marioGetPaneForPos(&pos);
    evtSetValue(entry, args[3], pane);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_pane(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 pane = evtGetValue(entry, args[0]);
    u8 * mp = (u8 *)marioGetPtr();
    MP_S32(mp, 0x1550) = pane;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_pane_change_func(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u32 fn = (u32)evtGetValue(entry, args[0]);
    u8 * mp = (u8 *)marioGetPtr();
    MP_U32(mp, 0x1558) = fn;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_pane_change_func(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    evtSetValue(entry, args[0], (s32)MP_U32(mp, 0x1558));
    return EVT_RET_CONTINUE;
}

s32 func_800f3310(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    func_8012d98c();
    return EVT_RET_CONTINUE;
}

s32 func_800f3334(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    func_8012d9fc(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_mario_check_3d(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    evtSetValue(entry, args[0], marioCheck3d());
    return EVT_RET_CONTINUE;
}

s32 func_800f33b0(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    u8 * mp = (u8 *)marioGetPtr();
    f32 ox, oy, oz;
    switch (MP_S8(mp, 0x38)) {
        case 0:
            ox = 22.0f; oy = 23.0f; oz = -8.0f;
            break;
        case 1:
            ox = 19.0f; oy = 21.0f; oz = -8.0f;
            break;
        case 2:
            ox = 43.0f; oy = 22.0f; oz = -8.0f;
            break;
        case 3:
            ox = 23.0f; oy = 23.0f; oz = -8.0f;
            break;
    }
    f32 s1, c1, s2, c2;
    sincosf(func_8015051c(MP_F32(mp, 0x184)), &s1, &c1);
    sincosf(MP_F32(mp, 0x170), &s2, &c2);
    f32 x = MP_F32(mp, 0x5c) + s1 * ox + s2 * oz;
    f32 y = MP_F32(mp, 0x60) + oy;
    f32 z = MP_F32(mp, 0x64) + c1 * ox + c2 * oz;
    evtSetFloat(entry, args[0], x);
    evtSetFloat(entry, args[1], y);
    evtSetFloat(entry, args[2], z);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_calc_damage_to_enemy(EvtEntry * entry, bool firstRun) { (void)entry; (void)firstRun;
    EvtScriptCode * args = entry->pCurData;
    s32 a = evtGetValue(entry, args[0]);
    s32 b = evtGetValue(entry, args[1]);
    EvtScriptCode out = args[2];
    s32 dmg = marioCalcDamageToEnemy(a, b);
    evtSetValue(entry, out, dmg);
    return EVT_RET_CONTINUE;
}


extern const char lbl_8032ff90[];
void func_80144bbc(f32 a, f32 b, f32 c, f32 d);
void func_801444d0(void * jumpPara);
void func_801442b4(void * jumpPara);
void func_80113524(void);

s32 func_800f074c(EvtEntry * entry, bool firstRun);
s32 evt_mario_walk_back_from_pos(EvtEntry * entry, bool firstRun);
s32 func_800f0d58(EvtEntry * entry, bool firstRun);
s32 func_800f119c(EvtEntry * entry, bool firstRun);

#pragma warn_implicitconv off
s32 func_800f074c(EvtEntry * entry, bool firstRun) {
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 z = evtGetFloat(entry, args[1]);
    s32 timeMs = evtGetValue(entry, args[2]);
    s32 isNpc = evtGetValue(entry, args[3]);
    u8 * mp = (u8 *)marioGetPtr();
    f32 lookX, lookZ;
    if (isNpc == 0) {
        lookX = evtGetFloat(entry, args[4]);
        lookZ = evtGetFloat(entry, args[5]);
    } else {
        u8 * npc = (u8 *)evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[4]));
        lookX = *(f32 *)(npc + 0x2a0);
        lookZ = *(f32 *)(npc + 0x2a8);
    }
    if (firstRun) {
        f32 frames = (60.0f * (f32)timeMs) / 1000.0f;
        f32 dist = distABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), x, z);
        f32 ang = angleABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), x, z);
        if (timeMs <= 0) {
            __assert2(lbl_8032ff90, 0x338, lbl_8032ff90 + 0xc, lbl_8032ff90 + 0x63);
        }
        func_80150b44(frames, ang, dist / frames);
        MP_U32(mp, 0) |= 0x20U;
    }
    MP_F32(mp, 0x174) = angleABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), lookX, lookZ);
    if (MP_U32(mp, 0) & 0x10U) {
        return 0;
    }
    {
        f32 diff = func_801504e8(angleABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), lookX, lookZ) - MP_F32(mp, 0x170));
        f32 targetDir = (diff < 180.0f) ? 180.0f : 0.0f;
        if (__fabsf(MP_F32(mp, 0x184) - targetDir) > 1.0f) {
            {
                f32 _t = (diff < 180.0f) ? 180.0f : 0.0f;
                MP_F32(mp, 0x184) = _t;
                MP_F32(mp, 0x174) = func_80150688((f32)(f64)_t); MP_F32(mp, 0x178) = MP_F32(mp, 0x174);
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_walk_back_from_pos(EvtEntry * entry, bool firstRun) {
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 z = evtGetFloat(entry, args[1]);
    f32 speed = evtGetFloat(entry, args[2]);
    s32 isNpc = evtGetValue(entry, args[3]);
    u8 * mp = (u8 *)marioGetPtr();
    f32 lookX, lookZ;
    if (isNpc == 0) {
        lookX = evtGetFloat(entry, args[4]);
        lookZ = evtGetFloat(entry, args[5]);
    } else {
        u8 * npc = (u8 *)evtNpcNameToPtr(entry, (const char *)evtGetValue(entry, args[4]));
        lookX = *(f32 *)(npc + 0x2a0);
        lookZ = *(f32 *)(npc + 0x2a8);
    }
    if (firstRun) {
        f32 dist = distABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), x, z);
        f32 ang = angleABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), x, z);
        f32 spd = speed / 60.0f;
        if (!(spd > 0.0f)) {
            __assert2(lbl_8032ff90, 0x374, lbl_8032ff90 + 0x37, lbl_8032ff90 + 0x8a);
        }
        func_80150b44(dist / spd, ang, spd);
        MP_U32(mp, 0) |= 0x20U;
    }
    MP_F32(mp, 0x174) = angleABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), lookX, lookZ);
    if (MP_U32(mp, 0) & 0x10U) {
        return 0;
    }
    {
        f32 diff = func_801504e8(angleABf(MP_F32(mp, 0x5c), MP_F32(mp, 0x64), lookX, lookZ) - MP_F32(mp, 0x170));
        f32 targetDir = (diff < 180.0f) ? 180.0f : 0.0f;
        if (__fabsf(MP_F32(mp, 0x184) - targetDir) > 1.0f) {
            {
                f32 _t = (diff < 180.0f) ? 180.0f : 0.0f;
                MP_F32(mp, 0x184) = _t;
                MP_F32(mp, 0x174) = func_80150688((f32)(f64)_t); MP_F32(mp, 0x178) = MP_F32(mp, 0x174);
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800f0d58(EvtEntry * entry, bool firstRun) {
    EvtScriptCode * args = entry->pCurData;
    f32 tx = evtGetFloat(entry, args[0]);
    f32 ty = evtGetFloat(entry, args[1]);
    f32 tz = evtGetFloat(entry, args[2]);
    f32 height = evtGetFloat(entry, args[3]);
    s32 timeMs = evtGetValue(entry, args[4]);
    u8 * mp = (u8 *)marioGetPtr();
    f32 frames = (60.0f * (f32)timeMs) / 1000.0f;
    Vec3 dst, curDot, dstDot, tmp;
    f32 s, c;

    if (firstRun) {
        *(s32 *)((u8 *)entry + 0x74) = 0;
    }
    if (height <= -1000.0f) {
        height = 20.0f;
    }
    if (*(s32 *)((u8 *)entry + 0x74) > 0 && *(u16 *)(mp + 0x2c) != 6) {
        return EVT_RET_CONTINUE;
    }
    dst.x = tx;
    dst.y = ty;
    dst.z = tz;

    switch (*(s32 *)((u8 *)entry + 0x74)) {
        case 0:
            marioChgMot(6);
            marioGravityDotProduct((Vec3 *)(mp + 0x5c), &curDot);
            marioGravityDotProduct(&dst, &dstDot);
            {
                f32 dist = distABf(curDot.x, curDot.z, dstDot.x, dstDot.z);
                if (dist < 0.01f) {
                    MP_F32(mp, 0x148) = 0.0f;
                } else {
                    MP_F32(mp, 0x148) = dist / frames;
                    { f32 _a = angleABf(curDot.x, curDot.z, dstDot.x, dstDot.z); MP_F32(mp, 0x178) = _a; MP_F32(mp, 0x174) = (f32)(f64)_a; }
                }
            }
            {
                f32 halfF = 0.5f * frames;
                f32 dy = dstDot.y - curDot.y;
                f32 g;
                if (dy > 1.0f) {
                    height = dy + MP_F32(mp, 0x198);
                }
                g = (height + height) / (halfF * halfF - halfF);
                func_80144bbc(g * halfF, -g, 0.0f, 0.0f);
            }
            (*(s32 *)((u8 *)entry + 0x74))++;
            break;
        case 1:
            {
                f32 spd = MP_F32(mp, 0x148) * marioGameGetSpeedScale();
                sincosf(MP_F32(mp, 0x178), &s, &c);
                ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x1364), &tmp, spd * s);
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
                ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x137c), &tmp, spd * c);
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
                func_801444d0(mp + 0xcd8);
                if (MP_F32(mp, 0xcd8) >= MP_F32(mp, 0xcdc) || MP_F32(mp, 0xce0) <= 0.0f) {
                    f32 halfF, dy, g;
                    marioGravityDotProduct((Vec3 *)(mp + 0x5c), &curDot);
                    marioGravityDotProduct(&dst, &dstDot);
                    halfF = 0.5f * frames;
                    dy = dstDot.y - curDot.y;
                    g = (dy + dy) / (halfF * halfF - halfF);
                    if (g >= 0.0f) {
                        g = -0.1f;
                    }
                    func_80144bbc(0.0f, g, 0.0f, 0.0f);
                    MP_U32(mp, 0) &= ~0x10000U;
                    MP_U32(mp, 0) |= 0x20000U;
                    (*(s32 *)((u8 *)entry + 0x74))++;
                } else {
                    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x1370), &tmp, MP_F32(mp, 0xce0));
                    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
                }
            }
            break;
        case 2:
            {
                f32 spd = MP_F32(mp, 0x148) * marioGameGetSpeedScale();
                sincosf(MP_F32(mp, 0x178), &s, &c);
                ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x1364), &tmp, spd * s);
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
                ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x137c), &tmp, spd * c);
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
                func_801442b4(mp + 0xcd8);
                if (func_800f0c28(MP_F32(mp, 0xce0)) != 0) {
                    marioClearJumpPara(mp + 0xcd8);
                    MP_U32(mp, 0) &= ~0xf0000U;
                    MP_U32(mp, 4) &= ~1U;
                    MP_F32(mp, 0x148) = 0.0f;
                    MP_F32(mp, 0x3d0) = 0.0f;
                    marioChgMot(0);
                    return EVT_RET_CONTINUE;
                }
            }
            break;
    }
    return 0;
}

s32 func_800f119c(EvtEntry * entry, bool firstRun) {
    EvtScriptCode * args = entry->pCurData;
    f32 tx = evtGetFloat(entry, args[0]);
    f32 ty = evtGetFloat(entry, args[1]);
    f32 tz = evtGetFloat(entry, args[2]);
    f32 height = evtGetFloat(entry, args[3]);
    s32 timeMs = evtGetValue(entry, args[4]);
    u8 * mp = (u8 *)marioGetPtr();
    f32 frames = (60.0f * (f32)timeMs) / 1000.0f;
    Vec3 dst, curDot, dstDot, tmp;
    f32 s, c;

    if (firstRun) {
        *(s32 *)((u8 *)entry + 0x74) = 0;
        *(f32 *)((u8 *)entry + 0x78) = 0.0f;
    }
    if (height <= -1000.0f) {
        height = 20.0f;
    }
    if (*(s32 *)((u8 *)entry + 0x74) > 0 && *(u16 *)(mp + 0x2c) != 6) {
        return EVT_RET_CONTINUE;
    }
    dst.x = tx;
    dst.y = ty;
    dst.z = tz;

    switch (*(s32 *)((u8 *)entry + 0x74)) {
        case 0:
            marioChgMot(6);
            marioGravityDotProduct((Vec3 *)(mp + 0x5c), &curDot);
            marioGravityDotProduct(&dst, &dstDot);
            {
                f32 dist = distABf(curDot.x, curDot.z, dstDot.x, dstDot.z);
                if (dist < 0.01f) {
                    MP_F32(mp, 0x148) = 0.0f;
                } else {
                    MP_F32(mp, 0x148) = dist / frames;
                    { f32 _a = angleABf(curDot.x, curDot.z, dstDot.x, dstDot.z); MP_F32(mp, 0x178) = _a; MP_F32(mp, 0x174) = (f32)(f64)_a; }
                }
            }
            {
                f32 halfF = 0.5f * frames;
                f32 dy = dstDot.y - curDot.y;
                f32 g;
                if (dy > 1.0f) {
                    height = dy + MP_F32(mp, 0x198);
                }
                g = (height + height) / (halfF * halfF - halfF);
                func_80144bbc(g * halfF, -g, 0.0f, 0.0f);
            }
            (*(s32 *)((u8 *)entry + 0x74))++;
            break;
        case 1:
            {
                f32 spd = MP_F32(mp, 0x148) * marioGameGetSpeedScale();
                sincosf(MP_F32(mp, 0x178), &s, &c);
                ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x1364), &tmp, spd * s);
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
                ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x137c), &tmp, spd * c);
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
                func_801444d0(mp + 0xcd8);
                if (MP_F32(mp, 0xcd8) >= MP_F32(mp, 0xcdc) || MP_F32(mp, 0xce0) <= 0.0f) {
                    f32 halfF, dy, g;
                    marioGravityDotProduct((Vec3 *)(mp + 0x5c), &curDot);
                    marioGravityDotProduct(&dst, &dstDot);
                    halfF = 0.5f * frames;
                    dy = dstDot.y - curDot.y;
                    g = (dy + dy) / (halfF * halfF - halfF);
                    if (g >= 0.0f) {
                        g = -0.1f;
                    }
                    func_80144bbc(0.0f, g, 0.0f, 0.0f);
                    MP_U32(mp, 0) &= ~0x10000U;
                    MP_U32(mp, 0) |= 0x20000U;
                    (*(s32 *)((u8 *)entry + 0x74))++;
                } else {
                    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x1370), &tmp, MP_F32(mp, 0xce0));
                    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
                    *(f32 *)((u8 *)entry + 0x78) += MP_F32(mp, 0xce0);
                }
            }
            break;
        case 2:
            {
                f32 spd = MP_F32(mp, 0x148) * marioGameGetSpeedScale();
                sincosf(MP_F32(mp, 0x178), &s, &c);
                ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x1364), &tmp, spd * s);
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
                ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x137c), &tmp, spd * c);
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
                func_801442b4(mp + 0xcd8);
                if (func_800f0c28(MP_F32(mp, 0xce0)) != 0) {
                    marioClearJumpPara(mp + 0xcd8);
                    MP_U32(mp, 0) &= ~0xf0000U;
                    MP_U32(mp, 4) &= ~1U;
                    MP_F32(mp, 0x148) = 0.0f;
                    MP_F32(mp, 0x3d0) = 0.0f;
                    marioChgMot(0);
                    return EVT_RET_CONTINUE;
                }
                {
                    f32 acc = *(f32 *)((u8 *)entry + 0x78) + MP_F32(mp, 0xce0);
                    if (acc <= 0.0f) {
                        ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x1370), &tmp, -acc);
                        ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &tmp, (Vec3 *)(mp + 0x5c));
                        marioClearJumpPara(mp + 0xcd8);
                        MP_U32(mp, 0) &= ~0xf0000U;
                        MP_U32(mp, 4) &= ~1U;
                        MP_F32(mp, 0x148) = 0.0f;
                        MP_F32(mp, 0x3d0) = 0.0f;
                        if (MP_U32(mp, 4) & 0x100U) {
                            func_80113524();
                        } else {
                            marioChgMot(0);
                        }
                        return EVT_RET_CONTINUE;
                    }
                    *(f32 *)((u8 *)entry + 0x78) = acc;
                }
            }
            break;
    }
    return 0;
}

}
