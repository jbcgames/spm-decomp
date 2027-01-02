#include <common.h>
#define PSMTXConcat PSMTXConcat_unused
#define PSMTXRotRad PSMTXRotRad_unused
#include <wii/mtx.h>
#undef PSMTXConcat
#undef PSMTXRotRad
#include <wii/gx.h>
#include <spm/camdrv.h>
#define gxsubDrawQuadMtx gxsubDrawQuadMtx_unused
#define gxsubDrawTextureMtx gxsubDrawTextureMtx_unused
#include <spm/gxsub.h>
#undef gxsubDrawQuadMtx
#undef gxsubDrawTextureMtx
#define FontDrawColor FontDrawColor_unused
#include <spm/fontmgr.h>
#undef FontDrawColor
#define iconNumberDispGx iconNumberDispGx_unused
#define iconDispGxCol iconDispGxCol_unused
#include <spm/icondrv.h>
#undef iconNumberDispGx
#undef iconDispGxCol
#include <spm/msgdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>

extern "C" {
void gxsubDrawQuadMtx(Mtx34 mtx, f32 width, f32 height, GXColor color);
void gxsubDrawTextureMtx(u32 texId, Mtx34 mtx, GXColor color);
void FontDrawColor(GXColor color);
void iconNumberDispGx(Mtx34 mtx, s32 number, s32 keta, s32 flags, GXColor color, s32 unk);
void iconDispGxCol(Mtx34 mtx, u32 flags, s32 iconId, GXColor color);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);

typedef struct {
    /* 0x00 */ u8 unk_00[0xa4];
    /* 0xa4 */ TPLHeader **tpl;
} Rel5ee24File;

typedef struct {
    /* 0x00 */ u32 charaId;
    /* 0x04 */ s32 score;
    /* 0x08 */ u64 unk_08;
    /* 0x10 */ u8 isNew;
    /* 0x11 */ u8 pad_11[7];
    /* 0x18 */ f32 slideT;
    /* 0x1c */ u8 pad_1c[4];
} Rel5ee24Entry;

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 gameId;
    /* 0x08 */ Rel5ee24File *file;
    /* 0x0c */ u32 unk_0c;
    /* 0x10 */ Rel5ee24Entry entries[5];
    /* 0xb0 */ s32 highlightIdx;
    /* 0xb4 */ f32 fadeT;
} Rel5ee24Work;

extern Rel5ee24Work *lbl_80f65be8;
extern u32 lbl_80cf46d8[];
extern const f32 lbl_80cf49c0[];
extern const char *lbl_80e5f0b0[];
extern const char *lbl_80e5f0c8[];

#define F_0_0    lbl_80cf49c0[1]
#define F_0_5    lbl_80cf49c0[5]
#define F_1_0    lbl_80cf49c0[9]
#define F_1000   lbl_80cf49c0[12]
#define F_65     lbl_80cf49c0[13]
#define F_60     lbl_80cf49c0[18]
#define F_10     lbl_80cf49c0[19]
#define F_15     lbl_80cf49c0[20]
#define F_12     lbl_80cf49c0[22]
#define F_2_0    lbl_80cf49c0[28]
#define F_176    lbl_80cf49c0[29]
#define F_832    lbl_80cf49c0[30]
#define F_480    lbl_80cf49c0[31]
#define F_200    lbl_80cf49c0[32]
#define F_165    lbl_80cf49c0[33]
#define F_NEG1   lbl_80cf49c0[34]
#define F_0_8    lbl_80cf49c0[35]
#define F_230    lbl_80cf49c0[36]
#define F_8      lbl_80cf49c0[37]
#define F_4      lbl_80cf49c0[38]
#define F_80     lbl_80cf49c0[39]
#define F_180    lbl_80cf49c0[40]
#define F_100    lbl_80cf49c0[41]
#define F_20     lbl_80cf49c0[42]
#define F_55     lbl_80cf49c0[43]
#define F_RAD15  lbl_80cf49c0[44]
#define F_25     lbl_80cf49c0[45]

