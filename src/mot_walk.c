#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern u8* marioGetPtr(void);

f32 func_80118e88(s32 applyScale, f32 speed);
f32 func_80118f40(void);
f32 func_80118f80(void);
f32 func_80118fc0(void);
f32 func_80119000(void);

f32 func_80118e88(s32 applyScale, f32 speed) {
    u8* mp = marioGetPtr();
    u32 flags4 = *(u32*)(mp + 4);
    if (flags4 & 0x4000U) {
        speed *= 0.75f;
    }
    if (flags4 & 0x100U) {
        if (*(u16*)(mp + 0x2c) != 0x2b) {
            speed *= 0.5f;
        }
    } else if ((*(u32*)(mp + 0) & 0x02000000U) || (flags4 & 0x800U)) {
        speed *= 0.5f;
    }
    if (applyScale != 0) {
        if (*(f32*)(mp + 0x164) != 0.0f) {
            speed *= *(f32*)(mp + 0x164);
        }
    }
    speed *= *(f32*)(mp + 0x248);
    return speed;
}

f32 func_80118f40(void) {
    u8* mp = marioGetPtr();
    f32 spd = (*(u32*)(mp + 4) & 0x00800000U) ? 2.0f : *(f32*)(mp + 0x14c);
    return func_80118e88(1, spd);
}

f32 func_80118f80(void) {
    u8* mp = marioGetPtr();
    f32 spd = (*(u32*)(mp + 4) & 0x00800000U) ? 4.0f : *(f32*)(mp + 0x150);
    return func_80118e88(1, spd);
}

f32 func_80118fc0(void) {
    u8* mp = marioGetPtr();
    f32 spd = (*(u32*)(mp + 4) & 0x00800000U) ? 2.0f : *(f32*)(mp + 0x14c);
    return func_80118e88(0, spd);
}

f32 func_80119000(void) {
    u8* mp = marioGetPtr();
    f32 spd = (*(u32*)(mp + 4) & 0x00800000U) ? 4.0f : *(f32*)(mp + 0x150);
    return func_80118e88(0, spd);
}


extern void func_801765a4(void);
extern void marioChgPose(const char *pose);
extern s32 func_801265a0(void);
extern s32 func_80126618(void);
extern f32 animPoseGetLoopTimes(s32 poseId);
extern s32 strcmp(const char *a, const char *b);
extern s32 marioIsAnimFinished(void);
extern s32 func_8016c694(void);
extern s32 func_80146ae8(void);
extern s32 func_801466a8(void);
extern s32 func_80148870(void);
extern s32 func_80146570(void);
extern s32 func_801468c8(void);
extern s32 func_801513a4(void);
extern void marioChgMot(s32 mot);
extern void func_80148c28(u8 *mp, s32 a, s32 b);
extern void func_80118bbc(void *hit, u32 val);
extern f32 compAngle(f32 a, f32 b);
extern const char lbl_80333268[];
extern u32 lbl_80426508[];

void func_80119040(u8 *mp);
void func_80119584(u8 *mp);

static inline s32 checkWalkStop(u8 *mp) {
    if (!*(f32 *)(mp + 0x168) && !*(f32 *)(mp + 0x148) &&
        (*(f32 *)(mp + 0x180) == *(f32 *)(mp + 0x184) ||
         animPoseGetLoopTimes(*(s32 *)(mp + 0x24c + func_80126618() * 4)) >= *(f32 *)(mp + 0x134c))) {
        return 1;
    }
    return 0;
}

