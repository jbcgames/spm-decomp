#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct TabEntry {
    u8 enabled;
    u8 pad01[3];
    s32 id;
    s32 unk08;
} TabEntry;

typedef struct TabWork {
    TabEntry* entries;
    s32 count;
    s32 cursor;
    s32 unk0C;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    s32 winId;
} TabWork;

typedef struct CharPixlItemWinWork {
    u16 flags;
    u8 unk02[0x42];
    TabWork charTab;
    TabWork pixlTab;
    TabWork itemTab;
    s32 openCount;
} CharPixlItemWinWork;

typedef struct PouchCharInfo {
    u8 unk00;
    u8 pad01;
    u16 id;
} PouchCharInfo;

extern CharPixlItemWinWork* lbl_805ae0f8;

extern void* memset(void* dst, s32 val, u32 size);
extern void* __memAlloc(s32 heap, u32 size);
extern void __memFree(s32 heap, void* ptr);
extern void pausewinMsgBoxInit(void* p);
extern void pausewinMsgBoxMain(void* p);
extern void pausewinMsgBoxDisp(void* p);
extern void pausewinMsgBoxDelete(void* p);
extern void func_80198874(void* a, TabWork* tab);
extern void dispTab(void* a, TabWork* tab, s32 type);
extern PouchCharInfo* pouchGetCharInfo(s32 idx);
extern u8* marioGetPtr(void);
extern u8* pouchGetPtr(void);
extern u32 func_800e1058(void);

void charPixlItemWinInit(void);
void charPixlItemWinReInit(void);
s32 charPixlItemWinIsClosed(void);
s32 charPixlItemWinGetNextWindow(void);
void func_80196004(s32* outIdx, s32* outId);
void initCharTab(s32 winId);
void func_801969dc(void* a);
void dispCharTab(void* a);
void deleteCharTab(void);
void func_80197544(void* a);
void dispPixlTab(void* a);
void deletePixlTab(void);
void initItemTab(s32 winId);
void func_80198238(void* a);
void dispItemTab(void* a);
void deleteItemTab(void);
void func_80198290(void* p);
void func_80198294(void* p);
void func_801982ac(void* p);
void func_801982b0(void* p);
void func_801982b4(u8* p);
void func_801982c0(void);
void func_801984f0(void);

void charPixlItemWinInit(void) {
    memset(lbl_805ae0f8, 0, sizeof(CharPixlItemWinWork));
}

void charPixlItemWinReInit(void) {
    memset(lbl_805ae0f8, 0, sizeof(CharPixlItemWinWork));
}

s32 charPixlItemWinIsClosed(void) {
    return lbl_805ae0f8->openCount == 0;
}

s32 charPixlItemWinGetNextWindow(void) {
    u16 f = lbl_805ae0f8->flags;
    if (f & 0x8000) {
        return -1;
    }
    if (f & 0x0800) {
        return -2;
    }
    if (f & 0x1000) {
        return 1;
    }
    if (f & 0x2000) {
        return 2;
    }
    return (f & 0x4000) ? 3 : 0;
}

void func_80196004(s32* outIdx, s32* outId) {
    TabWork* tab;
    CharPixlItemWinWork* wp = lbl_805ae0f8;
    if (wp->flags & 0x1000) {
        tab = &wp->charTab;
    } else if (wp->flags & 0x2000) {
        tab = &wp->pixlTab;
    } else if (wp->flags & 0x4000) {
        tab = &wp->itemTab;
    }
    *outIdx = tab->cursor;
    *outId = tab->entries[tab->cursor].id;
}

void initCharTab(s32 winId) {
    TabWork* tab = &lbl_805ae0f8->charTab;
    s32 i;
    memset(tab, 0, sizeof(TabWork));
    tab->entries = (TabEntry*)__memAlloc(1, 5 * sizeof(TabEntry));
    memset(tab->entries, 0, 5 * sizeof(TabEntry));
    tab->count = 0;
    for (i = 0; i < 4; i++) {
        PouchCharInfo* info = pouchGetCharInfo(i);
        s32 id = info->id;
        if (id != 0) {
            if (id - 0xd8 == *(s8*)(marioGetPtr() + 0x38)) {
                tab->cursor = tab->count;
            }
            tab->entries[tab->count].enabled = info->unk00;
            tab->entries[tab->count].id = id;
            tab->entries[tab->count].unk08 = 0;
            tab->count++;
        }
    }
    tab->unk0C = 0;
    tab->unk10 = 0.0f;
    tab->unk18 = 0.0f;
    tab->unk14 = 0.0f;
    tab->winId = winId;
}

void func_801969dc(void* a) {
    func_80198874(a, &lbl_805ae0f8->charTab);
}

void dispCharTab(void* a) {
    dispTab(a, &lbl_805ae0f8->charTab, 0);
}

void deleteCharTab(void) {
    __memFree(1, lbl_805ae0f8->charTab.entries);
    lbl_805ae0f8->openCount--;
}

void func_80197544(void* a) {
    func_80198874(a, &lbl_805ae0f8->pixlTab);
}

void dispPixlTab(void* a) {
    dispTab(a, &lbl_805ae0f8->pixlTab, 1);
}

void deletePixlTab(void) {
    __memFree(1, lbl_805ae0f8->pixlTab.entries);
    lbl_805ae0f8->openCount--;
}

