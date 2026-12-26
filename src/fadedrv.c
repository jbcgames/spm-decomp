#include <common.h>
#undef UNKNOWN_FUNCTION
#define UNKNOWN_FUNCTION(name)
#define fadedrv_wp fadedrv_wp_hdr
#define FadeEntry FadeEntry_hdr
#define FadeWork FadeWork_hdr
#include <spm/fadedrv.h>
#undef fadedrv_wp
#undef FadeEntry
#undef FadeWork
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#undef UNKNOWN_FUNCTION
#define UNKNOWN_FUNCTION(name) void name(void);
#include <msl/string.h>

#ifndef GX_FALSE
#define GX_FALSE 0
#define GX_TRUE 1
#define GX_MTX3x4 0
#define GX_MTX2x4 1
#define GX_TEVSTAGE0 0
#define GX_TEXMTX0 30
#define GX_IDENTITY 60
#define GX_PTIDENTITY 125
#define GX_TG_MTX2x4 1
#define GX_TG_TEX0 4
#define GX_TEV_ADD 0
#define GX_TB_ZERO 0
#define GX_CS_SCALE_1 0
#define GX_TEVPREV 0
#define GX_TEVREG0 1
#define GX_CC_TEXC 8
#define GX_CC_C0 2
#define GX_CC_ZERO 15
#define GX_CA_C0 1
#define GX_CA_TEXA 4
#define GX_CA_ZERO 7
#define GX_MODULATE 0
#define GX_REPLACE 3
#define GX_PASSCLR 4
#define GX_CLAMP 0
#define GX_TEXMAP0 0
#define GX_TEXCOORD0 0
#define GX_PNMTX0 0
#define GX_COLOR0A0 4
#define GX_SRC_REG 0
#define GX_LIGHT_NULL 0
#define GX_DF_NONE 0
#define GX_AF_NONE 2
#define GX_COLOR_NULL 0xff
#define GX_BM_NONE 0
#define GX_BM_BLEND 1
#define GX_BL_ONE 1
#define GX_BL_SRCALPHA 4
#define GX_BL_INVSRCALPHA 5
#define GX_BL_ZERO 0
#define GX_LO_CLEAR 0
#define GX_LO_COPY 3
#define GX_ALWAYS 7
#define GX_AOP_AND 0
#define GX_VA_POS 9
#define GX_VA_TEX0 13
#define GX_DIRECT 1
#define GX_VTXFMT0 0
#define GX_POS_XYZ 1
#define GX_F32 4
#define GX_TEX_ST 1
#define GX_QUADS 0x80
#define GX_CULL_BACK 2
#define GXWGFifo_f32 (*(volatile f32 *)0xCC008000)
#define GXPosition3f32(x, y, z) do { GXWGFifo_f32 = (x); GXWGFifo_f32 = (y); GXWGFifo_f32 = (z); } while (0)
#define GXTexCoord2f32(s, t) do { GXWGFifo_f32 = (s); GXWGFifo_f32 = (t); } while (0)
#endif

extern "C" {

extern s32 __assert2(const char * filename, s32 line, const char * assertion, const char * message, ...);
extern void animPoseRelease(s32 id);
extern void animPaperPoseRelease(s32 id);
extern s32 animPaperPoseEntry(const char * name, s32 animName);
extern s32 animPaperPoseGetId(const char * name, s32 animName);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern s32 animGroupBaseAsync(const char * name, s32 animName, s32 param_3);
extern s64 animTimeGetTime(s32 param_1);
extern void func_80077188(void * ip, s32 param_2);
extern void * func_8007706c(const char * name, s32 param_2);
extern void func_80076c8c(const char * name, s32 param_2);
extern void func_80077178(void * ip);
extern void evt_img_alloc_capture(void * param_1, s32 param_2);
extern void sptextureGet(s32 id, GXTexObj * texObj);
extern s32 spsndSFXOn(const char * name);
extern void spsndSFX_flagOn(s32 id, u32 flag);

extern void GXGetProjectionv(f32 * p);
extern void GXSetProjectionv(const f32 * p);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevColor(s32 id, GXColor color);
extern void GXLoadTexObj(const GXTexObj * obj, s32 id);
extern void GXLoadTexMtxImm(const Mtx34 mtx, u32 id, s32 type);
extern void GXSetTexCoordGen2(s32 dst_coord, s32 func, s32 src_param, u32 mtx, u8 normalize, u32 pt_texmtx);
extern void GXProject(f32 x, f32 y, f32 z, const Mtx34 mtx, const f32 * pm, const f32 * vp, f32 * sx, f32 * sy, f32 * sz);
extern void PSMTXScale(Mtx34 m, f32 xS, f32 yS, f32 zS);
extern void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);

