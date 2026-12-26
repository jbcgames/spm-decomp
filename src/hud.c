#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

extern u8 *lbl_805ae100;

extern void *memset(void *dst, s32 val, u32 size);
extern s32 pouchGetHp(void);
extern s32 pouchGetMaxHp(void);
extern s32 pouchGetXp(void);
extern s32 pouchGetCoin(void);
extern s32 pouchGetArcadeTokens(void);

void func_8019bea8(f32 val);
void func_80199c74(void);
void func_80199c88(void);
void func_80199c9c(void);
void func_80199cb0(void);
void hudGetPos(f32 *x, f32 *y);
void func_8019be84(void);
void hudTurnOffFlipTimeBox(s32 idx);
void hudStartCountdown(s32 a, s32 b);
void hudHide(void);
void hudUnhideAlt(void);
void func_80199b5c(void);
void func_80199b0c(void);
void hudLoadStats(void);
s32 func_80199cf8(void);
void hudUnhide(void);
void hudInit(void);
void func_8019af88(void);
void hudReInit(void);

void func_8019bea8(f32 val) {
    *(f32 *)(lbl_805ae100 + 0x188) = val;
}

void func_80199c74(void) {
    *(u32 *)lbl_805ae100 &= ~1U;
}

void func_80199c88(void) {
    *(u32 *)lbl_805ae100 |= 1U;
}

void func_80199c9c(void) {
    *(u32 *)lbl_805ae100 |= 0x10000U;
}

void func_80199cb0(void) {
    *(u32 *)lbl_805ae100 &= ~0x10000U;
}

void hudGetPos(f32 *x, f32 *y) {
    *x = *(f32 *)(lbl_805ae100 + 0x20);
    *y = *(f32 *)(lbl_805ae100 + 0x24);
}

void func_8019be84(void) {
    *(u16 *)(lbl_805ae100 + 0x70) = 0;
    *(s32 *)(lbl_805ae100 + 0x6c) = -1;
    *(u16 *)(lbl_805ae100 + 0x72) = 0;
}

void hudTurnOffFlipTimeBox(s32 idx) {
    lbl_805ae100[idx * 0x18 + 0x88] = 1;
    *(s32 *)(lbl_805ae100 + idx * 0x18 + 0x8c) = 0;
}

void hudStartCountdown(s32 a, s32 b) {
    *(u32 *)lbl_805ae100 |= 0x40000U;
    *(s32 *)(lbl_805ae100 + 0x178) = a;
    *(s32 *)(lbl_805ae100 + 0x17c) = b;
    *(s64 *)(lbl_805ae100 + 0x180) = 0;
}

void hudHide(void) {
    *(u32 *)lbl_805ae100 &= ~0x500U;
    *(u32 *)lbl_805ae100 &= ~0x5000U;
    *(u32 *)lbl_805ae100 |= 0xa000U;
}

void hudUnhideAlt(void) {
    *(u32 *)lbl_805ae100 &= ~0xa00U;
    *(u32 *)lbl_805ae100 &= ~0xa000U;
    *(u32 *)lbl_805ae100 |= 0x5000U;
}

void func_80199b5c(void) {
    hudHide();
    *(u32 *)lbl_805ae100 |= 2U;
}

void func_80199b0c(void) {
    hudUnhideAlt();
    *(u32 *)lbl_805ae100 |= 2U;
}

void hudLoadStats(void) {
    u8 *wp = lbl_805ae100;
    *(s32 *)(wp + 0x50) = pouchGetHp();
    *(s32 *)(wp + 0x54) = pouchGetMaxHp();
    *(s32 *)(wp + 0x5c) = pouchGetXp();
    *(s32 *)(wp + 0x58) = pouchGetCoin();
    *(s32 *)(wp + 0x60) = pouchGetArcadeTokens();
}

s32 func_80199cf8(void) {
    u8 *wp = lbl_805ae100;
    if (*(s32 *)(wp + 0x50) != pouchGetHp()) {
        return 1;
    }
    if (*(s32 *)(wp + 0x54) != pouchGetMaxHp()) {
        return 1;
    }
    if (*(s32 *)(wp + 0x58) != pouchGetCoin()) {
        return 1;
    }
    if (*(s32 *)(wp + 0x5c) != pouchGetXp()) {
        return 1;
    }
    return *(s32 *)(wp + 0x60) != pouchGetArcadeTokens();
}

