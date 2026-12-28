#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct WinMgrEntry {
    u32 flags;
    s32 state;
    s32 timer;
    u8 unk0C[0xc];
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    u8 unk28[4];
    s32 param;
    s32 priority;
} WinMgrEntry;

typedef struct WinMgrWork {
    s32 count;
    WinMgrEntry* entries;
} WinMgrWork;

typedef struct WinMgrSubItem {
    u16 unk00;
    u16 pad02;
    s32 animId;
    u32 unk08;
} WinMgrSubItem;

typedef struct WinMgrSelect {
    u32 flags0;
    u32 flags4;
    u8 unk08[8];
    s32 index;
    u8 unk14[0x10];
    s32 winCount;
    s32 winIds[4];
    WinMgrSubItem* items;
    s32 itemCount;
    s32 unk40;
} WinMgrSelect;

extern WinMgrWork* lbl_805adf48;

extern void* memset(void* dst, s32 val, u32 size);
extern void* __memAlloc(s32 heap, u32 size);
extern void __memFree(s32 heap, void* ptr);
extern void animPoseRelease(s32 id);

void winMgrInit(void);
void winmgrReInit(void);
void winMgrSetParam(s32 id, s32 param);
void winMgrOpen(s32 id);
void winMgrCloseAutoDelete(s32 id);
u32 winMgrAction(s32 id);
void winMgrSetSize(s32 id, s32 x, s32 y, s32 w, s32 h);
void winMgrSetPriority(s32 id, s32 priority);
s32 func_8003c8a8(WinMgrSelect* sel);
void func_8003c90c(WinMgrSelect* sel);
s32 func_8003c9d0(WinMgrSelect* sel);

void winMgrInit(void) {
    lbl_805adf48->count = 0x20;
    lbl_805adf48->entries = (WinMgrEntry*)__memAlloc(0, (u32)(lbl_805adf48->count * (s32)sizeof(WinMgrEntry)));
}

void winmgrReInit(void) {
    memset(lbl_805adf48->entries, 0, (u32)(lbl_805adf48->count * (s32)sizeof(WinMgrEntry)));
}

void winMgrSetParam(s32 id, s32 param) {
    WinMgrEntry* e = &lbl_805adf48->entries[id];
    if (e->flags & 1) {
        e->param = param;
    }
}

void winMgrOpen(s32 id) {
    WinMgrEntry* e = &lbl_805adf48->entries[id];
    if (e->flags & 1) {
        e->state = 10;
        e->timer = 0;
    }
}

void winMgrCloseAutoDelete(s32 id) {
    WinMgrEntry* e = &lbl_805adf48->entries[id];
    if (e->flags & 1) {
        e->state = 20;
        e->timer = 0;
        e->flags |= 8;
    }
}

u32 winMgrAction(s32 id) {
    return (lbl_805adf48->entries[id].flags >> 2) & 1;
}

void winMgrSetSize(s32 id, s32 x, s32 y, s32 w, s32 h) {
    WinMgrEntry* e = &lbl_805adf48->entries[id];
    if (e->flags & 1) {
        e->x = x;
        e->y = y;
        e->w = w;
        e->h = h;
    }
}

void winMgrSetPriority(s32 id, s32 priority) {
    WinMgrEntry* e = &lbl_805adf48->entries[id];
    if (e->flags & 1) {
        e->priority = priority;
    }
}

s32 func_8003c8a8(WinMgrSelect* sel) {
    if (!(sel->flags4 & 0x1000)) {
        return 0;
    }
    if (sel->flags4 & 0x2000) {
        return -1;
    }
    if (sel->unk40 != 0 && sel->index == 0 && (sel->flags0 & 1)) {
        return -1;
    }
    return sel->items[sel->index].unk00;
}

void func_8003c90c(WinMgrSelect* sel) {
    s32 i;
    for (i = 0; i < sel->winCount; i++) {
        lbl_805adf48->entries[sel->winIds[i]].flags &= ~1U;
    }
    for (i = 0; i < sel->itemCount; i++) {
        if (sel->items[i].animId != -1) {
            animPoseRelease(sel->items[i].animId);
        }
    }
    __memFree(0, sel->items);
    __memFree(0, sel);
}

s32 func_8003c9d0(WinMgrSelect* sel) {
    return sel->index;
}

typedef struct { u8 r, g, b, a; } WinColor;

extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void windowDispGX2_Waku_col(f32 mtx[3][4], s32 mode, WinColor col, f32 x, f32 y, f32 w, f32 h, f32 r);
extern void gxsubInit(void);
extern void gxsubDrawLineSquare(s32 mode, WinColor col, f32 x, f32 y, f32 w, f32 h);
extern u8 lbl_805af870;
extern u8 lbl_805af871;
extern u8 lbl_805af872;
extern u8 lbl_805af874;
extern u8 lbl_805af875;
extern u8 lbl_805af876;

void winMgrDisp(s32 camId, u8 *entry);
void winMgrDisp(s32 camId, u8 *entry) {
    f32 mtx[3][4];
    u8 *desc;
    (void)camId;

    PSMTXScale(mtx, *(f32 *)(entry + 0x10), *(f32 *)(entry + 0x10), *(f32 *)(entry + 0x10));
    desc = *(u8 **)(entry + 0x28);
    windowDispGX2_Waku_col(mtx, 0, (WinColor){desc[0x1c], desc[0x1d], desc[0x1e], (u8)*(u32 *)(entry + 0xc)},
                           (f32)*(s32 *)(entry + 0x18), (f32)*(s32 *)(entry + 0x1c),
                           (f32)*(s32 *)(entry + 0x20), (f32)*(s32 *)(entry + 0x24), 20.0f);
    gxsubInit();
    gxsubDrawLineSquare(0x10, (WinColor){0, 0, 0, (u8)(0xff - (u8)*(u32 *)(entry + 0xc))},
                        (f32)*(s32 *)(entry + 0x18), (f32)*(s32 *)(entry + 0x1c),
                        (f32)*(s32 *)(entry + 0x20) * *(f32 *)(entry + 0x10),
                        (f32)*(s32 *)(entry + 0x24) * *(f32 *)(entry + 0x10));

    switch (*(s32 *)(*(u8 **)(entry + 0x28) + 4)) {
        case 0:
            break;
        case 1:
            windowDispGX2_Waku_col(mtx, 0, (WinColor){lbl_805af870, lbl_805af871, lbl_805af872, (u8)*(u32 *)(entry + 0xc)},
                                   (f32)(*(s32 *)(entry + 0x18) + (*(s32 *)(entry + 0x20) - 150) / 2),
                                   (f32)(*(s32 *)(entry + 0x1c) + 14),
                                   150.0f, 28.0f, 8.0f);
            gxsubInit();
            gxsubDrawLineSquare(0x10, (WinColor){0, 0, 0, (u8)(0xff - (u8)*(u32 *)(entry + 0xc))},
                                (f32)(*(s32 *)(entry + 0x18) + (*(s32 *)(entry + 0x20) - 150) / 2),
                                (f32)(*(s32 *)(entry + 0x1c) + 14),
                                150.0f * *(f32 *)(entry + 0x10),
                                28.0f * *(f32 *)(entry + 0x10));
            break;
        case 2:
            windowDispGX2_Waku_col(mtx, 0, (WinColor){lbl_805af874, lbl_805af875, lbl_805af876, (u8)*(u32 *)(entry + 0xc)},
                                   (f32)(*(s32 *)(entry + 0x18) + (*(s32 *)(entry + 0x20) - 200) / 2),
                                   (f32)(*(s32 *)(entry + 0x1c) + 14),
                                   200.0f, 28.0f, 8.0f);
            gxsubInit();
            gxsubDrawLineSquare(0x10, (WinColor){0, 0, 0, (u8)(0xff - (u8)*(u32 *)(entry + 0xc))},
                                (f32)(*(s32 *)(entry + 0x18) + (*(s32 *)(entry + 0x20) - 200) / 2),
                                (f32)(*(s32 *)(entry + 0x1c) + 14),
                                200.0f * *(f32 *)(entry + 0x10),
                                28.0f * *(f32 *)(entry + 0x10));
            break;
    }

    {
        void (*cb)(u8 *) = *(void (**)(u8 *))(*(u8 **)(entry + 0x28) + 0x24);
        if (cb != NULL) {
            cb(entry);
        }
    }
}