typedef struct {
/* 0x00 */ u16 flags;
/* 0x02 */ u16 pad_0x02;
/* 0x04 */ s32 transitionType;
/* 0x08 */ s32 state;
/* 0x0C */ u32 pad_0x0C;
/* 0x10 */ s64 lengthMsec;
/* 0x18 */ GXColor startColor;
/* 0x1C */ GXColor curColor;
/* 0x20 */ Vec3 fadeCenterPosition;
/* 0x2C */ f32 progress;
/* 0x30 */ f32 angle;
/* 0x34 */ Mtx34 texMtx;
/* 0x64 */ f32 elapsed;
/* 0x68 */ const char * animPoseName;
/* 0x6C */ const char * animPoseSubName;
/* 0x70 */ s32 animPoseAnimName;
/* 0x74 */ s32 unkAnimposeId;
/* 0x78 */ s32 unkAnimPaperPoseId;
/* 0x7C */ s32 pad_0x7C;
/* 0x80 */ void * ip;
/* 0x84 */ s32 sfxId;
/* 0x88 */ s32 delayFrames;
/* 0x8C */ s32 dispLayer;
} FadeEntry;
SIZE_ASSERT(FadeEntry, 0x90)

typedef struct {
/* 0x000 */ u16 flags;
/* 0x002 */ u8 pad_0x002[0x008 - 0x002];
/* 0x008 */ FadeEntry entries[4];
/* 0x248 */ s32 curEntryIdx;
/* 0x24C */ s32 mapChangeInTransition;
/* 0x250 */ s32 mapChangeOutTransition;
/* 0x254 */ s32 fadeOutTime;
/* 0x258 */ s32 fadeInTime;
/* 0x25C */ u8 pad_0x25C[0x260 - 0x25C];
} FadeWork;
SIZE_ASSERT(FadeWork, 0x260)

FadeWork * fadedrv_wp;
static s32 (*lbl_805ae82c)(f32, f32, f32);
static u8 lbl_805adfc0[4] = { 0xff, 0x00, 0x00, 0x00 };

void func_80066558(f32 x, f32 y, f32 z);
void func_80066e4c(s32 cameraId, void * param);
void func_80067588(s32 cameraId, void * param);
s32 func_80067824(s32 idx);
void func_8006783c(s32 idx);
s32 func_800678d0(void);
s32 func_800678dc(void);
s32 func_800678fc(void);
s32 func_80067908(void);
void func_80067914(s32 out, s32 in);
s32 func_80067928(f32 a, f32 b, f32 c);
void func_800679d0(s32 (*fn)(f32, f32, f32));
void func_800679d8(void);

static void fadeEntryReset(FadeEntry * entry) {
    if (entry->unkAnimposeId >= 0) {
        animPoseRelease(entry->unkAnimposeId);
    }
    if (entry->unkAnimPaperPoseId >= 0) {
        animPaperPoseRelease(entry->unkAnimPaperPoseId);
    }
    if (entry->ip != NULL) {
        func_80077188(entry->ip, entry->animPoseAnimName);
    }
    memset(entry, 0, sizeof(FadeEntry));
    entry->unkAnimposeId = -1;
    entry->unkAnimPaperPoseId = -1;
    entry->fadeCenterPosition.x = 0.0f;
    entry->fadeCenterPosition.y = 0.0f;
    entry->fadeCenterPosition.z = 0.0f;
}

void fadeInit(void) {
    s32 i;
    fadedrv_wp = (FadeWork *)__memAlloc(HEAP_MAIN, sizeof(FadeWork));
    memset(fadedrv_wp, 0, sizeof(FadeWork));
    fadedrv_wp->mapChangeInTransition = 2;
    fadedrv_wp->mapChangeOutTransition = 1;
    fadedrv_wp->fadeOutTime = 300;
    fadedrv_wp->fadeInTime = 300;

    for (i = 0; i < 4; i++) {
        FadeEntry * entry = &fadedrv_wp->entries[i];
        entry->unkAnimposeId = -1;
        entry->unkAnimPaperPoseId = -1;
        entry->fadeCenterPosition.x = 0.0f;
        entry->fadeCenterPosition.y = 0.0f;
        entry->fadeCenterPosition.z = 0.0f;
        entry->delayFrames = 0;
    }

    fadedrv_wp->curEntryIdx = -1;
}