void hudUnhide(void) {
    if (*(u32 *)lbl_805ae100 & 0x1000U) {
        *(u32 *)lbl_805ae100 &= ~0x1000U;
        *(u32 *)lbl_805ae100 &= ~0xa00U;
        *(u32 *)lbl_805ae100 |= 0x500U;
    } else if (*(u32 *)lbl_805ae100 & 0x100U) {
        *(u32 *)lbl_805ae100 &= ~0xa00U;
        *(u32 *)lbl_805ae100 |= 0x500U;
    }
    if (*(u32 *)lbl_805ae100 & 0x2000U) {
        *(u32 *)lbl_805ae100 &= ~0x2000U;
        *(u32 *)lbl_805ae100 |= 0xa00U;
        *(u32 *)lbl_805ae100 &= ~0x500U;
    } else if (*(u32 *)lbl_805ae100 & 0x200U) {
        *(u32 *)lbl_805ae100 |= 0xa00U;
        *(u32 *)lbl_805ae100 &= ~0x500U;
    }
}

void hudInit(void) {
    memset(lbl_805ae100, 0, 0x190U);
    *(f32 *)(lbl_805ae100 + 0x1c) = 1.0f;
    *(f32 *)(lbl_805ae100 + 0x30) = 0.0f;
    *(f32 *)(lbl_805ae100 + 0x34) = 0.0f;
    *(f32 *)(lbl_805ae100 + 0x40) = 0.0f;
    *(f32 *)(lbl_805ae100 + 0x44) = 150.0f;
    *(u32 *)lbl_805ae100 |= 1U;
    *(f32 *)(lbl_805ae100 + 0x78) = 0.0f;
    *(f32 *)(lbl_805ae100 + 0x74) = 0.0f;
    lbl_805ae100[0x174] = 0;
    *(f32 *)(lbl_805ae100 + 0x80) = 0.0f;
    memset(lbl_805ae100 + 0x84, 0, 0xf0U);
    *(s32 *)(lbl_805ae100 + 0x64) = 0;
    *(s32 *)(lbl_805ae100 + 0x68) = 0;
    *(u16 *)(lbl_805ae100 + 0x70) = 0;
    *(s32 *)(lbl_805ae100 + 0x6c) = -1;
    *(u16 *)(lbl_805ae100 + 0x72) = 0;
    *(f32 *)(lbl_805ae100 + 0x188) = 0.0f;
    *(s32 *)(lbl_805ae100 + 0x18c) = -1;
}

void func_8019af88(void) {
    s32 i;
    for (i = 0; i < 10; i++) {
        *(s32 *)(lbl_805ae100 + i * 0x18 + 0x84) = 3;
        *(f32 *)(lbl_805ae100 + i * 0x18 + 0x90) = 35.0f;
        *(f32 *)(lbl_805ae100 + i * 0x18 + 0x94) = 9.0f;
        *(s32 *)(lbl_805ae100 + i * 0x18 + 0x98) = i;
    }
}


