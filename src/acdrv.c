#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct AcEntry AcEntry;
typedef void (*AcCallback)(AcEntry*);

typedef struct AcColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} AcColor;

struct AcEntry {
    u16 flags;
    u16 pad02;
    s32 type;
    u8 unk08[8];
    const char* name;
    s32 pausewinId;
    u8 unk18[8];
    AcColor col;
    s32 unk24;
    u8 unk28[0xc];
    AcCallback cb;
    u8 unk38[8];
};

typedef struct AcWork {
    s32 count;
    AcEntry* entries;
} AcWork;

extern AcWork* wp_805ADF50;

extern void* memset(void* dst, s32 val, u32 size);
extern s32 strcmp(const char* a, const char* b);
extern void* __memAlloc(s32 heap, u32 size);
extern void pausewinDelete(s32 id);
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void func_80040eb4(s32 a, f32 mtx[3][4], AcColor col);

void acInit(void);
void acReInit(void);
void func_8003ebb8(s32 unused, AcEntry* entry);
s32 func_8003f5d8(u8* p);
void acDelete(AcEntry* entry);
void acPauseAll(void);
void acUnpauseAll(void);
s32 func_8003f6bc(void);
s32 acIsRunning(void);
AcEntry* acNameToPtr(const char* name);

void acInit(void) {
    memset(wp_805ADF50, 0, sizeof(AcWork));
    wp_805ADF50->count = 4;
    wp_805ADF50->entries = (AcEntry*)__memAlloc(0, (u32)(wp_805ADF50->count * (s32)sizeof(AcEntry)));
}

void acReInit(void) {
    memset(wp_805ADF50->entries, 0, (u32)(wp_805ADF50->count * (s32)sizeof(AcEntry)));
}

void func_8003ebb8(s32 unused, AcEntry* entry) {
    f32 mtx[3][4];
    (void)unused;
    PSMTXTrans(mtx, 0.0f, 30.0f, 0.0f);
    func_80040eb4(entry->unk24, mtx, entry->col);
}

s32 func_8003f5d8(u8* p) {
    return *(s32*)(p + 8);
}

void acDelete(AcEntry* entry) {
    if (entry->pausewinId != -1) {
        pausewinDelete(entry->pausewinId);
    }
    if (entry->cb != 0) {
        entry->cb(entry);
    }
    entry->flags = 0;
}

void acPauseAll(void) {
    s32 i;
    AcEntry* e = wp_805ADF50->entries;
    for (i = 0; i < wp_805ADF50->count; i++, e++) {
        if (e->flags & 1) {
            e->flags |= 2;
        }
    }
}

void acUnpauseAll(void) {
    s32 i;
    AcEntry* e = wp_805ADF50->entries;
    for (i = 0; i < wp_805ADF50->count; i++, e++) {
        if (e->flags & 1) {
            e->flags &= ~2;
        }
    }
}

s32 func_8003f6bc(void) {
    s32 i;
    AcEntry* e = wp_805ADF50->entries;
    for (i = 0; i < wp_805ADF50->count; i++, e++) {
        if ((e->flags & 1) && e->type != 9 && e->type != 10 && e->type != 11 && e->type != 16) {
            break;
        }
    }
    if (i < wp_805ADF50->count) {
        return 1;
    }
    return 0;
}

s32 acIsRunning(void) {
    s32 i;
    AcEntry* e = wp_805ADF50->entries;
    for (i = 0; i < wp_805ADF50->count; i++, e++) {
        if (e->flags & 1) {
            break;
        }
    }
    if (i < wp_805ADF50->count) {
        return 1;
    }
    return 0;
}

AcEntry* acNameToPtr(const char* name) {
    s32 count;
    s32 i;
    AcWork* wp = wp_805ADF50;
    AcEntry* e = wp->entries;
    count = wp->count;
    for (i = 0; i < count; i++, e++) {
        if ((e->flags & 1) && e->name != 0 && strcmp(name, e->name) == 0) {
            return e;
        }
    }
    return 0;
}


typedef struct AcGXColor {
    u8 r, g, b, a;
} AcGXColor;
extern u8 *camGetPtr(s32 id);
extern u8 *wpadGetWork(void);
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXRotRad(f32 mtx[3][4], char axis, f32 rad);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 ab[3][4]);
extern void iconDispGxCol(const f32 mtx[3][4], s32 flags, u16 iconId, AcGXColor col);
extern u8 *gp;