typedef struct WinGXColor {
    u8 r, g, b, a;
} WinGXColor;
extern const char *msgSearch(const char *name);
extern u16 FontGetMessageWidthLine(const char *msg, u16 *lines);
extern void PSMTXTrans(void *mtx, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const void *a, const void *b, void *ab);
extern void FontDrawStart(void);
extern void FontDrawColor(WinGXColor col);
extern void FontDrawMessageMtx(void *mtx, const char *msg);

extern const char lbl_80326468[];
void func_8003e954(u8 *entry);
void func_8003e954(u8 *entry) {
    const char *msg = msgSearch(lbl_80326468 + 0x1e2);
    WinGXColor col = {0, 0, 0, 0xff};
    u16 lines;
    f32 w;
    f32 transMtx[3][4];
    f32 scaleMtx[3][4];

    if (*(s32 *)(entry + 0xc) == 0) {
        return;
    }
    col.a = (u8)*(s32 *)(entry + 0xc);
    w = (f32)FontGetMessageWidthLine(msg, &lines);
    if (w > (f32)(*(s32 *)(entry + 0x20) - 0x1e)) {
        PSMTXScale(scaleMtx, (f32)(*(s32 *)(entry + 0x20) - 0x1e) / w, 1.0f, 1.0f);
        w = (f32)(*(s32 *)(entry + 0x20) - 0x1e);
    } else {
        PSMTXScale(scaleMtx, 1.0f, 1.0f, 1.0f);
    }
    PSMTXTrans(transMtx,
               (f32)(*(s32 *)(entry + 0x18) + (u16)(s32)(((f32)*(s32 *)(entry + 0x20) - w) / 2.0f)),
               (f32)(*(s32 *)(entry + 0x1c) - (*(s32 *)(entry + 0x24) - (lines + 1) * 0x18) / 2),
               0.0f);
    PSMTXConcat(transMtx, scaleMtx, transMtx);
    FontDrawStart();
    FontDrawColor(col);
    FontDrawMessageMtx(transMtx, msg);
}


extern u8 *gp;
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 step, s32 maxStep);

void winMgrSeq(u8 *entry);
void winMgrSeq(u8 *entry) {
    *(u32 *)(entry + 0) |= 4;
    switch (*(s32 *)(*(u8 **)(entry + 0x28))) {
    case 0:
    switch (*(s32 *)(entry + 4)) {
        case 0:
            *(u32 *)(entry + 0) &= ~4;
            break;
        case 10:
            *(u32 *)(entry + 0) |= 2;
            *(f32 *)(entry + 0x10) = intplGetValue(0xb, 0.0f, 1.0f, *(s32 *)(entry + 8), (*(s32 *)(gp + 4) * 8) / 60);
            *(s32 *)(entry + 0xc) = 0;
            *(s32 *)(entry + 8) += 1;
            if (*(s32 *)(entry + 8) > (*(s32 *)(gp + 4) * 8) / 60) {
                *(s32 *)(entry + 8) = 0;
                *(s32 *)(entry + 4) = 11;
            }
            break;
        case 11:
            *(f32 *)(entry + 0x10) = 1.0f;
            *(s32 *)(entry + 0xc) = (u8)(s32)intplGetValue(0xb, 0.0f, 255.0f, *(s32 *)(entry + 8), (*(s32 *)(gp + 4) * 8) / 60);
            *(s32 *)(entry + 8) += 1;
            if (*(s32 *)(entry + 8) > (*(s32 *)(gp + 4) * 8) / 60) {
                *(s32 *)(entry + 8) = 0;
                *(s32 *)(entry + 4) = 0;
            }
            break;
        case 20:
            *(f32 *)(entry + 0x10) = 1.0f;
            *(s32 *)(entry + 0xc) = (u8)(s32)intplGetValue(0xb, 255.0f, 0.0f, *(s32 *)(entry + 8), (*(s32 *)(gp + 4) * 8) / 60);
            *(s32 *)(entry + 8) += 1;
            if (*(s32 *)(entry + 8) > (*(s32 *)(gp + 4) * 8) / 60) {
                *(s32 *)(entry + 8) = 0;
                *(s32 *)(entry + 4) = 21;
            }
            break;
        case 21:
            *(f32 *)(entry + 0x10) = intplGetValue(0xb, 1.0f, 0.0f, *(s32 *)(entry + 8), (*(s32 *)(gp + 4) * 8) / 60);
            *(s32 *)(entry + 0xc) = 0;
            *(s32 *)(entry + 8) += 1;
            if (*(s32 *)(entry + 8) > (*(s32 *)(gp + 4) * 8) / 60) {
                *(s32 *)(entry + 4) = 0;
                *(u32 *)(entry + 0) &= ~2;
                if (*(u32 *)(entry + 0) & 8) {
                    *(u32 *)(entry + 0) &= ~1;
                }
            }
            break;
    }
    }
}


extern void dispEntry(s32 cameraId, s32 renderMode, f32 order, void *callback, void *param);