void func_80119040(u8 *mp) {
    s32 isInit = 0;

    if (*(u32 *)(mp + 0xc) & 1U) {
        u32 f0 = *(u32 *)(mp + 0);
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)(mp + 0) = f0 & ~0x000f0000U;
        *(u32 *)(mp + 4) &= ~1U;
        if (f0 & 0x00100000U) {
            func_801765a4();
        }
        if (!*(f32 *)(mp + 0x4c)) {
            *(f32 *)(mp + 0x148) = func_80118f40();
        }
        if (*(s32 *)(mp + 0x3ac) != 1 && *(s32 *)(mp + 0x3ac) != 3) {
            if (*(s32 *)(mp + 0x3a4) != 0) {
                marioChgPose(lbl_80333268 + 0x27);
            } else if (*(u32 *)(mp + 0) & 0x00008000U) {
                if (func_801265a0() == 0) {
                    marioChgPose(lbl_80333268 + 0x2b);
                }
            } else if (*(u32 *)(mp + 4) & 0x00800000U) {
                marioChgPose(lbl_80333268 + 0x2f);
            } else {
                marioChgPose(lbl_80333268 + 0x33);
            }
        }
        if (!(*(u32 *)(mp + 8) & 0x01000000U)) {
            *(s32 *)(mp + 0x3c) = 0;
        }
        isInit = 1;
        *(f32 *)(mp + 0x44) = 0.0f;
        *(u32 *)(mp + 4) &= ~0x30000000U;
        *(f32 *)(mp + 0x1348) = *(f32 *)(mp + 0x184);
        *(f32 *)(mp + 0x50) = 0.0f;
    }

    if (*(f32 *)(mp + 0x1348) != *(f32 *)(mp + 0x184)) {
        f32 t = animPoseGetLoopTimes(*(s32 *)(mp + 0x24c + func_80126618() * 4)) + 0.25f;
        s32 it = (s32)t;
        if (t - (f32)it < 0.5f) {
            *(f32 *)(mp + 0x134c) = (f32)it + 0.5f;
        } else {
            *(f32 *)(mp + 0x134c) = (f32)it + 1.0f;
        }
    }

    *(f32 *)(mp + 0x1348) = *(f32 *)(mp + 0x184);
    if (*(s32 *)(mp + 0x3ac) == 3 && strcmp(*(const char **)(mp + 0x1c), lbl_80333268 + 0x33) == 0) {
        *(s32 *)(mp + 0x3ac) = 0;
    }
    if (*(s32 *)(mp + 0x3ac) == 1 && marioIsAnimFinished() != 0) {
        *(s32 *)(mp + 0x3ac) = 2;
        marioChgPose(lbl_80333268 + 0x27);
    }
    if (*(s32 *)(mp + 0x3ac) == 3 && marioIsAnimFinished() != 0) {
        *(s32 *)(mp + 0x3ac) = 0;
        marioChgPose(lbl_80333268 + 0x33);
    }

    if (*(f32 *)(mp + 0x248) == 1.0f) {
        if (func_8016c694() != 0) {
            if (strcmp(*(const char **)(mp + 0x1c), lbl_80333268 + 0x33) == 0) {
                marioChgPose(lbl_80333268 + 0x37);
            }
        } else {
            if (strcmp(*(const char **)(mp + 0x1c), lbl_80333268 + 0x37) == 0) {
                marioChgPose(lbl_80333268 + 0x33);
            }
        }
    }

    if (func_80146ae8() != 0) {
        return;
    }
    if (!(*(u32 *)(mp + 0) & 0x01000000U) || isInit == 0) {
        if (func_801466a8() != 0) {
            return;
        }
    }
    if (func_80148870() != 0) {
        return;
    }
    if (func_80146570() != 0) {
        return;
    }
    if (func_801468c8() != 0) {
        return;
    }
    if (func_801513a4() != 0 && !(*(u32 *)(mp + 0x10) & 2U)) {
        marioChgMot(2);
        return;
    }

    *(f32 *)(mp + 0x178) = *(f32 *)(mp + 0x16c);
    if (!*(f32 *)(mp + 0x4c)) {
        func_80148c28(mp, 1, 0);
    }

    {
        void *hit = *(void **)(mp + 0x1c4);
        if ((hit != NULL && !(*(u16 *)hit & 2U)) || (*(u32 *)(mp + 4) & 0x00008000U) || *(s32 *)(mp + 0x3b0) != 0) {
            {
                u32 rate;
                u32 f4 = *(u32 *)(mp + 4);
                if (f4 & 0x00800000U) {
                    rate = 20;
                } else if (f4 & 0x00004000U) {
                    rate = lbl_80426508[*(s8 *)(mp + 0x38) * 2] >> 1;
                } else {
                    rate = lbl_80426508[*(s8 *)(mp + 0x38) * 2];
                    if (*(f32 *)(mp + 0x248) == 1.0f && func_8016c694() != 0) {
                        rate = lbl_80426508[*(s8 *)(mp + 0x38) * 2 + 1];
                    }
                }
                if (*(u32 *)(mp + 0x10) & 0x00000400U) {
                    rate >>= 1;
                }
                if ((*(u32 *)(mp + 0x10) & 0x00000800U) || (mp[0x14] & 8U)) {
                    rate <<= 1;
                }
                rate += rate & 1U;
                func_80118bbc(*(void **)(mp + 0x1c4), rate);
            }
        }
    }

    *(f32 *)(mp + 0x44) += 1.0f;
    if (*(u32 *)(mp + 0) & 0x00008000U) {
        if (func_801265a0() == 0) {
            marioChgPose(lbl_80333268 + 0x2b);
        }
    }

    if (checkWalkStop(mp)) {
        marioChgMot(0);
    }
}