void func_80ca4720(s32 camId, void *param);

void func_80ca4720(s32 camId, void *param) {
    (void)param;
    CamEntry *cam = camGetPtr(camId);
    GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };
    if (lbl_80f65be8->file == NULL) {
        return;
    }

    f32 alpha = lbl_80f65be8->fadeT;
    if (alpha > F_1_0) {
        alpha = F_2_0 - alpha;
    }

    Mtx34 mtx;
    PSMTXIdentity(mtx);
    gxsubInit();
    gxsubDrawQuadMtx(mtx, F_832, F_480, (GXColor){ 0, 0, 0, (u8)(F_176 * alpha) });

    f32 yOffset = intplGetValue(11, F_200, F_0_0, (s32)(F_1000 * lbl_80f65be8->fadeT), 1000);
    gxsubInit_Tpl(lbl_80f65be8->file->tpl[0]);
    f32 titleW = gxsubGetTexWidth(16);
    gxsubGetTexHeight(16);
    PSMTXTrans(mtx, -titleW * F_0_5, F_165 + yOffset, F_0_0);
    gxsubEnableTexAlpha();
    gxsubDrawTextureMtx(16, mtx, white);

    PSMTXTrans(mtx, titleW * F_0_5, F_165 + yOffset, F_0_0);
    Mtx34 scaleMtx;
    PSMTXScale(scaleMtx, F_NEG1, F_1_0, F_1_0);
    PSMTXConcat(mtx, scaleMtx, mtx);
    gxsubEnableTexAlpha();
    gxsubDrawTextureMtx(16, mtx, white);

    FontDrawStart();
    FontDrawEdge();
    GXColor fontCol = { 0xFF, 0xFF, 0xFF, 0xFF };
    FontDrawColor(fontCol);

    const char *gameNames[4] = {
        "minigame_game1",
        "minigame_game2",
        "minigame_game3",
        "minigame_game4"
    };
    const char *msg = msgSearch(gameNames[lbl_80f65be8->gameId]);
    f32 msgW = F_0_8 * (f32)FontGetMessageWidth(msg);
    f32 maxW = F_230;
    if (msgW > maxW) {
        PSMTXScale(scaleMtx, F_0_8 * (maxW / msgW), F_0_8, F_1_0);
        PSMTXTrans(mtx, -maxW * F_0_5, F_10 + (F_165 + yOffset), F_0_0);
        PSMTXConcat(mtx, scaleMtx, mtx);
    } else {
        PSMTXScale(scaleMtx, F_0_8, F_0_8, F_1_0);
        PSMTXTrans(mtx, -msgW * F_0_5, F_10 + (F_165 + yOffset), F_0_0);
        PSMTXConcat(mtx, scaleMtx, mtx);
    }
    FontDrawStringMtx(mtx, msg);

    const char *str = msgSearch("minigame_rank_00");
    msgW = F_0_8 * (f32)FontGetMessageWidth(str);
    maxW = F_230;
    if (msgW > maxW) {
        PSMTXScale(scaleMtx, F_0_8 * (maxW / msgW), F_0_8, F_1_0);
        PSMTXTrans(mtx, -maxW * F_0_5, (F_165 + yOffset) - F_8, F_0_0);
        PSMTXConcat(mtx, scaleMtx, mtx);
    } else {
        PSMTXScale(scaleMtx, F_0_8, F_0_8, F_1_0);
        PSMTXTrans(mtx, -msgW * F_0_5, (F_165 + yOffset) - F_8, F_0_0);
        PSMTXConcat(mtx, scaleMtx, mtx);
    }
    FontDrawStringMtx(mtx, str);

    for (s32 i = 0; i < 5; i++) {
        f32 x = (f32)gp->framebufferHeight * cam->aspect;
        bool isDefault = (lbl_80f65be8->entries[i].unk_08 == 0);
        f32 texW = gxsubGetTexWidth(12);
        f32 texH = gxsubGetTexHeight(12);
        f32 slideT = lbl_80f65be8->entries[i].slideT;
        if (slideT <= F_1_0) {
            x = intplGetValue(11, x, F_0_0, (s32)(F_1000 * slideT), 1000);
        } else {
            x = intplGetValue(11, F_0_0, -x, (s32)(F_1000 * (slideT - F_1_0)), 1000);
        }

        f32 spacing = F_4 + texH; f32 y = F_65 - spacing * (f32)i;
        gxsubInit_Tpl(lbl_80f65be8->file->tpl[0]);
        PSMTXTrans(mtx, x, y, F_0_0);
        gxsubEnableTexAlpha();
        gxsubDrawTextureMtx(12, mtx, white);

        FontDrawStart();
        str = msgSearch(lbl_80e5f0b0[i]);
        f32 strW = (f32)FontGetMessageWidth(str);
        maxW = F_80;
        if (strW > maxW) {
            PSMTXScale(scaleMtx, maxW / strW, F_1_0, F_1_0);
            PSMTXTrans(mtx, (x - maxW * F_0_5) - F_180, F_12 + y, F_0_0);
            PSMTXConcat(mtx, scaleMtx, mtx);
        } else {
            PSMTXTrans(mtx, (x - strW * F_0_5) - F_180, F_12 + y, F_0_0);
        }
        FontDrawStringMtx(mtx, str);

        PSMTXTrans(mtx, x - F_100, y, F_0_0);
        gxsubInit_Tpl(lbl_80f65be8->file->tpl[0]);
        gxsubEnableTexAlpha();
        if (!isDefault) {
            gxsubDrawTextureMtx(lbl_80f65be8->entries[i].charaId + 8, mtx, white);
        } else {
            gxsubDrawTextureMtx(lbl_80cf46d8[lbl_80f65be8->entries[i].charaId], mtx, white);
        }

        if (i == lbl_80f65be8->highlightIdx && (gp->frameCounter % 30) > 10) {
            u16 arrowTexIds[8] = { 0x19, 0x19, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x19 };
            PSMTXTrans(mtx, (x + texW * F_0_5) - F_20, y, F_0_0);
            gxsubEnableTexAlpha();
            gxsubDrawTextureMtx(arrowTexIds[gp->language], mtx, white);
        }

        if (lbl_80f65be8->entries[i].isNew) {
            PSMTXTrans(mtx, F_20 + (x - texW * F_0_5), y, F_0_0);
            gxsubEnableTexAlpha();
            gxsubDrawTextureMtx(13, mtx, white);
        }

        u16 iconIds[8] = { 0x173, 0x177, 0x177, 0x17B, 0x17F, 0x183, 0x187, 0x177 };
        PSMTXTrans(mtx, F_180 + x, y - F_15, F_0_0);
        PSMTXScale(scaleMtx, F_0_8, F_0_8, F_1_0);
        PSMTXConcat(mtx, scaleMtx, mtx);
        iconNumberDispGx(mtx, lbl_80f65be8->entries[i].score, 7, 2, white, 0x40000);

        PSMTXTrans(mtx, F_55 + x, F_10 + y, F_0_0);
        Mtx34 rotMtx;
        PSMTXRotRad(rotMtx, 'z', F_RAD15);
        PSMTXConcat(mtx, rotMtx, mtx);
        iconDispGxCol(mtx, 16, iconIds[gp->language], white);

        FontDrawStart();
        str = msgSearch(lbl_80e5f0c8[lbl_80f65be8->entries[i].charaId]);
        f32 nameW = (f32)FontGetMessageWidth(str);
        maxW = F_60;
        if (nameW > maxW) {
            PSMTXScale(scaleMtx, maxW / nameW, F_1_0, F_1_0);
            PSMTXTrans(mtx, (x - maxW * F_0_5) - F_25, F_15 + y, F_0_0);
            PSMTXConcat(mtx, scaleMtx, mtx);
        } else {
            PSMTXTrans(mtx, (x - nameW * F_0_5) - F_25, F_15 + y, F_0_0);
        }
        FontDrawStringMtx(mtx, str);
    }
}
}