void winMgrMain(void);
void winMgrMain(void) {
    u8 *entry = (u8 *)lbl_805adf48->entries;
    s32 i;
    for (i = 0; i < lbl_805adf48->count; i++, entry += 0x34) {
        if (*(u32 *)(entry + 0) & 1) {
            void (*cb)(void *);
            winMgrSeq(entry);
            cb = *(void (**)(void *))(*(u8 **)(entry + 0x28) + 0x20);
            if (cb != NULL) {
                cb(entry);
            }
            if (*(u32 *)(entry + 0) & 2) {
                dispEntry(*(s32 *)(*(u8 **)(entry + 0x28) + 8), 4,
                          (f32)(*(s32 *)(entry + 0x30) + 0x12c), (void *)winMgrDisp, entry);
            }
        }
    }
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern void __assert2(const char *, s32, const char *, const char *, ...);

s32 winMgrEntry(u8 *desc);

s32 winMgrEntry(u8 *desc) {
    u8 *p = *(u8 **)((u8 *)lbl_805adf48 + 4);
    s32 i;
    for (i = 0; i < *(s32 *)lbl_805adf48; i++, p += 0x34) {
        if (!(*(u32 *)p & 1U)) {
            break;
        }
    }
    if (i >= *(s32 *)lbl_805adf48) {
        __assert2(lbl_80326468, 0xf7, lbl_80326468 + 9, lbl_80326468 + 0x15);
    }
    *(u32 *)p = 0;
    *(u32 *)p |= 1U;
    *(s32 *)(p + 4) = 0;
    *(s32 *)(p + 8) = 0;
    *(u8 **)(p + 0x28) = desc;
    *(s32 *)(p + 0x18) = *(s32 *)(desc + 0xc);
    *(s32 *)(p + 0x1c) = *(s32 *)(desc + 0x10);
    *(s32 *)(p + 0x20) = *(s32 *)(desc + 0x14);
    *(s32 *)(p + 0x24) = *(s32 *)(desc + 0x18);
    *(s32 *)(p + 0x30) = 0;
    *(f32 *)(p + 0x10) = 0.0f;
    *(s32 *)(p + 0xc) = 0;
    *(s32 *)(p + 0x2c) = 0;
    return i;
}


extern u8 *pouchGetPtr(void);
extern s32 sprintf(char *dst, const char *fmt, ...);
extern char *strcpy(char *dst, const char *src);
extern s32 pausewinEntry(s32, s32, s32, void *, void *, void *, s32, void *, f32, f32, f32, f32);
extern void pausewinMsgBoxInit(void);
extern void pausewinMsgBoxMain(void);
extern void pausewinMsgBoxDisp(void);
extern void pausewinMsgBoxDelete(void);
extern s32 evtGetValue(void *evt, s32 expr);
extern void *pausewinGetEntry(s32 id);
extern const char *msgSearchNoFallback(const char *key);
extern void pausewinSetMessage(void *pwin, s32 a, const char *msg);
extern void pausewinAppear(s32 id);
extern u8 lbl_80406e98[];
extern u8 itemDataTable[];

typedef struct WinSelectItem {
    u16 id;
    s32 unk4;
    u32 unk8;
} WinSelectItem;

typedef struct WinDescRaw {
    u8 data[0x28];
} WinDescRaw;

typedef struct WinSelectDescTbl {
    u16 count;
    u16 pad;
    u8 *descs;
} WinSelectDescTbl;

typedef struct WinSelectWork {
    u32 flags;          /* 0x00 */
    s32 unk04;          /* 0x04 */
    s32 type;           /* 0x08 */
    s32 unk0c;          /* 0x0c */
    s32 sel;            /* 0x10 */
    s32 unk14;          /* 0x14 */
    f32 x;              /* 0x18 */
    f32 y;              /* 0x1c */
    f32 z;              /* 0x20 */
    s32 winCount;       /* 0x24 */
    s32 winIds[3];      /* 0x28 */
    s32 pauseWinId;     /* 0x34 */
    WinSelectItem *items; /* 0x38 */
    s32 itemCount;      /* 0x3c */
    s32 extraItem;      /* 0x40 */
    s32 tabIdx;         /* 0x44 */
    s32 numTabs;        /* 0x48 */
    s32 tabs[8];        /* 0x4c */
} WinSelectWork;

static inline void winMgrSetParam_inline(s32 id, void *param) {
    u8 *ent = *(u8 **)((u8 *)lbl_805adf48 + 4) + id * 0x34;
    if (*(u32 *)ent & 1U) {
        *(void **)(ent + 0x2c) = param;
    }
}

static inline void winMgrSetSize_inline(s32 id, s32 x, s32 y, s32 w, s32 h) {
    u8 *ent = *(u8 **)((u8 *)lbl_805adf48 + 4) + id * 0x34;
    if (*(u32 *)ent & 1U) {
        *(s32 *)(ent + 0x18) = x;
        *(s32 *)(ent + 0x1c) = y;
        *(s32 *)(ent + 0x20) = w;
        *(s32 *)(ent + 0x24) = h;
    }
}

static inline void winmgr_assert(bool cond, const char *file, s32 line, const char *fn, const char *msg) {
    if (!cond) {
        __assert2(file, line, fn, msg);
    }
}

void *func_8003bc78(s32 type, s32 extraItem, u32 flags);

void *func_8003bc78(s32 type, s32 extraItem, u32 flags) {
    char msgBuf[128];
    u8 *firstDesc;
    WinSelectWork *w;
    s32 tblIdx;
    WinDescRaw *desc;
    s32 i;
    void *pwin;
    s32 firstId;
    u8 *itemInfo;

    pouchGetPtr();
    w = (WinSelectWork *)__memAlloc(0, 0x6c);
    memset(w, 0, 0x6c);
    w->type = type;
    w->sel = 0;
    w->unk14 = 0;
    w->y = 0.0f;
    w->x = 0.0f;
    w->z = 0.0f;
    w->extraItem = extraItem;
    w->flags = flags;
    w->unk04 = 0;

    tblIdx = type;
    if (type < 0) {
        tblIdx = 0;
    }
    {
        WinSelectDescTbl *tblEntry = &((WinSelectDescTbl *)lbl_80406e98)[tblIdx];
        desc = (WinDescRaw *)tblEntry->descs;
        w->winCount = tblEntry->count;
        for (i = 0; i < w->winCount; i++) {
            w->winIds[i] = winMgrEntry((u8 *)(desc++));
            winMgrSetParam_inline(w->winIds[i], w);
        }
        firstDesc = tblEntry->descs;
    }
    w->x = (f32)*(s32 *)(firstDesc + 0xc);
    w->y = (f32)(*(s32 *)(firstDesc + 0x10) - 0x36);
    w->pauseWinId = pausewinEntry(
        1, 0, 0,
        (void *)pausewinMsgBoxInit,
        (void *)pausewinMsgBoxMain,
        (void *)pausewinMsgBoxDisp,
        0,
        (void *)pausewinMsgBoxDelete,
        -262.0f, -120.0f, 524.0f, 80.0f
    );

    switch (w->type) {
        case 0: {
            w->items = (WinSelectItem *)__memAlloc(0, 0x18c);
            memset(w->items, 0, 0x18c);
            w->itemCount = 0;
            if (extraItem != 0) {
                w->items[w->itemCount].id = (u16)extraItem;
                w->items[w->itemCount++].unk4 = -1;
            }
            for (i = 0; i < 0x20; i++) {
                u16 id = ((u16 *)(pouchGetPtr() + 0x20))[i];
                if (id != 0) {
                    w->items[w->itemCount].id = id;
                    w->items[w->itemCount++].unk4 = -1;
                }
            }
            break;
        }
        case 1:
        case 2:
        case 3: {
            w->items = (WinSelectItem *)__memAlloc(0, 0x84);
            memset(w->items, 0, 0x84);
            w->itemCount = 0;
            if (extraItem != 0) {
                w->items[w->itemCount].id = (u16)extraItem;
                w->items[w->itemCount++].unk4 = -1;
            }
            for (i = 0; i < 10; i++) {
                u16 id = ((u16 *)(pouchGetPtr() + 0x60))[i];
                if (id != 0) {
                    w->items[w->itemCount].id = id;
                    w->items[w->itemCount++].unk4 = -1;
                }
            }
            break;
        }
        case 4: {
            w->items = (WinSelectItem *)__memAlloc(0, 0x18c);
            memset(w->items, 0, 0x18c);
            w->itemCount = 0;
            if (extraItem != 0) {
                w->items[w->itemCount].id = (u16)extraItem;
                w->items[w->itemCount++].unk4 = -1;
            }
            for (i = 0; i < 0x20; i++) {
                u16 id = ((u16 *)(pouchGetPtr() + 0x74))[i];
                if (id != 0) {
                    w->items[w->itemCount].id = id;
                    w->items[w->itemCount++].unk4 = -1;
                }
            }
            break;
        }
        case 5: {
            w->items = (WinSelectItem *)__memAlloc(0, 0xc0c);
            memset(w->items, 0, 0xc0c);
            w->itemCount = 0;
            for (i = 0; i < 0x100; i++) {
                if (pouchGetPtr()[0x20c + i] != 0) {
                    w->items[w->itemCount].id = (u16)(i + 0x11a);
                    w->items[w->itemCount++].unk4 = -1;
                }
            }
            break;
        }
        case 6: {
            w->items = (WinSelectItem *)__memAlloc(0, 0xc0c);
            memset(w->items, 0, 0xc0c);
            w->itemCount = 0;
            for (i = 0; i < 0x100; i++) {
                if (pouchGetPtr()[0x10c + i] != 0) {
                    w->items[w->itemCount].id = (u16)(i + 0x11a);
                    w->items[w->itemCount++].unk4 = -1;
                }
            }
            for (s32 ii = 0; ii < w->itemCount - 1; ii++) {
                for (s32 jj = ii + 1; jj < w->itemCount; jj++) {
                    if (*(u16 *)(itemDataTable + w->items[ii].id * 0x2c + 0x2a) > *(u16 *)(itemDataTable + w->items[jj].id * 0x2c + 0x2a)) {
                        WinSelectItem tmp;
                        tmp.id = w->items[ii].id;
                        tmp.unk4 = w->items[ii].unk4;
                        tmp.unk8 = w->items[ii].unk8;
                        w->items[ii] = w->items[jj];
                        w->items[jj] = tmp;
                    }
                }
            }
            break;
        }
        case 7: {
            w->tabIdx = 0;
            w->tabs[0] = 0x38;
            w->numTabs = 1;
            if (evtGetValue(NULL, -129999427) != 0) {
                w->tabs[w->numTabs++] = 0x39;
            }
            if (evtGetValue(NULL, -129999426) != 0) {
                w->tabs[w->numTabs++] = 0x3a;
            }
            if (evtGetValue(NULL, -129999425) != 0) {
                w->tabs[w->numTabs++] = 0x3b;
            }
            if (evtGetValue(NULL, -129999424) != 0) {
                w->tabs[w->numTabs++] = 0x3c;
            }
            if (evtGetValue(NULL, -129999423) != 0) {
                w->tabs[w->numTabs++] = 0x3d;
            }
            if (evtGetValue(NULL, -129999422) != 0) {
                w->tabs[w->numTabs++] = 0x3e;
            }
            for (i = w->numTabs; i < 8; i++) {
                w->tabs[i] = 0;
            }
            w->items = (WinSelectItem *)__memAlloc(0, 0x720);
            memset(w->items, 0, 0x720);
            w->itemCount = 0;
            for (i = 0; i < 0x97; i++) {
                u16 id = (u16)(i + 0x41);
                u16 cat = *(u16 *)(itemDataTable + id * 0x2c + 0x28);
                if (cat != 0) {
                    if ((w->tabIdx == 0 && cat == 1) || (cat == w->tabs[w->tabIdx] - 0x37)) {
                        w->items[w->itemCount].id = id;
                        w->items[w->itemCount++].unk4 = -1;
                    }
                }
            }
            for (s32 ii = 0; ii < w->itemCount - 1; ii++) {
                for (s32 jj = ii + 1; jj < w->itemCount; jj++) {
                    if (*(u16 *)(itemDataTable + w->items[ii].id * 0x2c + 0x2a) > *(u16 *)(itemDataTable + w->items[jj].id * 0x2c + 0x2a)) {
                        WinSelectItem tmp;
                        tmp.id = w->items[ii].id;
                        tmp.unk4 = w->items[ii].unk4;
                        tmp.unk8 = w->items[ii].unk8;
                        w->items[ii] = w->items[jj];
                        w->items[jj] = tmp;
                    }
                }
            }
            break;
        }
        default: {
            if (type < 0) {
                s32 *list = (s32 *)type;
                s32 n = 0;
                s32 allocSize;
                s32 idx;
                while (list[n++] != -1) {
                }
                if (flags & 0x400U) {
                    n /= 2;
                }
                allocSize = (n + 1) * 0xc;
                w->items = (WinSelectItem *)__memAlloc(0, (u32)allocSize);
                memset(w->items, 0, (u32)allocSize);
                w->itemCount = 0;
                if (extraItem != 0) {
                    w->items[w->itemCount].id = (u16)extraItem;
                    w->items[w->itemCount++].unk4 = -1;
                }
                idx = 0;
                while (list[idx] != -1) {
                    w->items[w->itemCount].id = (u16)list[idx++];
                    if (flags & 0x400U) {
                        w->items[w->itemCount].unk8 = (u16)list[idx++];
                    }
                    w->items[w->itemCount++].unk4 = -1;
                }
            }
            {
                s32 ok = 1;
                if (!(type < 0)) {
                    ok = 0;
                }
                if (!ok) {
                    __assert2(lbl_80326468, 0x313, lbl_80326468 + 0x2e, lbl_80326468 + 0x42);
                }
            }
            break;
        }
    }

    if (w->itemCount < 8) {
        winMgrSetSize_inline(
            w->winIds[0],
            *(s32 *)(firstDesc + 0xc),
            *(s32 *)(firstDesc + 0x10),
            *(s32 *)(firstDesc + 0x14),
            (s32)((f32)*(s32 *)(firstDesc + 0x18) - 25.0f * (f32)(8 - w->itemCount))
        );
    }

    pwin = pausewinGetEntry(w->pauseWinId);
    firstId = w->items[w->sel].id;
    itemInfo = itemDataTable + firstId * 0x2c;
    if (w->type == 7) {
        sprintf(msgBuf, lbl_80326468 + 0x4b, *(const char **)(itemInfo + 0x14));
        if (msgSearchNoFallback(msgBuf) == NULL) {
            sprintf(msgBuf, lbl_80326468 + 0x52, *(const char **)(itemInfo + 0x14));
            if (msgSearchNoFallback(msgBuf) == NULL) {
                strcpy(msgBuf, *(const char **)(itemInfo + 0x14));
            }
        }
        pausewinSetMessage(pwin, 0, msgBuf);
    } else if (firstId >= 0x11a) {
        pausewinSetMessage(pwin, 0, lbl_80326468 + 0x58);
    } else {
        pausewinSetMessage(pwin, firstId, NULL);
    }
    pausewinAppear(w->pauseWinId);
    return w;
}


void func_8003e5e0(u8 *arg);

void func_8003e5e0(u8 *arg) {
    u8 *w = *(u8 **)(arg + 0x2c);
    WinGXColor col = { 0, 0, 0, 0xff };
    const char *msg;
    u16 lines;
    f32 msgW;
    f32 transMtx[3][4];
    f32 scaleMtx[3][4];

    if (*(s32 *)(arg + 0xc) == 0) {
        return;
    }
    col.a = (u8)*(s32 *)(arg + 0xc);
    switch (*(s32 *)(w + 8)) {
        case 7:
            msg = msgSearch(lbl_80326468 + 0x135);
            break;
        case 2:
            msg = msgSearch(lbl_80326468 + 0x141);
            break;
        case 3:
            msg = msgSearch(lbl_80326468 + 0x155);
            break;
        case 4:
            msg = msgSearch(lbl_80326468 + 0x169);
            break;
        default:
            if (*(u32 *)w & 0x100U) {
                msg = msgSearch(lbl_80326468 + 0x17d);
            } else if (*(u32 *)w & 0x8U) {
                msg = msgSearch(lbl_80326468 + 0x191);
            } else if (*(u32 *)w & 0x4U) {
                msg = msgSearch(lbl_80326468 + 0x1a5);
            } else if (*(u32 *)w & 0x200U) {
                msg = msgSearch(lbl_80326468 + 0x1b9);
            } else {
                msg = msgSearch(lbl_80326468 + 0x1ce);
            }
            break;
    }
    msgW = (f32)FontGetMessageWidthLine(msg, &lines);
    if (msgW > (f32)(*(s32 *)(arg + 0x20) - 0x1e)) {
        PSMTXScale(scaleMtx, (f32)(*(s32 *)(arg + 0x20) - 0x1e) / msgW, 1.0f, 1.0f);
        msgW = (f32)(*(s32 *)(arg + 0x20) - 0x1e);
    } else {
        PSMTXScale(scaleMtx, 1.0f, 1.0f, 1.0f);
    }
    PSMTXTrans(
        transMtx,
        (f32)(*(s32 *)(arg + 0x18) + (u16)(((f32)*(s32 *)(arg + 0x20) - msgW) / 2.0f)),
        (f32)(*(s32 *)(arg + 0x1c) - (*(s32 *)(arg + 0x24) - (lines + 1) * 0x18) / 2),
        0.0f
    );
    PSMTXConcat(transMtx, scaleMtx, transMtx);
    FontDrawStart();
    FontDrawColor(col);
    FontDrawMessageMtx(transMtx, msg);
    {
        u8 *desc = *(u8 **)(arg + 0x28);
        s32 addH = lines * 0x16;
        winMgrSetSize(*(s32 *)(w + 0x2c), *(s32 *)(arg + 0x18), *(s32 *)(desc + 0x10) + addH / 2, *(s32 *)(arg + 0x20), *(s32 *)(desc + 0x18) + addH);
    }
}


extern u32 wpadGetButtonsHeldRepeat(s32 chan);
extern u32 wpadGetButtonsPressed(s32 chan);
extern void pausewinDelete(s32 id);
extern void spsndSFXOn(const char * name);

void func_8003c9d8(u8 * arg);
void func_8003c9d8(u8 * arg) {
    WinSelectWork * w = *(WinSelectWork **)(arg + 0x2c);
    u32 held = wpadGetButtonsHeldRepeat(0);
    u32 pressed = wpadGetButtonsPressed(0);

    switch (w->unk0c) {
        case 0: {
            s32 i;
            for (i = 0; i < w->winCount; i++) {
                winMgrOpen(w->winIds[i]);
            }
            w->unk0c++;
            break;
        }
        case 1: {
            if (!(lbl_805adf48->entries[w->winIds[0]].flags & 4)) {
                s32 prevSel = w->sel;
                if (held & 1U) {
                    w->sel++;
                } else if (held & 2U) {
                    w->sel--;
                } else if (w->type == 6) {
                    if (held & 8U) {
                        w->sel -= 8;
                        w->unk14 -= 8;
                        if (w->unk14 < 0) {
                            w->unk14 = 0;
                        }
                        if (w->sel < 0) {
                            w->sel = 0;
                            w->unk14 = 0;
                        }
                    } else if (held & 4U) {
                        w->sel += 8;
                        w->unk14 += 8;
                        if (w->unk14 > w->itemCount - 8) {
                            w->unk14 = w->itemCount - 8;
                        }
                        if (w->sel > w->itemCount - 1) {
                            w->sel = w->itemCount - 1;
                            w->unk14 = w->itemCount - 8;
                            if (w->unk14 < 0) {
                                w->unk14 = 0;
                            }
                        }
                    }
                } else if (w->type == 7) {
                    s32 prevTab = w->tabIdx;
                    if (held & 8U) {
                        w->tabIdx--;
                        if (w->tabIdx < 0) {
                            w->tabIdx = w->numTabs - 1;
                        }
                    } else if (held & 4U) {
                        w->tabIdx++;
                        if (w->tabIdx >= w->numTabs) {
                            w->tabIdx = 0;
                        }
                    }
                    if (prevTab != w->tabIdx) {
                        s32 i;
                        s32 ii, jj;
                        void * pwin;
                        u8 * itemInfo;
                        char msgBuf[0x80];
                        w->itemCount = 0;
                        for (i = 0; i < 0x97; i++) {
                            u16 id = (u16)(i + 0x41);
                            u16 cat = *(u16 *)(itemDataTable + id * 0x2c + 0x28);
                            if (cat != 0 && ((w->tabIdx == 0 && cat == 1) || cat == w->tabs[w->tabIdx] - 0x37)) {
                                w->items[w->itemCount].id = id;
                                w->items[w->itemCount++].unk4 = -1;
                                if (w->itemCount < 8) {
                                    u8 * desc = *(u8 **)(arg + 0x28);
                                    winMgrSetSize_inline(
                                        w->winIds[0],
                                        *(s32 *)(desc + 0xc),
                                        *(s32 *)(desc + 0x10),
                                        *(s32 *)(desc + 0x14),
                                        (s32)((f32)*(s32 *)(desc + 0x18) - 25.0f * (f32)(8 - w->itemCount))
                                    );
                                } else {
                                    u8 * desc = *(u8 **)(arg + 0x28);
                                    winMgrSetSize_inline(
                                        w->winIds[0],
                                        *(s32 *)(desc + 0xc),
                                        *(s32 *)(desc + 0x10),
                                        *(s32 *)(desc + 0x14),
                                        *(s32 *)(desc + 0x18)
                                    );
                                }
                            }
                        }
                        if (w->sel == 0) {
                            spsndSFXOn(lbl_80326468 + 0x6d);
                        }
                        w->sel = 0;
                        w->unk14 = 0;
                        w->z = 0.0f;
                        for (ii = 0; ii < w->itemCount - 1; ii++) {
                            for (jj = ii + 1; jj < w->itemCount; jj++) {
                                if (*(u16 *)(itemDataTable + w->items[ii].id * 0x2c + 0x2a) > *(u16 *)(itemDataTable + w->items[jj].id * 0x2c + 0x2a)) {
                                    WinSelectItem tmp;
                                    tmp = w->items[ii];
                                    w->items[ii] = w->items[jj];
                                    w->items[jj] = tmp;
                                }
                            }
                        }
                        pwin = pausewinGetEntry(w->pauseWinId);
                        itemInfo = itemDataTable + w->items[w->sel].id * 0x2c;
                        sprintf(msgBuf, lbl_80326468 + 0x4b, *(const char **)(itemInfo + 0x14));
                        if (msgSearchNoFallback(msgBuf) == NULL) {
                            sprintf(msgBuf, lbl_80326468 + 0x52, *(const char **)(itemInfo + 0x14));
                            if (msgSearchNoFallback(msgBuf) == NULL) {
                                strcpy(msgBuf, *(const char **)(itemInfo + 0x14));
                            }
                        }
                        pausewinSetMessage(pwin, 0, msgBuf);
                    }
                }

                if (pressed & 0x100U) {
                    if (w->type != 7) {
                        w->unk0c++;
                        if (w->itemCount == 0) {
                            w->unk04 |= 0x2000;
                            spsndSFXOn(lbl_80326468 + 0x87);
                        } else {
                            spsndSFXOn(lbl_80326468 + 0x9a);
                        }
                    }
                } else if ((pressed & 0x200U) && (w->flags & 1U)) {
                    w->unk04 |= 0x2000;
                    w->unk0c++;
                }

                if (w->sel >= w->itemCount) {
                    if (held & 1U) {
                        w->sel = 0;
                        w->unk14 = 0;
                    } else {
                        w->sel--;
                    }
                }
                if (w->sel < 0) {
                    if (held & 2U) {
                        w->sel = w->itemCount - 1;
                        if (w->itemCount - 8 > 0) {
                            w->unk14 = w->itemCount - 8;
                        }
                    } else {
                        w->sel++;
                    }
                }

                if (prevSel < w->sel) {
                    if (w->sel - w->unk14 > 5 && w->unk14 < w->itemCount - 8) {
                        w->unk14++;
                    }
                } else if (prevSel > w->sel) {
                    if (w->sel - w->unk14 < 2 && w->unk14 > 0) {
                        w->unk14--;
                    }
                }

                if (prevSel != w->sel) {
                    void * pwin = pausewinGetEntry(w->pauseWinId);
                    s32 id = w->items[w->sel].id;
                    u8 * itemInfo = itemDataTable + id * 0x2c;
                    if (w->type == 7) {
                        char msgBuf[0x80];
                        sprintf(msgBuf, lbl_80326468 + 0x4b, *(const char **)(itemInfo + 0x14));
                        if (msgSearchNoFallback(msgBuf) == NULL) {
                            sprintf(msgBuf, lbl_80326468 + 0x52, *(const char **)(itemInfo + 0x14));
                            if (msgSearchNoFallback(msgBuf) == NULL) {
                                strcpy(msgBuf, *(const char **)(itemInfo + 0x14));
                            }
                        }
                        pausewinSetMessage(pwin, 0, msgBuf);
                    } else if (id >= 0x11a) {
                        pausewinSetMessage(pwin, 0, lbl_80326468 + 0x58);
                    } else {
                        pausewinSetMessage(pwin, id, NULL);
                    }
                    spsndSFXOn(lbl_80326468 + 0x6d);
                }

                w->z += (25.0f * (f32)w->unk14 - w->z) / 6.0f;
                w->x += ((f32)*(s32 *)(arg + 0x18) - w->x) / 6.0f;
                w->y += (((f32)(*(s32 *)(arg + 0x1c) - 0x36) - 25.0f * (f32)(w->sel - w->unk14)) - w->y) / 6.0f;
            }
            break;
        }
        case 2: {
            s32 i;
            if (w->unk04 & 0x2000) {
                spsndSFXOn(lbl_80326468 + 0xaf);
            }
            for (i = 0; i < w->winCount; i++) {
                WinMgrEntry* e = &lbl_805adf48->entries[w->winIds[i]];
                if (e->flags & 1) {
                    e->state = 20;
                    e->timer = 0;
                }
            }
            pausewinDelete(w->pauseWinId);
            w->unk0c++;
            break;
        }
        case 3:
            if (!(lbl_805adf48->entries[w->winIds[0]].flags & 4)) {
                w->unk04 |= 0x1000;
                w->unk0c++;
            }
            break;
        case 4:
            break;
    }
}

typedef struct WinVec3 {
    f32 x;
    f32 y;
    f32 z;
} WinVec3;

extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, WinGXColor color);
extern void GXGetScissor(u32* left, u32* top, u32* wd, u32* ht);
extern void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
extern void animPoseSetAnim(s32 id, const char* anim, s32 forceReset);
extern void animPoseMain(s32 id);
extern void animPoseDrawMtx(s32 id, void* mtx, s32 mode, f32 rotY, f32 scale);
extern void iconDispGxCol(void* mtx, s32 flags, u16 iconId, WinGXColor color);
extern void iconDispGx2(void* mtx, s32 flags, u16 iconId);
extern void iconDispGx(WinVec3* pos, s32 flags, f32 scale, u16 iconId);
extern u16 FontGetMessageWidth(const char* msg);
extern void gxsubDrawLine(WinVec3* p0, WinVec3* p1, s32 width, WinGXColor color);
extern void PSMTXRotRad(void* mtx, char axis, f32 rad);

