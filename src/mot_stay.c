#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern u8 * marioGetPtr(void);
extern void spsndSFXOff(u32 id);
extern s32 func_80151354(void);
extern void marioChgMot(s32 mot);

void func_80112a2c(u8 * mp);
void func_801129a0(void);

void func_80112a2c(u8 * mp) {
    *(u32 *)(mp + 8) &= ~0x00004000U;
    if (*(s32 *)(mp + 0x3ac) == 4) {
        *(s32 *)(mp + 0x3ac) = 0;
    }
    {
        u8 * m = marioGetPtr();
        u32 sfx = *(u32 *)(m + 0x348);
        if (sfx != 0xffffffffU) {
            spsndSFXOff(sfx);
            *(s32 *)(m + 0x348) = -1;
        }
    }
}

void func_801129a0(void) {
    u8 * mp = marioGetPtr();
    switch (func_80151354()) {
        case 0:
            marioChgMot(0);
            break;
        case 2:
            if (*(u32 *)(mp + 0x10) & 2U) {
                marioChgMot(2);
            } else {
                marioChgMot(1);
            }
            break;
        case 1:
            marioChgMot(1);
            break;
    }
}


extern const char lbl_80332c98[];
extern void marioChgPose(const char *);
void func_80112a98(void);

void func_80112a98(void) {
    u8 *mp = (u8 *)marioGetPtr();
    if (*(u16 *)(mp + 0x2c) == 0 && ((*(u32 *)(mp + 0xc) & 1U) || *(s32 *)(mp + 0x3c) != 0)) {
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0x44) = 0.0f;
        marioChgPose(lbl_80332c98);
    }
}


extern void func_801765e0(void);
extern void marioClearJumpPara(void *);
extern void marioSoundInit(void);
extern void func_801765a4(void);
extern void marioChgMot2(s32);
extern void func_8017684c(void);
extern f32 marioGameGetSpeedScale(void);
extern s32 func_80146570(void);
extern s32 func_801513a4(void);
extern s32 strcmp(const char *, const char *);
extern s32 marioIsAnimFinished(void);
extern s32 func_80146ae8(void);
extern s32 func_801466a8(void);
extern s32 func_80148870(void);
extern s32 func_801468c8(void);
extern s32 func_8012dab0(void);
extern s32 pouchGetHp(void);
extern s32 sysMsec2Frame(s32);
extern s32 pouchCheckPixlSelected(s32);
extern u32 spsndSFXOn_3D(const char *, void *);
extern u8 *gp;

static s32 stay_isPinch(void) {
    if (func_8012dab0() != 0) {
        return 0;
    }
    return pouchGetHp() <= 1;
}

static void stay_playSleepSfx(void) {
    u8 *m2 = marioGetPtr();
    if (pouchCheckPixlSelected(0xe5) == 0) {
        const char *sfx;
        switch (*(s8 *)(m2 + 0x38)) {
            case 0: sfx = lbl_80332c98 + 0x20; break;
            case 1: return;
            case 2: sfx = lbl_80332c98 + 0x34; break;
            case 3: sfx = lbl_80332c98 + 0x48; break;
        }
        *(u32 *)(m2 + 0x348) = spsndSFXOn_3D(sfx, m2 + 0x5c);
    }
}