void func_8003ec24(s32 camId, u8 *param);
void func_8003ec24(s32 camId, u8 *param) {
    f32 mtxMain[3][4];
    f32 mtxTrans[3][4];
    f32 mtxRot[3][4];
    f32 mtxScale[3][4];
    AcGXColor col = {0xff, 0xff, 0xff, 0xff};
    u8 *cam = camGetPtr(camId);
    u8 *wp = wpadGetWork();
    f32 h = (f32)*(u16 *)(gp + 0x1a);
    f32 w = h * *(f32 *)(cam + 0x18c);
    f32 x = (*(f32 *)(wp + 0x8c) * w) / 2.0f;
    f32 y = (*(f32 *)(wp + 0x90) * -h) / 2.0f;
    s32 i;

    if (*(s8 *)(wp + 0xca) < 2) {
        return;
    }
    if (*(s32 *)(param + 4) != 6) {
        for (i = 0; i < 4; i++) {
            PSMTXTrans(mtxMain, x, y, 0.0f);
            PSMTXRotRad(mtxRot, 'z', 0.01745329238474369f * (90.0f * (f32)i));
            PSMTXTrans(mtxTrans, -20.0f, 20.0f, 0.0f);
            PSMTXConcat(mtxMain, mtxRot, mtxMain);
            PSMTXConcat(mtxMain, mtxTrans, mtxMain);
            iconDispGxCol(mtxMain, 0x4010, 0x20, col);
        }
    } else {
        PSMTXTrans(mtxMain, x, y, 0.0f);
        PSMTXScale(mtxScale, 0.6f, 0.6f, 0.6f);
        PSMTXConcat(mtxMain, mtxScale, mtxMain);
        iconDispGxCol(mtxMain, 0x4010, 0x1b, col);
    }
}


extern u16 FontGetMessageWidth(const char *msg);
extern void FontDrawStart_alpha(u8 alpha);
extern void FontDrawMessageMtx(f32 mtx[3][4], const char *msg);
extern void iconDispGxAlpha(void *pos, s32 flag, s32 iconId, s32 alpha, f32 scale);

void acMsgDisp(u8 *entry);
void func_80040dac(s32 count, s32 alpha, f32 x, f32 y);

void acMsgDisp(u8 *entry) {
    const char *msg = *(const char **)(entry + 0x54);
    f32 mtx[3][4];
    f32 smtx[3][4];
    f32 w;
    f32 maxW;

    if (msg == NULL) {
        return;
    }
    w = (f32)FontGetMessageWidth(msg);
    maxW = *(f32 *)(entry + 0xc) - 30.0f;
    if (w > maxW) {
        PSMTXScale(smtx, maxW / w, 1.0f, 1.0f);
        w = maxW;
    } else {
        PSMTXScale(smtx, 1.0f, 1.0f, 1.0f);
    }
    PSMTXTrans(mtx, (*(f32 *)(entry + 0xc) - w) / 2.0f + *(f32 *)(entry + 4), *(f32 *)(entry + 8) - 10.0f, 0.0f);
    PSMTXConcat(mtx, smtx, mtx);
    FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));
    FontDrawMessageMtx(mtx, msg);
}

void func_80040dac(s32 count, s32 alpha, f32 x, f32 y) {
    struct { f32 x, y, z; } pos;
    s32 i;

    pos.x = x - 0.5f * (16.0f * (f32)(count + 2));
    pos.y = y;
    pos.z = 0.0f;
    iconDispGxAlpha(&pos, 0x10, 0x15, alpha, 1.0f);
    pos.x += 16.0f;
    for (i = 0; i < count; i++) {
        iconDispGxAlpha(&pos, 0x10, 0x14, alpha, 1.0f);
        pos.x += 16.0f;
    }
    iconDispGxAlpha(&pos, 0x10, 0x16, alpha, 1.0f);
}




typedef struct { f32 x, y, z; } AcVec3;
extern void gxsubInit(void);
extern void gxsubDrawQuad(f32 x, f32 y, f32 w, f32 h, AcGXColor col);