void func_80119584(u8 *mp) {
    if (*(u32 *)(mp + 0xc) & 1U) {
        u32 f0 = *(u32 *)(mp + 0);
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)(mp + 0) = f0 & ~0x000f0000U;
        *(u32 *)(mp + 4) &= ~1U;
        if (f0 & 0x00100000U) {
            func_801765a4();
        }
        if (*(u32 *)(mp + 0) & 0x00008000U) {
            if (func_801265a0() == 0) {
                marioChgPose(lbl_80333268 + 0x2b);
            }
        } else if (*(s32 *)(mp + 0x3ac) != 1 && *(s32 *)(mp + 0x3ac) != 3) {
            if (*(s32 *)(mp + 0x3a4) != 0) {
                if (*(f32 *)(mp + 0x248) == 1.0f) {
                    marioChgPose(lbl_80333268 + 0x3b);
                } else {
                    marioChgPose(lbl_80333268 + 0x27);
                }
            } else if (*(u32 *)(mp + 4) & 0x00800000U) {
                marioChgPose(lbl_80333268 + 0x2f);
            } else if (*(f32 *)(mp + 0x248) == 1.0f) {
                marioChgPose(lbl_80333268 + 0x37);
            } else {
                marioChgPose(lbl_80333268 + 0x33);
            }
        }
        if (!*(f32 *)(mp + 0x4c)) {
            *(f32 *)(mp + 0x148) = func_80118f80();
        }
        *(u32 *)(mp + 4) &= ~0x30000000U;
        *(f32 *)(mp + 0x50) = 0.0f;
    }

    if (*(s32 *)(mp + 0x3ac) == 3 && strcmp(*(const char **)(mp + 0x1c), lbl_80333268 + 0x37) == 0) {
        *(s32 *)(mp + 0x3ac) = 0;
    }
    if (*(s32 *)(mp + 0x3ac) == 1 && marioIsAnimFinished() != 0) {
        *(s32 *)(mp + 0x3ac) = 2;
        marioChgPose(lbl_80333268 + 0x3b);
    }
    if (*(s32 *)(mp + 0x3ac) == 3 && marioIsAnimFinished() != 0) {
        *(s32 *)(mp + 0x3ac) = 0;
        marioChgPose(lbl_80333268 + 0x37);
    }

    if (*(f32 *)(mp + 0x248) == 1.0f) {
        if (func_8016c694() != 0) {
            if (strcmp(*(const char **)(mp + 0x1c), lbl_80333268 + 0x37) == 0) {
                marioChgPose(lbl_80333268 + 0x40);
            }
        } else {
            if (strcmp(*(const char **)(mp + 0x1c), lbl_80333268 + 0x40) == 0) {
                marioChgPose(lbl_80333268 + 0x37);
            }
        }
    } else {
        if (func_8016c694() != 0) {
            if (strcmp(*(const char **)(mp + 0x1c), lbl_80333268 + 0x33) == 0) {
                marioChgPose(lbl_80333268 + 0x37);
            }
        } else {
            if (strcmp(*(const char **)(mp + 0x1c), lbl_80333268 + 0x37) == 0) {
                marioChgPose(lbl_80333268 + 0x33);
            }
        }
    }

    if (func_80146ae8() != 0) {
        return;
    }
    if (func_801466a8() != 0) {
        return;
    }
    if (func_80148870() != 0) {
        return;
    }
    if (func_80146570() != 0) {
        return;
    }
    if (func_801468c8() != 0) {
        return;
    }

    {
        void *hit = *(void **)(mp + 0x1c4);
        if ((hit != NULL && !(*(u16 *)hit & 2U)) || (*(u32 *)(mp + 4) & 0x00008000U) || *(s32 *)(mp + 0x3b0) != 0) {
            {
                u32 rate;
                u32 f4 = *(u32 *)(mp + 4);
                if (f4 & 0x00800000U) {
                    rate = 20;
                } else {
                    if (*(f32 *)(mp + 0x248) == 1.0f) {
                        rate = lbl_80426508[*(s8 *)(mp + 0x38) * 2 + 1];
                    } else {
                        rate = lbl_80426508[*(s8 *)(mp + 0x38) * 2];
                    }
                    if (((f4 & 0x00004000U) || func_8016c694() != 0) && !(*(u32 *)(mp + 0x10) & 0x00000400U)) {
                        rate >>= 1;
                    }
                }
                if (*(u32 *)(mp + 0x10) & 0x00000400U) {
                    rate >>= 1;
                }
                if ((*(u32 *)(mp + 0x10) & 0x00000800U) || (mp[0x14] & 8U)) {
                    rate <<= 1;
                }
                rate += rate & 1U;
                func_80118bbc(*(void **)(mp + 0x1c4), rate);
            }
        }
    }

    *(f32 *)(mp + 0x44) += 1.0f;
    if (*(u32 *)(mp + 0) & 0x10U) {
        return;
    }
    if (func_801513a4() == 0 || (*(u32 *)(mp + 0x10) & 2U)) {
        marioChgMot(1);
        return;
    }

    *(f32 *)(mp + 0x178) = *(f32 *)(mp + 0x16c);
    if (!*(f32 *)(mp + 0x4c)) {
        func_80148c28(mp, 2, 0);
        if (*(u32 *)(mp + 0) & 0x40000000U) {
            if (*(f32 *)(mp + 0x168) && __fabsf(compAngle(*(f32 *)(mp + 0x16c), *(f32 *)(mp + 0x3c4))) > 50.0f) {
                marioChgPose(lbl_80333268 + 0x44);
            } else if (*(f32 *)(mp + 0x248) == 1.0f) {
                marioChgPose(lbl_80333268 + 0x37);
            } else {
                marioChgPose(lbl_80333268 + 0x33);
            }
        }
    }

    if (*(u32 *)(mp + 0) & 0x00008000U) {
        if (func_801265a0() == 0) {
            marioChgPose(lbl_80333268 + 0x2b);
        }
    }
    if (!*(f32 *)(mp + 0x168) && !*(f32 *)(mp + 0x148)) {
        marioChgMot(0);
    }
}

#ifdef __cplusplus
}
#endif