void fadeEntry(s32 transitionType, s32 lengthMsec, GXColor colour) {
    FadeEntry * entry;
    s32 entryIdx;
    s32 dispLayer = 0xc;
    u32 highBit = (u32)(transitionType & 0x10000);
    transitionType = (u16)transitionType;

    if (transitionType == 0) {
        return;
    }

    switch (transitionType) {
        case 9:
            colour.r = 0xe6; colour.g = 0xe6; colour.b = 0xe6; colour.a = 0xff;
            transitionType = 1;
            break;
        case 10:
            colour.r = 0xe6; colour.g = 0xe6; colour.b = 0xe6; colour.a = 0xff;
            transitionType = 2;
            break;
        case 11:
            colour.r = 0xe6; colour.g = 0xe6; colour.b = 0xe6; colour.a = 0xff;
            transitionType = 3;
            break;
        case 12:
            colour.r = 0xe6; colour.g = 0xe6; colour.b = 0xe6; colour.a = 0xff;
            transitionType = 4;
            break;
        case 13:
            colour.r = 0xe6; colour.g = 0xe6; colour.b = 0xe6; colour.a = 0xff;
            transitionType = 5;
            break;
        case 14:
            colour.r = 0xe6; colour.g = 0xe6; colour.b = 0xe6; colour.a = 0xff;
            transitionType = 6;
            break;
        case 15:
            colour.r = 0xe6; colour.g = 0xe6; colour.b = 0xe6; colour.a = 0xff;
            transitionType = 7;
            break;
        case 16:
            colour.r = 0xe6; colour.g = 0xe6; colour.b = 0xe6; colour.a = 0xff;
            transitionType = 8;
            break;
        case 17:
            transitionType = 1;
            dispLayer = 5;
            break;
        case 18:
            transitionType = 2;
            dispLayer = 5;
            break;
        case 19:
            transitionType = 5;
            dispLayer = 5;
            break;
        case 20:
            transitionType = 6;
            dispLayer = 5;
            break;
        case 21:
            transitionType = 7;
            dispLayer = 5;
            break;
        case 22:
            transitionType = 8;
            dispLayer = 5;
            break;
        case 23:
            colour.r = 0xe6; colour.g = 0xe6; colour.b = 0xe6; colour.a = 0xff;
            transitionType = 1;
            dispLayer = 5;
            break;
        case 24:
            colour.r = 0xe6; colour.g = 0xe6; colour.b = 0xe6; colour.a = 0xff;
            transitionType = 2;
            dispLayer = 5;
            break;
    }

    switch (transitionType) {
        case 3:
        case 4:
        case 7:
        case 8:
            if (lengthMsec > 0 && lengthMsec < 1000) {
                lengthMsec = 1000;
            } else if (lengthMsec < 0) {
                lengthMsec = lengthMsec - (lengthMsec * 2);
            }
            break;
        case 5:
        case 6:
            lengthMsec = 1000;
            break;
    }

    switch (transitionType) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            {
                FadeEntry * wp0;
                FadeEntry * wp2;
                if (highBit != 0) {
                    entryIdx = 1;
                    wp0 = fadedrv_wp->entries;
                    entry = wp0 + 1;
                } else {
                    entryIdx = 0;
                    wp0 = fadedrv_wp->entries;
                    entry = wp0;
                }
                wp2 = wp0 + 2;
                fadeEntryReset(wp2);
            }
            entry->delayFrames = 0;
            switch (transitionType) {
                case 1:
                case 3:
                case 5:
                case 7:
                    if (lengthMsec != 0) {
                        entry->delayFrames = 2;
                    }
                    break;
            }
            break;
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
            {
                FadeEntry * wp0 = fadedrv_wp->entries;
                entryIdx = 2;
                entry = wp0 + 2;
                fadeEntryReset(wp0);
                fadeEntryReset(&fadedrv_wp->entries[1]);
            }
            break;
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
            entryIdx = 3;
            entry = &fadedrv_wp->entries[0] + 3;
            switch (transitionType) {
                case 25:
                case 27:
                case 29:
                case 31:
                    if (entry->ip == NULL) {
                        __assert2("fadedrv.c", 0x146, "wp2->ip", "\x91\x4f\x82\xe0\x82\xc1\x82\xc4\x81\x41\x83\x4c\x83\x83\x83\x76\x83\x60\x83\x83\x82\xb5\x82\xc4\x82\xc8\x82\xa2\x82\xcc\x82\xc5\x81\x41\x95\x5c\x8e\xa6\x82\xb7\x82\xd7\x82\xab\x20\x49\x6d\x67\x20\x82\xaa\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42");
                    }
                    fadeEntryReset(&fadedrv_wp->entries[0]);
                    break;
            }
            break;
        default:
            __assert2("fadedrv.c", 0x18a, "0", "\x82\xbb\x82\xea\x82\xcd\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42\x5b\x20\x25\x64\x20\x5d", transitionType);
    }

    entry->flags = 0;
    entry->flags |= 1;
    entry->transitionType = (s32)transitionType;
    entry->lengthMsec = (s64)lengthMsec;
    entry->startColor = colour;
    entry->curColor = colour;
    entry->dispLayer = dispLayer;
    entry->progress = 0.0f;
    entry->angle = 0.0f;
    entry->elapsed = 0.0f;
    entry->state = 0;
    fadedrv_wp->curEntryIdx = entryIdx;

    switch (transitionType) {
        case 1:
        case 3:
        case 5:
        case 7:
            entry->progress = 1.0f;
            break;
    }

    switch (transitionType) {
        case 25:
            entry->animPoseName = "OFF_d_dokan_down";
            entry->animPoseSubName = "A_1";
            entry->animPoseAnimName = 2;
            break;
        case 26:
            entry->animPoseName = "OFF_d_dokan_down";
            entry->animPoseSubName = "A_2";
            entry->animPoseAnimName = 2;
            break;
        case 27:
            entry->animPoseName = "OFF_d_dokan_up";
            entry->animPoseSubName = "A_1";
            entry->animPoseAnimName = 2;
            break;
        case 28:
            entry->animPoseName = "OFF_d_dokan_up";
            entry->animPoseSubName = "A_2";
            entry->animPoseAnimName = 2;
            break;
        case 29:
            entry->animPoseName = "OFF_d_dokan_left";
            entry->animPoseSubName = "A_1";
            entry->animPoseAnimName = 2;
            break;
        case 30:
            entry->animPoseName = "OFF_d_dokan_left";
            entry->animPoseSubName = "A_2";
            entry->animPoseAnimName = 2;
            break;
        case 31:
            entry->animPoseName = "OFF_d_dokan_right";
            entry->animPoseSubName = "A_1";
            entry->animPoseAnimName = 2;
            break;
        case 32:
            entry->animPoseName = "OFF_d_dokan_right";
            entry->animPoseSubName = "A_2";
            entry->animPoseAnimName = 2;
            break;
        case 33:
            entry->animPoseName = "OFF_wall_bara";
            entry->animPoseSubName = "A_1";
            entry->animPoseAnimName = 2;
            break;
        case 34:
            entry->animPoseName = "OFF_wall_bara";
            entry->animPoseSubName = "Z_1";
            entry->animPoseAnimName = 2;
            break;
        case 35:
            entry->animPoseName = "OFF_house_01";
            entry->animPoseSubName = "A_1";
            entry->animPoseAnimName = 2;
            break;
        case 36:
            entry->animPoseName = "OFF_house_01";
            entry->animPoseSubName = "A_2";
            entry->animPoseAnimName = 2;
            break;
        case 37:
            entry->animPoseName = "OFF_d_biri";
            entry->animPoseSubName = "A_1";
            entry->animPoseAnimName = 2;
            break;
        case 38:
            entry->animPoseName = "OFF_d_biri";
            entry->animPoseSubName = "Z_1";
            entry->animPoseAnimName = 2;
            break;
        case 39:
            entry->animPoseName = "OFF_d_bom";
            entry->animPoseSubName = "A_1";
            entry->animPoseAnimName = 2;
            break;
        case 40:
            entry->animPoseName = "OFF_d_bom";
            entry->animPoseSubName = "Z_1";
            entry->animPoseAnimName = 2;
            break;
    }
}