void func_8004077c(u32 flags, u8 alpha, f32 x, f32 y, f32 v1, f32 v2, f32 v3);
void func_8004077c(u32 flags, u8 alpha, f32 x, f32 y, f32 v1, f32 v2, f32 v3) {
    f32 mtx[3][4];
    f32 smtx[3][4];
    f32 gw, halfW;
    f32 maxVal = 100.0f;
    f32 gx, gy, gh;
    f32 width = 200.0f;
    AcVec3 p0, p1;
    AcGXColor col;

    PSMTXTrans(mtx, x, y, 0.0f);
    PSMTXScale(smtx, (width - 32.0f) / 8.0f, 1.0f, 1.0f);
    PSMTXConcat(mtx, smtx, mtx);
    iconDispGxCol(mtx, 0x10, 0x11, (AcGXColor){255, 255, 255, alpha});

    PSMTXTrans(mtx, (x - (width - 32.0f) / 2.0f) - 8.0f, y, 0.0f);
    iconDispGxCol(mtx, 0x10, 0x12, (AcGXColor){255, 255, 255, alpha});

    PSMTXTrans(mtx, ((width - 32.0f) / 2.0f + x) + 8.0f, y, 0.0f);
    iconDispGxCol(mtx, 0x10, 0x13, (AcGXColor){255, 255, 255, alpha});

    gx = 11.0f + (x - 100.0f);
    gy = (20.0f + y) - 9.0f;
    gw = 178.0f;
    gh = 17.0f;
    gxsubInit();

    halfW = 0.5f * ((gw * v1) / 100.0f);
    if (flags & 4) {
        AcVec3 a = {0.0f, 0.0f, 0.0f};
        AcVec3 b = {0.0f, 0.0f, 0.0f};
        col = (AcGXColor){255, 255, 255, alpha};
        a.x = gx;
        a.y = gy;
        p0 = a;
        b.x = gx + gw;
        b.y = gy - gh;
        p1 = b;
        gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
    } else {
        AcVec3 a = {0.0f, 0.0f, 0.0f};
        AcVec3 b = {0.0f, 0.0f, 0.0f};
        a.x = gx;
        a.y = gy;
        p0 = a;
        b.x = gw / 2.0f + x;
        b.y = gy - gh;
        p1 = b;
        col = (AcGXColor){0, 0, 180, alpha};
        if (v1 == 100.0f) {
            gxsubDrawQuad(p0.x, p0.y, gw, p1.y - p0.y, col);
        } else {
            gxsubDrawQuad(p0.x, p0.y, halfW, p1.y - p0.y, col);
            gxsubDrawQuad(p1.x - halfW, p0.y, halfW, p1.y - p0.y, col);
        }

        if (v2 - v1 > 0.0f) {
            p0.x += halfW;
            p1.x -= halfW;
            halfW = 0.5f * ((gw * (v2 - v1)) / 100.0f);
            col = (AcGXColor){60, 0, 120, alpha};
            if (v2 == 100.0f) {
                gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
            } else {
                gxsubDrawQuad(p0.x, p0.y, halfW, p1.y - p0.y, col);
                gxsubDrawQuad(p1.x - halfW, p0.y, halfW, p1.y - p0.y, col);
            }
        }

        if (v3 - v2 > 0.0f) {
            p0.x += halfW;
            p1.x -= halfW;
            halfW = 0.5f * ((gw * (v3 - v2)) / 100.0f);
            col = (AcGXColor){120, 0, 60, alpha};
            if (v3 == 100.0f) {
                gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
            } else {
                gxsubDrawQuad(p0.x, p0.y, halfW, p1.y - p0.y, col);
                gxsubDrawQuad(p1.x - halfW, p0.y, halfW, p1.y - p0.y, col);
            }
        }

        if (maxVal - v3 > 0.0f) {
            p0.x += halfW;
            p1.x -= halfW;
            col = (AcGXColor){180, 0, 0, alpha};
            gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
        }
    }
}


extern const char lbl_803267b8[];
extern u8 acDefs_80406ED8[];
extern void __assert2(const char *file, s32 line, const char *cond, const char *fmt, ...);
extern s32 pausewinEntry(f32 x, f32 y, f32 w, f32 h, s32 a, s32 b, s32 c, s32 d, s32 e, void (*cb)(void), s32 f, s32 g);
extern void pausewinAppear(s32 id);
extern u8 *pausewinGetEntry(s32 id);
extern const char *msgSearch(const char *key);
extern void FontGetMessageWidthLine(const char *msg, u16 *outLines);