void hudReInit(void) {
    u8 *wp;
    s32 z = 0;
    *(u32 *)lbl_805ae100 |= 1U;
    if (*(u32 *)lbl_805ae100 & 0x1000U) {
        *(u32 *)lbl_805ae100 &= ~0x1000U;
        *(u32 *)lbl_805ae100 &= ~0xa00U;
        *(u32 *)lbl_805ae100 |= 0x500U;
    } else if (*(u32 *)lbl_805ae100 & 0x100U) {
        *(u32 *)lbl_805ae100 &= ~0xa00U;
        *(u32 *)lbl_805ae100 |= 0x500U;
    }
    if (*(u32 *)lbl_805ae100 & 0x2000U) {
        *(u32 *)lbl_805ae100 &= ~0x2000U;
        *(u32 *)lbl_805ae100 |= 0xa00U;
        *(u32 *)lbl_805ae100 &= ~0x500U;
    } else if (*(u32 *)lbl_805ae100 & 0x200U) {
        *(u32 *)lbl_805ae100 |= 0xa00U;
        *(u32 *)lbl_805ae100 &= ~0x500U;
    }
    *(u32 *)lbl_805ae100 &= ~0x30000U;
    *(s32 *)(lbl_805ae100 + 4) = z;
    wp = lbl_805ae100;
    *(s32 *)(wp + 0x50) = pouchGetHp();
    *(s32 *)(wp + 0x54) = pouchGetMaxHp();
    *(s32 *)(wp + 0x5c) = pouchGetXp();
    *(s32 *)(wp + 0x58) = pouchGetCoin();
    *(s32 *)(wp + 0x60) = pouchGetArcadeTokens();
    *(u8 *)(lbl_805ae100 + 0x174) = 0;
    *(f32 *)(lbl_805ae100 + 0x80) = 0.0f;
    memset(lbl_805ae100 + 0x84, 0, 0xf0);
    *(s32 *)(lbl_805ae100 + 0x64) = 0;
    *(s32 *)(lbl_805ae100 + 0x68) = 0;
    *(f32 *)(lbl_805ae100 + 0x188) = 0.0f;
    *(s32 *)(lbl_805ae100 + 0x18c) = -1;
    *(u32 *)lbl_805ae100 &= ~0x40000U;
}


extern u8 lbl_805ae941;
extern u8 lbl_805ae104;
extern u8 lbl_805ae940;
extern u8 *gp;
extern s32 spsndSFXOn(const char *name);
extern void spsndSFXOff(s32 id);
extern s32 spsndSFX_chkName(const char *name);

static inline s32 hudCalcStep(s32 cur, s32 target) {
    s32 diff = target - cur;
    if (diff != 0) {
        diff /= 10;
        if (diff == 0) {
            diff = (target > cur) ? 1 : -1;
        }
    }
    return diff;
}

void hudUpdateStats(void);

extern const char lbl_80337528[];
void hudUpdateStats(void) {
    u8 *wp;
    s32 hp, maxHp, coin, xp, tokens, oldCoin;
    lbl_805ae941++;
    if (lbl_805ae941 & 1) {
        return;
    }
    wp = lbl_805ae100;
    hp = pouchGetHp();
    maxHp = pouchGetMaxHp();
    coin = pouchGetCoin();
    xp = pouchGetXp();
    tokens = pouchGetArcadeTokens();

    if (hudCalcStep(*(s32 *)(wp + 0x50), hp) != 0) {
        *(s32 *)(lbl_805ae100 + 0x64) = 60;
    }
    if (*(s32 *)(lbl_805ae100 + 0x64) > 0) {
        *(s32 *)(lbl_805ae100 + 0x64) -= 1;
    }

    if (hudCalcStep(*(s32 *)(wp + 0x58), coin) != 0) {
        *(s32 *)(lbl_805ae100 + 0x68) = 60;
    }
    if (*(s32 *)(lbl_805ae100 + 0x68) > 0) {
        *(s32 *)(lbl_805ae100 + 0x68) -= 1;
    }

    if (*(u32 *)lbl_805ae100 & 0x1100U) {
        if (hudCalcStep(*(s32 *)(wp + 0x60), tokens) != 0) {
            if (*(u32 *)(lbl_805ae100 + 0x18c) == 0xffffffffU) {
                *(s32 *)(lbl_805ae100 + 0x18c) = spsndSFXOn((lbl_80337528 + 0x7c));
            }
        } else {
            if (*(u32 *)(lbl_805ae100 + 0x18c) != 0xffffffffU) {
                spsndSFXOff(*(s32 *)(lbl_805ae100 + 0x18c));
                spsndSFXOn((lbl_80337528 + 0x93));
                *(s32 *)(lbl_805ae100 + 0x18c) = -1;
            }
        }
    }

    *(s32 *)(wp + 0x50) += hudCalcStep(*(s32 *)(wp + 0x50), hp);
    *(s32 *)(wp + 0x54) += hudCalcStep(*(s32 *)(wp + 0x54), maxHp);
    oldCoin = *(s32 *)(wp + 0x58);
    *(s32 *)(wp + 0x58) += hudCalcStep(oldCoin, coin);
    *(s32 *)(wp + 0x5c) += hudCalcStep(*(s32 *)(wp + 0x5c), xp);
    *(s32 *)(wp + 0x60) += hudCalcStep(*(s32 *)(wp + 0x60), tokens);

    lbl_805ae104++;
    if (oldCoin != *(s32 *)(wp + 0x58)) {
        if ((s32)lbl_805ae104 >= ((*(s32 *)(gp + 4) * 100) / 1000) / 2) {
            lbl_805ae104 = 0;
            if (*(u32 *)lbl_805ae100 & 0x1100U) {
                if (spsndSFX_chkName((lbl_80337528 + 0xa9)) == 0) {
                    spsndSFXOn((lbl_80337528 + 0xbc));
                    lbl_805ae940 = 1;
                }
            }
        }
    }
    if (lbl_805ae104 >= 200) {
        lbl_805ae104 = 200;
    }
}