void func_80066558(f32 x, f32 y, f32 z) {
    FadeEntry * entry = &fadedrv_wp->entries[0];
    entry->fadeCenterPosition.x = x;
    entry->fadeCenterPosition.y = y;
    entry->fadeCenterPosition.z = z;
}

void fadeMain(void) {
    u32 desc1[10];
    u8 cap1[0x1a8];
    u32 desc2[10];
    u8 cap2[0x1a8];
    FadeEntry * entry = fadedrv_wp->entries;
    s32 i;


    for (i = 0; i < 4; i++, entry++) {
        if (!(entry->flags & 1)) {
            continue;
        }

        switch (entry->transitionType) {
            case 1:
            case 3:
            case 5:
            case 7:
                switch (entry->state) {
                    case 0:
                        if (entry->lengthMsec != 0) {
                            if (entry->delayFrames != 0) {
                                entry->delayFrames -= 1;
                            } else {
                                entry->elapsed += 1000.0f / (f32)gp->fps;
                            }
                            entry->progress = 1.0f - entry->elapsed / (f32)entry->lengthMsec;
                            entry->angle += 10.0f;
                            if (entry->progress < 0.0f) {
                                entry->progress = 0.0f;
                                entry->flags |= 2;
                                entry->state += 1;
                            }
                            if (entry->transitionType == 5 && entry->progress < 0.43f) {
                                entry->progress = 0.43f;
                                entry->state += 1;
                            }
                        } else {
                            entry->progress = 0.0f;
                            entry->flags |= 2;
                            entry->state += 1;
                        }
                        break;
                }
                break;
            case 2:
            case 4:
            case 6:
            case 8:
                switch (entry->state) {
                    case 0:
                        if (entry->transitionType == 6) {
                            if (entry->elapsed < 0.43f * (f32)entry->lengthMsec) {
                                entry->elapsed = 0.43f * (f32)entry->lengthMsec;
                            }
                        }
                        if (entry->lengthMsec != 0) {
                            entry->elapsed += 1000.0f / (f32)gp->fps;
                            entry->progress = entry->elapsed / (f32)entry->lengthMsec;
                            entry->angle -= 10.0f;
                            if (entry->progress > 1.0f) {
                                entry->progress = 1.0f;
                                entry->flags |= 2;
                                entry->state += 1;
                            }
                        } else {
                            entry->progress = 1.0f;
                            entry->flags |= 2;
                            entry->state += 1;
                        }
                        break;
                }
                break;
            case 33:
            case 34:
            case 35:
            case 36:
            case 37:
            case 38:
            case 39:
            case 40:
                switch (entry->state) {
                    case 0:
                        if (animGroupBaseAsync(entry->animPoseName, entry->animPoseAnimName, 0) == 0) {
                            if (entry->unkAnimPaperPoseId < 0) {
                                if (entry->transitionType == 34 || entry->transitionType == 36 ||
                                    entry->transitionType == 38 || entry->transitionType == 40) {
                                    fadedrv_wp->flags |= 0x8000;
                                }
                            }
                            break;
                        }
                        fadedrv_wp->flags &= ~0x8000;
                        if (entry->unkAnimPaperPoseId >= 0) {
                            func_80077188(entry->ip, entry->animPoseAnimName);
                            animPaperPoseRelease(entry->unkAnimPaperPoseId);
                            entry->unkAnimPaperPoseId = -1;
                            entry->ip = NULL;
                        }
                        entry->unkAnimPaperPoseId = animPaperPoseEntry(entry->animPoseName, entry->animPoseAnimName);
                        animPoseSetFlagF0On(entry->unkAnimPaperPoseId, 0x60000000);
                        func_80076c8c("fImg_dokan", entry->animPoseAnimName);
                        entry->ip = func_8007706c("fImg_dokan", entry->animPoseAnimName);
                        *(s32 *)((u8 *)entry->ip + 0x104) = animPaperPoseGetId(entry->animPoseName, entry->animPoseAnimName);
                        *(s64 *)((u8 *)entry->ip + 0x110) = animTimeGetTime(entry->animPoseAnimName);
                        *(s32 *)((u8 *)entry->ip + 0x108) = *(s32 *)((u8 *)entry + 0x6c);
                        func_80077178(entry->ip);
                        {
                            *(u32 **)(cap1 + 0x14) = desc1;
                            desc1[0] = (u32)"fImg_dokan";
                            desc1[1] = 0;
                            desc1[2] = 0;
                            desc1[3] = 0;
                            desc1[4] = 0;
                            desc1[5] = 0;
                            desc1[6] = 0x260;
                            desc1[7] = 0x1e0;
                            evt_img_alloc_capture(cap1, 1);
                        }
                        switch (entry->transitionType) {
                            case 37:
                                entry->sfxId = spsndSFXOn("SFX_MAP_CHANGE_DOKAN_IN1");
                                break;
                            case 39:
                                entry->sfxId = spsndSFXOn("SFX_MAP_CHANGE_DOKAN_IN1");
                                break;
                            case 33:
                                entry->sfxId = spsndSFXOn("SFX_MAP_CHANGE_DOKAN_IN1");
                                break;
                            case 35:
                                entry->sfxId = spsndSFXOn("SFX_MAP_CHANGE_DOKAN_IN1");
                                break;
                            case 38:
                                entry->sfxId = spsndSFXOn("SFX_MAP_CHANGE_DOKAN_OUT1");
                                break;
                            case 40:
                                entry->sfxId = spsndSFXOn("SFX_MAP_CHANGE_DOKAN_OUT1");
                                break;
                            case 34:
                                entry->sfxId = spsndSFXOn("SFX_MAP_CHANGE_DOKAN_OUT1");
                                break;
                            case 36:
                                entry->sfxId = spsndSFXOn("SFX_MAP_CHANGE_DOKAN_OUT1");
                                break;
                        }
                        entry->state += 1;
                        break;
                    case 1:
                        if (*(f32 *)((u8 *)entry->ip + 0x118) >= 1.0f) {
                            entry->flags |= 2;
                            switch (entry->transitionType) {
                                case 34:
                                case 36:
                                case 38:
                                case 40:
                                    func_80077188(entry->ip, entry->animPoseAnimName);
                                    animPaperPoseRelease(entry->unkAnimPaperPoseId);
                                    entry->unkAnimPaperPoseId = -1;
                                    entry->ip = NULL;
                                    break;
                            }
                            entry->state += 1;
                        }
                        break;
                }
                break;
            case 26:
            case 28:
            case 30:
            case 32:
                switch (entry->state) {
                    case 0:
                        if (animGroupBaseAsync(entry->animPoseName, entry->animPoseAnimName, 0) == 0) {
                            if (entry->unkAnimPaperPoseId < 0) {
                                break;
                            }
                        } else {
                            if (entry->unkAnimPaperPoseId >= 0) {
                                func_80077188(entry->ip, entry->animPoseAnimName);
                                animPaperPoseRelease(entry->unkAnimPaperPoseId);
                                entry->unkAnimPaperPoseId = -1;
                                entry->ip = NULL;
                            }
                            entry->unkAnimPaperPoseId = animPaperPoseEntry(entry->animPoseName, entry->animPoseAnimName);
                            animPoseSetFlagF0On(entry->unkAnimPaperPoseId, 0x60000000);
                            func_80076c8c("fImg_peron", entry->animPoseAnimName);
                            entry->ip = func_8007706c("fImg_peron", entry->animPoseAnimName);
                            *(s32 *)((u8 *)entry->ip + 0x104) = animPaperPoseGetId(entry->animPoseName, entry->animPoseAnimName);
                            *(s64 *)((u8 *)entry->ip + 0x110) = animTimeGetTime(entry->animPoseAnimName);
                            *(s32 *)((u8 *)entry->ip + 0x108) = *(s32 *)((u8 *)entry + 0x6c);
                            func_80077178(entry->ip);
                            {
                                *(u32 **)(cap2 + 0x14) = desc2;
                                desc2[0] = (u32)"fImg_peron";
                                desc2[1] = 0;
                                desc2[2] = 0;
                                desc2[3] = 2;
                                desc2[4] = 0;
                                desc2[5] = 0;
                                desc2[6] = 0x260;
                                desc2[7] = 0x1e0;
                                evt_img_alloc_capture(cap2, 1);
                            }
                            *(u32 *)((u8 *)entry->ip + 0x150) = 12;
                            *(u32 *)((u8 *)entry->ip + 0x154) = 12;
                            *(u32 *)((u8 *)entry->ip + 0xcc) |= 0x20000000;
                            entry->state += 1;
                        }
                        break;
                    case 1:
                        if (*(f32 *)((u8 *)entry->ip + 0x118) >= 1.0f) {
                            entry->flags |= 2;
                            if (entry->transitionType == 28) {
                                entry->flags |= 4;
                            }
                            entry->state += 1;
                        }
                        break;
                }
                break;
            case 25:
            case 27:
            case 29:
            case 31:
                switch (entry->state) {
                    case 0:
                        entry->ip = func_8007706c("fImg_peron", entry->animPoseAnimName);
                        *(s32 *)((u8 *)entry->ip + 0x104) = animPaperPoseGetId(entry->animPoseName, entry->animPoseAnimName);
                        *(s64 *)((u8 *)entry->ip + 0x110) = animTimeGetTime(entry->animPoseAnimName);
                        *(s32 *)((u8 *)entry->ip + 0x108) = *(s32 *)((u8 *)entry + 0x6c);
                        func_80077178(entry->ip);
                        if (entry->transitionType == 25) {
                            spsndSFX_flagOn(spsndSFXOn("SFX_EVT_BOSSMAP_KIRIKAE1"), 0x200);
                        } else if (entry->transitionType == 29) {
                            spsndSFX_flagOn(spsndSFXOn("SFX_EVT_SCREEN_CUT1"), 0x200);
                        } else if (entry->transitionType == 31) {
                            spsndSFX_flagOn(spsndSFXOn("SFX_EVT_SCREEN_BREAK1"), 0x200);
                        }
                        entry->state += 1;
                        break;
                    case 1:
                        if (*(f32 *)((u8 *)entry->ip + 0x118) >= 1.0f) {
                            entry->flags |= 2;
                            func_80077188(entry->ip, entry->animPoseAnimName);
                            animPaperPoseRelease(entry->unkAnimPaperPoseId);
                            entry->unkAnimPaperPoseId = -1;
                            entry->ip = NULL;
                            entry->state += 1;
                        }
                        break;
                }
                break;
            default:
                __assert2("fadedrv.c", 0x535, "0", "\x82\xdc\x82\xbe\x82\xc8\x82\xa2\x82\xe6\x20\x5b\x20\x25\x64\x20\x5d", entry->transitionType);
                break;
        }

        if (entry->transitionType >= 41 || entry->transitionType < 25) {
            switch (entry->dispLayer) {
                case 12:
                    dispEntry(12, 4, 0.0f, (DispCallback *)func_80066e4c, entry);
                    break;
                case 5:
                    dispEntry(5, 14, 100.0f, (DispCallback *)func_80066e4c, entry);
                    break;
                case 11:
                    dispEntry(11, 4, 1000.0f, (DispCallback *)func_80066e4c, entry);
                    break;
            }
        }
    }

    if (fadedrv_wp->flags & 0x8000) {
        dispEntry(12, 4, -100.0f, (DispCallback *)func_80067588, fadedrv_wp);
    }
}