AcEntry *acEntry(s32 type);
AcEntry *acEntry(s32 type) {
    AcWork *wp = wp_805ADF50;
    AcEntry *p = wp->entries;
    s32 i;
    for (i = 0; i < wp_805ADF50->count; i++, p++) {
        if (!(p->flags & 1U)) {
            break;
        }
    }
    if (i >= wp_805ADF50->count) {
        __assert2(lbl_803267b8 + 0x14, 0x1ce, lbl_803267b8 + 0x1c, lbl_803267b8 + 0x28);
    }
    p->type = type;
    p->flags = 1;
    *(s32 *)((u8 *)p + 8) = 0;
    *(s32 *)((u8 *)p + 0xc) = 0;
    *(s32 *)((u8 *)p + 0x10) = 0;
    p->pausewinId = -1;
    *(s64 *)((u8 *)p + 0x18) = *(s64 *)((u8 *)gp + 0xf8);
    {
        AcColor col = {0xff, 0xff, 0xff, 0};
        p->col = col;
    }
    p->unk24 = -1;
    *(s32 *)((u8 *)p + 0x28) = 0;
    if (*(const char **)(acDefs_80406ED8 + p->type * 0x14 + 0x10) != NULL) {
        u8 *pw;
        u16 lines;
        f32 h;
        p->pausewinId = pausewinEntry(-170.0f, 110.0f, 340.0f, 60.0f, 1, 0, 0, 0, 0, (void (*)(void))acMsgDisp, 0, 0);
        pausewinAppear(p->pausewinId);
        pw = pausewinGetEntry(p->pausewinId);
        *(const char **)(pw + 0x54) = msgSearch(*(const char **)(acDefs_80406ED8 + p->type * 0x14 + 0x10));
        FontGetMessageWidthLine(*(const char **)(pw + 0x54), &lines);
        h = (f32)((lines + 1) * 0x18 + 0x14);
        *(f32 *)(pw + 0x10) = h;
        *(f32 *)(pw + 8) = 140.0f + h;
    }
    {
        typedef struct {
            AcCallback init;
            void *cb1;
            void *cb2;
            void *cb3;
            const char *msg;
        } AcDef;
        AcDef *defs = (AcDef *)acDefs_80406ED8;
        AcCallback initCb = defs[type].init;
        *(AcCallback *)((u8 *)p + 0x2c) = initCb;
        *(void **)((u8 *)p + 0x30) = defs[type].cb1;
        *(void **)((u8 *)p + 0x34) = defs[type].cb2;
        *(void **)((u8 *)p + 0x38) = defs[type].cb3;
        if (initCb != NULL) {
            initCb(p);
        }
    }
    if (p->flags & 4U) {
        const char *msg = msgSearch(lbl_803267b8 + 0x41);
        *(const char **)(pausewinGetEntry(p->pausewinId) + 0x54) = msg;
    }
    return p;
}


extern s32 animGroupBaseAsync(const char *, s32, s32);
extern s32 animPoseEntry(const char *, s32);
extern void animPoseSetFlagF0On(s32, u32);
extern void animPoseSetAnim(s32, const char *, s32);
extern f32 animPoseGetLoopTimes(s32);
extern void animPoseRelease(s32);
extern void func_80243ad0(void);
extern s32 func_802412d0(void *);
extern void dispEntry(s32, s32, void *, void *, f32);

#define AC_OS_TICKS_TO_MSEC(ticks) ((ticks) / ((*(u32 *)0x800000f8U >> 2) / 1000U))

static inline s32 ac_check_pointer_in_center(void) {
    u8 *wpad = wpadGetWork();
    u16 fbH = *(u16 *)(gp + 0x1a);
    u8 *cam = camGetPtr(11);
    f32 halfW = (*(f32 *)(cam + 0x18c) * (f32)fbH) / 2.0f;
    f32 halfH = (f32)fbH / 2.0f;
    if (__fabsf(*(f32 *)(wpad + 0x8c) * halfW) < halfW / 2.0f &&
        __fabsf(*(f32 *)(wpad + 0x90) * halfH) < halfH / 2.0f &&
        *(s8 *)(wpad + 0xca) >= 2) {
        return 1;
    }
    return 0;
}