extern u8 *marioGetPtr(void);
extern s32 seqGetSeq(void);
extern s32 func_80058c80(void);
extern s32 marioChkKey(void);
extern s32 windowCheckOpen(void);
extern u8 *camGetPtr(s32 id);
extern f64 cos(f64 x);
extern void hudUpdateStats(void);
extern void hudDisp(s32 camId, void *param);
extern void dispEntry(s32 camId, s32 mode, f32 order, void (*fn)(s32, void *), void *param);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 spmarioGetSystemLevel(void);
extern u8 *gp;
extern const char lbl_80337528[];

void hudMain(void);
void hudMain(void) {
    u8 *mp = marioGetPtr();
    switch (seqGetSeq()) {
        case 2:
        case 3:
            if (func_80058c80() != 0 ||
                (marioChkKey() == 0 && windowCheckOpen() != 0) ||
                *(u16 *)(mp + 0x2c) == 0x44 ||
                *(u16 *)(mp + 0x2c) == 0x23 ||
                (*(u16 *)(mp + 0x2c) == 0x1f || *(u16 *)(mp + 0x2c) == 0x20 || *(u16 *)(mp + 0x2c) == 0x21)) {
                if (*(u32 *)lbl_805ae100 & 0x1100U) {
                    *(u32 *)lbl_805ae100 |= 0xa00U;
                    *(u32 *)lbl_805ae100 &= ~0x500U;
                }
            } else {
                if (!(*(u32 *)lbl_805ae100 & 0x1100U)) {
                    *(u32 *)lbl_805ae100 &= ~0xa00U;
                    *(u32 *)lbl_805ae100 |= 0x500U;
                }
            }
            if (*(u32 *)lbl_805ae100 & 0x1000U) {
                *(u32 *)lbl_805ae100 &= ~0xa00U;
            }
            if (*(u32 *)lbl_805ae100 & 0x2000U) {
                *(u32 *)lbl_805ae100 &= ~0x500U;
            }
            break;
        default:
            if (*(u32 *)lbl_805ae100 & 0x1100U) {
                *(u32 *)lbl_805ae100 |= 0xa00U;
                *(u32 *)lbl_805ae100 &= ~0x500U;
            }
            break;
    }

    if ((*(u32 *)lbl_805ae100 & 0x400U) ||
        (*(u32 *)lbl_805ae100 & 0x800U) ||
        (*(u32 *)lbl_805ae100 & 0x4000U) ||
        (*(u32 *)lbl_805ae100 & 0x8000U)) {
        *(f32 *)(lbl_805ae100 + 0x14) = *(f32 *)(lbl_805ae100 + 0x10);
        *(f32 *)(lbl_805ae100 + 0x18) = (*(u32 *)lbl_805ae100 & 0x4400U) ? 1.0f : 0.0f;
        *(f32 *)(lbl_805ae100 + 8) = 0.0f;
        *(f32 *)(lbl_805ae100 + 0xc) = (*(u32 *)lbl_805ae100 & 0x4400U)
            ? ((f32)((*(u32 *)camGetPtr(11) & 0x10000000U) ? 0x20 : 0x10) / *(f32 *)(lbl_805ae100 + 0x1c))
            : (28.0f / *(f32 *)(lbl_805ae100 + 0x1c));
        *(u32 *)lbl_805ae100 &= ~0x400U;
        *(u32 *)lbl_805ae100 &= ~0x800U;
        *(u32 *)lbl_805ae100 &= ~0x4000U;
        *(u32 *)lbl_805ae100 &= ~0x8000U;
        if (*(u32 *)lbl_805ae100 & 2U) {
            *(u32 *)lbl_805ae100 &= ~2U;
            *(f32 *)(lbl_805ae100 + 8) = *(f32 *)(lbl_805ae100 + 0xc);
            *(f32 *)(lbl_805ae100 + 0x10) = *(f32 *)(lbl_805ae100 + 0x18);
        }
    }

    if (*(u32 *)camGetPtr(11) & 0x2000U) {
        *(f32 *)(lbl_805ae100 + 8) = *(f32 *)(lbl_805ae100 + 0xc);
        *(f32 *)(lbl_805ae100 + 0x10) = *(f32 *)(lbl_805ae100 + 0x18);
    }

    *(f32 *)(lbl_805ae100 + 8) += 60.0f / (f32)*(s32 *)((u8 *)gp + 4);
    if (*(f32 *)(lbl_805ae100 + 8) >= *(f32 *)(lbl_805ae100 + 0xc)) {
        *(f32 *)(lbl_805ae100 + 8) = *(f32 *)(lbl_805ae100 + 0xc);
        *(f32 *)(lbl_805ae100 + 0x10) = *(f32 *)(lbl_805ae100 + 0x18);
    } else {
        f32 c = 1.0f - (f32)cos((3.1415927f * *(f32 *)(lbl_805ae100 + 8)) / *(f32 *)(lbl_805ae100 + 0xc));
        *(f32 *)(lbl_805ae100 + 0x10) =
            ((*(f32 *)(lbl_805ae100 + 0x18) - *(f32 *)(lbl_805ae100 + 0x14)) * c) * 0.5f +
            *(f32 *)(lbl_805ae100 + 0x14);
    }

    {
        f32 t = *(f32 *)(lbl_805ae100 + 0x10);
        *(f32 *)(lbl_805ae100 + 0x20) = *(f32 *)(lbl_805ae100 + 0x30) * t + *(f32 *)(lbl_805ae100 + 0x40) * (1.0f - t);
        *(f32 *)(lbl_805ae100 + 0x24) = *(f32 *)(lbl_805ae100 + 0x34) * t + *(f32 *)(lbl_805ae100 + 0x44) * (1.0f - t);
    }

    hudUpdateStats();
    if (!(*(u32 *)lbl_805ae100 & 1U)) {
        dispEntry(11, 4, 700.0f, hudDisp, 0);
    }

    if ((*(u32 *)lbl_805ae100 & 0x40000U) &&
        marioKeyOffChk() == 0 &&
        marioCtrlOffChk() == 0 &&
        seqGetSeq() == 2 &&
        spmarioGetSystemLevel() == 0) {
        u8 *wp = lbl_805ae100;
        *(s64 *)(wp + 0x180) += *(s64 *)((u8 *)gp + 0x108);
        if ((*(s64 *)(wp + 0x180) / ((*(u32 *)0x800000f8U >> 2) / 1000U)) > 1000) {
            *(s64 *)(wp + 0x180) = 0;
            *(s32 *)(wp + 0x178) -= 1;
            if (*(s32 *)(lbl_805ae100 + 0x178) == 30) {
                spsndSFXOn(lbl_80337528);
            } else if (*(s32 *)(lbl_805ae100 + 0x178) == 20) {
                spsndSFXOn(lbl_80337528 + 0x17);
            } else if (*(s32 *)(lbl_805ae100 + 0x178) == 10) {
                spsndSFXOn(lbl_80337528 + 0x17);
            } else if (*(s32 *)(lbl_805ae100 + 0x178) == 10) {
                spsndSFXOn(lbl_80337528 + 0x17);
            } else if (*(s32 *)(lbl_805ae100 + 0x178) <= 9 && *(s32 *)(lbl_805ae100 + 0x178) >= 6) {
                spsndSFXOn(lbl_80337528 + 0x2e);
            } else if (*(s32 *)(lbl_805ae100 + 0x178) <= 5 && *(s32 *)(lbl_805ae100 + 0x178) >= 1) {
                spsndSFXOn(lbl_80337528 + 0x48);
            } else if (*(s32 *)(lbl_805ae100 + 0x178) == 0) {
                spsndSFXOn(lbl_80337528 + 0x62);
            }
            if (*(s32 *)(lbl_805ae100 + 0x178) < 0) {
                *(s32 *)(lbl_805ae100 + 0x178) = 0;
                if (*(void (**)(void))(lbl_805ae100 + 0x17c) != 0) {
                    (*(void (**)(void))(lbl_805ae100 + 0x17c))();
                }
            }
        }
    }
}