void initItemTab(s32 winId) {
    TabWork* tab = &lbl_805ae0f8->itemTab;
    u8* mp = marioGetPtr();
    s32 i;
    memset(tab, 0, sizeof(TabWork));
    tab->entries = (TabEntry*)__memAlloc(1, 11 * sizeof(TabEntry));
    memset(tab->entries, 0, 11 * sizeof(TabEntry));
    tab->count = 0;
    for (i = 0; i < 10; i++) {
        s32 id = *(u16*)(pouchGetPtr() + 0x60 + i * 2);
        if (id != 0) {
            tab->entries[tab->count].enabled = 1;
            if (*(u32*)mp & 0x02000000U) {
                tab->entries[tab->count].enabled = 0;
            }
            if ((id >= 0x46 && id < 0x49) || id == 0x56) {
                if (func_800e1058() & 0x400U) {
                    tab->entries[tab->count].enabled = 0;
                }
            }
            tab->entries[tab->count].id = id;
            tab->count++;
        }
    }
    tab->cursor = 0;
    tab->unk0C = 0;
    tab->unk10 = 0.0f;
    tab->unk18 = 0.0f;
    tab->unk14 = 0.0f;
    tab->winId = winId;
}

void func_80198238(void* a) {
    func_80198874(a, &lbl_805ae0f8->itemTab);
}

void dispItemTab(void* a) {
    dispTab(a, &lbl_805ae0f8->itemTab, 2);
}

void deleteItemTab(void) {
    __memFree(1, lbl_805ae0f8->itemTab.entries);
    lbl_805ae0f8->openCount--;
}

void func_80198290(void* p) {
    pausewinMsgBoxInit(p);
}

void func_80198294(void* p) {
    if (!(lbl_805ae0f8->flags & 0xf800)) {
        pausewinMsgBoxMain(p);
    }
}

void func_801982ac(void* p) {
    pausewinMsgBoxDisp(p);
}

void func_801982b0(void* p) {
    pausewinMsgBoxDelete(p);
}

void func_801982b4(u8* p) {
    *(s32*)(p + 0x54) = 0;
}

void func_801982c0(void) {
}

void func_801984f0(void) {
}


typedef struct DispTabColor {
    u8 r, g, b, a;
} DispTabColor;

extern u8 *gp;
extern f32 lbl_80337370[];
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXRotRad(f32 mtx[3][4], char axis, f32 rad);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 ab[3][4]);
extern u8 *pausewinGetTpl(void);
extern void gxsubInit_Tpl(void *tpl);
extern void gxsubDrawTextureMtx(s32 texId, const f32 mtx[3][4], DispTabColor col);
extern u8 *pausewinGetEntry(s32 winId);

void dispTab(void *a, TabWork *tab, s32 tabIdx) {
    u8 *win = (u8 *)a;
    f32 mtxMain[3][4];
    f32 mtxScale[3][4];
    f32 mtxRot[3][4];
    f32 mtxBounce[3][4];
    f32 mtxShift[3][4];
    DispTabColor col = {0xff, 0xff, 0xff, 0xff};
    u8 *tabWin;

    col.a = (u8)*(s32 *)(win + 0x34);
    PSMTXTrans(mtxBounce, 0.0f, lbl_80337370[*(u32 *)(gp + 0x14) % 20U], 0.0f);
    PSMTXTrans(mtxShift, 0.0f, -5.0f, 0.0f);

    if (tab->count > 8) {
        if (tab->unk0C != 0) {
            PSMTXTrans(mtxMain, *(f32 *)(win + 0x04) + *(f32 *)(win + 0x0c) / 2.0f, *(f32 *)(win + 0x08) - 20.0f, 0.0f);
            PSMTXRotRad(mtxRot, 'z', 3.1415927410125732f);
            PSMTXScale(mtxScale, 0.6f, 0.6f, 0.6f);
            PSMTXConcat(mtxMain, mtxRot, mtxMain);
            PSMTXConcat(mtxMain, mtxBounce, mtxMain);
            PSMTXConcat(mtxMain, mtxScale, mtxMain);
            gxsubInit_Tpl(*(void **)*(void **)(pausewinGetTpl() + 0xa4));
            gxsubDrawTextureMtx(0x19, mtxMain, col);
        }
        if (tab->unk0C != tab->count - 8) {
            PSMTXTrans(mtxMain, *(f32 *)(win + 0x04) + *(f32 *)(win + 0x0c) / 2.0f, *(f32 *)(win + 0x08) - *(f32 *)(win + 0x10), 0.0f);
            PSMTXScale(mtxScale, 0.6f, 0.6f, 0.6f);
            PSMTXConcat(mtxMain, mtxBounce, mtxMain);
            PSMTXConcat(mtxMain, mtxScale, mtxMain);
            gxsubInit_Tpl(*(void **)*(void **)(pausewinGetTpl() + 0xa4));
            gxsubDrawTextureMtx(0x19, mtxMain, col);
        }
    }

    tabWin = pausewinGetEntry(((s32 *)lbl_805ae0f8)[tabIdx + 1]);
    col.a = (u8)((s32)col.a >> 1);

    PSMTXTrans(mtxMain, (*(f32 *)(tabWin + 0x04) + *(f32 *)(tabWin + 0x0c)) + 10.0f - 5.0f, *(f32 *)(tabWin + 0x08) - *(f32 *)(tabWin + 0x10) / 2.0f, 0.0f);
    PSMTXRotRad(mtxRot, 'z', 1.5707963705062866f);
    PSMTXScale(mtxScale, 0.6f, 0.6f, 0.6f);
    PSMTXConcat(mtxMain, mtxRot, mtxMain);
    PSMTXConcat(mtxMain, mtxBounce, mtxMain);
    PSMTXConcat(mtxMain, mtxShift, mtxMain);
    PSMTXConcat(mtxMain, mtxScale, mtxMain);
    gxsubInit_Tpl(*(void **)*(void **)(pausewinGetTpl() + 0xa4));
    gxsubDrawTextureMtx(0x19, mtxMain, col);

    PSMTXTrans(mtxMain, (*(f32 *)(tabWin + 0x04) - 10.0f) - 5.0f, *(f32 *)(tabWin + 0x08) - *(f32 *)(tabWin + 0x10) / 2.0f, 0.0f);
    PSMTXRotRad(mtxRot, 'z', 4.71238899230957f);
    PSMTXScale(mtxScale, 0.6f, 0.6f, 0.6f);
    PSMTXConcat(mtxMain, mtxRot, mtxMain);
    PSMTXConcat(mtxMain, mtxBounce, mtxMain);
    PSMTXConcat(mtxMain, mtxShift, mtxMain);
    PSMTXConcat(mtxMain, mtxScale, mtxMain);
    gxsubInit_Tpl(*(void **)*(void **)(pausewinGetTpl() + 0xa4));
    gxsubDrawTextureMtx(0x19, mtxMain, col);
}