void acMain(void);
void acMain(void) {
    s32 i;
    u8 *p = (u8 *)wp_805ADF50->entries;
    for (i = 0; i < wp_805ADF50->count; i++, p += 0x40) {
        s32 active;
        if (!(*(u16 *)p & 1U)) {
            continue;
        }
        active = 0;
        if (*(u16 *)p & 4U) {
            switch (*(s32 *)(p + 0x28)) {
                case 0:
                    if (animGroupBaseAsync(lbl_803267b8, 0, 0) != 0) {
                        *(s32 *)(p + 0x24) = animPoseEntry(lbl_803267b8, 0);
                        animPoseSetFlagF0On(*(s32 *)(p + 0x24), 0x60000000U);
                        animPoseSetAnim(*(s32 *)(p + 0x24), lbl_803267b8 + 0xc, 1);
                        p[0x23] = 0xff;
                        (*(s32 *)(p + 0x28))++;
                    }
                    break;
                case 1:
                    if (!(animPoseGetLoopTimes(*(s32 *)(p + 0x24)) < 1.0f)) {
                        animPoseSetAnim(*(s32 *)(p + 0x24), lbl_803267b8 + 0x10, 1);
                        (*(s32 *)(p + 0x28))++;
                    }
                    break;
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                    if (ac_check_pointer_in_center() != 0) {
                        *(s32 *)(p + 0x28) = 10;
                    } else if (!(animPoseGetLoopTimes(*(s32 *)(p + 0x24)) < 1.0f)) {
                        if (*(s32 *)(p + 0x28) < 6) {
                            animPoseSetAnim(*(s32 *)(p + 0x24), lbl_803267b8 + 0x10, 1);
                            (*(s32 *)(p + 0x28))++;
                        } else {
                            *(s32 *)(p + 0x28) = 20;
                        }
                    }
                    break;
                case 10:
                case 20: {
                    s32 a = (s32)p[0x23] - 0x10;
                    if (a > 0) {
                        p[0x23] = (u8)a;
                    } else {
                        const char *msg;
                        animPoseRelease(*(s32 *)(p + 0x24));
                        *(s32 *)(p + 0x24) = -1;
                        p[0x23] = 0;
                        *(s64 *)(p + 0x18) = *(s64 *)(gp + 0xf8);
                        func_80243ad0();
                        if (*(s32 *)(p + 0x28) == 10) {
                            *(s32 *)(p + 0x28) = 21;
                        } else {
                            *(s32 *)(p + 0x28) = 22;
                        }
                        msg = msgSearch(*(const char **)(acDefs_80406ED8 + *(s32 *)(p + 4) * 0x14 + 0x10));
                        *(const char **)(pausewinGetEntry(*(s32 *)(p + 0x14)) + 0x54) = msg;
                    }
                    break;
                }
                case 21:
                    if ((f32)AC_OS_TICKS_TO_MSEC(*(s64 *)(gp + 0xf8) - *(s64 *)(p + 0x18)) > 500.0f) {
                        (*(s32 *)(p + 0x28))++;
                    }
                    break;
                case 22:
                    active = 1;
                    break;
            }
            if (active == 0) {
                dispEntry(11, 4, (void *)func_8003ec24, p, 0.0f);
            }
        } else {
            switch (*(s32 *)(p + 4)) {
                case 9:
                case 10:
                case 11:
                case 16:
                    active = 1;
                    break;
                case 12:
                case 13:
                case 14:
                case 15:
                    if ((f32)AC_OS_TICKS_TO_MSEC(*(s64 *)(gp + 0xf8) - *(s64 *)(p + 0x18)) > 1000.0f) {
                        active = 1;
                    }
                    if (active == 0 && func_802412d0(p) != 0) {
                        *(s64 *)(p + 0x18) -= (s64)(((*(u32 *)0x800000f8U >> 2) / 1000U) * 1000);
                    }
                    break;
                default:
                    if ((f32)AC_OS_TICKS_TO_MSEC(*(s64 *)(gp + 0xf8) - *(s64 *)(p + 0x18)) > 1000.0f) {
                        active = 1;
                    }
                    break;
            }
        }
        if (active != 0) {
            s32 a = (s32)p[0x23];
            a += 0x10;
            if (a > 0xff) {
                a = 0xff;
            }
            p[0x23] = (u8)a;
            if (!(*(u16 *)p & 2U)) {
                void (*mainCb)(void *) = *(void (**)(void *))(p + 0x30);
                if (mainCb != 0) {
                    mainCb(p);
                }
            }
            if (*(void **)(p + 0x38) != 0) {
                dispEntry(11, 4, *(void **)(p + 0x38), p, 601.0f);
            }
        }
        if (*(s32 *)(p + 0x24) != -1) {
            dispEntry(0, 4, (void *)func_8003ebb8, p, 0.0f);
            dispEntry(11, 4, (void *)func_8003ebb8, p, 0.0f);
        }
    }
}


extern f32 intplGetValue(s32 mode, u32 cur, u32 max, f32 start, f32 end);