void func_80111fe8(u8 *mp);
void func_80111fe8(u8 *mp) {
    s32 init = 0;

    if (*(u32 *)(mp + 4) & 0x00400000U) {
        if (*(u32 *)mp & 0x00100000U) {
            func_801765e0();
        } else {
            marioChgMot(0x46);
        }
        return;
    }

    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)mp &= ~0x000f0000U;
        *(u32 *)(mp + 4) &= ~1U;
        marioClearJumpPara(mp + 0xcd8);
        *(f32 *)(mp + 0x50) = 0.0f;
        *(f32 *)(mp + 0x44) = 0.0f;
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0xf8) = *(f32 *)(mp + 0x5c);
        *(f32 *)(mp + 0xfc) = *(f32 *)(mp + 0x60);
        *(f32 *)(mp + 0x100) = *(f32 *)(mp + 0x64);
        *(s32 *)(mp + 0x360) = 0;
        *(s16 *)(mp + 0x42) = 0;
        *(f32 *)(mp + 0x364) = 0.0f;
        marioSoundInit();

        if (*(u32 *)mp & 0x40000000U) {
            marioChgPose(lbl_80332c98);
        } else {
            if (*(u32 *)mp & 0x00100000U) {
                func_801765a4();
            } else if (*(u32 *)(mp + 8) & 0x01000000U) {
                marioChgMot2(0x12);
                func_8017684c();
            }
            if (*(s32 *)(mp + 0x3ac) != 1 && *(s32 *)(mp + 0x3ac) != 3 && *(s32 *)(mp + 0x3ac) != 4) {
                if (*(s32 *)(mp + 0x3a4) != 0) {
                    *(s32 *)(mp + 0x3ac) = 2;
                    marioChgPose(lbl_80332c98 + 4);
                } else {
                    *(s32 *)(mp + 0x3ac) = 0;
                    marioChgPose(lbl_80332c98);
                }
            }
        }

        if (*(u16 *)(mp + 0x2e) != 0x12) {
            *(f32 *)(mp + 0x3d0) = 0.0f;
        }
        if (!(*(u32 *)mp & 0x10U)) {
            *(f32 *)(mp + 0x148) = 0.0f;
        }
        init = 1;
        *(u32 *)(mp + 4) &= ~0x30000000U;
        *(u32 *)mp &= ~0x00008000U;
    }

    *(f32 *)(mp + 0x364) += marioGameGetSpeedScale();
    if (*(f32 *)(mp + 0x364) > 10000.0f) {
        *(f32 *)(mp + 0x364) = 10000.0f;
    }

    if (*(f32 *)(mp + 0x48) <= 0.0f) {
        *(u32 *)(mp + 8) &= ~0x00004000U;
    }

    if (*(u32 *)mp & 0x40000000U) {
        if (func_80146570() != 0) {
            return;
        }
        if (*(f32 *)(mp + 0x168)) {
            if (func_801513a4() != 0 && !(*(u32 *)(mp + 0x10) & 2U)) {
                marioChgMot(2);
            } else {
                marioChgMot(1);
            }
        }
        return;
    }

    if (*(s32 *)(mp + 0x3ac) == 3 && strcmp(*(const char **)(mp + 0x1c), lbl_80332c98) == 0) {
        *(s32 *)(mp + 0x3ac) = 0;
    }
    if (*(s32 *)(mp + 0x3ac) == 1 && marioIsAnimFinished() != 0) {
        *(s32 *)(mp + 0x3ac) = 2;
        marioChgPose(lbl_80332c98 + 4);
    }
    if (*(s32 *)(mp + 0x3ac) == 3 && marioIsAnimFinished() != 0) {
        *(s32 *)(mp + 0x3ac) = 0;
        marioChgPose(lbl_80332c98);
    }
    if (*(s32 *)(mp + 0x3ac) == 0 && strcmp(*(const char **)(mp + 0x1c), lbl_80332c98 + 8) == 0 && marioIsAnimFinished() != 0) {
        marioChgPose(lbl_80332c98);
    }

    if (func_80146ae8() != 0) {
        return;
    }
    if (!((*(u32 *)mp & 0x01000000U) && init != 0)) {
        if (func_801466a8() != 0) {
            return;
        }
    }
    if (func_80148870() != 0) {
        return;
    }
    if (func_801468c8() != 0) {
        return;
    }
    if (*(u16 *)(mp + 0x2e) != 0xe && (*(s32 *)(mp + 0x1c4) != 0 || *(s32 *)(mp + 0x3b0) != 0)) {
        if (func_80146570() != 0) {
            return;
        }
    }

    {
        s32 moving = 0;
        if (*(f32 *)(mp + 0x168)) {
            moving = 1;
        }
        if (moving) {
            if ((s32)*(u8 *)(mp + 0x38) == 2 && *(s32 *)(mp + 0x3c) >= 0xc8) {
                if (*(s32 *)(mp + 0x3c) < 0xd2) {
                    *(s32 *)(mp + 0x3c) = 0xd2;
                }
            } else {
                if (func_801513a4() != 0 && !(*(u32 *)(mp + 0x10) & 2U)) {
                    marioChgMot(2);
                } else {
                    marioChgMot(1);
                }
            }
        }
    }

    if ((*(u32 *)mp & 8U) || (*(u32 *)(mp + 0xc) & 0x08000000U) || (*(u32 *)(mp + 8) & 0x40000000U)) {
        if (*(s32 *)(mp + 0x3c) > 0) {
            const char *pose = *(const char **)(mp + 0x1c);
            if (strcmp(pose, lbl_80332c98) != 0 && strcmp(pose, lbl_80332c98 + 0xe) != 0) {
                marioChgPose(lbl_80332c98);
                *(s32 *)(mp + 0x3c) = 0;
                *(u32 *)(mp + 8) &= ~0x00004000U;
            }
        }
        return;
    }

    if (*(s32 *)(mp + 0x3a4) != 0 || *(s32 *)(mp + 0x3ac) == 3) {
        *(f32 *)(mp + 0x44) = 0.0f;
        return;
    }

    if (*(f32 *)(mp + 0x48) && !(*(u32 *)(mp + 8) & 0x00100000U) && (*(u32 *)(mp + 8) & 0x00004000U)) {
        if (*(s32 *)(mp + 0x3c) < 0xc8) {
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) = 0xc8;
        }
    } else if (!stay_isPinch()) {
        if (*(s32 *)(mp + 0x3c) >= 0xc8) {
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                marioChgPose(lbl_80332c98 + 0x13);
            } else {
                marioChgPose(lbl_80332c98);
            }
            *(s32 *)(mp + 0x3c) = 0;
            *(f32 *)(mp + 0x44) = 0.0f;
        }
    } else {
        if (*(s32 *)(mp + 0x3c) >= 0x64 && *(s32 *)(mp + 0x3c) < 0xc8) {
            marioChgPose(lbl_80332c98);
            *(s32 *)(mp + 0x3c) = 0;
            *(f32 *)(mp + 0x44) = 0.0f;
        }
    }

    switch (*(s32 *)(mp + 0x3c)) {
        case 0:
            if (strcmp(*(const char **)(mp + 0x1c), lbl_80332c98 + 0x13) == 0 && marioIsAnimFinished() != 0) {
                marioChgPose(lbl_80332c98);
            }
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
            if (!stay_isPinch()) {
                if (*(f32 *)(mp + 0x44) >= 3000.0f) {
                    *(s32 *)(mp + 0x3c) = 0x64;
                }
            } else {
                if (*(f32 *)(mp + 0x44) >= 60.0f) {
                    *(s32 *)(mp + 0x3c) = 0xc8;
                }
            }
            break;
        case 0x64:
            marioChgPose(lbl_80332c98 + 0x18);
            *(f32 *)(mp + 0x44) = 50.0f;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 0x65:
            if (marioIsAnimFinished() != 0) {
                marioChgPose(lbl_80332c98);
                *(f32 *)(mp + 0x44) = 100.0f;
                *(s32 *)(mp + 0x3c) += 1;
            }
            break;
        case 0x66:
            *(f32 *)(mp + 0x44) -= marioGameGetSpeedScale();
            if (*(f32 *)(mp + 0x44) > 0.0f) {
                break;
            }
            marioChgPose(lbl_80332c98 + 0x1c);
            *(s16 *)(mp + 0x24) = 0;
            *(f32 *)(mp + 0x44) = 0.0f;
            *(s32 *)(mp + 0x3c) = 0x6e;
            *(s32 *)(mp + 0x360) = 0;
            break;
        case 0x6e: {
            f32 prev;
            s32 playSfx;
            {
                s32 lim = sysMsec2Frame(10000);
                *(s32 *)(mp + 0x360) += 1;
                if (*(s32 *)(mp + 0x360) >= lim) {
                *(s32 *)(mp + 0x360) = sysMsec2Frame(10000);
                }
            }
            prev = *(f32 *)(mp + 0x44);
            playSfx = 0;
            *(f32 *)(mp + 0x44) += marioGameGetSpeedScale();
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                if (prev < 90.0f && *(f32 *)(mp + 0x44) >= 90.0f) {
                    playSfx = 1;
                }
                if (*(f32 *)(mp + 0x44) >= 420.0f) {
                    *(f32 *)(mp + 0x44) -= 420.0f;
                }
            } else {
                if (prev < 16.0f && *(f32 *)(mp + 0x44) >= 16.0f) {
                    playSfx = 1;
                }
                if (*(f32 *)(mp + 0x44) >= 160.0f) {
                    *(f32 *)(mp + 0x44) -= 160.0f;
                }
            }
            if (playSfx != 0) {
                stay_playSleepSfx();
            }
            break;
        }
        case 0xc8:
            if ((s32)*(u8 *)(mp + 0x38) == 2) {
                marioChgPose(lbl_80332c98 + 0x5c);
            } else {
                marioChgPose(lbl_80332c98 + 0x61);
            }
            *(s16 *)(mp + 0x40) = 0;
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 0xc9: {
            u8 *m2;
            if (strcmp(*(const char **)(mp + 0x1c), lbl_80332c98 + 0x5c) == 0 && marioIsAnimFinished() != 0) {
                marioChgPose(lbl_80332c98 + 0x61);
            }
            m2 = marioGetPtr();
            *(s16 *)(m2 + 0x40) += 1;
            if (*(s16 *)(m2 + 0x40) >= (*(s32 *)(gp + 4) << 2)) {
                *(s16 *)(m2 + 0x40) = 0;
                *(s16 *)(m2 + 0x24) = 0;
            }
            break;
        }
        case 0xd2:
            marioChgPose(lbl_80332c98 + 0x13);
            *(s32 *)(mp + 0x3c) += 1;
            break;
        case 0xd3:
            if (marioIsAnimFinished() != 0) {
                if (func_801513a4() != 0 && !(*(u32 *)(mp + 0x10) & 2U)) {
                    marioChgMot(2);
                } else {
                    marioChgMot(1);
                }
            }
            break;
    }
}

#ifdef __cplusplus
}
#endif