typedef struct CpGXColor {
    u8 r, g, b, a;
} CpGXColor;
extern const char *msgSearch(const char *name);
extern u16 FontGetMessageWidth(const char *msg);
extern void FontDrawStart_alpha(u8 alpha);
extern void FontDrawColor(CpGXColor col);
extern void FontDrawMessageMtx(void *mtx, const char *msg);

extern const char lbl_803373c0[];
void func_801982c4(u8 *entry);
void func_801982c4(u8 *entry) {
    const char *title;
    f32 w, maxW;
    f32 transMtx[3][4];
    f32 scaleMtx[3][4];

    if (*(const char **)(entry + 0x54) == NULL) {
        return;
    }

    title = msgSearch(lbl_803373c0 + 0x78);
    w = 0.8f * (f32)FontGetMessageWidth(title);
    maxW = *(f32 *)(entry + 0xc) - 30.0f;
    if (w > maxW) {
        PSMTXScale(scaleMtx, maxW / w, 0.8f, 1.0f);
        w = maxW;
    } else {
        PSMTXScale(scaleMtx, 0.8f, 0.8f, 1.0f);
    }
    PSMTXTrans(transMtx, (*(f32 *)(entry + 0xc) - w) / 2.0f + *(f32 *)(entry + 4), *(f32 *)(entry + 8) - 10.0f, 0.0f);
    PSMTXConcat(transMtx, scaleMtx, transMtx);
    FontDrawStart_alpha((u8)(*(s32 *)(entry + 0x34) / 2));
    FontDrawColor((CpGXColor){0xff, 0x00, 0x00, 0xff});
    FontDrawMessageMtx(transMtx, title);

    w = (f32)FontGetMessageWidth(*(const char **)(entry + 0x54));
    maxW = *(f32 *)(entry + 0xc) - 30.0f;
    if (w > maxW) {
        PSMTXScale(scaleMtx, maxW / w, 1.0f, 1.0f);
        w = maxW;
    } else {
        PSMTXScale(scaleMtx, 1.0f, 1.0f, 1.0f);
    }
    PSMTXTrans(transMtx, (*(f32 *)(entry + 0xc) - w) / 2.0f + *(f32 *)(entry + 4), (*(f32 *)(entry + 8) - 10.0f) - 24.0f, 0.0f);
    PSMTXConcat(transMtx, scaleMtx, transMtx);
    FontDrawStart_alpha((u8)(*(s32 *)(entry + 0x34) / 2));
    FontDrawMessageMtx(transMtx, *(const char **)(entry + 0x54));
}


extern s32 pausewinCheckVisible(s32 id);
extern void _pausewinDelete(s32 id);
extern void pausewinDelete(s32 id);
extern void spsndSFXOn(const char *name);
s32 func_80195e64(s32 mode);
s32 func_80195e64(s32 mode) {
    s32 playSfx = 0;
    s32 i;
    s32 ret;
    if (*(u16 *)lbl_805ae0f8 & 0x8800U) {
        playSfx = 1;
    }
    for (ret = 0; ret < 3; ret++) {
        if (pausewinCheckVisible(*(s32 *)((u8 *)lbl_805ae0f8 + 0x10 + ret * 4)) != 0) {
            break;
        }
    }
    *(s32 *)((u8 *)lbl_805ae0f8 + 0xa4) = 3;
    if (mode != 0) {
        for (i = 0; i < 3; i++) {
            _pausewinDelete(*(s32 *)((u8 *)lbl_805ae0f8 + 4 + i * 4));
        }
        for (i = 3; i < 8; i++) {
            pausewinDelete(*(s32 *)((u8 *)lbl_805ae0f8 + 4 + i * 4));
        }
    } else {
        for (i = 0; i < 8; i++) {
            pausewinDelete(*(s32 *)((u8 *)lbl_805ae0f8 + 4 + i * 4));
        }
    }
    if (playSfx != 0) {
        spsndSFXOn(lbl_803373c0 + 0x22);
    }
    return ret;
}


extern u8 *pouchGetPixlInfo(s32);
extern u8 itemDataTable[];
typedef struct {
    u8 unk0;
    s32 itemId;
    u8 *info;
} PixlTabEntry;

void initPixlTab(s32 arg0);