void func_80066e4c(s32 cameraId, void * param) {
    FadeEntry * entry = (FadeEntry *)param;
    CamEntry * cam = camGetPtr(11);
    GXTexObj texObj;
    f32 proj[7];
    Mtx34 m3, m2, m1;
    f32 sx, sy, sz;
    f32 p, t;
    f32 halfW, halfH;
    (void)cameraId;

    switch (entry->transitionType) {
        case 1:
        case 3:
        case 5:
        case 7:
            if (entry->flags & 2) {
                return;
            }
            break;
    }

    GXGetProjectionv(proj);
    GXSetProjection(cam->projMtx, cam->projectionType);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_ALWAYS);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_C0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetCullMode(GX_CULL_BACK);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    switch (entry->transitionType) {
        case 1:
        case 2:
            GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            GXInitTexObj(&texObj, lbl_805adfc0, 1, 1, 0, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXLoadTexObj(&texObj, GX_TEXMAP0);
            PSMTXIdentity(entry->texMtx);
            entry->curColor.a = (u8)((f32)entry->startColor.a * entry->progress);
            break;
        case 3:
        case 4:
            GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            sptextureGet(0, &texObj);
            GXLoadTexObj(&texObj, GX_TEXMAP0);
            if (!(entry->flags & 2)) {
                p = 100.0f * entry->progress * entry->progress * entry->progress * entry->progress * entry->progress;
                PSMTXTrans(m3, 0.5f, 0.5f, 0.0f);
                PSMTXScale(m1, p * cam->aspect, p, 1.0f);
                PSMTXTrans(m2, -0.5f, -0.5f, 0.0f);
                PSMTXConcat(m3, m1, m1);
                PSMTXConcat(m1, m2, entry->texMtx);
            } else if (entry->transitionType == 4) {
                PSMTXTrans(entry->texMtx, 1.0f, 1.0f, 0.0f);
            }
            break;
        case 5:
        case 6:
            GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            sptextureGet(2, &texObj);
            GXLoadTexObj(&texObj, GX_TEXMAP0);
            if (!(entry->flags & 2)) {
                p = 100.0f * entry->progress * entry->progress * entry->progress * entry->progress * entry->progress;
                PSMTXTrans(m3, 0.5f, 0.5f, 0.0f);
                PSMTXScale(m1, p * cam->aspect, p, 1.0f);
                PSMTXTrans(m2, -0.5f, -0.5f, 0.0f);
                PSMTXConcat(m3, m1, m1);
                PSMTXConcat(m1, m2, entry->texMtx);
            } else if (entry->transitionType == 6) {
                PSMTXTrans(entry->texMtx, 1.0f, 1.0f, 0.0f);
            }
            break;
        case 7:
        case 8:
            GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            sptextureGet(1, &texObj);
            GXLoadTexObj(&texObj, GX_TEXMAP0);
            if (!(entry->flags & 2)) {
                CamEntry * cam5 = camGetPtr(5);
                GXProject(entry->fadeCenterPosition.x, entry->fadeCenterPosition.y, entry->fadeCenterPosition.z,
                          cam5->viewMtx, cam5->projection, cam5->viewport, &sx, &sy, &sz);
                sx -= 304.0f;
                sy = 240.0f - sy;
                sx = sx * (((f32)gp->framebufferHeight * cam->aspect) / (f32)gp->framebufferWidth);
                sx = sx / ((f32)gp->framebufferHeight * cam->aspect);
                sy = sy / (f32)gp->framebufferHeight;
                t = entry->progress;
                p = 100.0f * t * t * t * t * t;
                PSMTXTrans(m3, 0.5f, 0.5f, 0.0f);
                PSMTXScale(m1, p * cam->aspect, p, 1.0f);
                PSMTXTrans(m2, -0.5f - sx, -0.5f + sy, 0.0f);
                PSMTXConcat(m3, m1, m1);
                PSMTXConcat(m1, m2, entry->texMtx);
            } else if (entry->transitionType == 8) {
                PSMTXTrans(entry->texMtx, 1.0f, 1.0f, 0.0f);
            }
            break;
        default:
            __assert2("fadedrv.c", 0x648, "0", "\x82\xdc\x82\xbe\x82\xc8\x82\xa2\x82\xe6\x20\x5b\x20\x25\x64\x20\x5d", *(volatile s32 *)&entry->transitionType);
            break;
    }

    GXLoadTexMtxImm(entry->texMtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTevColor(GX_TEVREG0, entry->curColor);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    halfW = ((f32)gp->framebufferHeight * cam->aspect) / 2.0f;
    halfH = (f32)gp->framebufferHeight / 2.0f;
    GXPosition3f32(-halfW, halfH, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(halfW, halfH, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(halfW, -halfH, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-halfW, -halfH, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXSetProjectionv(proj);
}

void func_80067588(s32 cameraId, void * param) {
    CamEntry * cam = camGetPtr(12);
    f32 proj[7];
    f32 w, h;
    (void)cameraId;
    (void)param;

    GXGetProjectionv(proj);
    GXSetProjection(cam->projMtx, cam->projectionType);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_ALWAYS);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    if (fadedrv_wp->flags & 0x8000) {
        GXColor c = { 0, 0, 0, 255 };
        GXSetChanMatColor(GX_COLOR0A0, &c);
    } else {
        GXColor c = { 255, 255, 255, 255 };
        GXSetChanMatColor(GX_COLOR0A0, &c);
    }
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_COLOR_NULL, GX_COLOR_NULL, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_BACK);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    w = 32.0f;
    h = 24.0f;
    if (camGetPtr(11)->flag & 0x10000000) {
        w *= 1.3328125f;
    }
    GXWGFifo_f32 = -w;
    GXWGFifo_f32 = h;
    GXWGFifo_f32 = 0.0f;
    GXWGFifo_f32 = w;
    GXWGFifo_f32 = h;
    GXWGFifo_f32 = 0.0f;
    GXWGFifo_f32 = w;
    GXWGFifo_f32 = -h;
    GXWGFifo_f32 = 0.0f;
    GXWGFifo_f32 = -w;
    GXWGFifo_f32 = -h;
    GXWGFifo_f32 = 0.0f;
    GXSetProjectionv(proj);
}

bool fadeIsFinish(void) {
    s32 cur = *(s32 *)((u8 *)fadedrv_wp + 0x248);
    if (cur == -1) {
        return true;
    }
    return (bool)((fadedrv_wp->entries[cur].flags >> 1) & 1);
}

s32 func_80067824(s32 idx) {
    return (fadedrv_wp->entries[idx].flags >> 1) & 1;
}

void func_8006783c(s32 idx) {
    fadeEntryReset(&fadedrv_wp->entries[idx]);
}

s32 func_800678d0(void) {
    return fadedrv_wp->mapChangeInTransition;
}

s32 func_800678dc(void) {
    return fadedrv_wp->mapChangeOutTransition;
}

void fadeSetMapChangeTransition(s32 in, s32 out) {
    fadedrv_wp->mapChangeInTransition = in;
    fadedrv_wp->mapChangeOutTransition = out;
}

s32 func_800678fc(void) {
    return fadedrv_wp->fadeOutTime;
}

s32 func_80067908(void) {
    return fadedrv_wp->fadeInTime;
}

void func_80067914(s32 out, s32 in) {
    fadedrv_wp->fadeOutTime = out;
    fadedrv_wp->fadeInTime = in;
}

s32 func_80067928(f32 a, f32 b, f32 c) {
    if (lbl_805ae82c == NULL) {
        return 0;
    }
    if (strncmp(gp->mapName, "an2", 3) != 0) {
        lbl_805ae82c = NULL;
        return 0;
    }
    return lbl_805ae82c(a, b, c);
}

void func_800679d0(s32 (*fn)(f32, f32, f32)) {
    lbl_805ae82c = fn;
}

void func_800679d8(void) {
    FadeEntry * entry = fadedrv_wp->entries;
    s32 i;
    for (i = 0; i < 4; i++, entry++) {
        if ((entry->flags & 1) && (entry->flags & 4)) {
            fadeEntryReset(&fadedrv_wp->entries[i]);
        }
    }
}

}