void func_8003f934(u32 flags, s32 mode, u8 alpha, f32 x, f32 y, f32 val, f32 t1, f32 t2, f32 t3, f32 scale);
void func_8003f934(u32 flags, s32 mode, u8 alpha, f32 x, f32 y, f32 val, f32 t1, f32 t2, f32 t3, f32 scale) {
    f32 mtx[3][4];
    f32 smtx[3][4];
    AcVec3 p0;
    AcVec3 p1;
    AcGXColor col;
    f32 innerW;
    f32 innerH;
    f32 barW;
    f32 maxPct = 100.0f;
    f32 leftX;
    f32 topY;

    barW = 200.0f * scale;

    PSMTXTrans(mtx, x, y, 0.0f);
    PSMTXScale(smtx, (barW - 32.0f) / 8.0f, 1.0f, 1.0f);
    PSMTXConcat(mtx, smtx, mtx);
    iconDispGxCol(mtx, 0x10, 0x11, (AcGXColor){ 255, 255, 255, alpha });

    PSMTXTrans(mtx, (x - (barW - 32.0f) / 2.0f) - 8.0f, y, 0.0f);
    iconDispGxCol(mtx, 0x10, 0x12, (AcGXColor){ 255, 255, 255, alpha });

    PSMTXTrans(mtx, 8.0f + ((barW - 32.0f) / 2.0f + x), y, 0.0f);
    iconDispGxCol(mtx, 0x10, 0x13, (AcGXColor){ 255, 255, 255, alpha });

    innerW = 200.0f * scale - 22.0f;
    innerH = 17.0f;
    leftX = 11.0f + (x - (200.0f * scale) / 2.0f);
    topY = (20.0f + y) - 9.0f;

    gxsubInit();

    if (mode > 1) {
        p0 = (AcVec3){ leftX, topY, 0.0f };
        p1 = (AcVec3){ leftX + (innerW * t1) / 100.0f, topY - innerH, 0.0f };
        col = (AcGXColor){ 0x21, 0x21, 0x75, alpha };
        gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);

        if (t2 - t1 > 0.0f) {
            p0.x = p1.x;
            p1 = (AcVec3){ leftX + (innerW * t2) / 100.0f, topY - innerH, 0.0f };
            col = (AcGXColor){ 0x1d, 0x23, 0xa3, alpha };
            gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
        }
        if (t3 - t2 > 0.0f) {
            p0.x = p1.x;
            p1 = (AcVec3){ leftX + (innerW * t3) / 100.0f, topY - innerH, 0.0f };
            col = (AcGXColor){ 0x46, 0x0c, 0xb4, alpha };
            gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
        }
        if (maxPct - t3 > 0.0f) {
            p0.x = p1.x;
            p1 = (AcVec3){ leftX + (innerW * maxPct) / 100.0f, topY - innerH, 0.0f };
            col = (AcGXColor){ 0x73, 0x0d, 0x13, alpha };
            gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
        }

        if (t1 > 0.0f && t1 != 100.0f) {
            f32 cx = leftX + (innerW * t1) / 100.0f;
            p0 = (AcVec3){ cx - 1.0f, topY, 0.0f };
            p1 = (AcVec3){ cx + 1.0f, topY - innerH, 0.0f };
            col = (AcGXColor){ 0x54, 0x28, 0xd1, alpha };
            gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
        }
        if (t2 - t1 > 0.0f && t2 != 100.0f) {
            f32 cx = leftX + (innerW * t2) / 100.0f;
            p0 = (AcVec3){ cx - 1.0f, topY, 0.0f };
            p1 = (AcVec3){ cx + 1.0f, topY - innerH, 0.0f };
            col = (AcGXColor){ 0x7d, 0x2c, 0xb5, alpha };
            gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
        }
        if (t3 - t2 > 0.0f && t3 != 100.0f) {
            f32 cx = leftX + (innerW * t3) / 100.0f;
            p0 = (AcVec3){ cx - 1.0f, topY, 0.0f };
            p1 = (AcVec3){ cx + 1.0f, topY - innerH, 0.0f };
            col = (AcGXColor){ 0xa1, 0x1b, 0x55, alpha };
            gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
        }
    }

    if (val <= 0.0f) {
        return;
    }

    col = (AcGXColor){ 0x00, 0xe4, 0x86, alpha };
    if (flags & 7) {
        if (flags & 2) {
            col = (AcGXColor){ 0xff, 0x00, 0x00, alpha };
        } else if (flags & 4) {
            col = (AcGXColor){ 0xff, 0xff, 0xff, alpha };
        } else {
            f32 phase = intplGetValue(0xb, *(u32 *)(gp + 0x14) % 10, 10, 0.0f, 3.0f);
            AcGXColor cWhite = { 0xff, 0xff, 0xff, alpha };
            AcGXColor cBlack = { 0x00, 0x00, 0x00, alpha };
            s32 r, g, b;
            if (phase < 1.0f) {
                r = (s32)(col.r * (1.0f - phase) + cWhite.r * phase);
                g = (s32)(col.g * (1.0f - phase) + cWhite.g * phase);
                b = (s32)(col.b * (1.0f - phase) + cWhite.b * phase);
            } else if (phase < 2.0f) {
                phase -= 1.0f;
                r = (s32)(cWhite.r * (1.0f - phase) + cBlack.r * phase);
                g = (s32)(cWhite.g * (1.0f - phase) + cBlack.g * phase);
                b = (s32)(cWhite.b * (1.0f - phase) + cBlack.b * phase);
            } else {
                phase -= 2.0f;
                r = (s32)(cBlack.r * (1.0f - phase) + col.r * phase);
                g = (s32)(cBlack.g * (1.0f - phase) + col.g * phase);
                b = (s32)(cBlack.b * (1.0f - phase) + col.b * phase);
            }
            col = (AcGXColor){ (u8)r, (u8)g, (u8)b, col.a };
        }
        p0 = (AcVec3){ leftX, topY, 0.0f };
        p1 = (AcVec3){ innerW * val + leftX, topY - innerH, 0.0f };
        gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
    } else {
        f32 end;

        end = 100.0f * val;
        if (end > t1) {
            end = t1;
        }
        if (end > 0.0f) {
            p0 = (AcVec3){ leftX, topY, 0.0f };
            p1 = (AcVec3){ leftX + (innerW * end) / 100.0f, topY - innerH, 0.0f };
            col = (AcGXColor){ 0x00, 0xe4, 0x86, alpha };
            gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
        }

        end = 100.0f * val;
        if (end > t2) {
            end = t2;
        }
        if (end - t1 > 0.0f) {
            p0 = (AcVec3){ leftX + (innerW * t1) / 100.0f, topY, 0.0f };
            p1 = (AcVec3){ leftX + (innerW * end) / 100.0f, topY - innerH, 0.0f };
            col = (AcGXColor){ 0x2e, 0xb4, 0xf2, alpha };
            gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
        }

        end = 100.0f * val;
        if (end > t3) {
            end = t3;
        }
        if (end - t2 > 0.0f) {
            p0 = (AcVec3){ leftX + (innerW * t2) / 100.0f, topY, 0.0f };
            p1 = (AcVec3){ leftX + (innerW * end) / 100.0f, topY - innerH, 0.0f };
            col = (AcGXColor){ 0x75, 0x70, 0xff, alpha };
            gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
        }

        end = 100.0f * val;
        if (end > maxPct) {
            end = maxPct;
        }
        if (end - t3 > 0.0f) {
            p0 = (AcVec3){ leftX + (innerW * t3) / 100.0f, topY, 0.0f };
            p1 = (AcVec3){ leftX + (innerW * end) / 100.0f, topY - innerH, 0.0f };
            col = (AcGXColor){ 0xf3, 0x04, 0xbc, alpha };
            gxsubDrawQuad(p0.x, p0.y, p1.x - p0.x, p1.y - p0.y, col);
        }
    }
}