void initPixlTab(s32 arg0) {
    u8 *tab = (u8 *)lbl_805ae0f8 + 0x64;
    s32 i, j, selId, maxTop;
    memset(tab, 0, 0x20);
    *(void **)tab = __memAlloc(1, 0xcc);
    memset(*(void **)tab, 0, 0xcc);
    *(s32 *)(tab + 4) = 0;
    for (i = 0; i < 0x10; i++) {
        u8 *info = pouchGetPixlInfo(i);
        u16 itemId = *(u16 *)(info + 2);
        if (itemId != 0) {
            if (info[1] != 0) {
                *(s32 *)(tab + 8) = *(s32 *)(tab + 4);
            }
            ((PixlTabEntry *)(*(void **)tab))[*(s32 *)(tab + 4)].unk0 = info[0];
            ((PixlTabEntry *)(*(void **)tab))[*(s32 *)(tab + 4)].itemId = itemId;
            ((PixlTabEntry *)(*(void **)tab))[*(s32 *)(tab + 4)].info = info;
            *(s32 *)(tab + 4) += 1;
        }
    }
    selId = ((PixlTabEntry *)(*(void **)tab))[*(s32 *)(tab + 8)].itemId;
    for (i = 0; i < *(s32 *)(tab + 4) - 1; i++) {
        for (j = i + 1; j < *(s32 *)(tab + 4); j++) {
            if (*(u16 *)(itemDataTable + ((PixlTabEntry *)(*(void **)tab))[i].itemId * 0x2c + 0x2a) >
                *(u16 *)(itemDataTable + ((PixlTabEntry *)(*(void **)tab))[j].itemId * 0x2c + 0x2a)) {
                PixlTabEntry tmp = ((PixlTabEntry *)(*(void **)tab))[i];
                ((PixlTabEntry *)(*(void **)tab))[i] = ((PixlTabEntry *)(*(void **)tab))[j];
                ((PixlTabEntry *)(*(void **)tab))[j] = tmp;
            }
        }
    }
    for (i = 0; i < *(s32 *)(tab + 4); i++) {
        if (((PixlTabEntry *)(*(void **)tab))[i].itemId == selId) {
            break;
        }
    }
    *(s32 *)(tab + 8) = i;
    *(s32 *)(tab + 0xc) = (i > 5) ? i - 5 : 0;
    maxTop = *(s32 *)(tab + 4) - 8;
    if (maxTop > 0) {
        if (*(s32 *)(tab + 0xc) > maxTop) {
            *(s32 *)(tab + 0xc) = maxTop;
        }
    } else {
        *(s32 *)(tab + 0xc) = 0;
    }
    *(f32 *)(tab + 0x10) = 0.0f;
    *(f32 *)(tab + 0x18) = 0.0f;
    *(f32 *)(tab + 0x14) = 0.0f;
    *(s32 *)(tab + 0x1c) = arg0;
}

extern void func_801984f4(u8 *win, u8 *tab);

typedef struct {
    f32 x, y, z;
} Vec;
typedef f32 Mtx[3][4];

extern s32 pausewinCheckMoveDown(void);
extern s32 pausewinCheckMoveUp(void);
extern void pausewinDisappear(s32);
extern void pausewinAppear(s32);
extern s32 evtGetValue(void *, s32);
extern void pausewinSetMessage(void *, s32, const char *);
extern const char *getItemUseMsg(s32);
extern void FontGetMessageWidthLine(const char *, u16 *);
extern void pausewinGoNeutral(s32);
extern void pausewinHide(s32);
extern void GXSetFog(s32, f32, f32, f32, f32, CpGXColor);
extern void GXGetScissor(u32 *, u32 *, u32 *, u32 *);
extern void func_80193888(u16, u16, u16, u16);
extern void iconDispGxCol(Mtx, s32, u16, CpGXColor);
extern void FontDrawStart(void);
extern void iconDispGx(f32, Vec *, s32, s32);

void func_801984f4(u8 *win, u8 *tab) {
    s32 prev;
    if (*(s32 *)(tab + 4) == 0) {
        return;
    }
    prev = *(s32 *)(tab + 8);
    if (pausewinCheckMoveDown() != 0) {
        *(s32 *)(tab + 8) += 1;
    } else if (pausewinCheckMoveUp() != 0) {
        *(s32 *)(tab + 8) -= 1;
    }
    if (*(s32 *)(tab + 8) >= *(s32 *)(tab + 4)) {
        if (pausewinCheckMoveDown() != 0) {
            *(s32 *)(tab + 8) = 0;
            *(s32 *)(tab + 0xc) = 0;
        } else {
            *(s32 *)(tab + 8) -= 1;
        }
    }
    if (*(s32 *)(tab + 8) < 0) {
        if (pausewinCheckMoveUp() != 0) {
            *(s32 *)(tab + 8) = *(s32 *)(tab + 4) - 1;
            if (*(s32 *)(tab + 4) - 8 > 0) {
                *(s32 *)(tab + 0xc) = *(s32 *)(tab + 4) - 8;
            }
        } else {
            *(s32 *)(tab + 8) += 1;
        }
    }
    if (prev < *(s32 *)(tab + 8)) {
        if (*(s32 *)(tab + 8) > 5 && *(s32 *)(tab + 0xc) < *(s32 *)(tab + 4) - 8) {
            *(s32 *)(tab + 0xc) += 1;
        }
    } else if (prev > *(s32 *)(tab + 8)) {
        if (*(s32 *)(tab + 8) - *(s32 *)(tab + 0xc) < 3 && *(s32 *)(tab + 0xc) > 0) {
            *(s32 *)(tab + 0xc) -= 1;
        }
    }
    if (prev != *(s32 *)(tab + 8)) {
        const char *useMsg;
        spsndSFXOn(lbl_803373c0 + 0x85);
        {
            s32 itemId = *(s32 *)(*(u8 **)tab + *(s32 *)(tab + 8) * 0xc + 4);
            u16 id;
            u8 *entry = pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 0x1c));
            id = *(u16 *)(entry + 2);
        if (itemId == 0) {
            if (pausewinCheckVisible(id) != 0) {
                pausewinDisappear(id);
            }
        } else {
            if (pausewinCheckVisible(id) == 0) {
                pausewinAppear(id);
            }
        }
        if (itemId == 0xd8 && evtGetValue(0, -170000000) < 0x10) {
            pausewinSetMessage(entry, 0, lbl_803373c0 + 0x13);
        } else {
            pausewinSetMessage(entry, itemId, 0);
        }
        }
        {
        s32 itemId = *(s32 *)(*(u8 **)tab + *(s32 *)(tab + 8) * 0xc + 4);
        u8 *entry = pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 0x20));
        useMsg = getItemUseMsg(itemId);
        if (useMsg != 0) {
            u16 lines;
            *(const char **)(entry + 0x54) = msgSearch(useMsg);
            FontGetMessageWidthLine(*(const char **)(entry + 0x54), &lines);
            *(f32 *)(entry + 0x10) = (f32)((lines + 2) * 25 + 20);
            if (pausewinCheckVisible(*(s32 *)((u8 *)lbl_805ae0f8 + 0x20)) == 0) {
                pausewinGoNeutral(*(s32 *)((u8 *)lbl_805ae0f8 + 0x20));
            }
        } else {
            *(const char **)(entry + 0x54) = 0;
            if (pausewinCheckVisible(*(s32 *)((u8 *)lbl_805ae0f8 + 0x20)) != 0) {
                pausewinHide(*(s32 *)((u8 *)lbl_805ae0f8 + 0x20));
            }
        }
        }
    }
    *(f32 *)(tab + 0x10) += ((f32)*(s32 *)(tab + 0xc) * 25.0f - *(f32 *)(tab + 0x10)) / 6.0f;
    *(f32 *)(tab + 0x14) += (*(f32 *)(win + 4) - *(f32 *)(tab + 0x14)) / 6.0f;
    *(f32 *)(tab + 0x18) += (((((*(f32 *)(win + 8) - 10.0f) - 20.0f) - 24.0f) - (f32)(*(s32 *)(tab + 8) - *(s32 *)(tab + 0xc)) * 25.0f) - *(f32 *)(tab + 0x18)) / 6.0f;
}