typedef struct { u8 r, g, b, a; } HudGXColor;
typedef struct { f32 x, y, z; } HudVec3;

extern void *pouchGetPtr(void);
extern s32 func_8012dab0(void);
extern void func_8019b0dc(void);
extern s32 spsndSFX_chk(s32 id);
extern s32 spsndSFXOnVol(const char *name, s32 vol);
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 out[3][4]);
extern void iconDispGxCol(f32 mtx[3][4], u32 flags, u16 iconId, const HudGXColor *col);
extern s32 iconNumberDispGx(f32 mtx[3][4], s32 num, s32 maxDigits, s32 mode, const HudGXColor *col, s32 flags);
extern s32 pouchCheckHaveItem(s32 itemId);
extern u8 itemDataTable[];
extern s32 strcmp(const char *a, const char *b);
extern void iconGetWidthHight(u16 *w, u16 *h, u16 iconId);

extern const u8 hud_rodata_pad0[0x10];
const u8 hud_rodata_pad0[0x10] = { 1 };
static const f32 s_hudBaseX[4] = { -215.0f, -45.0f, 100.0f, 220.0f };
static const f32 s_hudBaseY[4] = { 162.0f, 162.0f, 162.0f, 162.0f };

static inline void hudDispNumber(f32 x, f32 y, f32 scale, s32 val, s32 maxDigits, s32 mode) {
    f32 mtx[3][4];
    f32 smtx[3][4];
    PSMTXTrans(mtx, x, y, 0.0f);
    PSMTXScale(smtx, scale, scale, 1.0f);
    PSMTXConcat(mtx, smtx, mtx);
    {
        HudGXColor col = { 255, 255, 255, 255 };
        iconNumberDispGx(mtx, val, maxDigits, mode, &col, 0);
    }
}