extern void **lp_805AE7A0;
extern void GXGetProjectionv(f32 *p);
extern void GXSetProjectionv(const f32 *p);
extern void GXSetProjection(const f32 mtx[4][4], s32 type);
extern u8 *camGetCurPtr(void);
extern void PSMTXCopy(const f32 src[3][4], f32 dst[3][4]);
extern void GXSetAlphaUpdate(u8 enable);
extern void GXSetDstAlpha(u8 enable, u8 alpha);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetMaterialEvtColor(s32 id, AcColor col);
extern void animPoseMain(s32 id);
extern void animPoseDrawMtx(s32 id, f32 mtx[3][4], s32 mode, f32 a, f32 b);
extern u32 GXGetTexBufferSize(u16 w, u16 h, u32 fmt, u8 mipmap, u8 maxLod);
extern void **smartAlloc(u32 size, s32 type);
extern void GXSetTexCopySrc(u16 left, u16 top, u16 w, u16 h);
extern void GXSetTexCopyDst(u16 w, u16 h, u32 fmt, u8 mipmap);
extern void GXCopyTex(void *dest, u8 clear);
extern void GXPixModeSync(void);
typedef struct AcGXTexObj { u32 dummy[8]; } AcGXTexObj;
extern void GXInitTexObj(AcGXTexObj *obj, void *img, u16 w, u16 h, u32 fmt, u32 wrapS, u32 wrapT, u8 mipmap);
extern void GXLoadTexObj(AcGXTexObj *obj, s32 mapId);
extern void GXSetCullMode(s32 mode);
extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, AcColor color);
extern void GXSetNumChans(u8 nChans);
extern void GXSetChanCtrl(s32 chan, u8 enable, s32 ambSrc, s32 matSrc, u32 lightMask, s32 diffFn, s32 attnFn);
extern void GXSetChanMatColor(s32 chan, AcColor color);
extern void GXSetNumTevStages(u8 nStages);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevOp(s32 stage, s32 mode);
extern void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXSetBlendMode(s32 type, s32 srcFactor, s32 dstFactor, s32 op);
extern void GXSetZCompLoc(u8 beforeTex);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetZMode(u8 compareEnable, s32 func, u8 updateEnable);
extern void GXSetNumTexGens(u8 nTexGens);
extern void GXSetTexCoordGen2(s32 dstCoord, s32 func, s32 srcParam, u32 mtx, u8 normalize, u32 postMtx);
extern void GXLoadPosMtxImm(const f32 mtx[3][4], u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXLoadTexMtxImm(const f32 mtx[3][4], u32 id, s32 type);
extern void GXBegin(u8 type, u8 vtxfmt, u16 nverts);

void func_80040eb4(s32 poseId, f32 mtx[3][4], AcColor col) {
    u8 *cam = camGetPtr(11);
    f32 texMtx[3][4];
    f32 saveMtx[3][4];
    f32 saveProj[7];
    AcGXTexObj texObj;

    if (poseId == -1) {
        return;
    }

    GXGetProjectionv(saveProj);
    GXSetProjection((const f32 (*)[4])(cam + 0x94), *(s32 *)(cam + 0x158));
    PSMTXCopy((const f32 (*)[4])(camGetCurPtr() + 0x54), saveMtx);
    PSMTXCopy((const f32 (*)[4])(cam + 0x54), (f32 (*)[4])(camGetCurPtr() + 0x54));
    GXSetAlphaUpdate(1);
    GXSetDstAlpha(1, 0xff);
    animPoseSetFlagF0On(poseId, 0x2000);
    animPoseSetMaterialEvtColor(poseId, col);
    animPoseMain(poseId);
    animPoseDrawMtx(poseId, mtx, 1, 0.0f, 20.0f);
    animPoseDrawMtx(poseId, mtx, 2, 0.0f, 20.0f);
    animPoseDrawMtx(poseId, mtx, 3, 0.0f, 20.0f);
    GXSetDstAlpha(0, 0);
    PSMTXCopy(saveMtx, (f32 (*)[4])(camGetCurPtr() + 0x54));

    if (*(s32 *)(camGetCurPtr() + 4) != 11) {
        u32 bufSize = GXGetTexBufferSize(0x260, 0x1e0, 1, 0, 0);
        lp_805AE7A0 = smartAlloc(bufSize, 3);
        GXSetTexCopySrc(0, 0, 0x260, 0x1e0);
        GXSetTexCopyDst(0x260, 0x1e0, 0x27, 0);
        GXCopyTex(*lp_805AE7A0, 1);
        GXPixModeSync();
    } else {
        f32 h, w;
        s32 i;
        if (lp_805AE7A0 == NULL) {
            __assert2(lbl_803267b8 + 0x14, 0x486, lbl_803267b8 + 0x50, lbl_803267b8 + 0x53);
        }
        GXInitTexObj(&texObj, *lp_805AE7A0, 0x260, 0x1e0, 1, 0, 0, 0);
        GXLoadTexObj(&texObj, 0);
        GXSetCullMode(0);
        GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, (AcColor){0xff, 0xff, 0xff, 0xff});
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        GXSetChanMatColor(4, col);
        GXSetNumTevStages(2);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        GXSetTevSwapMode(0, 0, 0);
        GXSetTevOrder(1, 1, 0, 0xff);
        GXSetTevColorOp(1, 0, 0, 0, 1, 0);
        GXSetTevColorIn(1, 0xf, 0xf, 0xf, 0xf);
        GXSetTevAlphaOp(1, 1, 0, 0, 1, 0);
        GXSetTevAlphaIn(1, 4, 7, 7, 0);
        GXSetTevSwapMode(1, 0, 0);
        GXSetCullMode(0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xd, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZMode(0, 7, 0);
        GXSetNumTexGens(2);
        GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
        GXSetTexCoordGen2(1, 1, 4, 0x1e, 0, 0x7d);
        f32 px = 4.0f;
        h = (f32)*(u16 *)(gp + 0x1a);
        w = h * *(f32 *)(cam + 0x18c);
        GXLoadPosMtxImm((const f32 (*)[4])(cam + 0x54), 0);
        GXSetCurrentMtx(0);
        for (i = 0; i < 4; i++) {
            switch (i) {
                case 0:
                    PSMTXTrans(texMtx, (1.0f / w) * px, 0.0f, 0.0f);
                    GXLoadTexMtxImm(texMtx, 0x1e, 1);
                    break;
                case 1:
                    PSMTXTrans(texMtx, 0.0f, (1.0f / h) * px, 0.0f);
                    GXLoadTexMtxImm(texMtx, 0x1e, 1);
                    break;
                case 2:
                    PSMTXTrans(texMtx, (-1.0f / w) * px, 0.0f, 0.0f);
                    GXLoadTexMtxImm(texMtx, 0x1e, 1);
                    break;
                case 3:
                    PSMTXTrans(texMtx, 0.0f, (-1.0f / h) * px, 0.0f);
                    GXLoadTexMtxImm(texMtx, 0x1e, 1);
                    break;
            }
            GXBegin(0x80, 0, 4);
            *(volatile f32 *)0xCC008000 = -w / 2.0f;
            *(volatile f32 *)0xCC008000 = -h / 2.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 1.0f;

            *(volatile f32 *)0xCC008000 = w / 2.0f;
            *(volatile f32 *)0xCC008000 = -h / 2.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 1.0f;
            *(volatile f32 *)0xCC008000 = 1.0f;

            *(volatile f32 *)0xCC008000 = w / 2.0f;
            *(volatile f32 *)0xCC008000 = h / 2.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 1.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;

            *(volatile f32 *)0xCC008000 = -w / 2.0f;
            *(volatile f32 *)0xCC008000 = h / 2.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
            *(volatile f32 *)0xCC008000 = 0.0f;
        }
        lp_805AE7A0 = NULL;
    }

    GXSetProjectionv(saveProj);
}

#ifdef __cplusplus
}
#endif