void func_80198874(void *winPtr, TabWork *tabPtr) {
    u8 *win = (u8 *)winPtr;
    u8 *tab = (u8 *)tabPtr;
    Mtx mtx1, mtx2;
    u32 sx, sy, sw, sh;
    CpGXColor textCol = {0, 0, 0, 255};
    CpGXColor iconCol = {255, 255, 255, 255};
    s32 i;

    textCol.a = (u8)*(s32 *)(win + 0x34);
    iconCol.a = (u8)*(s32 *)(win + 0x34);
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, (CpGXColor){255, 255, 255, 255});
    GXGetScissor(&sx, &sy, &sw, &sh);
    if (tab != (u8 *)lbl_805ae0f8 + 0x44) {
        func_80193888(
            (u16)(u32)(304.0f + *(f32 *)(win + 4)),
            (u16)(u32)(12.0f + (22.0f + (240.0f - *(f32 *)(win + 8)))),
            (u16)(u32)*(f32 *)(win + 0xc),
            (u16)(u32)(((*(f32 *)(win + 0x10) - 22.0f) - 8.0f) - 20.0f)
        );
    }
    for (i = 0; i < *(s32 *)(tab + 4); i++) {
        u8 *item = itemDataTable + *(s32 *)(*(u8 **)tab + i * 0xc + 4) * 0x2c;
        const char *msg = msgSearch(*(const char **)(item + 0x10));
        f32 y = *(f32 *)(tab + 0x10) + ((((*(f32 *)(win + 8) - 12.0f) - 20.0f) - 12.0f) - 25.0f * (f32)i) - 14.0f;
        f32 xOff, yOff;
        f32 maxW;

        marioGetPtr();
        xOff = 0.0f;
        yOff = 0.0f;
        if (tab == (u8 *)lbl_805ae0f8 + 0x44) {
            xOff = 16.0f;
        }
        if (*(s32 *)(*(u8 **)tab + i * 0xc + 4) == 0xdb) {
            yOff = -3.0f;
        }
        if (*(f32 *)(win + 8) < y - 32.0f || *(f32 *)(win + 8) - *(f32 *)(win + 0x10) > 32.0f + y) {
            continue;
        }
        if (*(u8 *)(*(u8 **)tab + i * 0xc) == 0) {
            CpGXColor c1 = {160, 160, 160, 0};
            c1.a = (u8)*(s32 *)(win + 0x34);
            textCol = c1;
            {
                CpGXColor c2 = {160, 160, 160, 0};
                c2.a = (u8)*(s32 *)(win + 0x34);
                iconCol = c2;
            }
        } else {
            CpGXColor c1 = {0, 0, 0, 0};
            c1.a = (u8)*(s32 *)(win + 0x34);
            textCol = c1;
            {
                CpGXColor c2 = {255, 255, 255, 0};
                c2.a = (u8)*(s32 *)(win + 0x34);
                iconCol = c2;
            }
        }
        PSMTXTrans(mtx1, 25.0f + *(f32 *)(win + 4) + xOff,
                   yOff + (*(f32 *)(tab + 0x10) + ((((*(f32 *)(win + 8) - 12.0f) - 20.0f) - 12.0f) - 25.0f * (f32)i) - 14.0f),
                   0.0f);
        if (tab != (u8 *)lbl_805ae0f8 + 0x44) {
            PSMTXScale(mtx2, 0.6f, 0.6f, 1.0f);
            PSMTXConcat(mtx1, mtx2, mtx1);
        } else {
            PSMTXScale(mtx2, 0.8f, 0.8f, 1.0f);
            PSMTXConcat(mtx1, mtx2, mtx1);
        }
        iconDispGxCol(mtx1, 0x10, *(u16 *)(item + 4), iconCol);
        PSMTXTrans(mtx1, 45.0f + *(f32 *)(win + 4) + xOff,
                   yOff + (*(f32 *)(tab + 0x10) + (((*(f32 *)(win + 8) - 12.0f) - 20.0f) - 25.0f * (f32)i)),
                   0.0f);
        {
            f32 width = (f32)FontGetMessageWidth(msg);
            maxW = (*(f32 *)(win + 0xc) - 45.0f) - 10.0f;
            if (width > maxW) {
                PSMTXScale(mtx2, maxW / width, 1.0f, 1.0f);
            } else {
                PSMTXScale(mtx2, 1.0f, 1.0f, 1.0f);
            }
        }
        PSMTXConcat(mtx1, mtx2, mtx1);
        FontDrawStart();
        FontDrawColor(textCol);
        FontDrawMessageMtx(mtx1, msg);
    }
    func_80193888((u16)sx, (u16)sy, (u16)sw, (u16)sh);
    {
        Vec cursor = {0.0f, 0.0f, 1.0f};
        cursor.x = *(f32 *)(tab + 0x14);
        cursor.y = *(f32 *)(tab + 0x18);
        iconDispGx(1.0f, &cursor, 0x14, 0xb3);
    }
}