void hudDisp(s32 camId, void *param) {
    (void)camId;
    (void)param;
    f32 mtx[3][4];
    f32 smtx[3][4];
    f32 baseY;
    f32 baseX;
    s32 lowHpHide;
    f32 y;
    f32 x;
    u8 *wp = lbl_805ae100;

    marioGetPtr();
    pouchGetPtr();
    {
        HudVec3 zero = { 0.0f, 0.0f, 0.0f };
        (void)zero;
    }
    if (func_8012dab0() != 0) {
        return;
    }
    baseX = *(f32 *)(lbl_805ae100 + 0x20);
    baseY = *(f32 *)(lbl_805ae100 + 0x24);
    func_8019b0dc();

    lowHpHide = 0;
    if ((f32)pouchGetHp() <= (f32)pouchGetMaxHp() / 5.0f || (pouchGetMaxHp() >= 25 && pouchGetHp() <= 5)) {
        if ((*(u32 *)(gp + 0x14) >> 5) & 1) {
            lowHpHide = 1;
        }
        if (pouchGetHp() > 1) {
            if (*(s16 *)(lbl_805ae100 + 0x72) == 1) {
                *(s16 *)(lbl_805ae100 + 0x70) = 0;
                *(s16 *)(lbl_805ae100 + 0x72) = 0;
            }
            if ((*(u32 *)lbl_805ae100 & 0x1100U) && spsndSFX_chk(*(s32 *)(lbl_805ae100 + 0x6c)) == 0) {
                if (*(s16 *)(lbl_805ae100 + 0x70) < 5) {
                    *(s32 *)(lbl_805ae100 + 0x6c) = spsndSFXOn(lbl_80337528 + 0xd0);
                } else {
                    *(s32 *)(lbl_805ae100 + 0x6c) = spsndSFXOnVol(lbl_80337528 + 0xd0, 0x40);
                }
                *(s16 *)(lbl_805ae100 + 0x70) += 1;
            }
        } else if (pouchGetHp() == 1) {
            if (*(s16 *)(lbl_805ae100 + 0x72) == 0) {
                *(s16 *)(lbl_805ae100 + 0x70) = 0;
                *(s16 *)(lbl_805ae100 + 0x72) = 1;
            }
            if ((*(u32 *)lbl_805ae100 & 0x1100U) && spsndSFX_chk(*(s32 *)(lbl_805ae100 + 0x6c)) == 0) {
                if (*(s16 *)(lbl_805ae100 + 0x70) < 5) {
                    *(s32 *)(lbl_805ae100 + 0x6c) = spsndSFXOn(lbl_80337528 + 0xdf);
                } else {
                    *(s32 *)(lbl_805ae100 + 0x6c) = spsndSFXOnVol(lbl_80337528 + 0xdf, 0x40);
                }
                *(s16 *)(lbl_805ae100 + 0x70) += 1;
            }
        }
    } else {
        *(s16 *)(lbl_805ae100 + 0x70) = 0;
        *(s16 *)(lbl_805ae100 + 0x72) = 0;
        *(s32 *)(lbl_805ae100 + 0x6c) = -1;
    }

    if (!lowHpHide) {
        u16 hpIcons[8] = { 180, 181, 181, 182, 183, 184, 185, 181 };
        lowHpHide = (*(u32 *)(gp + 0x14) & 0xf) < 10;
        x = baseX + s_hudBaseX[0];
        y = baseY + s_hudBaseY[0];
        if (*(u32 *)camGetPtr(11) & 0x10000000U) {
            x -= 75.0f;
        }
        PSMTXTrans(mtx, x, y, 0.0f);
        {
            HudGXColor col = { 255, 255, 255, 255 };
            iconDispGxCol(mtx, 0x10, hpIcons[*(u32 *)(gp + 8)], &col);
        }
        if ((*(s32 *)(lbl_805ae100 + 0x64) > 0 && lowHpHide) || *(s32 *)(lbl_805ae100 + 0x64) == 0) {
            x += 22.0f;
            y += 12.0f;
            hudDispNumber(x, y, 0.8f, *(s32 *)(wp + 0x50), 7, 0);
        } else {
            x += 22.0f;
            y += 12.0f;
        }
        x += 16.0f;
        y += -3.0f;
        PSMTXTrans(mtx, x, y, 0.0f);
        {
            HudGXColor col = { 255, 255, 255, 255 };
            iconDispGxCol(mtx, 0x10, 0x9b, &col);
        }
        x += 12.0f;
        y += -3.0f;
        hudDispNumber(x, y, 0.6f, *(s32 *)(wp + 0x54), 7, 8);
    }

    {
        u16 scoreIcons[8] = { 186, 187, 187, 188, 189, 190, 191, 187 };
        s32 score;
        y = baseY + s_hudBaseY[1];
        x = 4.0f + baseX;
        PSMTXTrans(mtx, x + (f32)(*(s32 *)(gp + 8) != 0 ? -8 : 0), y, 0.0f);
        {
            HudGXColor col = { 255, 255, 255, 255 };
            iconDispGxCol(mtx, 0x10, scoreIcons[*(u32 *)(gp + 8)], &col);
        }
        x += 80.0f;
        y += 12.0f;
        score = *(s32 *)(wp + 0x5c);
        if (score < 10000000) {
            hudDispNumber(x, y, 0.8f, score, 7, 2);
        } else {
            hudDispNumber(15.0f + x, y, 0.8f, score, 8, 2);
        }
    }

    {
        u16 coinIcons[8] = { 192, 193, 193, 194, 195, 196, 197, 193 };
        f32 cy;
        f32 cx;
        lowHpHide = (*(u32 *)(gp + 0x14) & 0xf) < 10;
        cx = baseX + s_hudBaseX[3];
        cy = baseY + s_hudBaseY[3];
        if (*(u32 *)camGetPtr(11) & 0x10000000U) {
            cx += 75.0f;
        }
        PSMTXTrans(mtx, cx, cy, 0.0f);
        {
            HudGXColor col = { 255, 255, 255, 255 };
            iconDispGxCol(mtx, 0x10, coinIcons[*(u32 *)(gp + 8)], &col);
        }
        cx += 2.0f;
        cy += 12.0f;
        PSMTXTrans(mtx, cx, cy, 0.0f);
        PSMTXScale(smtx, 0.8f, 0.8f, 1.0f);
        PSMTXConcat(mtx, smtx, mtx);
        {
            HudGXColor col = { 255, 255, 255, 255 };
            iconDispGxCol(mtx, 0x10, 0x99, &col);
        }
        cx += 54.0f;
        if ((*(s32 *)(lbl_805ae100 + 0x68) > 0 && lowHpHide) || *(s32 *)(lbl_805ae100 + 0x68) == 0) {
            hudDispNumber(cx, cy, 0.8f, *(s32 *)(wp + 0x58), 7, 0);
        }
    }

    if (*(u32 *)lbl_805ae100 & 0x40000U) {
        s32 t = *(s32 *)(lbl_805ae100 + 0x178);
        s32 sec = t % 60;
        s32 min = t / 60;
        f32 ty;
        f32 tx;
        tx = (baseX + s_hudBaseX[3]) - 18.0f;
        ty = (baseY + s_hudBaseY[3]) - 35.0f;
        if (*(u32 *)camGetPtr(11) & 0x10000000U) {
            tx += 75.0f;
        }
        if (pouchCheckHaveItem(0x30) || pouchCheckHaveItem(0x2c)) {
            PSMTXTrans(mtx, (tx - 32.0f) - 4.0f, ty, 0.0f);
            {
                HudGXColor col = { 255, 255, 255, 255 };
                iconDispGxCol(mtx, 0x10, *(u16 *)(itemDataTable + 0x844), &col);
            }
        }
        PSMTXTrans(mtx, tx, ty, 0.0f);
        {
            HudGXColor col = { 255, 255, 255, 255 };
            iconDispGxCol(mtx, 0x10, 0x15e, &col);
        }
        tx += 30.0f;
        ty += 8.0f;
        hudDispNumber(tx, ty, 0.8f, min, 1, 2);
        tx += 16.0f;
        PSMTXTrans(mtx, tx, ty, 0.0f);
        {
            HudGXColor col = { 255, 255, 255, 255 };
            iconDispGxCol(mtx, 0x10, 0x15d, &col);
        }
        tx += 14.0f;
        hudDispNumber(tx, ty, 0.8f, sec, 2, 10);
    }

    if (strcmp((const char *)(gp + 0x44), lbl_80337528 + 0xef) == 0) {
        u16 w0, h0, w1, h1;
        baseY += *(f32 *)(lbl_805ae100 + 0x188);
        {
            u16 tokenIcons[8] = { 396, 397, 397, 398, 399, 400, 401, 397 };
            if (*(u32 *)camGetPtr(11) & 0x10000000U) {
                baseX += 75.0f;
            } else {
                baseY -= 5.0f;
            }
            iconGetWidthHight(&w0, &h0, tokenIcons[0]);
            iconGetWidthHight(&w1, &h1, tokenIcons[*(u32 *)(gp + 8)]);
            PSMTXTrans(mtx, (135.0f + baseX) + (f32)(w0 - w1), (127.0f + baseY) + (f32)(h0 - h1), 0.0f);
            {
                HudGXColor col = { 255, 255, 255, 255 };
                iconDispGxCol(mtx, 0x10, tokenIcons[*(u32 *)(gp + 8)], &col);
            }
        }
        PSMTXTrans(mtx, 200.0f + baseX, 135.0f + baseY, 0.0f);
        {
            HudGXColor col = { 255, 255, 255, 255 };
            iconDispGxCol(mtx, 0x10, 0x99, &col);
        }
        PSMTXTrans(mtx, 54.0f + (2.0f + (220.0f + baseX)), 133.0f + baseY, 0.0f);
        PSMTXScale(smtx, 0.8f, 0.8f, 0.8f);
        PSMTXConcat(mtx, smtx, mtx);
        {
            HudGXColor col = { 255, 255, 255, 255 };
            iconNumberDispGx(mtx, *(s32 *)(wp + 0x60), 4, 2, &col, 0);
        }
    }
}

#ifdef __cplusplus
}
#endif
