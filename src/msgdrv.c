#include <common.h>
extern "C" { extern const char lbl_803241f0[]; extern void __assert2(const char *, s32, const char *, const char *, ...); }


#ifdef __cplusplus
extern "C" {
#endif
extern u16 lbl_805ae784;
extern u8 lbl_805af714, lbl_805af715, lbl_805af716, lbl_805af717;
extern u8 lbl_805af718, lbl_805af719, lbl_805af71a, lbl_805af71b;
extern void PSMTXTrans(void *mtx, f32 x, f32 y, f32 z);
extern void PSMTXScale(void *mtx, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const void *a, const void *b, void *ab);
extern void iconDispGxCol(void *mtx, s32 flags, s32 iconId, void *col);
extern void animPoseMain(s32 id);
extern void animPoseDraw(s32 id, s32 xlu, f32 x, f32 y, f32 z, f32 rotY, f32 scale);
void msgDispKeyWait(u8 *win);
typedef struct { f32 x, y, z; } MsgVec3;


typedef struct {
    const char *name;
    s32 id;
} MsgIconEntry;

extern u8 *lbl_805adf18;
extern u8 *lbl_805ae788;
extern u8 *gp;
extern MsgIconEntry lbl_80405bd8[];

extern s32 strcmp(const char *a, const char *b);
extern u32 strlen(const char *s);
extern char *strcpy(char *dst, const char *src);
extern void *memset(void *dst, s32 val, u32 size);
extern void *__memAlloc(s32 heap, u32 size);
extern void __memFree(s32 heap, void *ptr);
extern void DVDMgrClose(void *entry);
extern void smartFree(void *ptr);
extern void **smartAlloc(u32 size, s32 type);
extern u8 *windowGetPointer(s32 id);
extern void msgAnalize(void *work, const char *msg);
extern u8 *animGetPtr(void);
extern void GXSetZMode(s32 enable, s32 func, s32 update);
extern void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
extern void GXSetZCompLoc(s32 before);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void msgSetStayPose(void *work);

void msgUnload(s32 idx);
void dvdCb(s32 result, u8 *entry);
void msgWindow_Delete(u8 *win);
s32 msg_compare(const u32 *a, const u32 *b);
s32 _ismbblead(s32 c);
void msgWindow_Add(const char *msg, s32 winId);
void msgWindow_Repeat(s32 winId);
void msgDispKeyWait_render(s32 param);
s32 msgIconStr2ID(const char *str);
void msgWindow_ForceCloseAll(void);
const char *msgGetCommand(const char *src, char *cmd, char *arg);
void msgWindow_ForceClose(const char *name);
const char *msgSearchNoFallback(const char *key);
void **msgSpeakerInit(const char *msg, s32 a, u8 *b);

void msgUnload(s32 idx) {
    u8 *p = lbl_805adf18 + (idx << 4);
    *(u32 *)(p + 0) = 0;
    *(u32 *)(p + 4) = 0;
    *(u32 *)(p + 8) = 0;
    *(u32 *)(p + 0xc) = 0;
}

void dvdCb(s32 result, u8 *entry) {
    (void)result;
    DVDMgrClose(*(void **)(entry + 0x2c));
    lbl_805adf18[0x94] = 1;
}

void msgWindow_Delete(u8 *win) {
    if (*(void **)(win + 0x28) != NULL) {
        smartFree(*(void **)(win + 0x28));
        *(void **)(win + 0x28) = NULL;
    }
}

s32 msg_compare(const u32 *a, const u32 *b) {
    s32 r = strcmp((const char *)(lbl_805ae788 + *a), (const char *)(lbl_805ae788 + *b));
    if (r > 0) {
        return 1;
    }
    return (r < 0) ? -1 : 0;
}

s32 _ismbblead(s32 c) {
    u8 ch;
    if (*(s32 *)(gp + 8) != 0) {
        return 0;
    }
    ch = (u8)c;
    if ((ch >= 0x81 && ch <= 0x9f) || (ch >= 0xe0 && ch <= 0xfc)) {
        return 1;
    }
    return 0;
}

void msgWindow_Add(const char *msg, s32 winId) {
    u8 *win = windowGetPointer(winId);
    u8 **smart = *(u8 ***)(win + 0x28);
    *(s64 *)(*smart + 0x30) = *(s64 *)(gp + 0xf8);
    msgAnalize(smart, msg);
    *(u16 *)(win + 0) = 1;
    *(u16 *)(win + 2) |= 2;
}

void msgWindow_Repeat(s32 winId) {
    u8 *win = windowGetPointer(winId);
    u8 *work;
    *(u16 *)(win + 0) = 1;
    *(u16 *)(win + 2) |= 2;
    work = **(u8 ***)(win + 0x28);
    *(s64 *)(work + 0x30) = *(s64 *)(gp + 0xf8);
    *(s64 *)(work + 0x18) = *(s64 *)(gp + 0xf8);
    *(u32 *)(work + 0x20) = 0;
    *(u32 *)(work + 0x24) = 0;
    *(u32 *)(work + 0x28) = 0;
    *(u32 *)(work + 0x10) = 0;
}

void msgDispKeyWait_render(s32 param) {
    u8 *anim = animGetPtr();
    GXSetZMode(1, 7, 0);
    GXSetBlendMode(0, 4, 5, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(6, 0x80, 1, 0, 0);
    *(s32 *)(anim + 0xe0) = param;
}

s32 msgIconStr2ID(const char *str) {
    u32 i;
    for (i = 0; i < 0x18U; i++) {
        if (strcmp(lbl_80405bd8[i].name, str) == 0) {
            return lbl_80405bd8[i].id;
        }
    }
    return -1;
}

void msgWindow_ForceCloseAll(void) {
    s32 i;
    for (i = 0; i < 7; i++) {
        u8 *win = windowGetPointer(i);
        if (*(u16 *)(win + 2) != 0 && *(u16 *)(win + 0) != 0) {
            u8 **smart = *(u8 ***)(win + 0x28);
            if (smart != NULL && *(u32 *)(*smart) != 0) {
                *(u16 *)(win + 0) = 7;
                msgSetStayPose(*(void **)(win + 0x28));
            }
        }
    }
}

const char *msgGetCommand(const char *src, char *cmd, char *arg) {
    s32 i;
    s32 state = 0;
    for (i = 0; i < 0x80; i++, src++) {
        switch (*src) {
            case '>':
                if (state == 0) {
                    *cmd = 0;
                } else {
                    *arg = 0;
                }
                return src + 1;
            case ' ':
                if (state == 0) {
                    *cmd = 0;
                    state = 1;
                } else {
                    *arg++ = *src;
                }
                break;
            default:
                if (state == 0) {
                    *cmd++ = *src;
                } else {
                    *arg++ = *src;
                }
                break;
        }
    }
    return NULL;
}

void msgWindow_ForceClose(const char *name) {
    s32 i;
    for (i = 0; i < 7; i++) {
        u8 *win = windowGetPointer(i);
        if (*(u16 *)(win + 2) != 0 && *(u16 *)(win + 0) != 0) {
            u8 **smart = *(u8 ***)(win + 0x28);
            if (smart != NULL) {
                const char *s = *(const char **)(*smart);
                if (s != NULL && strcmp(s, name) == 0) {
                    *(u16 *)(win + 0) = 7;
                    msgSetStayPose(*(void **)(win + 0x28));
                }
            }
        }
    }
}

const char *msgSearchNoFallback(const char *key) {
    s32 i;
    u8 *slot = lbl_805adf18;
    for (i = 0; i < 9; i++, slot += 0x10) {
        u8 **smart = *(u8 ***)(slot + 0xc);
        if (smart != NULL) {
            u8 *tbl = *smart;
            s32 lo = 0;
            s32 hi = *(s32 *)(slot + 8);
            while (hi >= lo) {
                s32 mid = (lo + hi) / 2;
                if (mid >= *(s32 *)(slot + 8)) {
                    break;
                }
                {
                    s32 idx = mid * 8;
                    s32 cmp = strcmp(key, (const char *)(*(u8 **)(slot + 4) + *(u32 *)(tbl + idx)));
                    if (cmp == 0) {
                        return (const char *)(*(u8 **)(slot + 4) + *(u32 *)(tbl + idx + 4));
                    }
                    if (cmp < 0) {
                        hi = mid - 1;
                    }
                    if (cmp >= 0) {
                        lo = mid + 1;
                    }
                }
            }
        }
    }
    return NULL;
}

void **msgSpeakerInit(const char *msg, s32 a, u8 *b) {
    void **smart;
    u8 *work;
    char *buf = (char *)__memAlloc(0, strlen(msg));
    strcpy(buf, msg);
    smart = smartAlloc(0xf258U, 1);
    work = (u8 *)*smart;
    memset(work, 0, 0xf258U);
    *(u8 **)(work + 0xf24c) = b;
    *(s32 *)(work + 4) = 3;
    *(s32 *)(work + 0xf1fc) = a;
    *(s64 *)(work + 0x30) = *(s64 *)(gp + 0xf8);
    *(s64 *)(work + 0x18) = *(s64 *)(gp + 0xf8);
    *(u32 *)(work + 0xf228) = 0;
    work[0xf22c] = 0x7f;
    *(u32 *)(work + 0xf230) = 0;
    *(u16 *)(work + 0xf234) = 0;
    *(u16 *)(work + 0xf236) = 0;
    *(u16 *)(work + 0xf238) = 0;
    *(u16 *)(work + 0xf23a) = 0;
    *(s32 *)(work + 0xf23c) = 0x19;
    *(u32 *)(work + 0xf040) = 0;
    msgAnalize(smart, buf);
    if (*(s32 *)(b + 8) == 1) {
        *(u32 *)(work + 4) |= 0x400U;
    }
    if (*(s32 *)(b + 8) == 0xd) {
        *(u32 *)(work + 4) |= 0x400U;
    }
    __memFree(0, buf);
    return smart;
}


void msgDispKeyWait(u8 *win) {
    if (lbl_805ae784 == 0) {
        lbl_805ae784 = 1;
    }
    if (*(s32 *)(lbl_805adf18 + 0x90) == -1) return;
    if (*(s32 *)(win + 8) == 0xd) {
        if ((*(u32 *)(gp + 0x14) % 30U) < 15U) {
            f32 m1[3][4], m2[3][4];
            u8 col[4];
            PSMTXTrans(m1, (*(f32 *)(win + 0xc) + *(f32 *)(win + 0x14)) - 52.0f,
                       31.0f + (*(f32 *)(win + 0x10) - *(f32 *)(win + 0x18)), 0.0f);
            PSMTXScale(m2, 1.0f, 1.0f, 1.0f);
            PSMTXConcat(m1, m2, m1);
            col[0] = lbl_805af714; col[1] = lbl_805af715; col[2] = lbl_805af716; col[3] = lbl_805af717;
            iconDispGxCol(m1, 0x10, 0x160, col);
        }
    } else if (*(s32 *)(win + 8) == 0xe) {
        if ((*(u32 *)(gp + 0x14) % 30U) < 15U) {
            f32 m1[3][4], m2[3][4];
            u8 col[4];
            PSMTXTrans(m1, (*(f32 *)(win + 0xc) + *(f32 *)(win + 0x14)) - 52.0f,
                       40.0f + (*(f32 *)(win + 0x10) - *(f32 *)(win + 0x18)), 0.0f);
            PSMTXScale(m2, 1.0f, 1.0f, 1.0f);
            PSMTXConcat(m1, m2, m1);
            col[0] = lbl_805af718; col[1] = lbl_805af719; col[2] = lbl_805af71a; col[3] = lbl_805af71b;
            iconDispGxCol(m1, 0x10, 0x162, col);
        }
    } else {
        animPoseMain(*(s32 *)(lbl_805adf18 + 0x90));
        animPoseDraw(*(s32 *)(lbl_805adf18 + 0x90), 2,
                     (*(f32 *)(win + 0xc) + *(f32 *)(win + 0x14)) - 52.0f,
                     31.0f + (*(f32 *)(win + 0x10) - *(f32 *)(win + 0x18)),
                     0.0f, 180.0f, 5.0f);
    }
}


typedef struct MsgGXColor {
    u8 r, g, b, a;
} MsgGXColor;
extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, MsgGXColor color);
extern void windowDispGX_ItemBox(s32 type, MsgGXColor color, f32 x, f32 y, f32 w, f32 h, f32 r);
extern void func_80039b80(u8 alpha, f32 x, f32 y, f32 w, f32 h);
s32 msgDisp(u8 *arg0, u8 alpha, f32 baseX, f32 baseY);
extern void iconDispGxAlpha(const f32 *pos, s32 flags, s32 iconId, u8 alpha, f32 scale);

void selectWindow_Disp(s32 camId, u8 *win);
void selectWindow_Disp(s32 camId, u8 *win) {
    u8 *w = *(u8 **)(*(u8 **)(win + 0x28));
    f32 pos[3];
    MsgGXColor fogCol = {0, 0, 0, 0};
    (void)camId;

    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogCol);
    switch (*(s32 *)(win + 8)) {
        case 5:
            windowDispGX_ItemBox(0x33, (MsgGXColor){0xff, 0xff, 0xff, (u8)*(s16 *)(win + 6)}, *(f32 *)(win + 0xc), *(f32 *)(win + 0x10), *(f32 *)(win + 0x14), *(f32 *)(win + 0x18), 30.0f);
            break;
        case 0xf:
            func_80039b80((u8)*(s16 *)(win + 6), *(f32 *)(win + 0xc), *(f32 *)(win + 0x10), *(f32 *)(win + 0x14), *(f32 *)(win + 0x18));
            break;
    }
    msgDisp(*(u8 **)(win + 0x28), (u8)*(s16 *)(win + 6), 40.0f + *(f32 *)(win + 0xc), *(f32 *)(win + 0x10) - 25.0f);
    if (*(s32 *)(win + 8) == 5) {
        pos[0] = 2.0f + *(f32 *)(win + 0xc);
        *(f32 *)(w + 0xf248) += 0.3f * ((*(f32 *)(win + 0x10) - (f32)(*(s8 *)(w + 0xf243) * 31 + 0x3a)) - *(f32 *)(w + 0xf248));
        pos[1] = *(f32 *)(w + 0xf248);
        pos[2] = 0.0f;
        iconDispGxAlpha(pos, 0x14, 0xb3, (u8)*(s16 *)(win + 6), 1.0f);
    } else {
        pos[0] = 20.0f + *(f32 *)(win + 0xc);
        *(f32 *)(w + 0xf248) += 0.3f * ((*(f32 *)(win + 0x10) - (f32)(*(s8 *)(w + 0xf243) * 31 + 0x3a)) - *(f32 *)(w + 0xf248));
        pos[1] = *(f32 *)(w + 0xf248);
        pos[2] = 0.0f;
        iconDispGxAlpha(pos, 0x14, 0x161, (u8)*(s16 *)(win + 6), 1.0f);
    }
}