extern s32 pausewinEntry(s32 type, s32 a1, s32 a2, void *initFn, void *mainFn, void *a5, void *dispFn, void *delFn, f32 x, f32 y, f32 w, f32 h);
extern void pausewinMoveTo(s32 id, f32 x, f32 y);
extern s32 pouchCountPixls(void);
extern s32 pouchCountChars(void);
extern s32 pouchCountUseItems(void);
extern s32 func_801472b4(void);
extern s32 func_801471e8(void);
extern void func_80196174(void *p);
extern void func_80196c8c(void *p);
extern void func_801976e8(void *p);

static inline void cpiOpenSetupTab(TabWork *tab, s32 activeIdx) {
    s32 itemId;
    u16 winId;
    u8 *win;
    s32 itemId2;
    const char *msg;
    u16 lineCount;
    tab->unk10 = 25.0f * (f32)tab->unk0C;
    tab->unk14 = *(f32 *)((u8 *)tab->winId + 4);
    tab->unk18 = (*(f32 *)((u8 *)tab->winId + 8) - 10.0f - 20.0f - 24.0f) - 25.0f * (f32)(tab->cursor - tab->unk0C);
    itemId = tab->entries[tab->cursor].id;
    win = (u8 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 0x1c));
    winId = *(u16 *)(win + 2);
    if (itemId == 0) {
        if (pausewinCheckVisible(winId) != 0) {
            pausewinDisappear(winId);
        }
    } else {
        if (pausewinCheckVisible(winId) == 0) {
            pausewinAppear(winId);
        }
    }
    if (itemId == 0xd8 && evtGetValue(0, -170000000) < 16) {
        pausewinSetMessage(win, 0, lbl_803373c0 + 0x13);
    } else {
        pausewinSetMessage(win, itemId, 0);
    }
    itemId2 = tab->entries[tab->cursor].id;
    win = (u8 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 0x20));
    msg = getItemUseMsg(itemId2);
    if (msg != 0) {
        const char *s = msgSearch(msg);
        *(const char **)(win + 0x54) = s;
        FontGetMessageWidthLine(s, &lineCount);
        *(f32 *)(win + 0x10) = (f32)((lineCount + 2) * 25 + 20);
        if (pausewinCheckVisible(*(s32 *)((u8 *)lbl_805ae0f8 + 0x20)) == 0) {
            pausewinGoNeutral(*(s32 *)((u8 *)lbl_805ae0f8 + 0x20));
        }
    } else {
        *(void **)(win + 0x54) = 0;
        if (pausewinCheckVisible(*(s32 *)((u8 *)lbl_805ae0f8 + 0x20)) != 0) {
            pausewinHide(*(s32 *)((u8 *)lbl_805ae0f8 + 0x20));
        }
    }
    if (activeIdx == 0) {
        *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 4)) &= ~0x40;
        *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 8)) |= 0x40;
        *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 0xc)) |= 0x40;
    } else if (activeIdx == 1) {
        *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 4)) |= 0x40;
        *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 8)) &= ~0x40;
        *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 0xc)) |= 0x40;
    } else {
        *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 4)) |= 0x40;
        *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 8)) |= 0x40;
        *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 0xc)) &= ~0x40;
    }
}