static const f32 lbl_winmgr_arrow_bounce[20] = {
    0.0f, 0.25f, 0.5f, 0.75f, 1.0f, 1.25f, 1.5f, 1.75f, 2.0f, 2.25f,
    2.5f, 2.75f, 3.0f, 3.25f, 3.5f, 3.75f, 4.0f, 3.0f, 2.0f, 1.0f
};

void func_8003d2ac(WinMgrEntry* entry);
void func_8003d2ac(WinMgrEntry* entry) {
    u8* sel = (u8*)entry->param;
    u32 left, top, wd, ht;
    WinGXColor black = {0x00, 0x00, 0x00, 0xff};
    WinGXColor white = {0xff, 0xff, 0xff, 0xff};
    u8* pouch = pouchGetPtr();
    s32 alpha = *(s32*)((u8*)entry + 0xc);
    f32 nameXOfs = 0.0f;
    f32 ofs;
    s32 i;
    char buf[0x20];
    f32 mtx[3][4];
    f32 scale[3][4];
    f32 bobMtx[3][4];
    f32 rotMtx[3][4];
    const char* msg;

    if (alpha == 0) {
        return;
    }

    black.a = (u8)alpha;
    white.a = (u8)alpha;
    {
        WinGXColor fogCol = {0xff, 0xff, 0xff, 0xff};
        GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fogCol);
    }

    GXGetScissor(&left, &top, &wd, &ht);
    GXSetScissor((u32)(entry->x + 304), (u32)(274 - entry->y), (u32)entry->w, (u32)(entry->h - 50));

    ofs = 0.0f;
    for (i = 0; i < *(s32*)(sel + 0x3c); i++) {
        f32 py = *(f32*)(sel + 0x20) + (ofs + ((f32)(entry->y - 44) - 25.0f * (f32)i));
        if ((f32)entry->y < py - 32.0f || (f32)(entry->y - entry->h) > py + 32.0f) {
            continue;
        }
        if (*(s32*)(sel + 0x40) != 0) {
            ofs = 0.0f;
        }

        PSMTXTrans(mtx, (f32)(entry->x + 25), (*(f32*)(sel + 0x20) + (ofs + ((f32)(entry->y - 44) - 25.0f * (f32)i))) - 14.0f, 0.0f);
        PSMTXScale(scale, 0.6f, 0.6f, 1.0f);
        PSMTXConcat(mtx, scale, mtx);

        if ((*(WinMgrSubItem**)(sel + 0x38))[i].animId != -1) {
            PSMTXTrans(scale, 0.0f, 5.0f, 0.0f);
            PSMTXConcat(scale, mtx, mtx);
            animPoseSetAnim((*(WinMgrSubItem**)(sel + 0x38))[i].animId, lbl_80326468 + 0xc3, 0);
            animPoseMain((*(WinMgrSubItem**)(sel + 0x38))[i].animId);
            animPoseDrawMtx((*(WinMgrSubItem**)(sel + 0x38))[i].animId, mtx, 1, 0.0f, 3.0f);
            animPoseDrawMtx((*(WinMgrSubItem**)(sel + 0x38))[i].animId, mtx, 2, 0.0f, 3.0f);
            animPoseDrawMtx((*(WinMgrSubItem**)(sel + 0x38))[i].animId, mtx, 3, 0.0f, 3.0f);
        } else {
            u16 iconId = *(u16*)(itemDataTable + (*(WinMgrSubItem**)(sel + 0x38))[i].unk00 * 0x2c + 4);
            if (iconId != 0x1b6) {
                iconDispGxCol(mtx, 0x10, iconId, white);
            }
        }

        switch (*(s32*)(sel + 8)) {
            case 5: {
                f32 tw;
                sprintf(buf, lbl_80326468 + 0xc7,
                        *(s32*)(gp + 8) == 0 ? (lbl_80326468 + 0xce) : (lbl_80326468 + 0xd1),
                        *(u8*)(pouch + (*(WinMgrSubItem**)(sel + 0x38))[i].unk00 + 0xf2));
                f32 maxW = 30.0f;
                tw = (f32)FontGetMessageWidth(buf);
                if (tw > maxW) {
                    PSMTXScale(scale, maxW / tw, 0.5f, 0.5f);
                    tw = maxW;
                } else {
                    PSMTXScale(scale, 1.0f, 0.5f, 0.5f);
                }
                PSMTXTrans(mtx, (f32)(entry->x + 67) - tw, *(f32*)(sel + 0x20) + (ofs + ((f32)(entry->y - 42) - 25.0f * (f32)i)), 0.0f);
                PSMTXConcat(mtx, scale, mtx);
                FontDrawStart();
                FontDrawColor(black);
                FontDrawMessageMtx(mtx, buf);
                nameXOfs = 15.0f;
                break;
            }
            case 6: {
                f32 tw;
                sprintf(buf, lbl_80326468 + 0xc7,
                        *(s32*)(gp + 8) == 0 ? (lbl_80326468 + 0xce) : (lbl_80326468 + 0xd1),
                        *(u8*)(pouch + (*(WinMgrSubItem**)(sel + 0x38))[i].unk00 - 0xe));
                f32 maxW = 30.0f;
                tw = (f32)FontGetMessageWidth(buf);
                if (tw > maxW) {
                    PSMTXScale(scale, maxW / tw, 0.5f, 0.5f);
                    tw = maxW;
                } else {
                    PSMTXScale(scale, 1.0f, 0.5f, 0.5f);
                }
                PSMTXTrans(mtx, (f32)(entry->x + 67) - tw, *(f32*)(sel + 0x20) + (ofs + ((f32)(entry->y - 42) - 25.0f * (f32)i)), 0.0f);
                PSMTXConcat(mtx, scale, mtx);
                FontDrawStart();
                FontDrawColor(black);
                FontDrawMessageMtx(mtx, buf);
                nameXOfs = 15.0f;
                break;
            }
        }

        msg = msgSearch(*(const char**)(itemDataTable + (*(WinMgrSubItem**)(sel + 0x38))[i].unk00 * 0x2c + 0x10));
        PSMTXTrans(mtx, (f32)(entry->x + 60) + nameXOfs, *(f32*)(sel + 0x20) + (ofs + ((f32)(entry->y - 32) - 25.0f * (f32)i)), 0.0f);
        {
            f32 mw = (f32)FontGetMessageWidth(msg);
            f32 maxW = (((f32)entry->w - 60.0f) - 50.0f) - nameXOfs;
            if (mw > maxW) {
                PSMTXScale(scale, maxW / mw, 1.0f, 1.0f);
            } else {
                PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
            }
        }
        PSMTXConcat(mtx, scale, mtx);
        FontDrawStart();
        FontDrawColor(black);
        FontDrawMessageMtx(mtx, msg);

        if (*(s32*)(sel + 8) == 2 || *(s32*)(sel + 8) == 6) {
            f32 pw;
            sprintf(buf, lbl_80326468 + 0xd3, *(u16*)(itemDataTable + (*(WinMgrSubItem**)(sel + 0x38))[i].unk00 * 0x2c + 0x1a));
            f32 maxW = 30.0f;
            pw = (f32)FontGetMessageWidth(buf);
            if (pw > maxW) {
                PSMTXScale(scale, maxW / pw, 1.0f, 1.0f);
                pw = maxW;
            } else {
                PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
            }
            PSMTXTrans(mtx, ((f32)(entry->x + entry->w) - 10.0f) - pw, *(f32*)(sel + 0x20) + (ofs + ((f32)(entry->y - 32) - 25.0f * (f32)i)), 0.0f);
            PSMTXConcat(mtx, scale, mtx);
            FontDrawStart();
            FontDrawColor(black);
            FontDrawMessageMtx(mtx, buf);
        } else if (*(u32*)(sel + 0) & 0x10e) {
            f32 pw;
            sprintf(buf, lbl_80326468 + 0xd3, *(u16*)(itemDataTable + (*(WinMgrSubItem**)(sel + 0x38))[i].unk00 * 0x2c + 0x18));
            f32 maxW = 30.0f;
            pw = (f32)FontGetMessageWidth(buf);
            if (pw > maxW) {
                PSMTXScale(scale, maxW / pw, 1.0f, 1.0f);
                pw = maxW;
            } else {
                PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
            }
            PSMTXTrans(mtx, ((f32)(entry->x + entry->w) - 10.0f) - pw, *(f32*)(sel + 0x20) + (ofs + ((f32)(entry->y - 32) - 25.0f * (f32)i)), 0.0f);
            PSMTXConcat(mtx, scale, mtx);
            FontDrawStart();
            FontDrawColor(black);
            FontDrawMessageMtx(mtx, buf);
        } else if (*(u32*)(sel + 0) & 0x400) {
            f32 pw;
            sprintf(buf, lbl_80326468 + 0xd3, (*(WinMgrSubItem**)(sel + 0x38))[i].unk08);
            f32 maxW = 30.0f;
            pw = (f32)FontGetMessageWidth(buf);
            if (pw > maxW) {
                PSMTXScale(scale, maxW / pw, 1.0f, 1.0f);
                pw = maxW;
            } else {
                PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
            }
            PSMTXTrans(mtx, ((f32)(entry->x + entry->w) - 10.0f) - pw, *(f32*)(sel + 0x20) + (ofs + ((f32)(entry->y - 32) - 25.0f * (f32)i)), 0.0f);
            PSMTXConcat(mtx, scale, mtx);
            FontDrawStart();
            FontDrawColor(black);
            FontDrawMessageMtx(mtx, buf);
        }
    }

    if (*(s32*)(sel + 0x40) != 0) {
        s32 k;
        gxsubInit();
        for (k = 2; k < 30; k++) {
            WinVec3 p2 = {0.0f, 0.0f, 0.0f};
            p2.x = (f32)(entry->x + k * entry->w / 31 + 4);
            p2.y = ((f32)(entry->y - 32) - 25.0f) + *(f32*)(sel + 0x20);
            WinVec3 p1 = {0.0f, 0.0f, 0.0f};
            p1.x = (f32)(entry->x + k * entry->w / 31);
            p1.y = ((f32)(entry->y - 32) - 25.0f) + *(f32*)(sel + 0x20);
            gxsubDrawLine(&p1, &p2, 6, black);
        }
    }

    GXSetScissor(left, top, wd, ht);

    switch (*(s32*)(sel + 8)) {
        case 7: {
            const char* cookTitles[8] = {
                "cooknavi_00", "cooknavi_01", "cooknavi_02", "cooknavi_03",
                "cooknavi_04", "cooknavi_05", "cooknavi_06", "cooknavi_07"
            };
            msg = msgSearch(cookTitles[*(s32*)(sel + 0x4c + *(s32*)(sel + 0x44) * 4) - 0x38]);
            break;
        }
        default:
            if (*(u32*)(sel + 0) & 0x100) {
                msg = msgSearch(lbl_80326468 + 0xd6);
            } else if (*(u32*)(sel + 0) & 8) {
                msg = msgSearch(lbl_80326468 + 0xe9);
            } else if (*(u32*)(sel + 0) & 4) {
                msg = msgSearch(lbl_80326468 + 0xfc);
            } else if (*(u32*)(sel + 0) & 0x400) {
                msg = msgSearch(lbl_80326468 + 0x10f);
            } else {
                msg = msgSearch(lbl_80326468 + 0x122);
            }
            break;
    }

    {
        f32 maxW = 120.0f;
        f32 tw = (f32)FontGetMessageWidth(msg);
        if (tw > maxW) {
            PSMTXScale(scale, maxW / tw, 1.0f, 1.0f);
            tw = maxW;
        } else {
            PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
        }
        PSMTXTrans(mtx, ((f32)entry->w - tw) * 0.5f + (f32)entry->x, (f32)(entry->y + 14), 0.0f);
        PSMTXConcat(mtx, scale, mtx);
        FontDrawStart();
        FontDrawColor(white);
        FontDrawMessageMtx(mtx, msg);
    }

    if (*(s32*)(sel + 8) == 2 || (*(u32*)(sel + 0) & 0x10e)) {
        PSMTXTrans(mtx, (f32)(entry->x + entry->w) - 25.0f, (f32)(entry->y - 12), 0.0f);
        PSMTXScale(scale, 0.3f, 0.3f, 0.3f);
        PSMTXConcat(mtx, scale, mtx);
        iconDispGx2(mtx, 0x10, 0x97);
    } else if (*(u32*)(sel + 0) & 0x400) {
        PSMTXTrans(mtx, (f32)(entry->x + entry->w) - 25.0f, (f32)(entry->y - 22), 0.0f);
        PSMTXScale(scale, 0.8f, 0.8f, 0.8f);
        PSMTXConcat(mtx, scale, mtx);
        iconDispGx2(mtx, 0x10, 0x18b);
    }

    if (*(s32*)(sel + 0x3c) > 8) {
        PSMTXTrans(bobMtx, 0.0f, lbl_winmgr_arrow_bounce[*(u32*)(gp + 0x14) % 20], 0.0f);
        if (*(s32*)(sel + 0x14) != 0) {
            PSMTXTrans(mtx, (f32)entry->w * 0.5f + (f32)entry->x, (f32)(entry->y - 20), 0.0f);
            PSMTXRotRad(rotMtx, 'z', 3.1415927f);
            PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
            PSMTXConcat(mtx, rotMtx, mtx);
            PSMTXConcat(mtx, bobMtx, mtx);
            PSMTXConcat(mtx, scale, mtx);
            iconDispGxCol(mtx, 0x4010, 0x14e, white);
        }
        if (*(s32*)(sel + 0x14) != *(s32*)(sel + 0x3c) - 8) {
            PSMTXTrans(mtx, (f32)entry->w * 0.5f + (f32)entry->x, (f32)(entry->y - entry->h), 0.0f);
            PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
            PSMTXConcat(mtx, bobMtx, mtx);
            PSMTXConcat(mtx, scale, mtx);
            iconDispGxCol(mtx, 0x4010, 0x14e, white);
        }
    }

    if (*(s32*)(sel + 0x48) > 1) {
        f32 bobMtx2[3][4];
        f32 rotMtx2[3][4];
        PSMTXTrans(bobMtx2, 0.0f, lbl_winmgr_arrow_bounce[*(u32*)(gp + 0x14) % 20], 0.0f);
        PSMTXTrans(mtx, ((f32)entry->w * 0.5f + (f32)entry->x) - 120.0f, (f32)entry->y, 0.0f);
        PSMTXRotRad(rotMtx2, 'z', -1.5707964f);
        PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
        PSMTXConcat(mtx, rotMtx2, mtx);
        PSMTXConcat(mtx, bobMtx2, mtx);
        PSMTXConcat(mtx, scale, mtx);
        iconDispGxCol(mtx, 0x4010, 0x14e, white);

        PSMTXTrans(mtx, 120.0f + ((f32)entry->w * 0.5f + (f32)entry->x), (f32)entry->y, 0.0f);
        PSMTXRotRad(rotMtx2, 'z', 1.5707964f);
        PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
        PSMTXConcat(mtx, rotMtx2, mtx);
        PSMTXConcat(mtx, bobMtx2, mtx);
        PSMTXConcat(mtx, scale, mtx);
        iconDispGxCol(mtx, 0x4010, 0x14e, white);
    }

    {
        WinVec3 cursorPos = {0.0f, 0.0f, 1.0f};
        cursorPos.x = *(f32*)(sel + 0x18);
        cursorPos.y = *(f32*)(sel + 0x1c);
        iconDispGx(&cursorPos, 0x14, 1.0f, 0xb3);
    }
}
}