extern const char *getSpmarioDVDRoot(void);
extern const char *lbl_80405e50[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void *DVDMgrOpen(const char *path, s32 a, s32 b);
extern s32 DVDMgrGetLength(void *dvd);
extern void DVDMgrReadAsync(void *dvd, void *buf, s32 len, s32 off, void (*cb)(s32, void *));

void msgInit(void);
void msgInit(void) {
    char path[0x80];
    u8 *w;
    void *dvd;
    s32 len;

    *(s32 *)(lbl_805adf18 + 0x90) = -1;
    *(u32 *)(lbl_805adf18 + 0x04) = 0;
    *(u32 *)(lbl_805adf18 + 0x0c) = 0;
    *(u32 *)(lbl_805adf18 + 0x14) = 0;
    *(u32 *)(lbl_805adf18 + 0x1c) = 0;
    *(u32 *)(lbl_805adf18 + 0x24) = 0;
    *(u32 *)(lbl_805adf18 + 0x2c) = 0;
    *(u32 *)(lbl_805adf18 + 0x34) = 0;
    *(u32 *)(lbl_805adf18 + 0x3c) = 0;
    *(u32 *)(lbl_805adf18 + 0x44) = 0;
    *(u32 *)(lbl_805adf18 + 0x4c) = 0;
    *(u32 *)(lbl_805adf18 + 0x54) = 0;
    *(u32 *)(lbl_805adf18 + 0x5c) = 0;
    *(u32 *)(lbl_805adf18 + 0x64) = 0;
    *(u32 *)(lbl_805adf18 + 0x6c) = 0;
    *(u32 *)(lbl_805adf18 + 0x74) = 0;
    *(u32 *)(lbl_805adf18 + 0x7c) = 0;
    *(u32 *)(lbl_805adf18 + 0x84) = 0;
    *(u32 *)(lbl_805adf18 + 0x8c) = 0;

    {
        const char *g = "global";
        w = lbl_805adf18;
        sprintf(path, "%s/%s/%s.txt", getSpmarioDVDRoot(), lbl_80405e50[*(s32 *)(gp + 8)], g);
    }
    dvd = DVDMgrOpen(path, 2, 0);
    len = DVDMgrGetLength(dvd);
    *(u8 *)(lbl_805adf18 + 0x94) = 0;
    *(u8 *)(lbl_805adf18 + 0x95) = 0;
    *(s32 *)(w + 0) = len;
    *(void **)(w + 4) = __memAlloc(0, (u32)((len + 0x1f) & ~0x1f));
    DVDMgrReadAsync(dvd, *(void **)(w + 4), (*(s32 *)(w + 0) + 0x1f) & ~0x1f, 0, (void (*)(s32, void *))dvdCb);
}


extern s32 windowEntry(s32 pri);
extern u8 *windowGetPointer(s32 id);
extern void msgWindow_Main(u8 *win);
extern void msgWindow_Delete(u8 *win);
extern void msgWindow_Clear_Main(u8 *win);
extern void selectWindow_Main(u8 *win);

extern void sptextureGet(s32 id, void *texObj);
extern u16 GXGetTexObjWidth(void *texObj);
extern u16 GXGetTexObjHeight(void *texObj);
extern u8 *gp;
s32 msgWindow_Entry(const char *msg, s32 a1, s32 pri);

s32 msgWindow_Entry(const char *msg, s32 a1, s32 pri) {
    u8 *win;
    s32 id;
    id = windowEntry(pri);
    win = windowGetPointer(id);
    u8 **spk;
    u8 *buf;

    *(void (**)(u8 *))(win + 0x3c) = msgWindow_Main;
    *(void (**)(u8 *))(win + 0x40) = msgWindow_Delete;
    *(s16 *)(win + 0) = 5;
    *(s32 *)(win + 8) = -1;
    *(u16 *)(win + 2) |= 2;

    spk = (u8 **)msgSpeakerInit(msg, a1, win);
    *(u8 ***)(win + 0x28) = spk;
    buf = *spk;
    *(s32 *)(buf + 0xf250) = 0;
    *(s32 *)(buf + 0xf254) = 0;

    switch (*(s32 *)(win + 8)) {
        case 10:
            *(void (**)(u8 *))(win + 0x3c) = msgWindow_Clear_Main;
            /* fallthrough */
        case 0:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
        case 14:
            if (!(*(u16 *)(win + 2) & 4)) {
                *(f32 *)(win + 0xc) = -280.0f;
                *(f32 *)(win + 0x10) = 225.0f;
                *(f32 *)(win + 0x14) = 560.0f;
                *(f32 *)(win + 0x18) = 176.0f;
            }
            break;
        case 5:
        case 15:
            *(void (**)(u8 *))(win + 0x3c) = selectWindow_Main;
            *(f32 *)(win + 0xc) = (f32)(-(*(s16 *)(*(u8 **)*(u8 ***)(win + 0x28) + 0xf244)) / 2);
            *(f32 *)(win + 0x10) = (f32)(*(s16 *)(*(u8 **)*(u8 ***)(win + 0x28) + 0xf246));
            *(f32 *)(win + 0x14) = (f32)(*(s16 *)(*(u8 **)*(u8 ***)(win + 0x28) + 0xf244));
            *(f32 *)(win + 0x18) = (f32)(s16)((*(s8 *)(*(u8 **)*(u8 ***)(win + 0x28) + 0xf240) << 5) + 0x34);
            *(u8 *)(*(u8 **)*(u8 ***)(win + 0x28) + 0xf243) = *(u8 *)(*(u8 **)*(u8 ***)(win + 0x28) + 0xf241);
            *(f32 *)(buf + 0xf248) = *(f32 *)(win + 0x10) - (f32)((*(s8 *)(buf + 0xf243) * 0x1f) + 0x3a);
            break;
        case 1: {
            u8 texObj[0x20];
            sptextureGet(5, texObj);
            *(s16 *)(win + 4) = 10;
            if (*(s32 *)(gp + 8) == 0) {
                *(f32 *)(win + 0x14) = 0.7f * (f32)GXGetTexObjWidth(texObj);
                *(f32 *)(win + 0x18) = 0.7f * (f32)GXGetTexObjHeight(texObj);
            } else {
                *(f32 *)(win + 0x14) = 0.9f * (f32)GXGetTexObjWidth(texObj);
                *(f32 *)(win + 0x18) = 0.9f * (f32)GXGetTexObjHeight(texObj);
            }
            break;
        }
    }
    return id;
}


extern const char *getSpmarioDVDRoot(void);
extern const char *lbl_80405e50[];
extern int sprintf(char *buf, const char *fmt, ...);
extern s32 fileAsyncf(s32 type, void *cb, const char *fmt, ...);
extern void *fileAllocf(s32 type, const char *fmt, ...);
extern void *memcpy(void *dst, const void *src, u32 n);
extern void fileFree(void *fp);
extern void qsort(void *base, u32 num, u32 size, s32 (*cmp)(const void *, const void *));
extern void __assert2(const char *file, s32 line, const char *expr, const char *fmt, ...);
extern s32 animGroupBaseAsync(const char *name, s32 type, void *cb);
extern s32 animPoseEntry(const char *name, s32 type);
extern void animPoseSetAnim(s32 id, const char *anim, s32 force);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetFlagF0Off(s32 id, u32 flag);
extern void animPoseSetGXFunc(s32 id, void *func, s32 param);

s32 msgLoad(const char *name, s32 slot);
s32 msgLoad(const char *name, s32 slot) {
    u8 *entry;
    const char *str;
    u8 *fp;
    u32 *tbl;
    const char *msgptr;
    int i;
    s32 msgcount;
    s32 asyncRes;
    u32 off;
    char path[0x80];
    entry = lbl_805adf18 + slot * 0x10;

    *(s32 *)(entry + 8) = 0;
    *(s32 *)(entry + 0) = 0;
    *(void **)(entry + 0xc) = NULL;
    sprintf(path, lbl_803241f0 + 7, getSpmarioDVDRoot(), lbl_80405e50[*(s32 *)(gp + 8)], name);
    asyncRes = fileAsyncf(0, NULL, path);
    if (asyncRes == 0) {
        return 0;
    }
    if (asyncRes == -1) {
        return 1;
    }
    fp = (u8 *)fileAllocf(0, path);
    if ((s32)fp == -1) {
        return 1;
    }
    if (fp != NULL) {
        u8 *dataHdr = *(u8 **)(fp + 0xa4);
        u32 size = *(u32 *)(dataHdr + 4);
        void *buf;
        *(u32 *)(entry + 0) = size;
        buf = __memAlloc(1, (size + 0x1f) & ~0x1fU);
        *(void **)(entry + 4) = buf;
        dataHdr = *(u8 **)(fp + 0xa4);
        memcpy(buf, *(void **)(dataHdr + 0), *(u32 *)(dataHdr + 4));
        fileFree(fp);
    }

    if (*(char **)(entry + 4) == NULL) {
        *(s32 *)(entry + 8) = 0;
        *(s32 *)(entry + 0) = 0;
    } else {
        msgptr = *(const char **)(entry + 4);
        msgcount = 0;
        while (*(const s8 *)msgptr != 0) {
            msgptr += strlen(msgptr) + 1;
            msgcount++;
        }
        *(s32 *)(entry + 8) = msgcount / 2;
    }

    if (*(s32 *)(entry + 8) == 0) {
        *(void **)(entry + 0xc) = NULL;
    } else {
        void **sh;
        off = 0;
        sh = smartAlloc((u32)(*(s32 *)(entry + 8) * 8), 1);
        *(void ***)(entry + 0xc) = sh;
        str = *(const char **)(entry + 4);
        tbl = (u32 *)(*sh);
        for (i = 0; i < *(s32 *)(entry + 8); i++, tbl += 2) {
            tbl[0] = off;
            off += strlen(str) + 1;
            str += strlen(str) + 1;
            tbl[1] = off;
            off += strlen(str) + 1;
            str += strlen(str) + 1;
        }
        lbl_805ae788 = *(u8 **)(entry + 4);
        qsort(**(void ***)(entry + 0xc), (u32)(*(s32 *)(entry + 8)), 8, (s32 (*)(const void *, const void *))msg_compare);
    }
    return 1;
}

void msgdrvMain(void);
void msgdrvMain(void) {
    u8 *wp = lbl_805adf18;
    if (*(u8 *)(wp + 0x94) != 0 && *(u8 *)(wp + 0x95) == 0) {
        char *p = *(char **)(wp + 4);
        u32 off = 0;
        s32 i = 0;
        void **sh;
        char *p2;
        u32 *tbl;

        while (*p != '\0') {
            p += strlen(p) + 1;
            i++;
        }
        if ((i & 1) == 1) {
            __assert2(lbl_803241f0 + 0x14, 0x1c2, lbl_803241f0 + 0x1d, lbl_803241f0 + 0x2e);
        }
        *(s32 *)(wp + 8) = i / 2;
        sh = smartAlloc((u32)((i / 2) << 3), 0);
        *(void ***)(wp + 0xc) = sh;
        p2 = *(char **)(wp + 4);
        tbl = (u32 *)(*sh);
        for (i = 0; i < *(s32 *)(wp + 8); i++) {
            tbl[0] = off;
            off += strlen(p2) + 1;
            p2 += strlen(p2) + 1;
            tbl[1] = off;
            off += strlen(p2) + 1;
            p2 += strlen(p2) + 1;
            tbl += 2;
        }
        lbl_805ae788 = *(u8 **)(wp + 4);
        qsort(**(void ***)(wp + 0xc), (u32)(*(s32 *)(wp + 8)), 8, (s32 (*)(const void *, const void *))msg_compare);
        *(u8 *)(lbl_805adf18 + 0x95) = 1;
    }

    if (*(s32 *)(lbl_805adf18 + 0x90) == -1) {
        if (animGroupBaseAsync(lbl_803241f0 + 0x55, 2, NULL) != 0) {
            *(s32 *)(lbl_805adf18 + 0x90) = animPoseEntry(lbl_803241f0 + 0x55, 2);
            animPoseSetAnim(*(s32 *)(lbl_805adf18 + 0x90), lbl_803241f0 + 0x5d, 1);
            animPoseSetFlagF0On(*(s32 *)(lbl_805adf18 + 0x90), 0x60000000U);
            animPoseSetFlagF0Off(*(s32 *)(lbl_805adf18 + 0x90), 0x2000U);
            animPoseSetGXFunc(*(s32 *)(lbl_805adf18 + 0x90), (void *)msgDispKeyWait_render, 0);
        }
    }
}

extern void guideSetAnim(const char *anim);
extern void *fairyIdToPtr(s32 id);
extern void *fairyGetExtra(void);
extern void fairySetAnim(void *fp, const char *anim);
extern void marioChgPose(const char *anim);
extern s32 strncmp(const char *a, const char *b, u32 n);
extern void itemSetAnim(const char *name, const char *anim);
extern void npcSetStayPose(const char *name);
extern void npcSetTalkPose(const char *name);

void msgSetStayPose(void *work) {
    u8 *wp = *(u8 **)work;
    if (strcmp((const char *)(wp + 0xf204), lbl_803241f0 + 0x2d8) == 0) {
        guideSetAnim(lbl_803241f0 + 0x30b);
    } else if (strcmp((const char *)(wp + 0xf204), lbl_803241f0 + 0x2e6) == 0) {
        fairySetAnim(fairyIdToPtr(0), lbl_803241f0 + 0x30f);
    } else if (strcmp((const char *)(wp + 0xf204), lbl_803241f0 + 0x2f0) == 0) {
        fairySetAnim(fairyGetExtra(), lbl_803241f0 + 0x30f);
    } else if (strcmp((const char *)(wp + 0xf204), lbl_803241f0 + 0x2f8) == 0) {
        marioChgPose(lbl_803241f0 + 0x30f);
    } else if (strncmp((const char *)(wp + 0xf204), lbl_803241f0 + 0x302, 8) == 0) {
        itemSetAnim((const char *)(wp + 0xf20c), lbl_803241f0 + 0x30f);
    } else {
        npcSetStayPose((const char *)(wp + 0xf204));
    }
}

void msgSetTalkPose(void *work);
void msgSetTalkPose(void *work) {
    u8 *wp = *(u8 **)work;
    if (strcmp((const char *)(wp + 0xf204), lbl_803241f0 + 0x2d8) == 0) {
        guideSetAnim(lbl_803241f0 + 0x2e2);
    } else if (strcmp((const char *)(wp + 0xf204), lbl_803241f0 + 0x2e6) == 0) {
        fairySetAnim(fairyIdToPtr(0), lbl_803241f0 + 0x2e2);
    } else if (strcmp((const char *)(wp + 0xf204), lbl_803241f0 + 0x2f0) == 0) {
        fairySetAnim(fairyGetExtra(), lbl_803241f0 + 0x2e2);
    } else if (strcmp((const char *)(wp + 0xf204), lbl_803241f0 + 0x2f8) == 0) {
        marioChgPose(lbl_803241f0 + 0x2e2);
    } else if (strncmp((const char *)(wp + 0xf204), lbl_803241f0 + 0x302, 8) == 0) {
        itemSetAnim((const char *)(wp + 0xf20c), lbl_803241f0 + 0x2e2);
    } else {
        npcSetTalkPose((const char *)(wp + 0xf204));
    }
}

const char *msgSearch(const char *key);
const char *msgSearch(const char *key) {
    s32 i;
    u8 *entry = lbl_805adf18;
    for (i = 0; i < 9; i++, entry += 0x10) {
        void **sh = *(void ***)(entry + 0xc);
        if (sh != NULL) {
            u32 *tbl = (u32 *)(*sh);
            s32 lo = 0;
            s32 hi = *(s32 *)(entry + 8);
            while (hi >= lo) {
                s32 mid = (lo + hi) / 2;
                s32 cmp;
                if (mid >= *(s32 *)(entry + 8)) {
                    break;
                }
                cmp = strcmp(key, *(const char **)(entry + 4) + tbl[mid * 2]);
                if (cmp == 0) {
                    return *(const char **)(entry + 4) + tbl[mid * 2 + 1];
                }
                if (cmp < 0) {
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
        }
    }
    return msgSearch(lbl_803241f0 + 0x2c8);
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern const char *getSpmarioDVDRoot(void);
extern const char *lbl_80405e50[];
void msgWindow_Continue(s32 id);
void msgPreLoad(const char *name);

void msgWindow_Continue(s32 id) {
    u8 *win = (u8 *)windowGetPointer(id);
    if (win == NULL) {
        u8 *p = *(u8 **)(*(u8 **)(win + 0x28));
        __assert2(lbl_803241f0 + 0x14, 0xad4, lbl_803241f0 + 0x313, lbl_803241f0 + 0x320, *(s32 *)p);
    }
    *(u16 *)(win + 0) = 1;
    *(u16 *)(win + 2) |= 2U;
    {
        *(u64 *)(*(u8 **)(*(u8 **)(win + 0x28)) + 0x30) = *(u64 *)((u8 *)gp + 0xf8);
    }
}

void msgPreLoad(const char *name) {
    char buf[0x100];
    const char *root = getSpmarioDVDRoot();
    sprintf(buf, lbl_803241f0 + 7, root, lbl_80405e50[*(s32 *)((u8 *)gp + 8)], name);
    fileAsyncf(0, 0, buf);
}

extern void msgWindow_disp(s32 camId, void *param);
extern void windowDelete(void *win);
extern s32 msgMain(void *spk);
extern u32 wpadGetButtonsPressed(s32 pad);
extern void dispEntry(s32 camId, s32 renderMode, void (*cb)(s32, void *), void *param, f32 order);

void msgWindow_Clear_Main(u8 *win) {
    u8 *msg = *(u8 **)(*(u8 **)(win + 0x28));
    switch (*(u16 *)(win + 0)) {
        case 5:
            *(u16 *)(win + 0) = 1;
            *(s64 *)(win + 0x20) = *(s64 *)(gp + 0xf8);
            *(s64 *)(msg + 0x18) = *(s64 *)(gp + 0xf8);
            *(s64 *)(msg + 0x30) = *(s64 *)(gp + 0xf8);
            /* fallthrough */
        case 1:
        case 2:
        case 3:
        case 6:
            *(u16 *)(win + 2) |= 2U;
            if (*(s16 *)(win + 6) < 0xff) {
                s64 ms = (*(s64 *)(gp + 0xf8) - *(s64 *)(win + 0x20)) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
                *(s16 *)(win + 6) = (s16)((ms * 0xff) / 200);
                if (*(s16 *)(win + 6) > 0xff) {
                    *(s16 *)(win + 6) = 0xff;
                }
            }
            if (*(u16 *)(win + 0) != 2) {
                if (*(u16 *)(win + 0) == 3) {
                    s32 pressed;
                    if ((*(u32 *)(*(u8 **)(*(u8 **)(win + 0x28)) + 4) & 0x800U) && (wpadGetButtonsPressed(0) & 0x900U)) {
                        pressed = 1;
                    } else {
                        pressed = (wpadGetButtonsPressed(0) & 0x300U) != 0;
                    }
                    if (pressed != 0) {
                        *(u16 *)(win + 0) = 1;
                        *(s16 *)(msg + 0xa) = 2;
                    }
                } else {
                    switch (msgMain(*(void **)(win + 0x28))) {
                        case 0:
                            *(u16 *)(win + 0) = 7;
                            *(s64 *)(win + 0x20) = *(s64 *)(gp + 0xf8);
                            msgSetStayPose(*(void **)(win + 0x28));
                            break;
                        case 1:
                            *(u16 *)(win + 0) = 2;
                            *(u16 *)(win + 2) &= ~2U;
                            msgSetStayPose(*(void **)(win + 0x28));
                            break;
                        case 2:
                            *(u16 *)(win + 0) = 3;
                            break;
                        case 3:
                            break;
                    }
                }
            }
            break;
        case 7:
            if (*(s16 *)(win + 6) == 0) {
                windowDelete(win);
                return;
            } else {
                s64 ms = (*(s64 *)(gp + 0xf8) - *(s64 *)(win + 0x20)) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
                s32 maxA = 0xff;
                *(s16 *)(win + 6) = (s16)(maxA - (ms * maxA) / 200);
                if (*(s16 *)(win + 6) <= 0) {
                    *(s16 *)(win + 6) = 0;
                }
            }
            break;
    }
    dispEntry(11, 4, msgWindow_disp, win, 400.0f + (-(f32)*(s16 *)(win + 4)));
}


extern u32 wpadGetButtonsHeldRepeat(s32 pad);
extern s32 spsndSFXOn(const char *name);

void selectWindow_Main(u8 *win) {
    u8 *msg = *(u8 **)(*(u8 **)(win + 0x28));
    msgMain(*(void **)(win + 0x28));
    switch (*(u16 *)(win + 0)) {
        case 5:
            *(s16 *)(win + 6) += 0x19;
            if (*(s16 *)(win + 6) > 0xff) {
                *(s16 *)(win + 6) = 0xff;
                *(u16 *)(win + 0) = 1;
            }
            break;
        case 1:
            if (!(*(u32 *)(msg + 4) & 0x1000U)) {
                s8 prev = *(s8 *)(msg + 0xf243);
                s32 up;
                if (*(u32 *)(*(u8 **)(*(u8 **)(win + 0x28)) + 4) & 0x800U) {
                    up = 0;
                } else {
                    up = (wpadGetButtonsHeldRepeat(0) & 2U) != 0;
                }
                if (up != 0) {
                    *(s8 *)(msg + 0xf243) -= 1;
                } else {
                    s32 down;
                    if (*(u32 *)(*(u8 **)(*(u8 **)(win + 0x28)) + 4) & 0x800U) {
                        down = 0;
                    } else {
                        down = (wpadGetButtonsHeldRepeat(0) & 1U) != 0;
                    }
                    if (down != 0) {
                        *(s8 *)(msg + 0xf243) += 1;
                    }
                }
                if (*(s8 *)(msg + 0xf243) < 0) {
                    *(s8 *)(msg + 0xf243) = (s8)(*(s8 *)(msg + 0xf240) - 1);
                }
                if (*(s8 *)(msg + 0xf243) >= *(s8 *)(msg + 0xf240)) {
                    *(s8 *)(msg + 0xf243) = 0;
                }
                if (*(s32 *)(*(u8 **)(msg + 0xf24c) + 8) == 0xf) {
                    if (prev != *(s8 *)(msg + 0xf243)) {
                        spsndSFXOn(lbl_803241f0 + 0x364);
                    }
                } else {
                    if (prev != *(s8 *)(msg + 0xf243)) {
                        spsndSFXOn(lbl_803241f0 + 0x37a);
                    }
                }
                {
                    s32 cancel;
                    if (*(u32 *)(*(u8 **)(*(u8 **)(win + 0x28)) + 4) & 0x800U) {
                        cancel = 0;
                    } else {
                        cancel = (wpadGetButtonsPressed(0) & 0x200U) != 0;
                    }
                    if (cancel != 0) {
                        switch (*(s8 *)(msg + 0xf242)) {
                            case -1:
                                break;
                            case -2:
                                *(s8 *)(msg + 0xf243) = -1;
                                *(u16 *)(win + 0) = 7;
                                spsndSFXOn(lbl_803241f0 + 0x394);
                                break;
                            default:
                                *(s8 *)(msg + 0xf243) = *(s8 *)(msg + 0xf242);
                                *(u16 *)(win + 0) = 7;
                                spsndSFXOn(lbl_803241f0 + 0x394);
                                break;
                        }
                    } else {
                        s32 ok;
                        if ((*(u32 *)(*(u8 **)(*(u8 **)(win + 0x28)) + 4) & 0x800U) && (wpadGetButtonsPressed(0) & 0x900U)) {
                            ok = 1;
                        } else {
                            ok = (wpadGetButtonsPressed(0) & 0x100U) != 0;
                        }
                        if (ok != 0) {
                            *(u16 *)(win + 0) = 7;
                            if (*(s32 *)(*(u8 **)(msg + 0xf24c) + 8) == 0xf) {
                                spsndSFXOn(lbl_803241f0 + 0x3a9);
                            } else {
                                spsndSFXOn(lbl_803241f0 + 0x3bf);
                            }
                        }
                    }
                }
            }
            break;
        case 7:
            if (*(s16 *)(win + 6) == 0) {
                *(u16 *)(win + 0) = 4;
                *(u16 *)(win + 2) &= ~2U;
                return;
            }
            *(s16 *)(win + 6) -= 0x19;
            if (*(s16 *)(win + 6) <= 0) {
                *(s16 *)(win + 6) = 0;
            }
            break;
        case 4:
            return;
    }
    if (*(s32 *)(win + 8) == 5) {
        dispEntry(11, 4, (void (*)(s32, void *))selectWindow_Disp, win, 400.0f + (-(f32)*(s16 *)(win + 4)));
    } else {
        dispEntry(11, 14, (void (*)(s32, void *))selectWindow_Disp, win, 400.0f + (-(f32)*(s16 *)(win + 4)));
    }
}

extern const char *lbl_80405d50[];

static inline s32 msgCheckBtn0900_0300(u8 *win) {
    if ((*(u32 *)(*(u8 **)(*(u8 **)(win + 0x28)) + 4) & 0x800U) && (wpadGetButtonsPressed(0) & 0x900U)) {
        return 1;
    }
    return (wpadGetButtonsPressed(0) & 0x300U) != 0;
}

static inline s32 msgCheckBtn0a_02(u8 *win) {
    if (*(u32 *)(*(u8 **)(*(u8 **)(win + 0x28)) + 4) & 0x800U) {
        if (wpadGetButtonsPressed(0) & 0xaU) {
            return 1;
        }
    } else {
        if (wpadGetButtonsPressed(0) & 2U) {
            return 1;
        }
    }
    return 0;
}

static inline s32 msgCheckBtn0b05_0301(u8 *win) {
    if (*(u32 *)(*(u8 **)(*(u8 **)(win + 0x28)) + 4) & 0x800U) {
        if (wpadGetButtonsPressed(0) & 0xb05U) {
            return 1;
        }
    } else {
        if (wpadGetButtonsPressed(0) & 0x301U) {
            return 1;
        }
    }
    return 0;
}

static inline s32 msgDecPage(u8 *win) {
    u8 *m = *(u8 **)(*(u8 **)(win + 0x28));
    s32 p = *(s32 *)(m + 0xf03c) - 1;
    *(s32 *)(m + 0xf03c) = p;
    if (p < 0) {
        *(s32 *)(m + 0xf03c) = 0;
        return 0;
    }
    return 1;
}

static inline void msgIncPage(u8 *win) {
    u8 *m = *(u8 **)(*(u8 **)(win + 0x28));
    s32 p = *(s32 *)(m + 0xf03c) + 1;
    *(s32 *)(m + 0xf03c) = p;
    if (p > *(s32 *)(m + 0xf040) - 1) {
        *(s32 *)(m + 0xf03c) = *(s32 *)(m + 0xf040) - 1;
    }
}

void msgWindow_Main(u8 *win) {
    u8 *entry = *(u8 **)(win + 0x28);
    u8 *msg = *(u8 **)entry;

    if (*(s32 *)(msg + 0xf250) != 0) {
        if (*(s32 *)(msg + 0xf254) == 0) {
            msgSetTalkPose(entry);
            *(s32 *)(msg + 0xf254) = 1;
        }
        *(s32 *)(msg + 0xf250) -= 1;
        if (*(s32 *)(msg + 0xf250) == 0) {
            msgSetStayPose(entry);
            *(s32 *)(msg + 0xf254) = 0;
        }
    }

    switch (*(u16 *)(win + 0)) {
        case 5: {
            if (!(*(u16 *)(win + 2) & 8U)) {
                const char *sfx = lbl_80405d50[*(s32 *)(win + 8) * 2];
                if (sfx != 0) {
                    spsndSFXOn(sfx);
                }
            }
            *(s64 *)(win + 0x20) = *(s64 *)((u8 *)gp + 0xf8);
            *(u16 *)(win + 0) = 6;
        }
        case 6: {
            s64 ms;
            s32 maxA;
            *(u16 *)(win + 2) |= 2U;
            ms = (*(s64 *)((u8 *)gp + 0xf8) - *(s64 *)(win + 0x20)) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
            maxA = 0xff;
            *(s16 *)(win + 6) = (s16)((ms * maxA) / 200);
            if (*(s16 *)(win + 6) > 0xff) {
                *(s16 *)(win + 6) = (s16)maxA;
                *(u16 *)(win + 0) = 1;
                *(s64 *)(msg + 0x18) = *(s64 *)((u8 *)gp + 0xf8);
                *(s64 *)(msg + 0x30) = *(s64 *)((u8 *)gp + 0xf8);
            }
            break;
        }
        case 7: {
            if (!(*(u16 *)(win + 2) & 8U)) {
                const char *sfx = lbl_80405d50[*(s32 *)(win + 8) * 2 + 1];
                if (sfx != 0) {
                    spsndSFXOn(sfx);
                }
            }
            *(s64 *)(win + 0x20) = *(s64 *)((u8 *)gp + 0xf8);
            *(u16 *)(win + 0) = 8;
        }
        case 8: {
            s64 ms;
            s32 maxA;
            if (*(s16 *)(win + 6) == 0) {
                windowDelete(win);
                return;
            }
            ms = (*(s64 *)((u8 *)gp + 0xf8) - *(s64 *)(win + 0x20)) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
            maxA = 0xff;
            *(s16 *)(win + 6) = (s16)(maxA - (ms * maxA) / 200);
            if (*(s16 *)(win + 6) <= 0) {
                *(s16 *)(win + 6) = 0;
            }
            break;
        }
        case 1:
            switch (msgMain(*(void **)(win + 0x28))) {
                case 0:
                    *(u16 *)(win + 0) = 7;
                    msgSetStayPose(*(void **)(win + 0x28));
                    break;
                case 1:
                    *(u16 *)(win + 0) = 2;
                    *(u16 *)(win + 2) &= ~2U;
                    msgSetStayPose(*(void **)(win + 0x28));
                    break;
                case 2:
                    *(u16 *)(win + 0) = 3;
                    break;
                case 3:
                    break;

            }
            break;
        case 3:
            if (msgCheckBtn0900_0300(win) != 0) {
                *(u16 *)(win + 0) = 1;
                *(s16 *)(msg + 0xa) = 2;
            } else if (msgCheckBtn0a_02(win) != 0) {
                *(s32 *)(msg + 0xf03c) = *(s32 *)(msg + 0xf040) - 1;
                if (msgDecPage(win) != 0) {
                    *(u16 *)(win + 0) = 9;
                    *(s64 *)(win + 0x20) = *(s64 *)((u8 *)gp + 0xf8);
                    spsndSFXOn(lbl_803241f0 + 0x352);
                    *(u32 *)(msg + 4) |= 0x40U;
                }
            }
            break;
        case 9: {
            s32 targetY = ((s32 *)(msg + 0xf044))[*(s32 *)(msg + 0xf03c)];
            if (*(s32 *)(msg + 0x28) >= targetY) {
                s64 ms = (*(s64 *)((u8 *)gp + 0xf8) - *(s64 *)(win + 0x20)) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
                *(s32 *)(msg + 0x28) -= 0.6f * (f32)ms;
                *(s64 *)(win + 0x20) = *(s64 *)((u8 *)gp + 0xf8);
                if (*(s32 *)(msg + 0x28) <= targetY) {
                    *(s32 *)(msg + 0x28) = targetY;
                    *(u16 *)(win + 0) = 0xb;
                }
            }
            break;
        }
        case 10: {
            s32 targetY = ((s32 *)(msg + 0xf044))[*(s32 *)(msg + 0xf03c)];
            if (*(s32 *)(msg + 0x28) <= targetY) {
                s64 ms = (*(s64 *)((u8 *)gp + 0xf8) - *(s64 *)(win + 0x20)) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
                *(s32 *)(msg + 0x28) += 0.6f * (f32)ms;
                *(s64 *)(win + 0x20) = *(s64 *)((u8 *)gp + 0xf8);
                if (*(s32 *)(msg + 0x28) >= targetY) {
                    *(s32 *)(msg + 0x28) = targetY;
                    if (*(s32 *)(msg + 0xf03c) == *(s32 *)(msg + 0xf040) - 1) {
                        *(u16 *)(win + 0) = 3;
                        *(u32 *)(msg + 4) &= ~0x40U;
                    } else {
                        *(u16 *)(win + 0) = 0xb;
                    }
                }
            }
            break;
        }
        case 11:
            if (msgCheckBtn0b05_0301(win) != 0) {
                *(u16 *)(win + 0) = 0xa;
                *(s64 *)(win + 0x20) = *(s64 *)((u8 *)gp + 0xf8);
                msgIncPage(win);
            } else if (msgCheckBtn0b05_0301(win) != 0) {
                *(u16 *)(win + 0) = 0xa;
                *(s64 *)(win + 0x20) = *(s64 *)((u8 *)gp + 0xf8);
                *(s32 *)(msg + 0xf03c) = *(s32 *)(msg + 0xf040) - 1;
            } else if (msgCheckBtn0a_02(win) != 0) {
                *(u16 *)(win + 0) = 9;
                *(s64 *)(win + 0x20) = *(s64 *)((u8 *)gp + 0xf8);
                if (msgDecPage(win) != 0) {
                    spsndSFXOn(lbl_803241f0 + 0x352);
                }
            }
            break;
        case 0:
        case 2:
        case 4:
            break;
    }

    dispEntry(11, 4, msgWindow_disp, win, 400.0f + (-(f32)*(s16 *)(win + 4)));
}



typedef struct {
    u8 pad0[0x4];
    u32 flags;
    u16 curId;
    u8 padA[0x6];
    s32 count;
    u8 pad14[0x4];
    s64 startTime;
    u8 pad20[0x8];
    s32 scrollY;
    u8 pad2C[0x10];
    u8 entries[0xf000];
    s32 page;
    s32 numPages;
    s32 pageOffsets[127];
    u8 padF240[3];
    s8 field_f243;
    u8 padF244[8];
    u8 *win;
} MsgDispWork;

extern void FontDrawStart_alpha(u8 alpha);
extern void FontDrawColor(MsgGXColor col);
extern void FontDrawColor_(void);
extern void FontDrawColorIDX(s32 idx);
extern MsgGXColor FontGetDrawColor(void);
extern void FontDrawNoise(void);
extern void FontDrawNoiseOff(void);
extern void FontDrawEdge(void);
extern void FontDrawEdgeOff(void);
extern void FontDrawRainbowColor(void);
extern void FontDrawRainbowColorOff(void);
extern void FontDrawScale(f32 scale);
extern void FontDrawCode(f32 x, f32 y, u16 code);
extern void FontDrawCodeMtx(void *mtx, u16 code);
extern void PSMTXIdentity(void *mtx);
extern void PSMTXScaleApply(const void *src, void *dst, f32 x, f32 y, f32 z);
extern void PSMTXTransApply(const void *src, void *dst, f32 x, f32 y, f32 z);
extern void animPoseDrawMtx(s32 id, void *mtx, s32 xlu, f32 rotY, f32 scale);
extern void GXSetTevColor(s32 id, MsgGXColor col);
extern void GXGetScissor(u32 *x, u32 *y, u32 *w, u32 *h);
extern void GXSetScissor(u32 x, u32 y, u32 w, u32 h);
extern u16 kanjiGetWidth(void);
extern s32 irand(s32 max);
extern f64 cos(f64 x);
extern f64 sin(f64 x);

s32 msgDisp(u8 *arg0, u8 alpha, f32 baseX, f32 baseY) {
    MsgDispWork *wp = *(MsgDispWork **)arg0;
    u8 *cur = wp->entries;
    s32 i;
    s32 ret = 0;

    FontDrawStart_alpha(alpha);
    for (i = 0; i < wp->count; i++, cur += 0x18) {
            u16 code = *(u16 *)(cur + 4);
            switch (code) {
                case 0xffff:
                    return 0;
                case 0xfffe:
                    if (wp->curId == *(s16 *)(cur + 6)) {
                        ret = 1;
                    }
                    break;
                case 0xfff7:
                    FontDrawColor(*(MsgGXColor *)cur);
                    break;
                case 0xfff6:
                    if (*(s32 *)(cur + 0) != 0) {
                        FontDrawNoise();
                    } else {
                        FontDrawNoiseOff();
                    }
                    break;
                case 0xfff3:
                    if (*(s32 *)(cur + 0) != 0) {
                        FontDrawEdge();
                    } else {
                        FontDrawEdgeOff();
                    }
                    break;
                case 0xfff4: {
                    MsgGXColor saved = FontGetDrawColor();
                    f32 mtx[3][4];
                    PSMTXIdentity(mtx);
                    if (*(f32 *)(cur + 0x14) >= 90.0f && *(f32 *)(cur + 0x14) <= 270.0f) {
                        PSMTXScaleApply(mtx, mtx, 1.0f, 1.0f, -1.0f);
                    }
                    PSMTXTransApply(mtx, mtx,
                        baseX + (f32)*(s16 *)(cur + 6),
                        ((f32)*(s16 *)(cur + 8) + (baseY + (f32)wp->scrollY)) - 40.0f,
                        0.0f);
                    animPoseMain(*(s32 *)(cur + 0));
                    animPoseDrawMtx(*(s32 *)(cur + 0), mtx, 2, *(f32 *)(cur + 0x14), *(f32 *)(cur + 0x10));
                    FontDrawStart_alpha(alpha);
                    FontDrawColor(saved);
                    break;
                }
                case 0xfff0:
                case 0xfff1:
                case 0xfff5:
                case 0xfff9:
                case 0xfffa:
                case 0xfffb:
                case 0xfffc:
                case 0xfffd:
                    break;
                case 0xfff2:
                case 0xfff8:
                default: {
                    s32 fadeFlag = 0;
                    u8 fadeAlpha = 0xff;
                    f32 x = baseX + (f32)*(s16 *)(cur + 6);
                    f32 y = (f32)*(s16 *)(cur + 8) + (baseY + (f32)wp->scrollY);

                    if (wp->flags & 0x40U) {
                        f32 charY = (f32)*(s16 *)(cur + 8);
                        s32 page;
                        s32 *po;
                        MsgGXColor tevCol;
                        if (code == 0xfff8) {
                            charY += (f32)*(s16 *)(cur + 0xa);
                        }
                        page = wp->page;
                        po = &wp->pageOffsets[page];
                        if (wp->scrollY == po[0]) {
                            if (charY + (f32)po[1] > 0.0f) {
                                fadeFlag = 1;
                            } else {
                                break;
                            }
                        } else if (wp->scrollY < po[0]) {
                            if (charY + (f32)po[0] > 0.0f) {
                                fadeFlag = 1;
                            } else {
                                s32 diff = po[0] - wp->scrollY;
                                if (diff > 100) {
                                    diff = 100;
                                }
                                fadeAlpha = (u8)(((100 - diff) * 255) / 100);
                                if (page != wp->numPages - 1) {
                                    if (charY + (f32)po[1] > 0.0f) {
                                        fadeFlag = 1;
                                    } else {
                                        break;
                                    }
                                } else {
                                    tevCol = FontGetDrawColor();
                                    tevCol.a = (u8)((tevCol.a * fadeAlpha) / 255);
                                    GXSetTevColor(1, tevCol);
                                }
                            }
                        } else {
                            if (charY + (f32)po[1] > 0.0f) {
                                fadeFlag = 1;
                            } else {
                                s32 diff = wp->scrollY - po[0];
                                if (diff > 100) {
                                    diff = 100;
                                }
                                fadeAlpha = (u8)((diff * 255) / 100);
                                if (page != wp->numPages - 2) {
                                    if (charY + (f32)po[2] > 0.0f) {
                                        fadeFlag = 1;
                                    } else {
                                        break;
                                    }
                                } else {
                                    tevCol = FontGetDrawColor();
                                    tevCol.a = (u8)((tevCol.a * fadeAlpha) / 255);
                                    GXSetTevColor(1, tevCol);
                                }
                            }
                        }
                    }

                    if (*(u16 *)(cur + 4) == 0xfff8) {
                        MsgGXColor icCol = { 0xff, 0xff, 0xff, 0xff };
                        icCol.a = alpha;
                        if ((*(s16 *)(cur + 0xa) + wp->scrollY) + *(s16 *)(cur + 8) > 0) {
                            break;
                        }
                        if (fadeFlag != 0) {
                            icCol = (MsgGXColor){ 0xff, 0xff, 0xff, (u8)((alpha * fadeAlpha) / 255) };
                        }
                        {
                            MsgVec3 pos;
                            f32 mtx[3][4];
                            f32 smtx[3][4];
                            u8 *win;
                            pos.x = baseX + (f32)*(s16 *)(cur + 6);
                            pos.y = (f32)*(s16 *)(cur + 0xa) + ((f32)*(s16 *)(cur + 8) + (baseY + (f32)wp->scrollY));
                            pos.z = 0.0f;
                            PSMTXTrans(mtx, pos.x, pos.y, 0.0f);
                            PSMTXScale(smtx, *(f32 *)(cur + 0x10), *(f32 *)(cur + 0x10), *(f32 *)(cur + 0x10));
                            PSMTXConcat(mtx, smtx, mtx);
                            {
                                MsgGXColor col = icCol;
                                iconDispGxCol(mtx, 0x4010, (u16)*(u32 *)(cur + 0), &col);
                            }
                            FontDrawStart_alpha(alpha);
                            FontDrawColor(FontGetDrawColor());
                            win = wp->win;
                            if (win != 0 && *(s32 *)(win + 8) == 3) {
                                FontDrawColor((MsgGXColor){ 0xff, 0xff, 0xff, 0xff });
                            }
                        }
                    } else {
                        if ((f32)(*(s16 *)(cur + 8) + wp->scrollY) >= 32.0f * *(f32 *)(cur + 0x10) - 10.0f) {
                            break;
                        }
                        if (fadeFlag != 0) {
                            MsgGXColor c = { 0x50, 0x50, 0x50, 0xff };
                            u8 *win = wp->win;
                            switch (*(s32 *)(win + 8)) {
                                case 3:
                                case 8: {
                                    MsgGXColor c2 = { 0x6e, 0x6e, 0x6e, 0xff };
                                    c.r = c2.r;
                                    c.g = c2.g;
                                    c.b = c2.b;
                                    break;
                                }
                            }
                            c.a = fadeAlpha;
                            GXSetTevColor(1, c);
                            FontDrawScale(*(f32 *)(cur + 0x10));
                            FontDrawCode(x, y, *(u16 *)(cur + 4));
                            FontDrawColor_();
                        } else {
                            u32 flags = *(u32 *)(cur + 0);
                            if (flags & 1U) {
                                u16 halfW = (u16)(kanjiGetWidth() >> 1);
                                u32 sx, sy, sw, sh;
                                f32 mtx[3][4];
                                GXGetScissor(&sx, &sy, &sw, &sh);
                                if (*(f32 *)(cur + 0x14) > 2.0f) {
                                    GXSetScissor(0, sy, 0x260, 0x1e0 - sy);
                                }
                                if (*(u32 *)(cur + 0) & 2U) {
                                    x += (f32)(irand(10000) % 3);
                                    y += (f32)(irand(10000) % 3);
                                }
                                PSMTXTrans(mtx, (f32)-(s32)halfW, 12.0f, 0.0f);
                                PSMTXScaleApply(mtx, mtx, *(f32 *)(cur + 0x14), *(f32 *)(cur + 0x14), *(f32 *)(cur + 0x14));
                                PSMTXTransApply(mtx, mtx, (f32)halfW, -12.0f, 0.0f);
                                PSMTXScaleApply(mtx, mtx, *(f32 *)(cur + 0x10), *(f32 *)(cur + 0x10), *(f32 *)(cur + 0x10));
                                PSMTXTransApply(mtx, mtx, x, y, 0.0f);
                                FontDrawCodeMtx(mtx, *(u16 *)(cur + 4));
                                *(f32 *)(cur + 0x14) = 0.5f * (*(f32 *)(cur + 0x14) - 1.0f) + 1.0f;
                                GXSetScissor(sx, sy, sw, sh);
                            } else if (flags & 2U) {
                                f32 yy;
                                x += (f32)(irand(10000) % 3);
                                yy = y + (f32)(irand(10000) % 3);
                                FontDrawScale(*(f32 *)(cur + 0x10));
                                FontDrawCode(x, yy, *(u16 *)(cur + 4));
                            } else if (flags & 4U) {
                                s64 ms = (*(s64 *)((u8 *)gp + 0xf8) - wp->startTime) / ((*(u32 *)0x800000f8U >> 2) / 1000U);
                                f32 angle = 0.01f * (f32)ms - 0.02f * x;
                                f32 xx = 3.2f * (f32)cos(angle) + x;
                                y -= 3.2f * (f32)sin(angle);
                                FontDrawScale(*(f32 *)(cur + 0x10));
                                FontDrawCode(xx, y, *(u16 *)(cur + 4));
                            } else if (flags & (0x100U << wp->field_f243)) {
                                s64 ms = (*(s64 *)((u8 *)gp + 0xf8) - wp->startTime) / ((*(u32 *)0x800000f8U >> 2) / 1000U);
                                f32 angle = 0.01f * (f32)ms - 0.02f * x;
                                f32 xx = 3.2f * (f32)cos(angle) + x;
                                y -= 3.2f * (f32)sin(angle);
                                FontDrawScale(*(f32 *)(cur + 0x10));
                                FontDrawColor((MsgGXColor){ 0x00, 0x00, 0x00, 0x50 });
                                FontDrawCode(xx, y, *(u16 *)(cur + 4));
                                FontDrawEdge();
                                FontDrawRainbowColor();
                                FontDrawColor((MsgGXColor){ 0xff, 0xff, 0xff, 0xff });
                                FontDrawCode(xx - 4.0f, 4.0f + y, *(u16 *)(cur + 4));
                                FontDrawEdgeOff();
                                FontDrawRainbowColorOff();
                                FontDrawColorIDX(0);
                            } else {
                                FontDrawScale(*(f32 *)(cur + 0x10));
                                FontDrawCode(x, y, *(u16 *)(cur + 4));
                            }
                        }
                    }
                    break;
                }
            }
    }
    return ret;
}

extern void *camGetCurPtr(void);
extern void __assert(const char *, s32, const char *);
extern void getScreenPoint(const MsgVec3 *in, MsgVec3 *out);
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 cur, s32 max);
extern void windowDispGX_Message(s32 type, s16 dir, u8 alpha, f32 x, f32 y, f32 w, f32 h, f32 sx, f32 sy);
extern void windowDispGX_Kanban(s32 type, MsgGXColor color, f32 x, f32 y, f32 w, f32 h);
extern void windowDispGX_System(s32 type, u8 alpha, f32 x, f32 y, f32 w, f32 h);
extern void GXSetScissor(u32 left, u32 top, u32 width, u32 height);

void msgWindow_disp(s32 cameraId, void *param) {
    u8 *win = (u8 *)param;
    u8 *cam;
    s32 waitKey;
    (void)cameraId;

    cam = (u8 *)camGetCurPtr();
    waitKey = 0;
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, (MsgGXColor){0, 0, 0, 0});

    switch (*(s32 *)(win + 8)) {
    case 0:
    case 1:
    case 6:
    case 8:
    case 11:
    case 12:
        if (*(s16 *)(win + 0x2c) != 0) {
            MsgVec3 sp;
            if (*(s16 *)(win + 0x2c) & 0x10) {
                sp = *(MsgVec3 *)(win + 0x30);
            } else {
                getScreenPoint((const MsgVec3 *)(win + 0x30), &sp);
            }
            if (sp.z > 1.0f || sp.z < 0.0f) {
                break;
            }
            switch (*(s32 *)(win + 8)) {
            case 0:
            case 6:
            case 8:
            case 11:
            case 12: {
                f32 cx = intplGetValue(0, sp.x, *(f32 *)(win + 0x14) / 2.0f + *(f32 *)(win + 0xc), *(s16 *)(win + 6), 0xff);
                f32 cy = intplGetValue(0, sp.y, *(f32 *)(win + 0x10) - *(f32 *)(win + 0x18) / 2.0f, *(s16 *)(win + 6), 0xff);
                f32 w = intplGetValue(0, 10.0f, *(f32 *)(win + 0x14), *(s16 *)(win + 6), 0xff);
                f32 h = intplGetValue(0, 10.0f, *(f32 *)(win + 0x18), *(s16 *)(win + 6), 0xff);
                windowDispGX_Message(*(s32 *)(win + 8), *(s16 *)(win + 0x2c), (u8)*(s16 *)(win + 6),
                    cx - w / 2.0f, h / 2.0f + cy, w, h, sp.x, sp.y);
                if (*(s16 *)(win + 6) == 0xff) {
                    GXSetScissor(*(u16 *)(cam + 0x18), (u32)(240.0f - (*(f32 *)(win + 0x10) - 36.0f)), *(u16 *)(cam + 0x1c), 100);
                    waitKey = msgDisp(*(u8 **)(win + 0x28), (u8)*(s16 *)(win + 6), 62.0f + *(f32 *)(win + 0xc), *(f32 *)(win + 0x10) - 36.0f);
                }
                break;
            }
            case 1: {
                f32 cx, cy, w, h;
                *(f32 *)(win + 0xc) = sp.x - *(f32 *)(win + 0x14) / 2.0f;
                if (*(s16 *)(win + 0x2c) & 8) {
                    *(f32 *)(win + 0x10) = sp.y - 80.0f;
                } else {
                    *(f32 *)(win + 0x10) = 60.0f + sp.y;
                }
                cx = intplGetValue(0, sp.x, *(f32 *)(win + 0x14) / 2.0f + *(f32 *)(win + 0xc), *(s16 *)(win + 6), 0xff);
                cy = intplGetValue(0, sp.y, *(f32 *)(win + 0x10) - *(f32 *)(win + 0x18) / 2.0f, *(s16 *)(win + 6), 0xff);
                w = intplGetValue(0, 10.0f, *(f32 *)(win + 0x14), *(s16 *)(win + 6), 0xff);
                h = intplGetValue(0, 10.0f, *(f32 *)(win + 0x18), *(s16 *)(win + 6), 0xff);
                windowDispGX_Message(*(s32 *)(win + 8), *(s16 *)(win + 0x2c), (u8)*(s16 *)(win + 6),
                    cx - w / 2.0f, h / 2.0f + cy, w, h, sp.x, sp.y);
                if (*(s16 *)(win + 6) == 0xff) {
                    s32 top = 240 - ((s32)*(f32 *)(win + 0x10) - 10);
                    if (top < 0) top = 0;
                    if (top > 480) top = 480;
                    GXSetScissor(*(u16 *)(cam + 0x18), (u32)top, *(u16 *)(cam + 0x1c), 0x7e);
                    msgDisp(*(u8 **)(win + 0x28), (u8)*(s16 *)(win + 6), 28.0f + *(f32 *)(win + 0xc), *(f32 *)(win + 0x10) - 6.0f);
                }
                break;
            }
            default:
                __assert(lbl_803241f0 + 0x14, 0xc56, lbl_803241f0 + 0x362);
                break;
            }
        } else {
            windowDispGX_Message(*(s32 *)(win + 8), 0, (u8)*(s16 *)(win + 6),
                *(f32 *)(win + 0xc), *(f32 *)(win + 0x10), *(f32 *)(win + 0x14), *(f32 *)(win + 0x18), 0.0f, 0.0f);
            GXSetScissor(*(u16 *)(cam + 0x18), (u32)(240.0f - (*(f32 *)(win + 0x10) - 36.0f)), *(u16 *)(cam + 0x1c), 100);
            waitKey = msgDisp(*(u8 **)(win + 0x28), (u8)*(s16 *)(win + 6), 62.0f + *(f32 *)(win + 0xc), *(f32 *)(win + 0x10) - 36.0f);
        }
        break;
    case 2:
    case 4:
    case 9: {
        windowDispGX_Kanban(*(s32 *)(win + 8), (MsgGXColor){0xff, 0xff, 0xff, (u8)*(s16 *)(win + 6)}, *(f32 *)(win + 0xc), *(f32 *)(win + 0x10), *(f32 *)(win + 0x14), *(f32 *)(win + 0x18));
        GXSetScissor(*(u16 *)(cam + 0x18), (u32)((240.0f - (*(f32 *)(win + 0x10) - 36.0f)) - 2.0f), *(u16 *)(cam + 0x1c), 0x68);
        waitKey = msgDisp(*(u8 **)(win + 0x28), (u8)*(s16 *)(win + 6), 62.0f + *(f32 *)(win + 0xc), *(f32 *)(win + 0x10) - 36.0f);
        break;
    }
    case 7: {
        windowDispGX_Kanban(*(s32 *)(win + 8), (MsgGXColor){0xff, 0xff, 0xff, (u8)*(s16 *)(win + 6)}, *(f32 *)(win + 0xc), *(f32 *)(win + 0x10), *(f32 *)(win + 0x14), *(f32 *)(win + 0x18));
        GXSetScissor(*(u16 *)(cam + 0x18), (u32)((240.0f - (*(f32 *)(win + 0x10) - 36.0f)) - 8.0f), *(u16 *)(cam + 0x1c), 0x7e);
        waitKey = msgDisp(*(u8 **)(win + 0x28), (u8)*(s16 *)(win + 6), 62.0f + *(f32 *)(win + 0xc), *(f32 *)(win + 0x10) - 36.0f);
        break;
    }
    case 13:
        windowDispGX_System(*(s32 *)(win + 8), (u8)*(s16 *)(win + 6), *(f32 *)(win + 0xc), *(f32 *)(win + 0x10), *(f32 *)(win + 0x14), *(f32 *)(win + 0x18));
        GXSetScissor(*(u16 *)(cam + 0x18), (u32)((240.0f - (*(f32 *)(win + 0x10) - 36.0f)) - 8.0f), *(u16 *)(cam + 0x1c), 0x7e);
        waitKey = msgDisp(*(u8 **)(win + 0x28), (u8)*(s16 *)(win + 6), 62.0f + *(f32 *)(win + 0xc), *(f32 *)(win + 0x10) - 36.0f);
        break;
    case 3:
        windowDispGX_System(*(s32 *)(win + 8), (u8)*(s16 *)(win + 6), *(f32 *)(win + 0xc), *(f32 *)(win + 0x10), *(f32 *)(win + 0x14), *(f32 *)(win + 0x18));
        GXSetScissor(*(u16 *)(cam + 0x18), (u32)((240.0f - (*(f32 *)(win + 0x10) - 36.0f)) - 8.0f), *(u16 *)(cam + 0x1c), (u32)(*(f32 *)(win + 0x18) - 50.0f));
        waitKey = msgDisp(*(u8 **)(win + 0x28), (u8)*(s16 *)(win + 6), 62.0f + *(f32 *)(win + 0xc), *(f32 *)(win + 0x10) - 36.0f);
        break;
    case 10:
        GXSetScissor(*(u16 *)(cam + 0x18), (u32)((240.0f - (*(f32 *)(win + 0x10) - 36.0f)) - 8.0f), *(u16 *)(cam + 0x1c), (u32)(*(f32 *)(win + 0x18) - 50.0f));
        waitKey = msgDisp(*(u8 **)(win + 0x28), (u8)*(s16 *)(win + 6), 62.0f + *(f32 *)(win + 0xc), *(f32 *)(win + 0x10) - 36.0f);
        break;
    case 14:
        GXSetScissor(*(u16 *)(cam + 0x18), (u32)(240.0f - (*(f32 *)(win + 0x10) - 30.0f)), *(u16 *)(cam + 0x1c), (u32)(*(f32 *)(win + 0x18) - 66.0f));
        waitKey = msgDisp(*(u8 **)(win + 0x28), (u8)*(s16 *)(win + 6), 62.0f + *(f32 *)(win + 0xc), *(f32 *)(win + 0x10) - 36.0f);
        break;
    case 5:
    case 15:
        break;
    default:
        __assert(lbl_803241f0 + 0x14, 0xc8a, lbl_803241f0 + 0x362);
        break;
    }

    GXSetScissor(*(u16 *)(cam + 0x18), *(u16 *)(cam + 0x1a), *(u16 *)(cam + 0x1c), *(u16 *)(cam + 0x1e));
    if (waitKey != 0) {
        msgDispKeyWait(win);
    }
}


extern s32 lbl_805ae780;
extern const char **lbl_80405cd8[];
extern const char *lbl_80405d10[];
extern void spsndSFXOnVol(const char *sfx, s8 vol);
extern void spsndSFXOn_3D(const char *sfx, MsgVec3 *pos);

typedef struct MsgMainEntry {
    u32 val;
    u16 cmd;
    s16 arg6;
    s16 arg8;
    s16 argA;
    u32 time;
    u32 unk10;
    u32 unk14;
} MsgMainEntry;

typedef struct MsgMainWork {
    u32 unk0;
    u32 flags;
    u16 page;
    u16 waitState;
    u16 unkC;
    u16 unkE;
    s32 curIdx;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 timer;
    s32 scrollTarget;
    s32 scrollCur;
    u32 unk2C;
    s64 prevTime;
    u32 unk38;
    MsgMainEntry entries[0xa00];
    u8 pad_f03c[4];
    s32 histCount;
    struct { s32 val; } hist[0x6e];
    void (*callback)(s32 event, void *spk);
    u8 pad_f200[0x28];
    s32 voiceIdx;
    s8 voiceVol;
    u8 pad_f22d[0x1f];
    u8 *win;
    s32 unkF250;
} MsgMainWork;

static inline s32 msgCheckSkipBtn(void *spk) {
    if (((*(MsgMainWork **)spk)->flags & 0x800U) && (wpadGetButtonsPressed(0) & 0x900U)) {
        return 1;
    }
    return (wpadGetButtonsPressed(0) & 0x300U) != 0;
}

static inline void msgPlayVoiceSfx(void *spk) {
    MsgMainWork *mw = *(MsgMainWork **)spk;
    s32 winType = *(s32 *)(mw->win + 8);
    if (winType != 1 && winType != 0xf && lbl_805ae780 == 0) {
        const char **tbl = lbl_80405cd8[mw->voiceIdx];
        spsndSFXOnVol(tbl[irand(3)], mw->voiceVol);
        lbl_805ae780 = 1;
    }
}

s32 msgMain(void *spk) {
    MsgMainWork *mw = *(MsgMainWork **)spk;
    MsgMainEntry *entry;
    s32 idx;

    lbl_805ae780 = 0;

    if (mw->flags & 2U) {
        if (mw->callback != NULL) {
            mw->callback(0, spk);
        }
        mw->flags &= ~2U;
        {
            MsgMainWork *m = *(MsgMainWork **)spk;
            if (!(m->flags & 0x400U)) {
                s32 cnt = m->histCount;
                if (cnt < 0x6e) {
                    if (cnt == 0 || m->hist[(u32)(cnt - 1)].val != 0) {
                        m->hist[m->histCount++].val = 0;
                    }
                }
            }
        }
    }

    if (mw->scrollTarget > mw->scrollCur) {
        s64 delta = (*(s64 *)(gp + 0xf8) - mw->prevTime) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
        mw->scrollCur += 0.36f * (f32)delta;
        if (!(mw->flags & 0x80U)) {
            if (msgCheckSkipBtn(spk)) {
                mw->flags |= 4U;
            }
        }
        if (!(mw->flags & 0x10U) && (mw->flags & 4U)) {
            s64 delta2 = (*(s64 *)(gp + 0xf8) - mw->prevTime) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000);
            mw->scrollCur += 0.36f * (f32)delta2;
        }
        if (mw->scrollTarget < mw->scrollCur) {
            mw->scrollCur = mw->scrollTarget;
        }
        mw->prevTime = *(s64 *)(gp + 0xf8);
        return 3;
    }

    switch (mw->waitState) {
    case 1:
        return 2;
    case 2: {
        const char *sfx;
        mw->unkC = 1;
        mw->page++;
        mw->waitState = 0;
        sfx = lbl_80405d10[mw->voiceIdx];
        if (sfx != NULL) {
            spsndSFXOnVol(sfx, mw->voiceVol);
        }
        mw->timer += 0x64;
        if (mw->callback != NULL) {
            mw->callback(3, spk);
        }
        break;
    }
    default: {
        s32 delta = (s32)((*(s64 *)(gp + 0xf8) - mw->prevTime) / (s64)((*(u32 *)0x800000f8 >> 2) / 1000));
        if (!(mw->flags & 0x80U)) {
            if (msgCheckSkipBtn(spk)) {
                mw->flags |= 4U;
            }
        }
        if (!(mw->flags & 0x10U) && (mw->flags & 4U)) {
            delta *= 100;
        }
        mw->timer += delta;
        break;
    }
    }

    mw->prevTime = *(s64 *)(gp + 0xf8);

    idx = mw->curIdx;
    entry = &mw->entries[idx];
    for (; idx < 0xa00; idx++, entry++) {
        if (entry->time > mw->timer) {
            break;
        }
        switch (entry->cmd) {
        case 0xffff:
            if (mw->callback != NULL) {
                mw->callback(1, spk);
            }
            mw->curIdx = idx;
            return 0;
        case 0xfffe:
            if (entry->arg6 == mw->page) {
                mw->waitState = 1;
                mw->timer = entry->time;
                mw->flags &= ~4U;
                if (mw->callback != NULL) {
                    mw->callback(2, spk);
                }
            }
            break;
        case 0xfffd:
            mw->scrollTarget -= entry->arg8;
            mw->timer = entry->time;
            {
            s32 val = mw->scrollTarget;
            MsgMainWork *m = *(MsgMainWork **)spk;
            if (!(m->flags & 0x400U)) {
                s32 cnt = m->histCount;
                if (cnt < 0x6e) {
                    if (cnt == 0 || ((s32 *)((u8 *)m + cnt * 4 + 0xf044))[-1] != val) {
                        m->hist[m->histCount++].val = val;
                    }
                }
            }
        }
            break;
        case 0xfffc:
            mw->curIdx = idx + 1;
            mw->timer = entry->time;
            mw->flags &= ~4U;
            return 1;
        case 0xfffb:
            if (mw->callback != NULL) {
                mw->callback(4, spk);
            }
            break;
        case 0xfffa:
            mw->voiceIdx = (s32)entry->val;
            break;
        case 0xfff9:
            mw->voiceVol = (s8)entry->val;
            break;
        case 0xfff8:
            break;
        case 0xfff5:
            if (entry->val != 0) {
                mw->flags = (mw->flags | 0x80U) & ~4U;
                mw->timer = entry->time;
            } else {
                mw->flags &= ~0x80U;
            }
            break;
        case 0xfff4:
            break;
        case 0xfff1:
            spsndSFXOn(*(const char **)entry->val);
            break;
        case 0xfff0: {
            MsgVec3 pos;
            pos.x = (f32)entry->arg6;
            pos.y = (f32)entry->arg8;
            pos.z = (f32)entry->argA;
            spsndSFXOn_3D(*(const char **)entry->val, &pos);
            break;
        }
        default:
            if (mw->callback != NULL) {
                mw->callback(5, spk);
            }
            if (entry->val & 0x10U) {
                msgPlayVoiceSfx(spk);
            } else if (entry->val & 8U) {
                MsgMainWork *mw2 = *(MsgMainWork **)spk;
                if (*(s32 *)(mw2->win + 8) != 3) {
                    mw2->unkF250 = 0xf;
                }
                msgPlayVoiceSfx(spk);
            }
            break;
        }
    }

    mw->curIdx = idx;
    if (mw->waitState != 0) {
        return 2;
    }
    return 3;
}

}