void charPixlItemWinOpen(s32 tabType, s32 mode);
void charPixlItemWinOpen(s32 tabType, s32 mode) {
    f32 w;
    f32 h;
    memset(lbl_805ae0f8, 0, sizeof(CharPixlItemWinWork));
    w = 148.0f;
    if (mode == 0) {
        *(s32 *)((u8 *)lbl_805ae0f8 + 4) = pausewinEntry(0, 0, 10, 0, 0, 0, 0, 0, 5.0f + (-w / 2.0f - 180.0f), 160.0f, 0.0f, 0.0f);
        if (pouchCountPixls() > 0) {
            *(s32 *)((u8 *)lbl_805ae0f8 + 8) = pausewinEntry(0, 1, 10, 0, 0, 0, 0, 0, -w / 2.0f + 5.0f, 160.0f, 0.0f, 0.0f);
        } else {
            *(s32 *)((u8 *)lbl_805ae0f8 + 8) = -1;
        }
        *(s32 *)((u8 *)lbl_805ae0f8 + 0xc) = pausewinEntry(0, 2, 10, 0, 0, 0, 0, 0, 5.0f + (-w / 2.0f + 180.0f), 160.0f, 0.0f, 0.0f);
        pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 4));
        pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 8));
        pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0xc));
    } else {
        *(s32 *)((u8 *)lbl_805ae0f8 + 4) = pausewinEntry(0, 0, 10, 0, 0, 0, 0, 0, 5.0f + (-w / 2.0f - 180.0f), 190.0f, 0.0f, 0.0f);
        if (pouchCountPixls() > 0) {
            *(s32 *)((u8 *)lbl_805ae0f8 + 8) = pausewinEntry(0, 1, 10, 0, 0, 0, 0, 0, -w / 2.0f + 5.0f, 190.0f, 0.0f, 0.0f);
        } else {
            *(s32 *)((u8 *)lbl_805ae0f8 + 8) = -1;
        }
        *(s32 *)((u8 *)lbl_805ae0f8 + 0xc) = pausewinEntry(0, 2, 10, 0, 0, 0, 0, 0, 5.0f + (-w / 2.0f + 180.0f), 190.0f, 0.0f, 0.0f);
        pausewinGoNeutral(*(s32 *)((u8 *)lbl_805ae0f8 + 4));
        pausewinGoNeutral(*(s32 *)((u8 *)lbl_805ae0f8 + 8));
        pausewinGoNeutral(*(s32 *)((u8 *)lbl_805ae0f8 + 0xc));
        pausewinMoveTo(*(s32 *)((u8 *)lbl_805ae0f8 + 4), 5.0f + (-w / 2.0f - 180.0f), 160.0f);
        pausewinMoveTo(*(s32 *)((u8 *)lbl_805ae0f8 + 8), -w / 2.0f + 5.0f, 160.0f);
        pausewinMoveTo(*(s32 *)((u8 *)lbl_805ae0f8 + 0xc), 5.0f + (-w / 2.0f + 180.0f), 160.0f);
    }
    spsndSFXOn(lbl_803373c0);

    h = 25.0f * (f32)pouchCountChars() + 50.0f;
    if (h > 250.0f || h < 0.0f) {
        h = 250.0f;
    }
    *(s32 *)((u8 *)lbl_805ae0f8 + 0x10) = pausewinEntry(1, 0, 5, (void *)initCharTab, (void *)func_80196174, (void *)func_801969dc, (void *)dispCharTab, (void *)deleteCharTab, ((-w / 2.0f - 180.0f) + w / 2.0f) - 90.0f, 140.0f, 180.0f, h);

    h = 25.0f * (f32)pouchCountPixls() + 50.0f;
    if (h > 250.0f || h < 0.0f) {
        h = 250.0f;
    }
    *(s32 *)((u8 *)lbl_805ae0f8 + 0x14) = pausewinEntry(1, 0, 5, (void *)initPixlTab, (void *)func_80196c8c, (void *)func_80197544, (void *)dispPixlTab, (void *)deletePixlTab, (-w / 2.0f + w / 2.0f) - 90.0f, 140.0f, 180.0f, h);

    h = 25.0f * (f32)pouchCountUseItems() + 50.0f;
    if (h > 250.0f || h < 0.0f) {
        h = 250.0f;
    }
    *(s32 *)((u8 *)lbl_805ae0f8 + 0x18) = pausewinEntry(1, 0, 5, (void *)initItemTab, (void *)func_801976e8, (void *)func_80198238, (void *)dispItemTab, (void *)deleteItemTab, ((-w / 2.0f + 180.0f) + w / 2.0f) - 90.0f, 140.0f, 180.0f, h);

    { s32 idx = tabType + 3; pausewinAppear(((s32 *)((u8 *)lbl_805ae0f8 + 4))[idx]); }

    *(s32 *)((u8 *)lbl_805ae0f8 + 0x1c) = pausewinEntry(1, 0, 0, (void *)func_80198290, (void *)func_80198294, (void *)func_801982ac, 0, (void *)func_801982b0, -262.0f, -120.0f, 524.0f, 80.0f);
    *(s32 *)((u8 *)lbl_805ae0f8 + 0x20) = pausewinEntry(1, 0, 0, (void *)func_801982b4, (void *)func_801982c0, (void *)func_801982c4, 0, (void *)func_801984f0, -270.0f, 110.0f, 340.0f, 60.0f);
    *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 0x20)) |= 8;

    switch (tabType) {
        case 0:
            cpiOpenSetupTab(&lbl_805ae0f8->charTab, 0);
            break;
        case 1:
            cpiOpenSetupTab(&lbl_805ae0f8->pixlTab, 1);
            break;
        case 2:
            cpiOpenSetupTab(&lbl_805ae0f8->itemTab, 2);
            break;
    }

    if (*(void **)((u8 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 0x1c)) + 0x54) != 0) {
        pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x1c));
    }
    if (pouchCountChars() == 0 || func_801472b4() == 0) {
        *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 4)) |= 4;
    }
    if (pouchCountPixls() == 0 || func_801471e8() == 0) {
        *(u16 *)pausewinGetEntry(*(s32 *)((u8 *)lbl_805ae0f8 + 8)) |= 4;
    }
}


extern s32 pausewinCheckMoveLeft(void);
extern s32 pausewinCheckMoveRight(void);
extern s32 pausewinCheckPressOk(void);
extern s32 pausewinCheckPressBack(void);
extern u32 pausewinGetOpenButtonMask(void);
extern u32 wpadGetButtonsPressed(s32 chan);
extern u8 *gp;

void func_801976e8(void *arg) {
    CharPixlItemWinWork *wp = lbl_805ae0f8;
    if (wp->flags & 0xf800) {
        return;
    }
    if (pausewinCheckMoveLeft() != 0) {
        if (pouchCountPixls() != 0 && func_801471e8() != 0) {
            pausewinDisappear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x18));
            pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x14));
            spsndSFXOn(lbl_803373c0 + 0x36);
            cpiOpenSetupTab(&lbl_805ae0f8->pixlTab, 1);
        } else if (pouchCountChars() != 0 && func_801472b4() != 0) {
            pausewinDisappear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x18));
            pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x10));
            spsndSFXOn(lbl_803373c0 + 0x36);
            cpiOpenSetupTab(&lbl_805ae0f8->charTab, 0);
        }
    } else if (pausewinCheckMoveRight() != 0) {
        if (pouchCountChars() != 0 && func_801472b4() != 0) {
            pausewinDisappear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x18));
            pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x10));
            spsndSFXOn(lbl_803373c0 + 0x36);
            cpiOpenSetupTab(&lbl_805ae0f8->charTab, 0);
        } else if (pouchCountPixls() != 0 && func_801471e8() != 0) {
            pausewinDisappear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x18));
            pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x14));
            spsndSFXOn(lbl_803373c0 + 0x36);
            cpiOpenSetupTab(&lbl_805ae0f8->pixlTab, 1);
        }
    } else if (pausewinCheckPressOk() != 0) {
        if (*(u32 *)marioGetPtr() & 0x02000000U) {
            spsndSFXOn(lbl_803373c0 + 0x50);
        } else if (wp->itemTab.count == 0) {
            spsndSFXOn(lbl_803373c0 + 0x50);
        } else if (wp->itemTab.entries[wp->itemTab.cursor].enabled == 0) {
            spsndSFXOn(lbl_803373c0 + 0x50);
        } else {
            spsndSFXOn(lbl_803373c0 + 0x63);
            lbl_805ae0f8->flags |= 0x4000;
        }
    } else if (pausewinCheckPressBack() != 0) {
        lbl_805ae0f8->flags |= 0x8000;
    } else if (wpadGetButtonsPressed(0) & pausewinGetOpenButtonMask()) {
        if (!(*(u32 *)gp & 0x1000U)) {
            lbl_805ae0f8->flags |= 0x800;
        }
    } else {
        func_801984f4((u8 *)arg, (u8 *)&lbl_805ae0f8->itemTab);
    }
}


void func_80196174(void *arg) {
    CharPixlItemWinWork *wp = lbl_805ae0f8;
    if (wp->flags & 0xf800) {
        return;
    }
    if (pausewinCheckMoveLeft() != 0) {
        pausewinDisappear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x10));
        pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x18));
        spsndSFXOn(lbl_803373c0 + 0x36);
        cpiOpenSetupTab(&lbl_805ae0f8->itemTab, 2);
    } else if (pausewinCheckMoveRight() != 0) {
        if (pouchCountPixls() != 0 && func_801471e8() != 0) {
            pausewinDisappear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x10));
            pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x14));
            spsndSFXOn(lbl_803373c0 + 0x36);
            cpiOpenSetupTab(&lbl_805ae0f8->pixlTab, 1);
        } else {
            pausewinDisappear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x10));
            pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x18));
            spsndSFXOn(lbl_803373c0 + 0x36);
            cpiOpenSetupTab(&lbl_805ae0f8->itemTab, 2);
        }
    } else if (pausewinCheckPressOk() != 0) {
        if (wp->charTab.entries[wp->charTab.cursor].enabled == 0) {
            spsndSFXOn(lbl_803373c0 + 0x50);
        } else {
            spsndSFXOn(lbl_803373c0 + 0x63);
            lbl_805ae0f8->flags |= 0x1000;
        }
    } else if (pausewinCheckPressBack() != 0) {
        lbl_805ae0f8->flags |= 0x8000;
    } else if (wpadGetButtonsPressed(0) & pausewinGetOpenButtonMask()) {
        if (!(*(u32 *)gp & 0x1000U)) {
            lbl_805ae0f8->flags |= 0x800;
        }
    } else {
        func_801984f4((u8 *)arg, (u8 *)&lbl_805ae0f8->charTab);
    }
}


void func_80196c8c(void *arg) {
    if (lbl_805ae0f8->flags & 0xf800) {
        return;
    }
    if (pausewinCheckMoveLeft() != 0) {
        if (pouchCountChars() != 0 && func_801472b4() != 0) {
            pausewinDisappear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x14));
            pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x10));
            spsndSFXOn(lbl_803373c0 + 0x36);
            cpiOpenSetupTab(&lbl_805ae0f8->charTab, 0);
        } else {
            pausewinDisappear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x14));
            pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x18));
            spsndSFXOn(lbl_803373c0 + 0x36);
            cpiOpenSetupTab(&lbl_805ae0f8->itemTab, 2);
        }
    } else if (pausewinCheckMoveRight() != 0) {
        pausewinDisappear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x14));
        pausewinAppear(*(s32 *)((u8 *)lbl_805ae0f8 + 0x18));
        spsndSFXOn(lbl_803373c0 + 0x36);
        cpiOpenSetupTab(&lbl_805ae0f8->itemTab, 2);
    } else if (pausewinCheckPressOk() != 0) {
        TabWork *tab = &lbl_805ae0f8->pixlTab;
        s32 idx = tab->cursor;
        u8 en = tab->entries[idx].enabled;
        u8 *info = (u8 *)tab->entries[idx].unk08;
        if (en == 0) {
            spsndSFXOn(lbl_803373c0 + 0x50);
        } else {
            if (info != 0) {
                s32 i;
                for (i = 0; i < tab->count; i++) {
                    *((u8 *)tab->entries[i].unk08 + 1) = 0;
                }
                *(info + 1) = 1;
            }
            spsndSFXOn(lbl_803373c0 + 0x63);
            lbl_805ae0f8->flags |= 0x2000;
        }
    } else if (pausewinCheckPressBack() != 0) {
        lbl_805ae0f8->flags |= 0x8000;
    } else if (wpadGetButtonsPressed(0) & pausewinGetOpenButtonMask()) {
        if (!(*(u32 *)gp & 0x1000U)) {
            lbl_805ae0f8->flags |= 0x800;
        }
    } else {
        func_801984f4((u8 *)arg, (u8 *)&lbl_805ae0f8->pixlTab);
    }
}

#ifdef __cplusplus
}
#endif