extern "C" {
extern u16 kanjiSearch(u16 code);
#define msgKanjiGetWidth(code) (((u16 (*)(u16))kanjiGetWidth)(code))
extern u16 hankakuSearch(s8 code);
extern void iconGetWidthHight(u16 *w, u16 *h, u16 id);
extern const char *spsndGetSFXEntry(const char *name);
extern s32 sscanf(const char *str, const char *fmt, ...);
extern s32 evtGetValue(void *evt, s32 var);
extern u8 SCGetLanguage(void);

typedef struct MsgAnalizeCell {
    u32 attr;
    u16 code;
    s16 x;
    s16 y;
    s16 unkA;
    u32 time;
    f32 scale;
    f32 unk14;
} MsgAnalizeCell;

typedef struct MsgAnalizeWork {
    u8 pad0[0x4];
    u32 flags;
    u8 pad8[0x28];
    u32 time;
    u8 pad34[0x4];
    s32 cellCount;
    MsgAnalizeCell cells[0xa00];
    u8 padF03C[0x1ec];
    s32 unkF228;
    u8 padF22C[0x4];
    u32 savedTime;
    s16 savedX;
    s16 savedY;
    s16 savedPage;
    s16 savedLineY;
    s32 speed;
    s8 selCount;
    s8 selDefault;
    s8 selCancel;
    u8 padF243;
    s16 selWidth;
    s16 selY;
    u8 padF248[0x4];
    u8 *win;
} MsgAnalizeWork;

void msgAnalize(void *work, const char *msg) {
    MsgAnalizeWork *wp = *(MsgAnalizeWork **)work;
    u8 *win = wp->win;
    const char *p = msg;
    char cmd[0x80];
    char arg[0x80];
    u32 attr = 0;
    f32 scale = 1.0f;
    f32 maxScale = 0.0f;
    u32 maxLineW = 0x46;
    s32 centerStart = 0;
    s32 rubyFlag;
    s16 baseY = 0;
    s16 page;
    s16 lineY;
    s16 x;
    s16 y;
    s16 rubyX;
    u32 time;
    s32 speed;
    f32 dynScale;
    MsgAnalizeCell *cell = &wp->cells[wp->cellCount];

    if (*(s32 *)(win + 8) < 0) {
        *(s32 *)(win + 8) = 0;
    }

    page = wp->savedPage;
    time = wp->savedTime;
    lineY = wp->savedLineY;
    x = wp->savedX;
    y = wp->savedY;
    speed = wp->speed;

    switch (*(s32 *)(win + 8)) {
        case 3:
        case 0xd:
        case 0xe:
            switch (*(s32 *)(win + 8)) {
                case 3:
                    ((u8 *)&cell->attr)[0] = 0xff;
                    ((u8 *)&cell->attr)[1] = 0xff;
                    ((u8 *)&cell->attr)[2] = 0xff;
                    ((u8 *)&cell->attr)[3] = 0xff;
                    break;
                case 0xd:
                    ((u8 *)&cell->attr)[0] = 0xff;
                    ((u8 *)&cell->attr)[1] = 0xff;
                    ((u8 *)&cell->attr)[2] = 0xff;
                    ((u8 *)&cell->attr)[3] = 0xff;
                    break;
            }
            cell->code = 0xfff7;
            cell->time = time;
            cell++;
            wp->cellCount++;
            break;
    }

    for (;;) {
        if (wp->cellCount >= 0xa00) {
            __assert2(lbl_803241f0 + 0x14, 0x69f, lbl_803241f0 + 0x9e, lbl_803241f0 + 0xbf, wp->cellCount);
        }

        if (_ismbblead(*p)) {
            u16 code = kanjiSearch(*(const u16 *)p);
            u16 w = msgKanjiGetWidth(code);
            f32 adv;

            cell->code = code;
            cell->x = x;
            cell->y = (s16)(y - (s16)(32.0f * scale));
            cell->scale = scale;
            adv = scale * (f32)(w + 4);
            cell->attr = attr;
            {
                u16 ch = *(const u16 *)p;
                if (ch == 0x8145 || ch == 0x8148 || ch == 0x8149) {
                    cell->attr |= 0x10U;
                } else if (ch != 0x8140 && ch != 0x8151) {
                    cell->attr |= 0x8U;
                }
            }
            if (attr & 1U) {
                cell->unk14 = dynScale;
            }
            if (maxScale < scale) {
                maxScale = scale;
            }
            cell->time = time;
            x += (s16)adv;
            p += 2;
            cell++;
            wp->cellCount++;
            time += speed;
            continue;
        }

        switch (*p) {
            case '\0':
                cell->code = 0xffff;
                cell->time = time;
                if (wp->selWidth == 0) {
                    if (maxLineW < (u32)x) {
                        maxLineW = (u32)x;
                    }
                    wp->selWidth = (s16)(maxLineW + 0x50);
                }
                wp->savedTime = time;
                wp->savedX = x;
                wp->savedY = y;
                wp->savedPage = page;
                wp->savedLineY = lineY;
                return;

            case '\n':
                cell->code = 0xfffb;
                cell->time = time;
                if (maxScale == 0.0f) {
                    maxScale = 1.0f;
                }
                if (wp->flags & 0x10U) {
                    y = (s16)((f32)y - 0.55f * (32.0f * maxScale));
                    lineY = (s16)((f32)lineY - 0.55f * (32.0f * maxScale));
                } else {
                    y = (s16)((f32)y - 32.0f * maxScale);
                    lineY = (s16)((f32)lineY - 32.0f * maxScale);
                }
                p++;
                cell++;
                wp->cellCount++;
                maxScale = 0.0f;
                time += speed;
                if (wp->flags & 0x20U) {
                    s32 idx = wp->selCount;
                    attr &= ~0x000fff00U;
                    wp->selCount = (s8)(idx + 1);
                    attr |= 0x100U << idx;
                    if (wp->selWidth == 0 && maxLineW < (u32)x) {
                        maxLineW = (u32)x;
                    }
                    if (*(s32 *)(win + 8) == 0xf) {
                        ((u8 *)&cell->attr)[0] = 0xff;
                    ((u8 *)&cell->attr)[1] = 0xff;
                    ((u8 *)&cell->attr)[2] = 0xff;
                    ((u8 *)&cell->attr)[3] = 0xff;
                        cell->code = 0xfff7;
                        cell->time = time;
                        cell++;
                        wp->cellCount++;
                    }
                }
                x = 0;
                continue;

            case '<':
                p = msgGetCommand(p + 1, cmd, arg);
                if (strcmp(cmd, lbl_803241f0 + 0xe5) == 0 || strcmp(cmd, lbl_803241f0 + 0xe7) == 0) {
                    cell->code = 0xfffe;
                    cell->x = page;
                    cell->time = time;
                    time += 100;
                    cell++;
                    wp->cellCount++;
                    page++;
                } else if (strcmp(cmd, lbl_803241f0 + 0xeb) == 0) {
                    wp->flags |= 0x800U;
                } else if (strcmp(cmd, lbl_803241f0 + 0xf3) == 0 || strcmp(cmd, lbl_803241f0 + 0xf5) == 0) {
                    if (lineY != 0) {
                        cell->code = 0xfffd;
                        cell->y = (s16)(lineY - 3);
                        y -= 3;
                        cell->time = time;
                        time += 50;
                        cell++;
                        wp->cellCount++;
                        lineY = 0;
                        baseY = (s16)(y - 3);
                    }
                } else if (strcmp(cmd, lbl_803241f0 + 0xff) == 0 || strcmp(cmd, lbl_803241f0 + 0x101) == 0) {
                    cell->code = 0xfffc;
                    cell->time = time;
                    time += 50;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x10b) == 0) {
                    s32 px, py;
                    sscanf(arg, lbl_803241f0 + 0x10f, &px, &py);
                    x = (s16)px;
                    if (py != 999) {
                        lineY = (s16)(-py);
                        y = (s16)(baseY - py);
                    }
                } else if (strcmp(cmd, lbl_803241f0 + 0x114) == 0) {
                    sscanf(arg, lbl_803241f0 + 0x11a, &scale);
                } else if (strcmp(cmd, lbl_803241f0 + 0x11d) == 0) {
                    scale = 1.0f;
                } else if (strcmp(cmd, lbl_803241f0 + 0x124) == 0) {
                    s32 wtime;
                    sscanf(arg, lbl_803241f0 + 0x129, &wtime);
                    time += wtime;
                } else if (strcmp(cmd, lbl_803241f0 + 0x12c) == 0) {
                    sscanf(arg, lbl_803241f0 + 0x129, &speed);
                } else if (strcmp(cmd, lbl_803241f0 + 0x132) == 0) {
                    speed = wp->speed;
                } else if (strcmp(cmd, lbl_803241f0 + 0x139) == 0) {
                    sscanf(arg, lbl_803241f0 + 0x11a, &dynScale);
                    attr |= 1U;
                } else if (strcmp(cmd, lbl_803241f0 + 0x141) == 0) {
                    attr &= ~1U;
                } else if (strcmp(cmd, lbl_803241f0 + 0x14a) == 0) {
                    attr |= 2U;
                } else if (strcmp(cmd, lbl_803241f0 + 0x150) == 0) {
                    attr &= ~2U;
                } else if (strcmp(cmd, lbl_803241f0 + 0x157) == 0) {
                    attr |= 4U;
                } else if (strcmp(cmd, lbl_803241f0 + 0x15c) == 0) {
                    attr &= ~4U;
                } else if (strcmp(cmd, lbl_803241f0 + 0x162) == 0) {
                    sscanf(arg, lbl_803241f0 + 0x166, &cell->attr);
                    cell->code = 0xfff7;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x169) == 0) {
                    cell->attr = 0x1e1414ffU;
                    cell->code = 0xfff7;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x16e) == 0) {
                    cell->attr = 1;
                    cell->code = 0xfff6;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x174) == 0) {
                    cell->attr = 0;
                    cell->code = 0xfff6;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x17b) == 0) {
                    cell->attr = 1;
                    cell->code = 0xfff3;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x180) == 0) {
                    cell->attr = 0;
                    cell->code = 0xfff3;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x186) == 0) {
                    cell->attr = 1;
                    cell->code = 0xfff5;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x18b) == 0) {
                    cell->attr = 0;
                    cell->code = 0xfff5;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x191) == 0) {
                    *(s32 *)(win + 8) = 2;
                    speed = 0;
                    wp->speed = 0;
                } else if (strcmp(cmd, lbl_803241f0 + 0x197) == 0) {
                    *(s32 *)(win + 8) = 3;
                    ((u8 *)&cell->attr)[0] = 0xff;
                    ((u8 *)&cell->attr)[1] = 0xff;
                    ((u8 *)&cell->attr)[2] = 0xff;
                    ((u8 *)&cell->attr)[3] = 0xff;
                    cell->code = 0xfff7;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x19e) == 0) {
                    *(s32 *)(win + 8) = 8;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1a3) == 0) {
                    *(s32 *)(win + 8) = 7;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1a9) == 0) {
                    *(s32 *)(win + 8) = 9;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1b0) == 0) {
                    *(s32 *)(win + 8) = 6;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1b5) == 0) {
                    *(s32 *)(win + 8) = 0xd;
                    ((u8 *)&cell->attr)[0] = 0xff;
                    ((u8 *)&cell->attr)[1] = 0xff;
                    ((u8 *)&cell->attr)[2] = 0xff;
                    ((u8 *)&cell->attr)[3] = 0xff;
                    cell->code = 0xfff7;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1b8) == 0) {
                    *(s32 *)(win + 8) = 4;
                    speed = 0;
                    wp->speed = 0;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1bf) == 0) {
                    *(s32 *)(win + 8) = 1;
                    wp->flags |= 0x10U;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1c5) == 0) {
                    *(s32 *)(win + 8) = 0xa;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1cb) == 0) {
                    *(s32 *)(win + 8) = 0xe;
                    *(u16 *)(win + 2) |= 4U;
                    *(f32 *)(win + 0xc) = -280.0f;
                    *(f32 *)(win + 0x10) = -60.0f;
                    *(f32 *)(win + 0x14) = 560.0f;
                    *(f32 *)(win + 0x18) = 176.0f;
                    ((u8 *)&cell->attr)[0] = 0xff;
                    ((u8 *)&cell->attr)[1] = 0xff;
                    ((u8 *)&cell->attr)[2] = 0xff;
                    ((u8 *)&cell->attr)[3] = 0xff;
                    cell->code = 0xfff7;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                    wp->unkF228 = 3;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1cf) == 0) {
                    if (evtGetValue(NULL, -170000000) >= 0x1a5) {
                        *(s32 *)(win + 8) = 0xc;
                    } else {
                        *(s32 *)(win + 8) = 0xb;
                    }
                } else if (strcmp(cmd, lbl_803241f0 + 0x1d5) == 0) {
                    *(s32 *)(win + 8) = 0xb;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1dc) == 0) {
                    s16 wx, wy, ww, wh;
                    sscanf(arg, lbl_803241f0 + 0x1e1, &wx, &wy, &ww, &wh);
                    *(u16 *)(win + 2) |= 4U;
                    *(f32 *)(win + 0xc) = (f32)wx;
                    *(f32 *)(win + 0x10) = (f32)wy;
                    *(f32 *)(win + 0x14) = (f32)ww;
                    *(f32 *)(win + 0x18) = (f32)wh;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1ee) == 0) {
                    s16 defSel, cancelSel;
                    *(s32 *)(win + 8) = 5;
                    wp->flags |= 0x20U;
                    sscanf(arg, lbl_803241f0 + 0x1e1, &defSel, &cancelSel, &wp->selWidth, &wp->selY);
                    attr |= 0x100U;
                    wp->selDefault = (s8)defSel;
                    wp->selCancel = (s8)cancelSel;
                    wp->selCount = 1;
                    speed = 0;
                } else if (strcmp(cmd, lbl_803241f0 + 0x1f5) == 0) {
                    s16 defSel, cancelSel;
                    *(s32 *)(win + 8) = 0xf;
                    wp->flags |= 0x20U;
                    sscanf(arg, lbl_803241f0 + 0x1e1, &defSel, &cancelSel, &wp->selWidth, &wp->selY);
                    attr |= 0x100U;
                    wp->selDefault = (s8)defSel;
                    wp->selCancel = (s8)cancelSel;
                    wp->selCount = 1;
                    speed = 0;
                    wp->selY = 0x8c;
                    wp->selWidth = 0;
                    ((u8 *)&cell->attr)[0] = 0xff;
                    ((u8 *)&cell->attr)[1] = 0xff;
                    ((u8 *)&cell->attr)[2] = 0xff;
                    ((u8 *)&cell->attr)[3] = 0xff;
                    cell->code = 0xfff7;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x200) == 0) {
                    sscanf(arg, lbl_803241f0 + 0x129, &cell->attr);
                    cell->code = 0xfffa;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x203) == 0) {
                    sscanf(arg, lbl_803241f0 + 0x129, &cell->attr);
                    cell->code = 0xfff9;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x207) == 0) {
                    cell->attr = (u32)spsndGetSFXEntry(arg);
                    cell->code = 0xfff1;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x20d) == 0) {
                    char sfxName[0x40];
                    s16 sx, sy, sz;
                    sscanf(arg, lbl_803241f0 + 0x216, sfxName, &sx, &sy, &sz);
                    if (strlen(sfxName) >= 0x40U) {
                        __assert2(lbl_803241f0 + 0x14, 0x80a, lbl_803241f0 + 0x225, lbl_803241f0 + 0x238, sfxName);
                    }
                    cell->attr = (u32)spsndGetSFXEntry(sfxName);
                    cell->x = sx;
                    cell->y = sy;
                    cell->unkA = sz;
                    cell->code = 0xfff0;
                    cell->time = time;
                    cell++;
                    wp->cellCount++;
                } else if (strcmp(cmd, lbl_803241f0 + 0x258) == 0) {
                    *(u16 *)(win + 2) |= 8U;
                } else if (strcmp(cmd, lbl_803241f0 + 0x260) == 0) {
                    centerStart = wp->cellCount;
                } else if (strcmp(cmd, lbl_803241f0 + 0x267) == 0) {
                    s32 i;
                    s32 off = (420 - x) / 2;
                    for (i = centerStart; i < wp->cellCount; i++) {
                        if (wp->cells[i].code < 0xfff0) {
                            wp->cells[i].x += (s16)off;
                        }
                    }
                    continue;
                } else if (strcmp(cmd, lbl_803241f0 + 0x26f) == 0) {
                    char iconName[0x20];
                    s32 iconId;
                    f32 icScale;
                    s32 offX, offY, advX;
                    s32 isHM = 0;

                    if (arg[0] >= '0' && arg[0] <= '9') {
                        sscanf(arg, lbl_803241f0 + 0x274, &iconId, &icScale, &offX, &offY, &advX);
                    } else {
                        sscanf(arg, lbl_803241f0 + 0x27f, iconName, &icScale, &offX, &offY, &advX);
                        if (strcmp(iconName, lbl_803241f0 + 0x28a) == 0) {
                            isHM = 1;
                        }
                        iconId = msgIconStr2ID(iconName);
                        if (iconId < 0) {
                            iconId = 0;
                        }
                    }

                    if (!isHM) {
                        u16 iw, ih;
                        f32 fx, fy;
                        cell->attr = (u32)iconId;
                        iconGetWidthHight(&iw, &ih, (u16)iconId);
                        cell->code = 0xfff8;
                        fx = (f32)x;
                        cell->x = (s16)((f32)offX + (0.5f * (f32)iw * icScale + fx));
                        fy = (f32)y;
                        cell->y = (s16)((fy - 0.5f * (f32)ih * icScale) - (f32)(s16)(32.0f * scale));
                        cell->unkA = (s16)offY;
                        cell->scale = icScale;
                        cell->time = time;
                        cell++;
                        wp->cellCount++;
                        x = (s16)(fx + ((f32)(iw + 2) * icScale + (f32)advX));
                        time += speed;
                    } else {
                        u16 code;
                        u16 w;
                        s16 cw;
                        if (*(s32 *)(gp + 8) == 0) {
                            code = kanjiSearch(0x94b5);
                        } else {
                            code = hankakuSearch(-0x30);
                        }
                        w = msgKanjiGetWidth(code);
                        cw = (s16)(scale * (f32)(w + 4));
                        cell->code = code;
                        cell->x = x;
                        cell->y = (s16)(y - (s16)(32.0f * scale));
                        cell->scale = scale;
                        cell->attr = attr | 8U;
                        if (attr & 1U) {
                            cell->unk14 = dynScale;
                        }
                        if (maxScale < scale) {
                            maxScale = scale;
                        }
                        cell->time = time;
                        cell++;
                        wp->cellCount++;
                        time += speed;
                        x += cw;
                    }
                } else if (strcmp(cmd, lbl_803241f0 + 0x28d) == 0) {
                    char group[0x20];
                    char anim[0x20];
                    s32 ax, ay, flip;
                    f32 ascale;
                    sscanf(arg, lbl_803241f0 + 0x292, group, anim, &ax, &ay, &ascale, &flip);
                    cell->attr = (u32)animPoseEntry(group, 2);
                    animPoseSetAnim((s32)cell->attr, anim, 1);
                    animPoseSetFlagF0On((s32)cell->attr, 0x60000000U);
                    animPoseSetFlagF0Off((s32)cell->attr, 0x2000U);
                    if (*(s32 *)(lbl_805adf18 + 0x90) != -1) {
                        animPoseSetGXFunc((s32)cell->attr, (void *)msgDispKeyWait_render, 0);
                    }
                    cell->code = 0xfff4;
                    cell->x = (s16)ax;
                    cell->y = (s16)(baseY - ay);
                    cell->scale = ascale;
                    cell->unk14 = (flip == 0) ? 0.0f : 180.0f;
                    cell++;
                    wp->cellCount++;
                    time += speed;
                } else if (strcmp(cmd, lbl_803241f0 + 0x29f) == 0) {
                    if (*(u32 *)(gp + 8) == 1) {
                        const char *str = (SCGetLanguage() == 3) ? (lbl_803241f0 + 0x2aa) : (lbl_803241f0 + 0x2bb);
                        const char *sp = str;
                        u32 i;
                        for (i = 0; i < strlen(str); i++, sp++) {
                            u16 code = hankakuSearch(*sp);
                            u16 w = msgKanjiGetWidth(code);
                            f32 adv;
                            cell->code = code;
                            cell->x = x;
                            cell->y = (s16)(y - (s16)(32.0f * scale));
                            cell->scale = scale;
                            adv = scale * (f32)(w + 2);
                            cell->attr = attr;
                            if (*p != ' ') {
                                cell->attr |= 8U;
                            }
                            if (attr & 1U) {
                                cell->unk14 = dynScale;
                            }
                            if (maxScale < scale) {
                                maxScale = scale;
                            }
                            cell->time = time;
                            x += (s16)adv;
                            cell++;
                            wp->cellCount++;
                            time += speed;
                        }
                    }
                } else if (strcmp(cmd, lbl_803241f0 + 0x2c6) == 0) {
                    if (*(s32 *)(wp->win + 8) != 1) {
                        rubyX = x;
                    }
                } else if (cmd[0] == 'R' || (cmd[0] == '/' && cmd[0] == 0x2f72)) {
                    rubyFlag = (cmd[0] == 'R') ? 1 : 2;
                    if (*(s32 *)(wp->win + 8) == 1) {
                        continue;
                    }
                    {
                        const char *rp = cmd + rubyFlag;
                        s32 len = (s32)strlen(rp) / 2;
                        s32 i;
                        u16 totalW = 0;
                        s16 rx;
                        for (i = 0; i < len; i++, rp += 2) {
                            u16 code = kanjiSearch(*(const u16 *)rp);
                            u16 w = msgKanjiGetWidth(code);
                            totalW += (u16)(0.55f * (scale * (f32)(w + 4)));
                        }
                        totalW = (u16)((f32)totalW - 0.55f * (4.0f * scale));
                        rx = (s16)(0.5f * (((f32)(rubyX + x) - 4.0f * scale) - (f32)totalW));
                        rp = cmd + rubyFlag;
                        for (i = 0; i < len; i++, rp += 2) {
                            u16 code = kanjiSearch(*(const u16 *)rp);
                            u16 w = msgKanjiGetWidth(code);
                            f32 adv = 0.55f * (scale * (f32)(w + 4));
                            cell->code = code;
                            cell->x = rx;
                            cell->y = y;
                            cell->scale = 0.55f * scale;
                            cell->attr = attr;
                            if (attr & 1U) {
                                cell->unk14 = dynScale;
                            }
                            cell->time = 0;
                            rx += (s16)adv;
                            cell++;
                            wp->cellCount++;
                        }
                    }
                    continue;
                }
                if (*p == '\n') {
                    p++;
                }
                continue;

            default: {
                u16 code;
                u16 w;
                f32 adv;
                if (*(s32 *)(gp + 8) == 0 && *p >= '0' && *p <= '9') {
                    code = kanjiSearch((u16)(*p + 0x821f));
                } else {
                    code = hankakuSearch(*p);
                }
                w = msgKanjiGetWidth(code);
                cell->code = code;
                cell->x = x;
                cell->y = (s16)(y - (s16)(32.0f * scale));
                cell->scale = scale;
                adv = scale * (f32)(w + 2);
                cell->attr = attr;
                if (*p != ' ') {
                    cell->attr |= 8U;
                }
                if (attr & 1U) {
                    cell->unk14 = dynScale;
                }
                if (maxScale < scale) {
                    maxScale = scale;
                }
                cell->time = time;
                x += (s16)adv;
                p++;
                cell++;
                wp->cellCount++;
                time += speed;
                continue;
            }
        }
    }
}
}
