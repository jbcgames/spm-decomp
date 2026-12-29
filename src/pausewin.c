#include <common.h>

#ifdef __cplusplus
extern "C" {
extern const char lbl_80336ab8[];
extern const char lbl_80336f8c[];
#endif

extern u8 *lbl_805ae930;
extern u8 *gp;
extern u8 *lbl_805ae0f0;
extern s32 lbl_80429be8[];
extern const char *lbl_80429e18[];
extern const char *lbl_80429e34[];
extern const char *lbl_80429e60[];
extern const char *lbl_80429e7c[];
extern u32 lbl_80336b28[3];

extern u32 wpadGetButtonsHeldRepeat(s32 chan);
extern u32 wpadGetButtonsPressed(s32 chan);
extern s32 pouchCountPixls(void);
extern s32 pouchCountCardsKnown(void);
extern s32 pouchCountRecipesKnown(void);
extern s32 pouchCountMapsOwned(void);
extern void fileFree(void *fp);
extern s32 evtGetValue(void *evt, s32 expr);
extern void animPoseRelease(s32 id);
extern void smartFree(void *ptr);
void _pausewinDelete(s32 id);
extern void iconDispGx(const void *pos, s32 mode, s32 iconId, f32 scale);
extern void charPixlItemWinReInit(void);
extern void func_80180cd0(void);
extern void func_80181924(void);
extern void func_80243a28(void);
extern s32 animPoseGetGroupIdx(s32 id, const char *name);
extern u8 *animGetPtr(void);
extern void GXSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
extern void GXSetZCompLoc(u8 before_tex);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetZMode(u8 compare_enable, s32 func, u8 update_enable);
extern void spsndSFXOn(const char *name);
extern void spsndClearFlag(u32 flag);
extern u8 *marioGetPtr(void);
extern void spmarioSystemLevel(s32 level);
extern void marioKeyOn(void);
extern void marioCtrlOn(void);
extern u8 *camGetPtr(s32 id);
extern void acUnpauseAll(void);
extern void func_801d23d4(void);
extern void func_801299f8(void);
extern void hudUnhide(void);
extern void func_80199cb0(void);
extern void func_8023d0dc(s32 a, s32 b);
extern void func_8023b77c(s32 a);
extern void gxsubInit(void);
extern void gxsubDrawLine(const void *p1, const void *p2, s32 width, const void *color);
extern void __memFree(s32 heap, void *ptr);

void *pausewinGetEntry(s32 id);
void *pausewinGetTpl(void);
void pausewinReInit(void);
s32 pausewinGetOpenButtonMask(void);
u32 pausewinCheckMoveUp(void);
u32 pausewinCheckMoveDown(void);
u32 pausewinCheckMoveLeft(void);
u32 pausewinCheckMoveRight(void);
u32 pausewinCheckPressOk(void);
u32 pausewinCheckPressBack(void);
void pausewinEntryDisp(void);
void pausewinMoveTo(s32 id, f32 x, f32 y);
void pausewinAppear(s32 id);
void pausewinDisappear(s32 id);
void pausewinDelete(s32 id);
void pausewinGoNeutral(s32 id);
void pausewinHide(s32 id);
s32 pausewinCheckVisible(s32 id);
void pausewinUnpauseGame(void);
s32 pausewinCheckHavePixls(void);
s32 pausewinCheckHaveCards(void);
s32 pausewinCheckHaveRecipes(void);
s32 pausewinCheckHaveMaps(void);
s32 pluswinStubButtonCheck(void);
void pluswinCloseFromSubmenu(s32 skipIdx);
void pluswinCursorDisp(void);
void pausewinMsgBoxInit(u8 *entry);
void pausewinMsgBoxMain(u8 *entry);
void pausewinMsgBoxDelete(void);
s32 evt_pluswin_select_return_pipe(void);
s32 pluswinIsChapter1Unlocked(void);
s32 pluswinIsChapter2Unlocked(void);
s32 pluswinIsChapter3Unlocked(void);
s32 pluswinIsChapter4Unlocked(void);
s32 pluswinIsChapter5Unlocked(void);
s32 pluswinIsChapter6Unlocked(void);
s32 pluswinIsChapter7Unlocked(void);
s32 pluswinIsChapter8Unlocked(void);
void pluswinChapterCtrlDisp(void);
void pluswinChapterLevelPreviewDisp(u8 *entry);
s32 func_8018c7dc(s32 id, s32 groupIdx);
s32 func_8018c85c(s32 id, s32 groupIdx);
s32 func_8018c8dc(s32 id, s32 groupIdx);
s32 func_8018c95c(s32 id, s32 groupIdx);
void func_8018d1ac(void);
void func_8018e9cc(s32 mode);
void func_8018efb0(void);
void func_8019345c(void);
void func_80193860(s32 idx);
void func_80193874(s32 idx);
void func_801950f8(f32 val);

void *pausewinGetEntry(s32 id) {
    return *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
}

void *pausewinGetTpl(void) {
    return *(void **)(lbl_805ae930 + 8);
}

void pausewinReInit(void) {
    s32 i;
    for (i = 0; i < *(s32 *)lbl_805ae930; i++) {
        _pausewinDelete(i);
    }
    *(s32 *)(lbl_805ae930 + 0x1c) = 0;
    *(u8 *)(lbl_805ae930 + 0x39) = 1;
    *(u8 *)(lbl_805ae930 + 0x3a) = 1;
    charPixlItemWinReInit();
    func_80180cd0();
    func_80181924();
    func_80243a28();
}

s32 pausewinGetOpenButtonMask(void) {
    return 0x10;
}

u32 pausewinCheckMoveUp(void) {
    return (wpadGetButtonsHeldRepeat(0) >> 1) & 1U;
}

u32 pausewinCheckMoveDown(void) {
    return wpadGetButtonsHeldRepeat(0) & 1U;
}

u32 pausewinCheckMoveLeft(void) {
    return (wpadGetButtonsHeldRepeat(0) >> 3) & 1U;
}

u32 pausewinCheckMoveRight(void) {
    return (wpadGetButtonsHeldRepeat(0) >> 2) & 1U;
}

u32 pausewinCheckPressOk(void) {
    return (wpadGetButtonsPressed(0) >> 8) & 1U;
}

u32 pausewinCheckPressBack(void) {
    return (wpadGetButtonsPressed(0) >> 9) & 1U;
}

void pausewinEntryDisp(void) {
    s32 i;
    for (i = 0; i < *(s32 *)lbl_805ae930; i++) {
        s32 idx = (*(s32 **)(lbl_805ae930 + 0x18))[i];
        if (idx != -1) {
            u8 *entry = *(u8 **)(lbl_805ae930 + 4) + idx * 0x78;
            if ((*(u16 *)entry & 1U) && *(s32 *)(entry + 0x34) != 0) {
                void (*cb)(u8 *) = *(void (**)(u8 *))(entry + 0x70);
                if (cb != NULL) {
                    cb(entry);
                }
            }
        }
    }
}

void pausewinMoveTo(s32 id, f32 x, f32 y) {
    u8 *entry;
    if (id == -1) {
        return;
    }
    entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
    if (!(*(u16 *)entry & 1U)) {
        return;
    }
    *(f32 *)(entry + 0x14) = *(f32 *)(entry + 4);
    *(f32 *)(entry + 0x18) = *(f32 *)(entry + 8);
    *(f32 *)(entry + 0x1c) = x;
    *(f32 *)(entry + 0x20) = y;
    *(s32 *)(entry + 0x3c) = 0x1e;
    *(s32 *)(entry + 0x38) = 0;
}

void pausewinAppear(s32 id) {
    u8 *entry;
    if (id == -1) {
        return;
    }
    entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
    if (!(*(u16 *)entry & 1U)) {
        return;
    }
    *(s32 *)(entry + 0x3c) = 10;
    *(s32 *)(entry + 0x38) = 0;
}

void pausewinDisappear(s32 id) {
    u8 *entry;
    if (id == -1) {
        return;
    }
    entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
    if (!(*(u16 *)entry & 1U)) {
        return;
    }
    *(s32 *)(entry + 0x3c) = 20;
    *(s32 *)(entry + 0x38) = 0;
}

void pausewinDelete(s32 id) {
    u8 *entry;
    if (id == -1) {
        return;
    }
    entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
    if (!(*(u16 *)entry & 1U)) {
        return;
    }
    if (*(s32 *)(entry + 0x3c) != 0) {
        *(s32 *)(entry + 0x3c) = 20;
        *(s32 *)(entry + 0x38) = 0;
        *(u16 *)entry |= 2U;
    } else {
        _pausewinDelete(id);
    }
}

void pausewinGoNeutral(s32 id) {
    u8 *entry;
    if (id == -1) {
        return;
    }
    entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
    if (!(*(u16 *)entry & 1U)) {
        return;
    }
    *(f32 *)(entry + 0x2c) = 1.0f;
    *(s32 *)(entry + 0x34) = 0xff;
    *(s32 *)(entry + 0x3c) = 12;
    *(s32 *)(entry + 0x38) = 0;
}

void pausewinHide(s32 id) {
    u8 *entry;
    if (id == -1) {
        return;
    }
    entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
    if (!(*(u16 *)entry & 1U)) {
        return;
    }
    *(f32 *)(entry + 0x2c) = 0.0f;
    *(s32 *)(entry + 0x34) = 0;
    *(s32 *)(entry + 0x3c) = 0;
    *(s32 *)(entry + 0x38) = 0;
}

s32 pausewinCheckVisible(s32 id) {
    u8 *entry;
    if (id == -1) {
        return 0;
    }
    entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
    if (!(*(u16 *)entry & 1U)) {
        return 0;
    }
    if (*(s32 *)(entry + 0x3c) >= 10 && *(s32 *)(entry + 0x3c) < 20) {
        return 1;
    }
    return 0;
}

void pausewinUnpauseGame(void) {
    u8 *mp = marioGetPtr();
    u8 *cam;
    spmarioSystemLevel(0);
    marioKeyOn();
    marioCtrlOn();
    cam = camGetPtr(*(s32 *)(mp + 0x120));
    *(u32 *)cam &= ~0x800U;
    acUnpauseAll();
    func_801d23d4();
    func_801299f8();
    cam = camGetPtr(0xb);
    *(u32 *)cam &= ~0x4000U;
    hudUnhide();
    func_80199cb0();
    func_8023d0dc(0, 250);
    func_8023d0dc(1, 250);
    func_8023d0dc(2, 250);
    func_8023b77c(250);
    spsndClearFlag(0x80);
}

s32 pausewinCheckHavePixls(void) {
    return pouchCountPixls() != 0;
}

s32 pausewinCheckHaveCards(void) {
    return pouchCountCardsKnown() != 0;
}

s32 pausewinCheckHaveRecipes(void) {
    return pouchCountRecipesKnown() != 0;
}

s32 pausewinCheckHaveMaps(void) {
    return pouchCountMapsOwned() != 0;
}

s32 pluswinStubButtonCheck(void) {
    return 1;
}

void pluswinCloseFromSubmenu(s32 skipIdx) {
    s32 i;
    for (i = 0; i < 11U; i++) {
        if (i != skipIdx && i != 8 && i != 9) {
            _pausewinDelete(*(s32 *)(lbl_805ae0f0 + 4 + i * 4));
        }
    }
    hudUnhide();
    func_8023d0dc(0, 250);
    func_8023d0dc(1, 250);
    func_8023b77c(250);
    spsndSFXOn(lbl_80336ab8 + 0x96);
    spsndClearFlag(0x80);
    __memFree(1, *(void **)(lbl_805ae0f0 + 0x18c));
}

void pluswinCursorDisp(void) {
    if (*(u16 *)lbl_805ae0f0 == 0) {
        struct LocalV3 { f32 x, y, z; };
        struct LocalV3 pos = *(struct LocalV3 *)lbl_80336b28;
        pos.x = *(f32 *)(lbl_805ae0f0 + 0x98);
        pos.y = *(f32 *)(lbl_805ae0f0 + 0x9c);
        iconDispGx(&pos.x, 0x14, 0xb3, 1.0f);
    }
}

void pausewinMsgBoxInit(u8 *entry) {
    *(s32 *)(entry + 0x4c) = 0;
    *(s32 *)(entry + 0x50) = 0;
    *(s32 *)(entry + 0x54) = 0;
    *(f32 *)(entry + 0x58) = 0.0f;
}

void pausewinMsgBoxMain(u8 *entry) {
    if (*(s32 *)(entry + 0x50) > 2 && (wpadGetButtonsPressed(0) & 0x800U)) {
        if (*(s32 *)(entry + 0x4c) < ((*(s32 *)(entry + 0x50) + 1) / 2 - 1) * 2) {
            *(s32 *)(entry + 0x4c) += 2;
        } else {
            *(s32 *)(entry + 0x4c) = 0;
        }
        spsndSFXOn(lbl_80336f8c + 0x119);
    }
}

void pausewinMsgBoxDelete(void) {
}

s32 evt_pluswin_select_return_pipe(void) {
    *(s32 *)(lbl_805ae0f0 + 0x1a4) = 0x32;
    return 2;
}

s32 pluswinIsChapter1Unlocked(void) {
    return evtGetValue(NULL, -170000000) >= lbl_80429be8[0];
}

s32 pluswinIsChapter2Unlocked(void) {
    return evtGetValue(NULL, -170000000) >= lbl_80429be8[4];
}

s32 pluswinIsChapter3Unlocked(void) {
    return evtGetValue(NULL, -170000000) >= lbl_80429be8[8];
}

s32 pluswinIsChapter4Unlocked(void) {
    return evtGetValue(NULL, -170000000) >= lbl_80429be8[12];
}

s32 pluswinIsChapter5Unlocked(void) {
    return evtGetValue(NULL, -170000000) >= lbl_80429be8[16];
}

s32 pluswinIsChapter6Unlocked(void) {
    return evtGetValue(NULL, -170000000) >= lbl_80429be8[20];
}

s32 pluswinIsChapter7Unlocked(void) {
    return evtGetValue(NULL, -170000000) >= lbl_80429be8[24];
}

s32 pluswinIsChapter8Unlocked(void) {
    return evtGetValue(NULL, -170000000) >= lbl_80429be8[28];
}

void pluswinChapterCtrlDisp(void) {
}

void pluswinChapterLevelPreviewDisp(u8 *entry) {
    if (*(s32 *)(entry + 0x5c) > 0) {
        struct LocalV3 { f32 x, y, z; };
        union LocalCol { u32 raw; u8 b[4]; };
        struct LocalV3 p1, p2;
        struct LocalV3 base = {0};
        base.x = *(f32 *)(entry + 4);
        base.y = *(f32 *)(entry + 8) - *(f32 *)(entry + 0x10) / 2.0f;
        p1 = base;
        p2 = base;
        p2.x -= 20.0f;
        gxsubInit();
        {
            union LocalCol col2;
            union LocalCol col = {0};
            col.b[3] = (u8)*(s32 *)(entry + 0x34);
            col2 = col;
            gxsubDrawLine(&p1.x, &p2.x, 0x20, col2.b);
        }
    }
}

s32 func_8018c7dc(s32 id, s32 groupIdx) {
    s32 _id = id;
    u32 i;
    for (i = 0; i < 7; i++) {
        if (groupIdx == animPoseGetGroupIdx(_id, lbl_80429e18[i])) {
            return 1;
        }
    }
    return 0;
}

s32 func_8018c85c(s32 id, s32 groupIdx) {
    s32 _id = id;
    u32 i;
    for (i = 0; i < 11; i++) {
        if (groupIdx == animPoseGetGroupIdx(_id, lbl_80429e34[i])) {
            return 1;
        }
    }
    return 0;
}

s32 func_8018c8dc(s32 id, s32 groupIdx) {
    s32 _id = id;
    u32 i;
    for (i = 0; i < 7; i++) {
        if (groupIdx == animPoseGetGroupIdx(_id, lbl_80429e60[i])) {
            return 1;
        }
    }
    return 0;
}

s32 func_8018c95c(s32 id, s32 groupIdx) {
    s32 _id = id;
    u32 i;
    for (i = 0; i < 3; i++) {
        if (groupIdx == animPoseGetGroupIdx(_id, lbl_80429e7c[i])) {
            return 1;
        }
    }
    return 0;
}

void func_8018d1ac(void) {
    animPoseRelease(*(s32 *)(lbl_805ae0f0 + 0x174));
    smartFree(*(void **)(lbl_805ae0f0 + 0x178));
    *(s32 *)(lbl_805ae0f0 + 0x174) = -1;
    *(void **)(lbl_805ae0f0 + 0x178) = NULL;
}

void func_8018e9cc(s32 mode) {
    u8 *ap = animGetPtr();
    GXSetBlendMode(0, 1, 0, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(6, 0x7f, 1, 0, 0);
    GXSetZMode(0, 3, 1);
    *(s32 *)(ap + 0xe0) = mode;
}

void func_8018efb0(void) {
}

void func_8019345c(void) {
    if (*(void **)(lbl_805ae0f0 + 0x180) != NULL) {
        fileFree(*(void **)(lbl_805ae0f0 + 0x180));
    }
    *(void **)(lbl_805ae0f0 + 0x180) = NULL;
}

void func_80193860(s32 idx) {
    *(u8 *)(lbl_805ae930 + 0x39 + idx) = 1;
}

void func_80193874(s32 idx) {
    *(u8 *)(lbl_805ae930 + 0x39 + idx) = 0;
}

void func_801950f8(f32 val) {
    *(f32 *)(lbl_805ae930 + 0x3c) = val;
}


extern void * __memAlloc(s32 heap, u32 size);
extern void charPixlItemWinInit(void);
extern void func_8019beb4(void);
extern void func_80243958(void);
typedef struct { u8 pad0[4]; u16 iconId; u8 pad6[2]; const char *animName; const char *poseName; u8 pad10[0x17]; u8 flag27; u8 pad28[4]; } PwItemData;
extern PwItemData itemDataTable[];
extern u8 * npcGetTribe(s32 id);
extern const char * msgSearch(const char * name);
extern s32 sprintf(char * dst, const char * fmt, ...);
extern char lbl_80513970[];
extern s32 FontGetMessageWidthLine(const char * msg, u16 * outLines);
extern s32 lbl_80429c68[][4];
extern u8 * lbl_805ae0f4;
extern void * memset(void * dst, s32 val, u32 size);
extern u8 * marioGetPtr(void);
extern s32 func_8012b4ac(void);
extern s32 * lbl_8042a028[][4];
extern void hudHide(void);

void pausewinInit(void);
void pausewinSetMessageCard(u8 * entry, s32 itemId);
s32 pluswinCheckChapterUnlocked(s32 chapter, s32 sub);
void minuswinOpen(void);

void pausewinInit(void) {
    s32 i;
    lbl_805ae930 = (u8 *)__memAlloc(0, 0x40);
    *(s32 *)lbl_805ae930 = 0x80;
    *(void **)(lbl_805ae930 + 4) = __memAlloc(0, (u32)(*(s32 *)lbl_805ae930 * 0x78));
    *(void **)(lbl_805ae930 + 0x18) = __memAlloc(0, (u32)(*(s32 *)lbl_805ae930 * 4));
    for (i = 0; i < *(s32 *)lbl_805ae930; i++) {
        (*(s32 **)(lbl_805ae930 + 0x18))[i] = -1;
    }
    *(s32 *)(lbl_805ae930 + 8) = 0;
    *(s32 *)(lbl_805ae930 + 0xc) = 0;
    *(s32 *)(lbl_805ae930 + 0x10) = 0;
    *(s32 *)(lbl_805ae930 + 0x14) = 0;
    lbl_805ae930[0x39] = 1;
    lbl_805ae930[0x3a] = 1;
    charPixlItemWinInit();
    func_80180cd0();
    func_80181924();
    func_8019beb4();
    func_80243958();
}

void pausewinSetMessageCard(u8 * entry, s32 itemId) {
    if (itemId > 0) {
        u8 * item = (u8 *)itemDataTable + itemId * 0x2c;
        u16 tribeId = *(u16 *)(item + 0x28);
        u16 lines;
        if ((s32)tribeId != -1) {
            u8 * tribe = npcGetTribe(tribeId);
            const char * fmt = msgSearch(*(const char **)(item + 0x14));
            sprintf(lbl_80513970, fmt, tribe[0x18], tribe[0x64]);
            *(const char **)(entry + 0x54) = lbl_80513970;
        } else {
            *(const char **)(entry + 0x54) = msgSearch(*(const char **)(item + 0x14));
        }
        FontGetMessageWidthLine(*(const char **)(entry + 0x54), &lines);
        *(s32 *)(entry + 0x50) = (s32)lines + 1;
        *(s32 *)(entry + 0x4c) = 0;
        *(f32 *)(entry + 0x58) = 0.0f;
    } else {
        *(const char **)(entry + 0x54) = NULL;
        *(s32 *)(entry + 0x50) = 0;
        *(s32 *)(entry + 0x4c) = 0;
        *(f32 *)(entry + 0x58) = 0.0f;
    }
}

s32 pluswinCheckChapterUnlocked(s32 chapter, s32 sub) {
    s32 req = lbl_80429c68[chapter][sub];
    if (req == -1) {
        if (evtGetValue(NULL, -129998896) == 0) return 0;
    } else if (req == -2) {
        if (evtGetValue(NULL, -129998898) == 0) return 0;
    } else if (req == -3) {
        if (evtGetValue(NULL, -129998894) == 0) return 0;
    } else if (req == -4) {
        if (evtGetValue(NULL, -129998895) == 0) return 0;
    } else {
        if (evtGetValue(NULL, -170000000) < req) return 0;
    }
    return 1;
}

void minuswinOpen(void) {
    u8 * mp;
    s32 mode;
    s32 * list;
    s32 count;
    memset(lbl_805ae0f4, 0, 0x74);
    *(s32 *)(lbl_805ae0f4 + 4) = -1;
    *(s32 *)(lbl_805ae0f4 + 0) = 0;
    *(s32 *)(lbl_805ae0f4 + 8) = 0;
    *(f32 *)(lbl_805ae0f4 + 0xc) = 0.0f;
    mp = marioGetPtr();
    mode = 0;
    if (*(u32 *)(mp + 4) & 0x00400000U) {
        mode = 2;
        if (*(u32 *)(mp + 4) & 0x00200000U) {
            mode = 3;
        }
    } else if (func_8012b4ac() != 0 || (*(u32 *)(mp + 4) & 0x100U)) {
        mode = 1;
    }
    list = lbl_8042a028[*(s8 *)(mp + 0x38)][mode];
    for (count = 0; list[count] != -1; count++) {
        *(s32 *)(lbl_805ae0f4 + 0x10 + count * 0xc) = list[count];
        *(s32 *)(lbl_805ae0f4 + 0x14 + count * 0xc) = count * 4;
        *(f32 *)(lbl_805ae0f4 + 0x18 + count * 0xc) = 0.0f;
    }
    *(s32 *)(lbl_805ae0f4 + 0x70) = count;
    hudHide();
}

typedef void (*PausewinDeleteCb)(u8 * entry);

void _pausewinDelete(s32 id) {
    if (id == -1) {
        return;
    }
    u8 * entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
    if (!(*(u16 *)entry & 1U)) {
        return;
    }
    PausewinDeleteCb cb = *(PausewinDeleteCb *)(entry + 0x74);
    if (cb != NULL) {
        cb(entry);
    }
    *(u16 *)entry = 0;
    {
        s32 i;
        for (i = 0; i < *(s32 *)lbl_805ae930; i++) {
            if (id == (*(s32 **)(lbl_805ae930 + 0x18))[i]) {
                (*(s32 **)(lbl_805ae930 + 0x18))[i] = -1;
                break;
            }
        }
    }
    if (*(s32 *)(entry + 0x40) == 0) {
        s32 type = *(s32 *)(entry + 0x44);
        if (type < 0x37) {
            *(s32 *)(lbl_805ae930 + 0xc) -= 1;
            if (*(s32 *)(lbl_805ae930 + 0xc) == 0 && *(void **)(lbl_805ae930 + 8) != NULL) {
                fileFree(*(void **)(lbl_805ae930 + 8));
                *(void **)(lbl_805ae930 + 8) = NULL;
            }
        } else if (type < 0x58) {
            *(s32 *)(lbl_805ae930 + 0x14) -= 1;
            if (*(s32 *)(lbl_805ae930 + 0x14) == 0 && *(void **)(lbl_805ae930 + 0x10) != NULL) {
                fileFree(*(void **)(lbl_805ae930 + 0x10));
                *(void **)(lbl_805ae930 + 0x10) = NULL;
            }
        }
    }
}


typedef struct PwColor {
    u8 r, g, b, a;
} PwColor;

extern void GXGetScissor(u32 *left, u32 *top, u32 *wd, u32 *ht);
extern void func_80193888(u16 left, u16 top, u16 wd, u16 ht);
extern u16 FontGetMessageWidth(const char *msg);
extern void PSMTXScale(f32 m[3][4], f32 x, f32 y, f32 z);
extern void PSMTXTrans(f32 m[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 ab[3][4]);
extern void FontDrawStart_alpha(u8 alpha);
extern void FontDrawMessageMtx(const f32 mtx[3][4], const char *msg);
extern void iconDispGxCol(const f32 mtx[3][4], s32 flags, s32 iconId, PwColor col);

void pausewinMsgBoxDisp(u8 *win);
void pausewinMsgBoxDisp(u8 *win) {
    u32 sx, sy, sw, sh;
    f32 mtxMain[3][4];
    f32 mtxScale[3][4];
    f32 msgW, maxW, diff, step;

    if (*(const char **)(win + 0x54) == NULL) {
        return;
    }

    GXGetScissor(&sx, &sy, &sw, &sh);
    func_80193888(
        (u16)(u32)(*(f32 *)(win + 0x04) + 304.0f),
        (u16)(u32)((240.0f - *(f32 *)(win + 0x08)) + 10.0f),
        (u16)(u32)(*(f32 *)(win + 0x0c)),
        (u16)(u32)(*(f32 *)(win + 0x10) - 20.0f)
    );

    msgW = (f32)FontGetMessageWidth(*(const char **)(win + 0x54));
    maxW = (*(f32 *)(win + 0x0c) - 40.0f) - 5.0f;
    if (msgW > maxW) {
        PSMTXScale(mtxScale, maxW / msgW, 1.0f, 1.0f);
    } else {
        PSMTXScale(mtxScale, 1.0f, 1.0f, 1.0f);
    }

    diff = (f32)(*(s32 *)(win + 0x4c) * 0x1c) - *(f32 *)(win + 0x58);
    if (diff > 0.0f) {
        step = diff / 4.0f;
    } else {
        step = (2.0f * (diff / 4.0f)) / 3.0f;
    }
    *(f32 *)(win + 0x58) += step;

    PSMTXTrans(mtxMain, *(f32 *)(win + 0x04) + 20.0f, (*(f32 *)(win + 0x08) - 14.0f) + *(f32 *)(win + 0x58), 0.0f);
    PSMTXConcat(mtxMain, mtxScale, mtxMain);
    FontDrawStart_alpha((u8)*(s32 *)(win + 0x34));
    FontDrawMessageMtx(mtxMain, *(const char **)(win + 0x54));
    func_80193888((u16)sx, (u16)sy, (u16)sw, (u16)sh);

    if (*(s32 *)(win + 0x50) > 2) {
        PwColor col = {0xff, 0xff, 0xff, 0xff};
        col.a = (u8)*(s32 *)(win + 0x34);
        PSMTXTrans(mtxMain, (*(f32 *)(win + 0x04) + *(f32 *)(win + 0x0c)) - 20.0f, (*(f32 *)(win + 0x08) - *(f32 *)(win + 0x10)) + 18.0f, 0.0f);
        PSMTXScale(mtxScale, 0.6f, 0.6f, 0.6f);
        PSMTXConcat(mtxMain, mtxScale, mtxMain);
        iconDispGxCol(mtxMain, 0x4010, 0x30, col);
    }
}


extern double sin(double x);
extern void gxsubInit_Tpl(void *tpl);
extern void gxsubDrawTextureMtx(s32 id, const f32 mtx[3][4], PwColor col);
extern u8 *camGetCurPtr(void);
extern void TPLGetGXTexObjFromPalette(void *tpl, void *texObj, u32 id);
extern void GXLoadTexObj(void *texObj, s32 mapId);
extern u16 GXGetTexObjWidth(void *texObj);
extern u16 GXGetTexObjHeight(void *texObj);
extern void GXSetNumTexGens(u8 n);
extern void GXSetTexCoordGen2(s32 dst, s32 type, s32 src, u32 mtx, u8 norm, u32 ptMtx);
extern void GXLoadPosMtxImm(const f32 mtx[3][4], u32 id);
extern void GXSetCurrentMtx(u32 id);
extern void GXBegin(u8 prim, u8 vtxfmt, u16 nverts);
extern u8 *lbl_805ae930;
extern u8 *gp;

static inline void pwGXPos3f32(f32 x, f32 y, f32 z) {
    *(volatile f32 *)0xCC008000 = x;
    *(volatile f32 *)0xCC008000 = y;
    *(volatile f32 *)0xCC008000 = z;
}
static inline void pwGXTex2f32(f32 s, f32 t) {
    *(volatile f32 *)0xCC008000 = s;
    *(volatile f32 *)0xCC008000 = t;
}

void pluswinChapterButtonDisp(u8 *win);
void pluswinChapterButtonDisp(u8 *win) {
    f32 mtx[3][4];
    f32 mtx2[3][4];
    PwColor col = {0xff, 0xff, 0xff, 0x00};
    s32 ch;
    f32 offset, s;

    col.a = (u8)*(s32 *)(win + 0x34);
    ch = *(s32 *)(win + 0x5c);
    offset = 2.0f * (f32)sin((f32)*(u32 *)(gp + 0x14) / 10.0f);
    if (ch < 4) {
        PSMTXTrans(mtx, *(f32 *)(win + 4) - 28.0f, (*(f32 *)(win + 8) - 32.0f) + offset, 0.0f);
    } else {
        PSMTXTrans(mtx, (*(f32 *)(win + 4) + *(f32 *)(win + 0xc)) + 28.0f, (*(f32 *)(win + 8) - 32.0f) + offset, 0.0f);
    }
    iconDispGxCol(mtx, 0x10, (u16)(ch + 0x31), col);

    col = (PwColor){0, 0, 0, (u8)((*(u32 *)(win + 0x34) >> 1) & 0x7f)};
    gxsubInit_Tpl(*(void **)(*(u8 **)(*(u8 **)(lbl_805ae930 + 8) + 0xa4)));
    PSMTXTrans(mtx2, 0.0f, -5.0f - offset, 0.0f);
    PSMTXConcat(mtx, mtx2, mtx);
    s = 1.0f - (0.2f * (2.0f + offset)) / 4.0f;
    PSMTXScale(mtx2, s, 0.2f * s, 1.0f);
    PSMTXConcat(mtx, mtx2, mtx);
    gxsubDrawTextureMtx(0x18, mtx, col);
}

void pluswinBgDispSub(u8 *win, s32 texId, f32 xOff, f32 yOff);
void pluswinBgDispSub(u8 *win, s32 texId, f32 xOff, f32 yOff) {
    u8 texObj[0x20];
    u8 *cam = camGetCurPtr();
    f32 w, h;
    s32 i, j;

    TPLGetGXTexObjFromPalette(*(void **)(*(u8 **)(*(u8 **)(lbl_805ae930 + 8) + 0xa4)), texObj, (u32)texId);
    GXLoadTexObj(texObj, 0);
    w = (f32)GXGetTexObjWidth(texObj);
    h = (f32)GXGetTexObjHeight(texObj);
    w *= 4.0f;
    h *= 4.0f;
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            f32 mtx[3][4];
            f32 px = xOff + (*(f32 *)(win + 4) + *(f32 *)(win + 0xc) * (f32)(i - 2));
            f32 py = yOff + (*(f32 *)(win + 8) - *(f32 *)(win + 0x10) * (f32)(j - 2));
            PSMTXTrans(mtx, px, py, 0.0f);
            PSMTXConcat((const f32 (*)[4])(cam + 0x54), mtx, mtx);
            GXLoadPosMtxImm(mtx, 0);
            GXSetCurrentMtx(0);
            GXBegin(0x80, 0, 4);
            pwGXPos3f32(-w / 2.0f, -h / 2.0f, 0.0f);
            pwGXTex2f32(0.0f, 1.0f);
            pwGXPos3f32(w / 2.0f, -h / 2.0f, 0.0f);
            pwGXTex2f32(1.0f, 1.0f);
            pwGXPos3f32(w / 2.0f, h / 2.0f, 0.0f);
            pwGXTex2f32(1.0f, 0.0f);
            pwGXPos3f32(-w / 2.0f, h / 2.0f, 0.0f);
            pwGXTex2f32(0.0f, 0.0f);
        }
    }
}


extern void *pouchGetPtr(void);
extern const char *msgSearch(const char *name);

void func_80191350(u8 *entry);
void func_80191350(u8 *entry) {
    char buf[0x100];
    f32 m1[3][4];
    f32 m2[3][4];
    s32 count;
    f32 w;
    f32 maxW;

    pouchGetPtr();
    count = pouchCountRecipesKnown();
    sprintf(buf, (lbl_80336f8c + 0x2af), msgSearch((lbl_80336f8c + 0x2b9)), count, 0x60);
    w = (f32)FontGetMessageWidth(buf);
    maxW = *(f32 *)(entry + 0xc) - 20.0f;
    if (w > maxW) {
        PSMTXTrans(m1, (*(f32 *)(entry + 0xc) / 2.0f + *(f32 *)(entry + 4)) - maxW / 2.0f, *(f32 *)(entry + 8) - 10.0f, 0.0f);
        PSMTXScale(m2, maxW / w, 0.66f, 1.0f);
        PSMTXConcat(m1, m2, m1);
    } else {
        PSMTXTrans(m1, (*(f32 *)(entry + 0xc) / 2.0f + *(f32 *)(entry + 4)) - w / 2.0f, *(f32 *)(entry + 8) - 10.0f, 0.0f);
        PSMTXScale(m2, 1.0f, 0.66f, 1.0f);
        PSMTXConcat(m1, m2, m1);
    }
    FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));
    FontDrawMessageMtx(m1, buf);
}


typedef struct PwGXColor {
    u8 r, g, b, a;
} PwGXColor;
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 cur, s32 max);
extern u8 lbl_80336b90[];
extern u8 lbl_804299c8[];
extern void gxsubInit_Colour(void);
extern void gxsubDrawQuadGradient(f32 x, f32 y, f32 w, f32 h, PwGXColor c1, PwGXColor c2);
extern void gxsubDrawLineSquare(s32 width, PwGXColor col, f32 x, f32 y, f32 w, f32 h);
extern void GXSetCullMode(s32 mode);
extern void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, PwGXColor col);
extern void GXSetNumChans(u8 n);
extern void GXSetChanCtrl(s32 chan, s32 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
extern void GXSetChanMatColor(s32 chan, PwGXColor col);
extern void GXSetNumTevStages(u8 n);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 out_reg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 out_reg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevSwapMode(s32 stage, s32 ras, s32 tex);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern s32 pouchCheckRecipeKnown(s32 id);
extern s32 pouchCheckHaveItem(s32 id);
extern void FontDrawColor(PwGXColor col);

void pluswinBgDisp(u8 *entry);
void pluswinBgDisp(u8 *entry) {
    u32 scX, scY, scW, scH;
    PwGXColor cTop, cBot;
    f32 t, inv;
    u8 *p;
    u32 i;

    camGetCurPtr();
    *(s32 *)(lbl_805ae0f0 + 0x190) += 1;
    if (*(s32 *)(lbl_805ae0f0 + 0x190) > 0x17) {
        *(s32 *)(lbl_805ae0f0 + 0x190) = 0x17;
    }
    t = intplGetValue(0xb, 0.0f, 1.0f, *(s32 *)(lbl_805ae0f0 + 0x190), 0x17);
    inv = 1.0f - t;
    {
        u8 *w = lbl_805ae0f0;
        u8 *dst = lbl_80336b90 + (*(s32 *)(w + 0x88) << 3);
        u32 alpha = *(u32 *)(entry + 0x34);
        cTop.r = (u8)(s32)((f32)*(u8 *)(w + 0x194) * inv + t * (f32)dst[0]);
        cTop.g = (u8)(s32)((f32)*(u8 *)(w + 0x195) * inv + t * (f32)dst[1]);
        cTop.b = (u8)(s32)((f32)*(u8 *)(w + 0x196) * inv + t * (f32)dst[2]);
        cTop.a = (u8)alpha;
        cBot.r = (u8)(s32)((f32)*(u8 *)(w + 0x198) * inv + t * (f32)dst[4]);
        cBot.g = (u8)(s32)((f32)*(u8 *)(w + 0x199) * inv + t * (f32)dst[5]);
        cBot.b = (u8)(s32)((f32)*(u8 *)(w + 0x19a) * inv + t * (f32)dst[6]);
        cBot.a = (u8)alpha;
        *(u8 *)(w + 0x19c) = cTop.r;
        *(u8 *)(w + 0x19d) = cTop.g;
        *(u8 *)(w + 0x19e) = cTop.b;
        *(u8 *)(w + 0x19f) = (u8)alpha;
        *(u8 *)(lbl_805ae0f0 + 0x1a0) = cBot.r;
        *(u8 *)(lbl_805ae0f0 + 0x1a1) = cBot.g;
        *(u8 *)(lbl_805ae0f0 + 0x1a2) = cBot.b;
        *(u8 *)(lbl_805ae0f0 + 0x1a3) = (u8)alpha;
    }
    gxsubInit_Colour();
    gxsubDrawQuadGradient(*(f32 *)(entry + 4), *(f32 *)(entry + 8), *(f32 *)(entry + 0xc), *(f32 *)(entry + 0x10), cTop, cBot);
    gxsubInit();
    {
        PwGXColor lineCol = {0, 0, 0, 0};
        lineCol.a = (u8)*(u32 *)(entry + 0x34);
        gxsubDrawLineSquare(0x10, lineCol, *(f32 *)(entry + 4), *(f32 *)(entry + 8), *(f32 *)(entry + 0xc), *(f32 *)(entry + 0x10));
    }
    GXGetScissor(&scX, &scY, &scW, &scH);
    func_80193888((u16)(u32)(304.0f + *(f32 *)(entry + 4)), (u16)(u32)(240.0f - *(f32 *)(entry + 8)), (u16)(u32)*(f32 *)(entry + 0xc), (u16)(u32)*(f32 *)(entry + 0x10));
    GXSetCullMode(0);
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, (PwGXColor){0xff, 0xff, 0xff, 0xff});
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    {
        PwGXColor matCol = {0xff, 0xff, 0xff, 0x00};
        matCol.a = (u8)*(u32 *)(entry + 0x34);
        GXSetChanMatColor(4, matCol);
    }
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 0xc);
    GXSetTevAlphaIn(0, 7, 4, 5, 7);
    GXSetTevSwapMode(0, 0, 0);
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

    p = lbl_804299c8;
    for (i = 0; i < 8; i++, p += 0x14) {
        *(f32 *)(p + 4) = 0.5f * *(f32 *)(p + 0xc) + *(f32 *)(p + 4);
        *(f32 *)(p + 8) = 0.5f * *(f32 *)(p + 0x10) + *(f32 *)(p + 8);
        if (*(f32 *)(p + 4) < 0.0f) {
            *(f32 *)(p + 4) += *(f32 *)(entry + 0xc);
        }
        if (*(f32 *)(p + 4) > *(f32 *)(entry + 0xc)) {
            *(f32 *)(p + 4) -= *(f32 *)(entry + 0xc);
        }
        if (*(f32 *)(p + 8) < 0.0f) {
            *(f32 *)(p + 8) += *(f32 *)(entry + 0x10);
        }
        if (*(f32 *)(p + 8) > *(f32 *)(entry + 0x10)) {
            *(f32 *)(p + 8) -= *(f32 *)(entry + 0x10);
        }
        pluswinBgDispSub(entry, *(s32 *)(p + 0), *(f32 *)(p + 4), *(f32 *)(p + 8));
    }
    func_80193888((u16)scX, (u16)scY, (u16)scW, (u16)scH);
}

void func_80191128(u8 *entry);
void func_80191128(u8 *entry) {
    PwGXColor bgCol = {0xd8, 0xff, 0x7f, 0x00};
    PwGXColor lineCol = {0, 0, 0, 0};
    s32 itemId = (*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)];
    const char *msg;
    f32 w, maxW;
    f32 m1[3][4], m2[3][4];

    bgCol.a = (u8)*(u32 *)(entry + 0x34);
    lineCol.a = (u8)*(u32 *)(entry + 0x34);
    if (*(u32 *)(lbl_805ae0f0 + 0x1a8) & 1) {
        return;
    }
    gxsubInit_Colour();
    gxsubDrawQuadGradient(*(f32 *)(entry + 4), *(f32 *)(entry + 8), *(f32 *)(entry + 0xc), *(f32 *)(entry + 0x10), bgCol, bgCol);
    gxsubInit();
    gxsubDrawLineSquare(0x10, lineCol, *(f32 *)(entry + 4), *(f32 *)(entry + 8), *(f32 *)(entry + 0xc), *(f32 *)(entry + 0x10));

    if (pouchCheckRecipeKnown(itemId)) {
        msg = msgSearch(*(const char **)((u8 *)itemDataTable + itemId * 0x2c + 0x10));
        w = (f32)FontGetMessageWidth(msg);
    } else {
        msg = msgSearch((lbl_80336ab8 + 0x221));
        w = (f32)FontGetMessageWidth(msg);
    }
    maxW = *(f32 *)(entry + 0xc) - 20.0f;
    if (w > maxW) {
        PSMTXTrans(m1, (*(f32 *)(entry + 0xc) - maxW) / 2.0f + *(f32 *)(entry + 4), *(f32 *)(entry + 8) - 2.0f, 0.0f);
        PSMTXScale(m2, maxW / w, 1.0f, 1.0f);
        PSMTXConcat(m1, m2, m1);
    } else {
        PSMTXTrans(m1, (*(f32 *)(entry + 0xc) - w) / 2.0f + *(f32 *)(entry + 4), *(f32 *)(entry + 8) - 2.0f, 0.0f);
    }
    FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));
    FontDrawMessageMtx(m1, msg);
}

void func_80193498(u8 *entry);
void func_80193498(u8 *entry) {
    PwGXColor bgCol = {0x5b, 0xeb, 0xd5, 0x00};
    PwGXColor lineCol = {0, 0, 0, 0};
    s32 itemId = *(s32 *)(lbl_805ae0f0 + 0x164) + 0xea;
    const char *msg;
    f32 w, maxW;
    f32 m1[3][4], m2[3][4];

    lineCol.a = bgCol.a = (u8)*(u32 *)(entry + 0x34);
    if (*(u32 *)(lbl_805ae0f0 + 0x1a8) & 1) {
        return;
    }
    gxsubInit_Colour();
    gxsubDrawQuadGradient(*(f32 *)(entry + 4), *(f32 *)(entry + 8), *(f32 *)(entry + 0xc), *(f32 *)(entry + 0x10), bgCol, bgCol);
    gxsubInit();
    gxsubDrawLineSquare(0x10, lineCol, *(f32 *)(entry + 4), *(f32 *)(entry + 8), *(f32 *)(entry + 0xc), *(f32 *)(entry + 0x10));

    if (pouchCheckHaveItem(itemId)) {
        msg = msgSearch(*(const char **)((u8 *)itemDataTable + itemId * 0x2c + 0x10));
        w = (f32)FontGetMessageWidth(msg);
    } else {
        msg = msgSearch(lbl_80336ab8 + 0x221);
        w = (f32)FontGetMessageWidth(msg);
    }
    maxW = *(f32 *)(entry + 0xc) - 20.0f;
    if (w > maxW) {
        PSMTXTrans(m1, (*(f32 *)(entry + 0xc) - maxW) / 2.0f + *(f32 *)(entry + 4), *(f32 *)(entry + 8) - 2.0f, 0.0f);
        PSMTXScale(m2, maxW / w, 1.0f, 1.0f);
        PSMTXConcat(m1, m2, m1);
    } else {
        PSMTXTrans(m1, (*(f32 *)(entry + 0xc) - w) / 2.0f + *(f32 *)(entry + 4), *(f32 *)(entry + 8) - 2.0f, 0.0f);
    }
    FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));
    FontDrawMessageMtx(m1, msg);
}

void pluswinChapterLevelDisp(u8 *entry);
void pluswinChapterLevelDisp(u8 *entry) {
    f32 mtx[3][4];
    char buf[0x20];
    f32 w;

    sprintf(buf, (lbl_80336f8c + 0x21b), *(s32 *)(entry + 0x5c) + 1, *(s32 *)(entry + 0x60) + 1);
    w = (f32)FontGetMessageWidth(buf);
    if (!(*(u16 *)entry & 0x10)) {
        PSMTXTrans(mtx, (*(f32 *)(entry + 0xc) - w) / 2.0f + *(f32 *)(entry + 4), 2.0f + *(f32 *)(entry + 8), 0.0f);
    } else {
        PSMTXTrans(mtx, ((*(f32 *)(entry + 0xc) - w) / 2.0f + *(f32 *)(entry + 4)) - 5.0f, 5.0f + (2.0f + *(f32 *)(entry + 8)), 0.0f);
    }
    FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));
    FontDrawColor((PwGXColor){0xff, 0xff, 0xff, 0xff});
    FontDrawMessageMtx(mtx, buf);
}


typedef struct PwSousaEntry {
    f32 x;
    f32 y;
    f32 ox;
    f32 oy;
    f32 maxW;
} PwSousaEntry;

extern PwSousaEntry lbl_8042a068[];
extern s32 strcmp(const char *a, const char *b);
void func_80193a04(const char *msgName, s32 idx, f32 alpha);

void func_80193a04(const char *msgName, s32 idx, f32 alpha) {
    const char *msg = msgSearch(msgName);
    f32 scale = 0.8f;
    f32 w = scale * (f32)FontGetMessageWidth(msg);
    f32 x = lbl_8042a068[idx].x + lbl_8042a068[idx].ox;
    f32 y = lbl_8042a068[idx].y + lbl_8042a068[idx].oy;
    f32 maxW = lbl_8042a068[idx].maxW;
    f32 mtx[3][4];
    f32 smtx[3][4];

    if (strcmp(msgName, (lbl_80336f8c + 0x2ef)) == 0) {
        y -= 10.0f;
    }
    if (*(u32 *)((u8 *)gp + 8) == 5 && strcmp(msgName, (lbl_80336f8c + 0x2fb)) == 0) {
        y += 8.0f;
    }

    if (w > maxW) {
        PSMTXTrans(mtx, x, 15.0f * (1.0f - alpha) + y, 0.0f);
        PSMTXScale(smtx, scale * (maxW / w), scale, scale);
        PSMTXConcat(mtx, smtx, mtx);
    } else {
        PSMTXTrans(mtx, (maxW - w) / 2.0f + x, 15.0f * (1.0f - alpha) + y, 0.0f);
        PSMTXScale(smtx, scale, scale, scale);
        PSMTXConcat(mtx, smtx, mtx);
    }

    FontDrawStart_alpha((u8)(255.0f * alpha));
    FontDrawMessageMtx(mtx, msg);
}


extern PwItemData itemDataTable[];
extern void GXGetScissor(u32 *left, u32 *top, u32 *width, u32 *height);
extern void func_80193888(u16 left, u16 top, u16 width, u16 height);
extern void PSMTXRotRad(f32 mtx[3][4], char axis, f32 rad);
void func_80192a98(u8 *entry);

void func_80192a98(u8 *entry) {
    PwColor col = {0xff, 0xff, 0xff, 0x00};
    s32 itemId = *(s32 *)(entry + 0x5c);
    f32 mtx[3][4];

    col.a = (u8)*(u32 *)(entry + 0x34);

    if (pouchCheckHaveItem(itemId) == 0) {
        gxsubInit_Tpl(*(void **)*(void **)(*(u8 **)(lbl_805ae930 + 8) + 0xa4));
        PSMTXTrans(mtx, *(f32 *)(entry + 0xc) / 2.0f + *(f32 *)(entry + 4), *(f32 *)(entry + 8) - *(f32 *)(entry + 0x10) / 2.0f, 0.0f);
        gxsubDrawTextureMtx(0x13, mtx, col);
    } else if (evtGetValue(0, itemId - 0x7bfa4ac) == 0) {
        PSMTXTrans(mtx, *(f32 *)(entry + 0xc) / 2.0f + *(f32 *)(entry + 4), *(f32 *)(entry + 8) - *(f32 *)(entry + 0x10) / 2.0f, 0.0f);
        iconDispGxCol(mtx, 0x4010, *(u16 *)((u8 *)itemDataTable + itemId * 0x2c + 4), col);
    } else {
        PSMTXTrans(mtx, *(f32 *)(entry + 0xc) / 2.0f + *(f32 *)(entry + 4), *(f32 *)(entry + 8) - *(f32 *)(entry + 0x10) / 2.0f, 0.0f);
        iconDispGxCol(mtx, 0x4010, *(u16 *)((u8 *)itemDataTable + itemId * 0x2c + 4), col);
        gxsubInit_Tpl(*(void **)*(void **)(*(u8 **)(lbl_805ae930 + 8) + 0xa4));
        gxsubDrawTextureMtx(0x12, mtx, col);
    }

    if (itemId == 0xea) {
        s32 page = *(s32 *)(lbl_805ae0f0 + 0x164) / 24;
        u32 sx, sy, sw, sh;
        f32 amtx[3][4];
        f32 rmtx[3][4];

        GXGetScissor(&sx, &sy, &sw, &sh);
        func_80193888(0, 0, 0x260, 0x1e0);

        if (page > 0 && (*(u32 *)((u8 *)gp + 0x14) & 0x1f) < 20) {
            PSMTXTrans(amtx, 220.0f, 130.0f, 0.0f);
            iconDispGxCol(amtx, 0x4010, 0x14c, col);
        }
        if (page < 1 && (*(u32 *)((u8 *)gp + 0x14) & 0x1f) < 20) {
            PSMTXTrans(amtx, 220.0f, -90.0f, 0.0f);
            PSMTXRotRad(rmtx, 'z', 3.1415927f);
            PSMTXConcat(amtx, rmtx, amtx);
            iconDispGxCol(amtx, 0x4010, 0x14c, col);
        }

        func_80193888((u16)sx, (u16)sy, (u16)sw, (u16)sh);
    }
}


extern void GXSetScissor(u32 left, u32 top, u32 width, u32 height);
void func_801936b8(u8 *entry);

void func_801936b8(u8 *entry) {
    s32 count;
    s32 i;
    char buf[0x100];
    f32 w;
    f32 maxW;
    f32 mtx[3][4];
    f32 smtx[3][4];

    pouchGetPtr();
    count = 0;
    for (i = 0; i < 48; i++) {
        if (evtGetValue(0, i - 0x7bfa3c2) != 0) {
            count++;
        }
    }

    sprintf(buf, (lbl_80336f8c + 0x2af), msgSearch((lbl_80336f8c + 0x2e6)), count, 48);
    w = (f32)FontGetMessageWidth(buf);
    maxW = *(f32 *)(entry + 0xc) - 20.0f;

    if (w > maxW) {
        PSMTXTrans(mtx, (*(f32 *)(entry + 0xc) / 2.0f + *(f32 *)(entry + 4)) - maxW / 2.0f, *(f32 *)(entry + 8) - 10.0f, 0.0f);
        PSMTXScale(smtx, maxW / w, 0.66f, 1.0f);
        PSMTXConcat(mtx, smtx, mtx);
    } else {
        PSMTXTrans(mtx, (*(f32 *)(entry + 0xc) / 2.0f + *(f32 *)(entry + 4)) - w / 2.0f, *(f32 *)(entry + 8) - 10.0f, 0.0f);
        PSMTXScale(smtx, 1.0f, 0.66f, 1.0f);
        PSMTXConcat(mtx, smtx, mtx);
    }

    FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));
    FontDrawMessageMtx(mtx, buf);
}

void func_80193888(u16 left, u16 top, u16 width, u16 height) {
    u8 *cam;

    camGetCurPtr();
    cam = camGetPtr(0xb);
    if (!(*(u32 *)cam & 0x10000000)) {
        GXSetScissor(left, top, width, height);
        return;
    }
    if (left == 0 && width == 0x260) {
        GXSetScissor(left, top, width, height);
        return;
    }
    {
        f32 x0 = (f32)left - 304.0f;
        f32 x1 = x0 + (f32)width;
        f32 w = (f32)*(u16 *)((u8 *)gp + 0x1a) * *(f32 *)(camGetPtr(0xb) + 0x18c);
        f32 scale = (f32)*(u16 *)((u8 *)gp + 0x18) / w;
        f32 nx0, nx1;
        x0 *= scale;
        x1 *= scale;
        nx0 = 304.0f + x0;
        nx1 = 304.0f + x1;
        GXSetScissor((u16)nx0, top, (u16)(nx1 - nx0), height);
    }
}


void func_80190eb8(u8 *entry);

void func_80190eb8(u8 *entry) {
    PwColor col = {0xff, 0xff, 0xff, 0x00};
    s32 itemId = *(s32 *)(entry + 0x5c);
    f32 mtx[3][4];
    f32 smtx[3][4];

    col.a = (u8)*(u32 *)(entry + 0x34);

    if (pouchCheckRecipeKnown(itemId)) {
        PSMTXTrans(mtx, *(f32 *)(entry + 0xc) / 2.0f + *(f32 *)(entry + 4), (*(f32 *)(entry + 8) - *(f32 *)(entry + 0x10) / 2.0f) - 20.0f, 0.0f);
        PSMTXScale(smtx, 1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, smtx, mtx);
        iconDispGxCol(mtx, 0x10, *(u16 *)((u8 *)itemDataTable + itemId * 0x2c + 4), col);
    } else {
        gxsubInit_Tpl(*(void **)*(void **)(*(u8 **)(lbl_805ae930 + 8) + 0xa4));
        PSMTXTrans(mtx, *(f32 *)(entry + 0xc) / 2.0f + *(f32 *)(entry + 4), *(f32 *)(entry + 8) - *(f32 *)(entry + 0x10) / 2.0f, 0.0f);
        gxsubDrawTextureMtx(0x13, mtx, col);
    }

    if (itemId == 0x78) {
        s32 page = *(s32 *)(lbl_805ae0f0 + 0x164) / 24;
        u32 sx, sy, sw, sh;
        f32 amtx[3][4];
        f32 rmtx[3][4];

        GXGetScissor(&sx, &sy, &sw, &sh);
        func_80193888(0, 0, 0x260, 0x1e0);

        if (page > 0 && (*(u32 *)((u8 *)gp + 0x14) & 0x1f) < 20) {
            PSMTXTrans(amtx, 220.0f, 130.0f, 0.0f);
            iconDispGxCol(amtx, 0x4010, 0x14c, col);
        }
        if (page < 3 && (*(u32 *)((u8 *)gp + 0x14) & 0x1f) < 20) {
            PSMTXTrans(amtx, 220.0f, -90.0f, 0.0f);
            PSMTXRotRad(rmtx, 'z', 3.1415927f);
            PSMTXConcat(amtx, rmtx, amtx);
            iconDispGxCol(amtx, 0x4010, 0x14c, col);
        }

        func_80193888((u16)sx, (u16)sy, (u16)sw, (u16)sh);
    }
}


extern void pausewinUpdate(void);
extern void func_80181248(void);
extern void func_80182704(void);
extern void func_80244740(void);
extern void pausewinDisp(s32 camId, void *param);
extern void dispEntry(s32 camId, s32 renderMode, void (*cb)(s32, void *), void *param, f32 order);

void pausewinMain(void);

void pausewinMain(void) {
    s32 i;
    u8 *entry;

    pausewinUpdate();
    func_80181248();
    func_80182704();
    func_80244740();

    entry = *(u8 **)((u8 *)lbl_805ae930 + 4);
    for (i = 0; i < *(s32 *)lbl_805ae930; i++, entry += 0x78) {
        if (*(u16 *)entry & 1U) {
            switch (*(s32 *)(entry + 0x3c)) {
                case 0:
                    break;
                case 10:
                    *(f32 *)(entry + 0x2c) = intplGetValue(11, 0.0f, 1.0f, *(s32 *)(entry + 0x38), 8);
                    *(s32 *)(entry + 0x34) = 0;
                    *(s32 *)(entry + 0x38) += 1;
                    if (*(s32 *)(entry + 0x38) > 8) {
                        *(s32 *)(entry + 0x38) = 0;
                        *(s32 *)(entry + 0x3c) = 11;
                    }
                    break;
                case 11:
                    *(f32 *)(entry + 0x2c) = 1.0f;
                    *(u32 *)(entry + 0x34) = (u8)intplGetValue(11, 0.0f, 255.0f, *(s32 *)(entry + 0x38), 8);
                    *(s32 *)(entry + 0x38) += 1;
                    if (*(s32 *)(entry + 0x38) > 8) {
                        *(s32 *)(entry + 0x38) = 0;
                        *(s32 *)(entry + 0x3c) = 12;
                    }
                    break;
                case 12:
                    if (*(void (**)(void *))(entry + 0x68) != NULL) {
                        (*(void (**)(void *))(entry + 0x68))(entry);
                    }
                    break;
                case 20:
                    *(f32 *)(entry + 0x2c) = 1.0f;
                    *(u32 *)(entry + 0x34) = (u8)intplGetValue(11, 255.0f, 0.0f, *(s32 *)(entry + 0x38), 8);
                    *(s32 *)(entry + 0x38) += 1;
                    if (*(s32 *)(entry + 0x38) > 8) {
                        *(s32 *)(entry + 0x38) = 0;
                        *(s32 *)(entry + 0x3c) = 21;
                    }
                    break;
                case 21:
                    *(f32 *)(entry + 0x2c) = intplGetValue(11, 1.0f, 0.0f, *(s32 *)(entry + 0x38), 8);
                    *(s32 *)(entry + 0x34) = 0;
                    *(s32 *)(entry + 0x38) += 1;
                    if (*(s32 *)(entry + 0x38) > 8) {
                        *(s32 *)(entry + 0x38) = 0;
                        *(s32 *)(entry + 0x3c) = 0;
                        if (*(u16 *)entry & 2U) {
                            _pausewinDelete(i);
                        }
                    }
                    break;
                case 30:
                    *(f32 *)(entry + 4) = intplGetValue(11, *(f32 *)(entry + 0x14), *(f32 *)(entry + 0x1c), *(s32 *)(entry + 0x38), 8);
                    *(f32 *)(entry + 8) = intplGetValue(11, *(f32 *)(entry + 0x18), *(f32 *)(entry + 0x20), *(s32 *)(entry + 0x38), 8);
                    *(s32 *)(entry + 0x38) += 1;
                    if (*(s32 *)(entry + 0x38) > 8) {
                        *(s32 *)(entry + 0x38) = 0;
                        *(s32 *)(entry + 0x3c) = 12;
                    }
                    break;
            }
        }
    }

    dispEntry(11, 4, (void (*)(s32, void *))pausewinDisp, NULL, 600.0f);
    dispEntry(11, 4, (void (*)(s32, void *))pausewinEntryDisp, NULL, 599.0f);
}


extern char lbl_805136b8[];
extern const char *lbl_804296f8[];
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);
extern u32 strlen(const char *s);
extern void marioKeyOff(void);
extern void marioCtrlOff(void);
extern void acPauseAll(void);
extern void msgWindow_ForceCloseAll(void);
extern void func_801d23cc(void);
extern void marioChgPose(const char *name);
extern void wpadRumbleOff(s32 chan);
extern void hudUnhideAlt(void);
extern void func_80199c9c(void);
extern void func_8023cfe8(s32 ch, s32 vol, s32 ms);
extern void func_8023b680(s32 vol, s32 ms);
extern void spsndSetFlag(u32 flag);
extern void func_801521ec(void);

char *pausewinNumberToString(s32 num, s32 digits);
char *pausewinNumberToString(s32 num, s32 digits) {
    char buf[0x100];
    s32 i;
    if (num < 0) {
        strcpy(lbl_805136b8, lbl_80336f8c + 0x63);
        num = -num;
    } else {
        strcpy(lbl_805136b8, lbl_80336f8c + 0x66);
    }
    sprintf(buf, lbl_80336f8c + 0x67, num);
    if (digits < 0) {
        for (i = 0; (u32)i < strlen(buf); i++) {
            strcat(lbl_805136b8, lbl_804296f8[buf[i] - '0']);
        }
    } else {
        for (i = 0; i < digits; i++) {
            if ((u32)i < (u32)(digits - strlen(buf))) {
                strcat(lbl_805136b8, lbl_80336f8c + 0x6a);
            } else {
                strcat(lbl_805136b8, lbl_804296f8[buf[i - (digits - strlen(buf))] - '0']);
            }
        }
    }
    if (*(s32 *)(gp + 8) != 0) {
        if (digits < 0) {
            sprintf(lbl_805136b8, lbl_80336f8c + 0x67, num);
        } else {
            sprintf(buf, lbl_80336f8c + 0x6d, digits);
            sprintf(lbl_805136b8, buf, num);
        }
    }
    return lbl_805136b8;
}

void pluswinClose(s32 instant);
void pluswinClose(s32 instant) {
    u32 i;
    if (instant == 0) {
        for (i = 0; i < 11; i++) {
            s32 id = *(s32 *)(lbl_805ae0f0 + 4 + i * 4);
            if (id != -1) {
                u8 *entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
                if (*(u16 *)entry & 1) {
                    if (*(s32 *)(entry + 0x3c) != 0) {
                        *(s32 *)(entry + 0x3c) = 0x14;
                        *(s32 *)(entry + 0x38) = 0;
                        *(u16 *)entry |= 2;
                    } else {
                        _pausewinDelete(id);
                    }
                }
            }
        }
    } else {
        _pausewinDelete(*(s32 *)(lbl_805ae0f0 + 4));
        _pausewinDelete(*(s32 *)(lbl_805ae0f0 + 8));
        _pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0xc));
        for (i = 3; i < 11; i++) {
            s32 id = *(s32 *)(lbl_805ae0f0 + 4 + i * 4);
            if (id != -1) {
                u8 *entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
                if (*(u16 *)entry & 1) {
                    if (*(s32 *)(entry + 0x3c) != 0) {
                        *(s32 *)(entry + 0x3c) = 0x14;
                        *(s32 *)(entry + 0x38) = 0;
                        *(u16 *)entry |= 2;
                    } else {
                        _pausewinDelete(id);
                    }
                }
            }
        }
    }
    hudUnhide();
    if (instant == 0) {
        func_8023d0dc(0, 0xfa);
        func_8023d0dc(1, 0xfa);
        func_8023b77c(0xfa);
        spsndSFXOn(lbl_80336f8c + 0x96);
        spsndClearFlag(0x80);
    }
    __memFree(1, *(void **)(lbl_805ae0f0 + 0x18c));
}

void pausewinPauseGame(void);
void pausewinPauseGame(void) {
    u8 *mp = marioGetPtr();
    s32 i;
    spmarioSystemLevel(2);
    marioKeyOff();
    marioCtrlOff();
    *(u32 *)camGetPtr(*(s32 *)(mp + 0x120)) |= 0x800U;
    acPauseAll();
    msgWindow_ForceCloseAll();
    func_801d23cc();
    if (*(s32 *)(mp + 0x1c4) != 0 && !(*(u32 *)(mp + 4) & 0x100U) && !(*(u32 *)(mp + 4) & 0x400000U)) {
        u16 mot = *(u16 *)(marioGetPtr() + 0x2c);
        if ((u16)(mot + 0xffe1U) > 2U) {
            if (*(s32 *)(mp + 0x3a4) != 0) {
                marioChgPose(lbl_80336f8c + 0x44);
            } else {
                marioChgPose(lbl_80336f8c + 0x48);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        wpadRumbleOff(i);
    }
    *(u32 *)camGetPtr(0xb) |= 0x4000U;
    hudUnhideAlt();
    func_80199c9c();
    func_8023cfe8(0, 0x32, 0xfa);
    func_8023cfe8(1, 0x32, 0xfa);
    func_8023cfe8(2, 0x32, 0xfa);
    func_8023b680(0x32, 0xfa);
    spsndSetFlag(0x80);
    func_801521ec();
}

extern s32 strncmp(const char *a, const char *b, u32 n);
extern s32 evtSetValue(void *evt, s32 expr, s32 val);

s32 evt_pluswin_get_return_pipe_msg(void *evt, s32 isFirstCall);
s32 evt_pluswin_get_return_pipe_msg(void *evt, s32 isFirstCall) {
    s32 *args = *(s32 **)((u8 *)evt + 0x14);
    const char *mapName = (const char *)((u8 *)gp + 0x44);
    (void)isFirstCall;
    if (strncmp(mapName, lbl_80336f8c + 0x15e, 3) == 0) {
        evtSetValue(evt, args[0], (s32)(lbl_80336f8c + 0x162));
    } else if (strncmp(mapName, lbl_80336f8c + 0x171, 2) == 0) {
        evtSetValue(evt, args[0], (s32)(lbl_80336f8c + 0x174));
    } else if (evtGetValue(evt, -0x07bfa2d1) == 0) {
        evtSetValue(evt, -0x07bfa2d1, 1);
        evtSetValue(evt, args[0], (s32)(lbl_80336f8c + 0x183));
    } else {
        evtSetValue(evt, args[0], (s32)(lbl_80336f8c + 0x192));
    }
    return 2;
}

#ifdef __cplusplus
}
#endif

extern "C" {
extern PwItemData itemDataTable[];
extern const char *msgSearchNoFallback(const char *);
void pausewinSetMessage(u8 *win, s32 itemId, const char *msg);

void pausewinSetMessage(u8 *win, s32 itemId, const char *msg) {
    if (itemId > 0) {
        u8 *item = (u8 *)itemDataTable + itemId * 0x2c;
        u16 lines;
        if (*(u16 *)win & 0x80U) {
            *(const char **)(win + 0x54) = msgSearch(*(const char **)(item + 0x14));
        } else {
            char buf[0x80];
            sprintf(buf, lbl_80336f8c + 0x12c, *(const char **)(item + 0x14));
            *(const char **)(win + 0x54) = msgSearchNoFallback(buf);
            if (*(const char **)(win + 0x54) == NULL) {
                *(const char **)(win + 0x54) = msgSearch(*(const char **)(item + 0x14));
            }
        }
        FontGetMessageWidthLine(*(const char **)(win + 0x54), &lines);
        *(s32 *)(win + 0x50) = (s32)lines + 1;
        *(s32 *)(win + 0x4c) = 0;
        *(f32 *)(win + 0x58) = 0.0f;
    } else if (msg != NULL) {
        u16 lines;
        *(const char **)(win + 0x54) = msgSearch(msg);
        FontGetMessageWidthLine(*(const char **)(win + 0x54), &lines);
        *(s32 *)(win + 0x50) = (s32)lines + 1;
        *(s32 *)(win + 0x4c) = 0;
        *(f32 *)(win + 0x58) = 0.0f;
    } else {
        *(const char **)(win + 0x54) = NULL;
        *(s32 *)(win + 0x50) = 0;
        *(s32 *)(win + 0x4c) = 0;
        *(f32 *)(win + 0x58) = 0.0f;
    }
}

extern s32 seqGetSeq(void);
extern s32 fadeIsFinish(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_80146f0c(void);
extern s32 func_80061d78(void);
extern s32 charPixlItemWinIsClosed(void);
extern s32 pouchGetCurPixl(void);
extern s32 func_8016e3b8(void);
extern const char *hitGetName(void *hit);
extern s32 minuswinMain(void);
extern void pluswinOpen(s32 a, s32 b);
extern s32 pluswinMain(void);
extern s32 pouchCountChars(void);
extern s32 func_801472b4(void);
extern void charPixlItemWinOpen(s32 a, s32 b);
extern s32 charPixlItemWinGetNextWindow(void);
extern s32 func_80195e64(s32 a);
extern void func_80196004(s32 *a, s32 *b);
extern s32 animGroupBaseAsync(const char *name, s32 a, s32 b);
extern void func_8014744c(s32 idx);
extern void marioChangePixl(s32 oldPixl, s32 newPixl);
extern void pouchRemoveItem(s32 id);
extern void *getItemUseEvt(s32 id);
extern void *evtEntryType(void *script, s32 a, s32 b, s32 c);
extern s32 evtCheckID(s32 id);
extern const char *lbl_804296d8[];
extern s32 lbl_805ae934;
extern s32 lbl_805ae938;

void pausewinUpdate(void) {
    if (*(u32 *)gp & 8U) {
        return;
    }
    if (seqGetSeq() != 2) {
        return;
    }
    switch (*(s32 *)(lbl_805ae930 + 0x1c)) {
        case 0:
            if (fadeIsFinish() == 0 || marioKeyOffChk() != 0 || marioCtrlOffChk() != 0 ||
                func_80146f0c() == 0 || func_80061d78() != 0 || charPixlItemWinIsClosed() == 0) {
                break;
            }
            *(s32 *)(lbl_805ae930 + 0x34) = pouchGetCurPixl();
            if (wpadGetButtonsPressed(0) & 0x1000U) {
                if (func_8016e3b8() != 0) {
                    break;
                }
                if (strcmp((const char *)(gp + 0x44), lbl_80336f8c + 0x4c) == 0 &&
                    evtGetValue(NULL, -0xa21fe80) < 0x23) {
                    const char *hn = hitGetName(*(void **)((u8 *)marioGetPtr() + 0x1c4));
                    if (strcmp(hn, lbl_80336f8c + 0x53) == 0 || strcmp(hn, lbl_80336f8c + 0x5b) == 0) {
                        break;
                    }
                }
                pausewinPauseGame();
                minuswinOpen();
                *(s32 *)(lbl_805ae930 + 0x1c) = 0x3c;
            } else if ((wpadGetButtonsPressed(0) >> 4) & 1U) {
                pausewinPauseGame();
                pluswinOpen(0, 0);
                *(s32 *)(lbl_805ae930 + 0x1c) = 0x32;
                *(u8 *)(lbl_805ae930 + 0x38) = 0;
            } else {
                s32 both;
                if (wpadGetButtonsPressed(0) & 0x200U) {
                    lbl_805ae934 = 3;
                }
                if (wpadGetButtonsPressed(0) & 0x100U) {
                    lbl_805ae938 = 2;
                }
                if (lbl_805ae934 != 0 && lbl_805ae938 != 0) {
                    lbl_805ae938 = 0;
                    lbl_805ae934 = 0;
                    both = 1;
                } else {
                    if (lbl_805ae934 != 0) {
                        lbl_805ae934--;
                    }
                    if (lbl_805ae938 != 0) {
                        lbl_805ae938--;
                    }
                    both = 0;
                }
                if (both != 0 && pouchCountChars() != 0 && func_801472b4() != 0) {
                    u16 motion = *(u16 *)((u8 *)marioGetPtr() + 0x2c);
                    if ((u16)(motion + 0xffe1U) > 2U) {
                        pausewinPauseGame();
                        charPixlItemWinOpen(0, 0);
                        *(s32 *)(lbl_805ae930 + 0x1c) = 0xa;
                        *(u8 *)(lbl_805ae930 + 0x38) = 1;
                    }
                }
            }
            break;
        case 0xa:
            switch (charPixlItemWinGetNextWindow()) {
                case -1:
                    if (*(u8 *)(lbl_805ae930 + 0x38) != 0) {
                        func_80195e64(0);
                        pausewinUnpauseGame();
                        *(s32 *)(lbl_805ae930 + 0x1c) = 0;
                    } else {
                        pluswinOpen(func_80195e64(1), 1);
                        *(s32 *)(lbl_805ae930 + 0x1c) = 0x32;
                    }
                    break;
                case -2:
                    pluswinOpen(func_80195e64(1), 1);
                    *(s32 *)(lbl_805ae930 + 0x1c) = 0x32;
                    *(u8 *)(lbl_805ae930 + 0x38) = 0;
                    break;
                case 1:
                    func_80196004((s32 *)(lbl_805ae930 + 0x28), (s32 *)(lbl_805ae930 + 0x2c));
                    func_80195e64(0);
                    *(s32 *)(lbl_805ae930 + 0x1c) = 0x14;
                    break;
                case 2:
                    func_80196004((s32 *)(lbl_805ae930 + 0x28), (s32 *)(lbl_805ae930 + 0x2c));
                    func_80195e64(0);
                    *(s32 *)(lbl_805ae930 + 0x1c) = 0x1e;
                    break;
                case 3:
                    func_80196004((s32 *)(lbl_805ae930 + 0x28), (s32 *)(lbl_805ae930 + 0x2c));
                    func_80195e64(0);
                    *(s32 *)(lbl_805ae930 + 0x1c) = 0x28;
                    break;
            }
            break;
        case 0x14: {
            s32 idx = *(s32 *)(lbl_805ae930 + 0x2c) - 0xd8;
            if (lbl_804296d8[idx * 2] != NULL) {
                animGroupBaseAsync(lbl_804296d8[idx * 2], 2, 0);
            }
            if (lbl_804296d8[idx * 2 + 1] != NULL) {
                animGroupBaseAsync(lbl_804296d8[idx * 2 + 1], 2, 0);
            }
            func_8014744c(*(s32 *)(lbl_805ae930 + 0x2c) - 0xd8);
            pausewinUnpauseGame();
            *(s32 *)(lbl_805ae930 + 0x1c) = 0;
            break;
        }
        case 0x1e:
            if (*(s32 *)(lbl_805ae930 + 0x34) != pouchGetCurPixl()) {
                if (animGroupBaseAsync(*(const char **)((u8 *)itemDataTable + pouchGetCurPixl() * 0x2c + 8), 2, 0) == 0) {
                    break;
                }
                marioChangePixl(*(s32 *)(lbl_805ae930 + 0x34), pouchGetCurPixl());
            }
            pausewinUnpauseGame();
            *(s32 *)(lbl_805ae930 + 0x1c) = 0;
            break;
        case 0x28:
            if (*(s32 *)(lbl_805ae930 + 0x2c) == 0) {
                pausewinUnpauseGame();
                *(s32 *)(lbl_805ae930 + 0x1c) = 0;
            } else {
                spmarioSystemLevel(1);
                if (*(s32 *)(lbl_805ae930 + 0x2c) >= 0x41 && *(s32 *)(lbl_805ae930 + 0x2c) < 0xd8) {
                    pouchRemoveItem(*(s32 *)(lbl_805ae930 + 0x2c));
                }
                *(f32 *)(lbl_805ae930 + 0x3c) = *(f32 *)(gp + 0x1c);
                *(f32 *)(gp + 0x1c) = 1.0f;
                *(void **)(lbl_805ae930 + 0x20) = evtEntryType(getItemUseEvt(*(s32 *)(lbl_805ae930 + 0x2c)), 0, 0, 0);
                *(s32 *)((u8 *)(*(void **)(lbl_805ae930 + 0x20)) + 0xac) = *(s32 *)(lbl_805ae930 + 0x2c);
                *(s32 *)(lbl_805ae930 + 0x24) = *(s32 *)((u8 *)(*(void **)(lbl_805ae930 + 0x20)) + 0x158);
                *(s32 *)(lbl_805ae930 + 0x1c) += 1;
            }
            break;
        case 0x29:
            if (evtCheckID(*(s32 *)(lbl_805ae930 + 0x24)) == 0) {
                if (*(f32 *)(gp + 0x1c) == 1.0f && *(f32 *)(lbl_805ae930 + 0x3c) != 1.0f) {
                    *(f32 *)(gp + 0x1c) = *(f32 *)(lbl_805ae930 + 0x3c);
                }
                pausewinUnpauseGame();
                *(s32 *)(lbl_805ae930 + 0x1c) = 0;
            }
            break;
        case 0x32:
            switch (pluswinMain()) {
                case -1:
                    pluswinClose(0);
                    pausewinUnpauseGame();
                    *(s32 *)(lbl_805ae930 + 0x1c) = 0;
                    break;
                case -2:
                    pluswinCloseFromSubmenu(*(s32 *)(lbl_805ae930 + 0x30));
                    *(s32 *)(lbl_805ae930 + 0x1c) = 0x28;
                    break;
                case -3:
                    pluswinCloseFromSubmenu(*(s32 *)(lbl_805ae930 + 0x30));
                    pausewinUnpauseGame();
                    *(s32 *)(lbl_805ae930 + 0x1c) = 0;
                    break;
                case 1:
                    pluswinClose(1);
                    *(s32 *)(lbl_805ae930 + 0x1c) = 0xa;
                    break;
            }
            break;
        case 0x3c:
            if (minuswinMain() == 0) {
                hudUnhide();
                pausewinUnpauseGame();
                *(s32 *)(lbl_805ae930 + 0x1c) = 0;
            }
            break;
    }
}

extern u8 *lbl_805ae0f4;
extern u8 jumptable_80429658[];
extern s32 pouchCountKeyItems(void);
extern const char *getSpmarioDVDRoot(void);
extern s32 fileAsyncf(s32 heap, s32 unused, const char *fmt, ...);
extern void *fileAllocf(s32 heap, const char *fmt, ...);
extern s32 animPoseEntry(const char *name, s32 a);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetAnim(s32 id, const char *anim, s32 force);
extern f32 animPoseGetLoopTimes(s32 id);
extern void animPoseMain(s32 id);
void minuswinDisp(s32 camId, void *param);
s32 pausewinEntry(f32 x, f32 y, f32 w, f32 h, s32 a, s32 type, s32 prio, void *initCb, void *mainCb, void *dispCb, void *delCb, void *userWork);
void pluswinKeyItemMain(u8 *entry);
void pluswinKeyItemDisp(u8 *entry);


void pluswinCloseChapters(void);
void func_8018cf18(void);
void func_801901b0(void);
void func_80191ac0(void);
void pluswinCardCtrlDisp(u8 *entry);
void pluswinChapterTitleDisp(u8 *entry);
s32 minuswinMain(void);
void pluswinKeyItemWinOpen(void);

void pluswinCloseChapters(void) {
    s32 i;
    char msg[0x40];
    for (i = 0; i < 11; i++) {
        pausewinDelete(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
    }
    for (i = 0; i < 8; i++) {
        if (i != 4) {
            pausewinAppear(*(s32 *)(lbl_805ae0f0 + 4 + i * 4));
        }
    }
    pausewinAppear(*(s32 *)(lbl_805ae0f0 + 0x2c));
    {
        s32 id = *(s32 *)(lbl_805ae0f0 + 0x14);
        if (id != -1) {
            u8 *entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
            if (*(u16 *)entry & 1U) {
                *(f32 *)(entry + 0x14) = *(f32 *)(entry + 4);
                *(f32 *)(entry + 0x18) = *(f32 *)(entry + 8);
                *(f32 *)(entry + 0x1c) = *(f32 *)(entry + 0x24);
                *(f32 *)(entry + 0x20) = *(f32 *)(entry + 0x28);
                *(s32 *)(entry + 0x3c) = 30;
                *(s32 *)(entry + 0x38) = 0;
            }
        }
    }
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x14) * 0x78) |= 0x100U;
    *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x14) * 0x78 + 0x24) - 25.0f;
    *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x14) * 0x78 + 0x28) - 30.0f;
    sprintf(msg, lbl_80336f8c + 0x87, *(s32 *)(lbl_805ae0f0 + 0x88));
    pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, msg);
}

void func_8018cf18(void) {
    s32 i;
    char msg[0x40];
    for (i = 0; i < 2; i++) {
        pausewinDelete(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
    }
    for (i = 0; i < 8; i++) {
        if (i != 5) {
            pausewinAppear(*(s32 *)(lbl_805ae0f0 + 4 + i * 4));
        }
    }
    pausewinAppear(*(s32 *)(lbl_805ae0f0 + 0x2c));
    {
        s32 id = *(s32 *)(lbl_805ae0f0 + 0x18);
        if (id != -1) {
            u8 *entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
            if (*(u16 *)entry & 1U) {
                *(f32 *)(entry + 0x14) = *(f32 *)(entry + 4);
                *(f32 *)(entry + 0x18) = *(f32 *)(entry + 8);
                *(f32 *)(entry + 0x1c) = *(f32 *)(entry + 0x24);
                *(f32 *)(entry + 0x20) = *(f32 *)(entry + 0x28);
                *(s32 *)(entry + 0x3c) = 30;
                *(s32 *)(entry + 0x38) = 0;
            }
        }
    }
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x18) * 0x78) |= 0x100U;
    *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x18) * 0x78 + 0x24) - 25.0f;
    *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x18) * 0x78 + 0x28) - 30.0f;
    sprintf(msg, lbl_80336f8c + 0x87, *(s32 *)(lbl_805ae0f0 + 0x88));
    pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, msg);
}

void func_801901b0(void) {
    s32 i;
    char msg[0x40];
    for (i = 0; i < 0x62; i++) {
        pausewinDelete(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
    }
    for (i = 0; i < 8; i++) {
        if (i != 6) {
            pausewinAppear(*(s32 *)(lbl_805ae0f0 + 4 + i * 4));
        }
    }
    pausewinAppear(*(s32 *)(lbl_805ae0f0 + 0x2c));
    {
        s32 id = *(s32 *)(lbl_805ae0f0 + 0x1c);
        if (id != -1) {
            u8 *entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
            if (*(u16 *)entry & 1U) {
                *(f32 *)(entry + 0x14) = *(f32 *)(entry + 4);
                *(f32 *)(entry + 0x18) = *(f32 *)(entry + 8);
                *(f32 *)(entry + 0x1c) = *(f32 *)(entry + 0x24);
                *(f32 *)(entry + 0x20) = *(f32 *)(entry + 0x28);
                *(s32 *)(entry + 0x3c) = 30;
                *(s32 *)(entry + 0x38) = 0;
            }
        }
    }
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x1c) * 0x78) |= 0x100U;
    *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x1c) * 0x78 + 0x24) - 25.0f;
    *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x1c) * 0x78 + 0x28) - 30.0f;
    sprintf(msg, lbl_80336f8c + 0x87, *(s32 *)(lbl_805ae0f0 + 0x88));
    pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, msg);
}

void func_80191ac0(void) {
    s32 i;
    char msg[0x40];
    for (i = 0; i < 0x32; i++) {
        pausewinDelete(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
    }
    for (i = 0; i < 8; i++) {
        if (i != 7) {
            pausewinAppear(*(s32 *)(lbl_805ae0f0 + 4 + i * 4));
        }
    }
    pausewinAppear(*(s32 *)(lbl_805ae0f0 + 0x2c));
    {
        s32 id = *(s32 *)(lbl_805ae0f0 + 0x20);
        if (id != -1) {
            u8 *entry = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
            if (*(u16 *)entry & 1U) {
                *(f32 *)(entry + 0x14) = *(f32 *)(entry + 4);
                *(f32 *)(entry + 0x18) = *(f32 *)(entry + 8);
                *(f32 *)(entry + 0x1c) = *(f32 *)(entry + 0x24);
                *(f32 *)(entry + 0x20) = *(f32 *)(entry + 0x28);
                *(s32 *)(entry + 0x3c) = 30;
                *(s32 *)(entry + 0x38) = 0;
            }
        }
    }
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x20) * 0x78) |= 0x100U;
    *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x20) * 0x78 + 0x24) - 25.0f;
    *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x20) * 0x78 + 0x28) - 30.0f;
    sprintf(msg, lbl_80336f8c + 0x87, *(s32 *)(lbl_805ae0f0 + 0x88));
    pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, msg);
}

void pluswinCardCtrlDisp(u8 *entry) {
    u8 *pouch = (u8 *)pouchGetPtr();
    s32 count = 0;
    s32 i;
    char buf[0x100];
    f32 mtx[3][4];
    f32 scaleMtx[3][4];
    f32 width;
    f32 maxWidth;

    for (i = 0; i < 256; i++) {
        if (pouch[0x10c + i] != 0) {
            count++;
        }
    }
    sprintf(buf, lbl_80336f8c + 0x29c, msgSearch(lbl_80336f8c + 0x2a6), count, 256);
    width = (f32)FontGetMessageWidth(buf);
    maxWidth = *(f32 *)(entry + 0xc) - 20.0f;
    if (width > maxWidth) {
        PSMTXTrans(mtx, *(f32 *)(entry + 4) + *(f32 *)(entry + 0xc) / 2.0f - maxWidth / 2.0f, *(f32 *)(entry + 8) - 10.0f, 0.0f);
        PSMTXScale(scaleMtx, maxWidth / width, 0.66f, 1.0f);
        PSMTXConcat(mtx, scaleMtx, mtx);
    } else {
        PSMTXTrans(mtx, *(f32 *)(entry + 4) + *(f32 *)(entry + 0xc) / 2.0f - width / 2.0f, *(f32 *)(entry + 8) - 10.0f, 0.0f);
        PSMTXScale(scaleMtx, 1.0f, 0.66f, 1.0f);
        PSMTXConcat(mtx, scaleMtx, mtx);
    }
    FontDrawStart_alpha((u8)*(s32 *)(entry + 0x34));
    FontDrawMessageMtx(mtx, buf);
}

static s32 pwCheckChapterLevelUnlocked(s32 ch, s32 lv) {
    s32 req = ((s32 (*)[4])(jumptable_80429658 + 0x590))[ch][lv];
    if (req == -1) {
        if (evtGetValue(NULL, -129998897) != 0) {
            return 1;
        }
        return 0;
    } else if (req == -2) {
        if (evtGetValue(NULL, -129998896) != 0) {
            return 1;
        }
        return 0;
    } else {
        if (evtGetValue(NULL, -170000000) >= req) {
            return 1;
        }
        return 0;
    }
}

void pluswinChapterTitleDisp(u8 *entry) {
    PwGXColor col = {0xff, 0xdc, 0xa3, 0x00};
    PwGXColor lineCol = {0, 0, 0, 0};
    const char *msg;
    f32 width;
    f32 maxWidth;
    f32 mtx[3][4];
    f32 scaleMtx[3][4];

    col.a = (u8)*(s32 *)(entry + 0x34);
    lineCol.a = (u8)*(s32 *)(entry + 0x34);
    gxsubInit_Colour();
    gxsubDrawQuadGradient(*(f32 *)(entry + 4), *(f32 *)(entry + 8), *(f32 *)(entry + 0xc), *(f32 *)(entry + 0x10), col, col);
    gxsubInit();
    gxsubDrawLineSquare(0x10, lineCol, *(f32 *)(entry + 4), *(f32 *)(entry + 8), *(f32 *)(entry + 0xc), *(f32 *)(entry + 0x10));

    if (*(s32 *)(lbl_805ae0f0 + 0x160) < 10) {
        msg = msgSearch(((const char **)(jumptable_80429658 + 0x718))[*(s32 *)(lbl_805ae0f0 + 0x164)]);
    } else {
        if (!pwCheckChapterLevelUnlocked(*(s32 *)(lbl_805ae0f0 + 0x164), *(s32 *)(lbl_805ae0f0 + 0x168))) {
            msg = msgSearch(lbl_80336f8c + 0x221);
        } else {
            msg = msgSearch(((const char **)(jumptable_80429658 + 0x740))[*(s32 *)(lbl_805ae0f0 + 0x164) * 4 + *(s32 *)(lbl_805ae0f0 + 0x168)]);
        }
    }

    width = (f32)FontGetMessageWidth(msg);
    maxWidth = 220.0f;
    if (width > maxWidth) {
        PSMTXTrans(mtx, -maxWidth * 0.5f, *(f32 *)(entry + 8) - 2.0f, 0.0f);
        PSMTXScale(scaleMtx, maxWidth / width, 1.0f, 1.0f);
        PSMTXConcat(mtx, scaleMtx, mtx);
    } else {
        PSMTXTrans(mtx, -width * 0.5f, *(f32 *)(entry + 8) - 2.0f, 0.0f);
    }
    FontDrawStart_alpha((u8)*(s32 *)(entry + 0x34));
    FontDrawMessageMtx(mtx, msg);
}

s32 minuswinMain(void) {
    s32 i;
    switch (*(s32 *)lbl_805ae0f4) {
        case 0:
            if (fileAsyncf(4, 0, lbl_80336f8c + 0x370, getSpmarioDVDRoot()) != 0) {
                *(void **)(lbl_805ae0f4 + 8) = fileAllocf(4, lbl_80336f8c + 0x370, getSpmarioDVDRoot());
                (*(s32 *)lbl_805ae0f4)++;
            }
            break;
        case 1:
            if (animGroupBaseAsync(lbl_80336f8c + 0x380, 0, 0) != 0) {
                *(s32 *)(lbl_805ae0f4 + 4) = animPoseEntry(lbl_80336f8c + 0x380, 0);
                animPoseSetFlagF0On(*(s32 *)(lbl_805ae0f4 + 4), 0x60000000U);
                animPoseSetAnim(*(s32 *)(lbl_805ae0f4 + 4), lbl_80336f8c + 0x38c, 1);
                spsndSFXOn(lbl_80336f8c + 0x390);
                (*(s32 *)lbl_805ae0f4)++;
            }
            break;
        case 2:
            *(f32 *)(lbl_805ae0f4 + 0xc) = animPoseGetLoopTimes(*(s32 *)(lbl_805ae0f4 + 4));
            if (*(f32 *)(lbl_805ae0f4 + 0xc) > 1.0f) {
                *(f32 *)(lbl_805ae0f4 + 0xc) = 1.0f;
            }
            if (*(f32 *)(lbl_805ae0f4 + 0xc) < 1.0f) {
                break;
            }
            for (i = 0; i < *(s32 *)(lbl_805ae0f4 + 0x70); i++) {
                if (*(s32 *)(i * 0xc + lbl_805ae0f4 + 0x14) != 0) {
                    *(s32 *)(i * 0xc + lbl_805ae0f4 + 0x14) -= 1;
                } else {
                    *(f32 *)(i * 0xc + lbl_805ae0f4 + 0x18) += 0.15f;
                    if (*(f32 *)(i * 0xc + lbl_805ae0f4 + 0x18) > 1.0f) {
                        *(f32 *)(i * 0xc + lbl_805ae0f4 + 0x18) = 1.0f;
                    }
                }
            }
            if (wpadGetButtonsPressed(0) & 0x1200U) {
                animPoseSetAnim(*(s32 *)(lbl_805ae0f4 + 4), lbl_80336f8c + 0x3a4, 1);
                spsndSFXOn(lbl_80336f8c + 0x3a8);
                    for (i = 0; i < *(s32 *)(lbl_805ae0f4 + 0x70); i++) {
                        *(s32 *)(lbl_805ae0f4 + 0x14 + i * 0xc) = i * 4;
                    }
                (*(s32 *)lbl_805ae0f4)++;
            }
            break;
        case 3:
            for (i = 0; i < *(s32 *)(lbl_805ae0f4 + 0x70); i++) {
                if (*(s32 *)(i * 0xc + lbl_805ae0f4 + 0x14) != 0) {
                    *(s32 *)(i * 0xc + lbl_805ae0f4 + 0x14) -= 1;
                } else {
                    *(f32 *)(i * 0xc + lbl_805ae0f4 + 0x18) -= 0.15f;
                    if (*(f32 *)(i * 0xc + lbl_805ae0f4 + 0x18) < 0.0f) {
                        *(f32 *)(i * 0xc + lbl_805ae0f4 + 0x18) = 0.0f;
                    }
                }
            }
            *(f32 *)(lbl_805ae0f4 + 0xc) = 1.0f - animPoseGetLoopTimes(*(s32 *)(lbl_805ae0f4 + 4));
            if (*(f32 *)(lbl_805ae0f4 + 0xc) > 0.0f) {
                break;
            }
            animPoseRelease(*(s32 *)(lbl_805ae0f4 + 4));
            fileFree(*(void **)(lbl_805ae0f4 + 8));
            return 0;
            break;
    }
    if (*(s32 *)(lbl_805ae0f4 + 4) != -1) {
        animPoseMain(*(s32 *)(lbl_805ae0f4 + 4));
    }
    dispEntry(0, 4, (void (*)(s32, void *))minuswinDisp, NULL, 0.0f);
    dispEntry(11, 4, (void (*)(s32, void *))minuswinDisp, NULL, 0.0f);
    return 1;
}

void pluswinKeyItemWinOpen(void) {
    u8 *bg = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
    s32 i;
    *(s8 *)(lbl_805ae0f0 + 0xa0) = (s8)pausewinEntry(
        5.0f + (*(f32 *)(bg + 4) + *(f32 *)(bg + 0xc) / 2.0f - 136.0f),
        *(f32 *)(bg + 8) - 32.0f,
        0.0f, 0.0f,
        0, 0x35, 100,
        NULL, (void *)pluswinKeyItemMain, (void *)pluswinKeyItemDisp, NULL, NULL
    );
    pausewinAppear(*(s8 *)(lbl_805ae0f0 + 0xa0));
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0) * 0x78) |= 0x10U;
    for (i = 0; i < 8; i++) {
        if (i != 3) {
            pausewinDisappear(*(s32 *)(lbl_805ae0f0 + 4 + i * 4));
        }
    }
    pausewinDisappear(*(s32 *)(lbl_805ae0f0 + 0x2c));
    pausewinMoveTo(*(s32 *)(lbl_805ae0f0 + 0x10), *(f32 *)(bg + 4) + 10.0f, *(f32 *)(bg + 8) - 10.0f);
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x10) * 0x78) &= ~0x100U;
    *(s32 *)(lbl_805ae0f0 + 0x164) = 0;
    *(f32 *)(lbl_805ae0f0 + 0x16c) = 0.0f;
    *(f32 *)(lbl_805ae0f0 + 0x170) = 0.0f;
    if (pouchCountKeyItems() > 0) {
        u8 *sub = *(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0) * 0x78;
        *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(sub + 4);
        *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(sub + 8) - 24.0f;
        {
            u8 *msgWin = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78;
            pausewinSetMessage(
                msgWin,
                *(u16 *)((u8 *)pouchGetPtr() + 0x20 + *(s32 *)(lbl_805ae0f0 + 0x164) * 2),
                NULL
            );
        }
    } else {
        *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(bg + 4);
        *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(bg + 8) - 24.0f;
    }
    *(s32 *)(lbl_805ae0f0 + 0x184) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x1a4) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
    *(u8 *)(lbl_805ae0f0 + 0x1ac) = 0;
}

extern void __assert2(const char *file, s32 line, const char *expr, const char *msg, ...);
extern void *memset(void *dst, s32 val, u32 n);
extern PwItemData itemDataTable[];
void pluswinCardBgMain(u8 *entry);
extern void pluswinCardBgDisp(u8 *entry);
extern s32 pouchCheckCardKnown(s32 cardId);

void pluswinCardsWinOpen(void);

s32 pausewinEntry(f32 x, f32 y, f32 w, f32 h, s32 type, s32 texId, s32 prio, void *initCb, void *mainCb, void *dispCb, void *delCb, void *userWork) {
    u8 *wp = lbl_805ae930;
    u8 *entry = *(u8 **)(wp + 4);
    s32 i;
    s32 count;
    s32 j;
    u8 texObj[0x20];

    for (i = 0; i < *(s32 *)wp; i++, entry += 0x78) {
        if (!(*(u16 *)entry & 1U)) {
            break;
        }
    }
    if (i >= *(s32 *)wp) {
        __assert2(lbl_80336f8c, 0x2ca, lbl_80336f8c + 0xb, lbl_80336f8c + 0x17);
    }

    if (type == 0) {
        const char *langs[8] = {"jp", "us", "uk", "ge", "fr", "sp", "it", "uk"};
        if (texId < 0x37) {
            if (*(void **)(lbl_805ae930 + 8) == NULL) {
                *(void **)(lbl_805ae930 + 8) = fileAllocf(4, lbl_80336f8c + 0x1e, getSpmarioDVDRoot(), langs[*(s32 *)(gp + 8)]);
            }
            *(s32 *)(lbl_805ae930 + 0xc) += 1;
        } else if (texId < 0x58) {
            if (*(void **)(lbl_805ae930 + 0x10) == NULL) {
                *(void **)(lbl_805ae930 + 0x10) = fileAllocf(4, lbl_80336f8c + 0x32, getSpmarioDVDRoot());
            }
            *(s32 *)(lbl_805ae930 + 0x14) += 1;
        }
    }

    memset(entry, 0, 0x78);
    *(u16 *)entry = 1;
    *(s16 *)(entry + 2) = (s16)i;
    *(f32 *)(entry + 4) = x;
    *(f32 *)(entry + 8) = y;
    *(f32 *)(entry + 0xc) = w;
    *(f32 *)(entry + 0x10) = h;
    *(f32 *)(entry + 0x24) = x;
    *(f32 *)(entry + 0x28) = y;
    *(f32 *)(entry + 0x2c) = 0.0f;
    {
        PwGXColor white = {0xff, 0xff, 0xff, 0xff};
        *(PwGXColor *)(entry + 0x30) = white;
    }
    *(s32 *)(entry + 0x34) = 0;
    *(s32 *)(entry + 0x3c) = 0;
    *(s32 *)(entry + 0x38) = 0;
    *(s32 *)(entry + 0x40) = type;
    *(s32 *)(entry + 0x44) = texId;
    *(s32 *)(entry + 0x48) = prio;

    if (type == 0) {
        if (texId < 0x37) {
            void *fp = *(void **)(lbl_805ae930 + 8);
            if (fp != NULL) {
                TPLGetGXTexObjFromPalette(**(void ***)((u8 *)fp + 0xa4), texObj, (u32)texId);
            }
        } else if (texId < 0x58) {
            void *fp = *(void **)(lbl_805ae930 + 0x10);
            if (fp != NULL) {
                TPLGetGXTexObjFromPalette(**(void ***)((u8 *)fp + 0xa4), texObj, (u32)(texId - 0x37));
            }
        }
        *(f32 *)(entry + 0xc) = (f32)GXGetTexObjWidth(texObj);
        *(f32 *)(entry + 0x10) = (f32)GXGetTexObjHeight(texObj);
    }

    *(void **)(entry + 0x64) = initCb;
    *(void **)(entry + 0x68) = mainCb;
    *(void **)(entry + 0x6c) = dispCb;
    *(void **)(entry + 0x70) = delCb;
    *(void **)(entry + 0x74) = userWork;

    if (initCb != NULL) {
        ((void (*)(u8 *))initCb)(entry);
    }

    count = 0;
    {
        u8 *p = *(u8 **)(lbl_805ae930 + 4);
        for (j = 0; j < *(s32 *)lbl_805ae930; j++, p += 0x78) {
            if (*(u16 *)p & 1U) {
                (*(s32 **)(lbl_805ae930 + 0x18))[count++] = j;
            }
        }
    }
    for (j = 0; j < count - 1; j++) {
        s32 k;
        for (k = j + 1; k < count; k++) {
            s32 *order = *(s32 **)(lbl_805ae930 + 0x18);
            u8 *entries = *(u8 **)(lbl_805ae930 + 4);
            s32 a = order[j];
            s32 b = order[k];
            if (*(s32 *)(entries + a * 0x78 + 0x48) > *(s32 *)(entries + b * 0x78 + 0x48)) {
                order[j] = b;
                (*(s32 **)(lbl_805ae930 + 0x18))[k] = a;
            }
        }
    }
    for (; count < *(s32 *)lbl_805ae930; count++) {
        (*(s32 **)(lbl_805ae930 + 0x18))[count] = -1;
    }
    return i;
}

void pluswinCardsWinOpen(void) {
    u8 *bg = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
    s32 i;
    s32 j;

    for (i = 0; i < 256; i++) {
        (*(s32 **)(lbl_805ae0f0 + 0x18c))[i] = i + 0x11a;
    }
    for (i = 0; i < 255; i++) {
        for (j = i + 1; j < 256; j++) {
            if (*(u16 *)((u8 *)itemDataTable + (*(s32 **)(lbl_805ae0f0 + 0x18c))[i] * 0x2c + 0x2a) > *(u16 *)((u8 *)itemDataTable + (*(s32 **)(lbl_805ae0f0 + 0x18c))[j] * 0x2c + 0x2a)) {
                s32 tmp = (*(s32 **)(lbl_805ae0f0 + 0x18c))[i];
                (*(s32 **)(lbl_805ae0f0 + 0x18c))[i] = (*(s32 **)(lbl_805ae0f0 + 0x18c))[j];
                (*(s32 **)(lbl_805ae0f0 + 0x18c))[j] = tmp;
            }
        }
    }

    *(s8 *)(lbl_805ae0f0 + 0xa0) = (s8)pausewinEntry(
        *(f32 *)(bg + 4) + 25.0f,
        *(f32 *)(bg + 8) - 50.0f - 5.0f,
        *(f32 *)(bg + 0xc) - 50.0f,
        *(f32 *)(bg + 0x10) - 100.0f,
        0, 0x36, 100,
        NULL, (void *)pluswinCardBgMain, (void *)pluswinCardBgDisp, NULL, NULL
    );
    pausewinAppear(*(s8 *)(lbl_805ae0f0 + 0xa0));
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0) * 0x78) |= 0x10U;

    *(s8 *)(lbl_805ae0f0 + 0xa1) = (s8)pausewinEntry(
        *(f32 *)(bg + 4) + *(f32 *)(bg + 0xc) - 200.0f - 20.0f,
        *(f32 *)(bg + 8) - 12.0f,
        200.0f, 30.0f,
        1, 0, 100,
        NULL, NULL, (void *)pluswinCardCtrlDisp, NULL, NULL
    );
    pausewinAppear(*(s8 *)(lbl_805ae0f0 + 0xa1));

    for (i = 0; i < 8; i++) {
        if (i != 5) {
            pausewinDisappear(*(s32 *)(lbl_805ae0f0 + 4 + i * 4));
        }
    }
    pausewinDisappear(*(s32 *)(lbl_805ae0f0 + 0x2c));
    pausewinMoveTo(*(s32 *)(lbl_805ae0f0 + 0x18), *(f32 *)(bg + 4) + 10.0f, *(f32 *)(bg + 8) - 10.0f);
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x18) * 0x78) &= ~0x100U;

    *(s32 *)(lbl_805ae0f0 + 0x164) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x168) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x160) = 0;
    *(f32 *)(lbl_805ae0f0 + 0x16c) = 0.0f;
    *(f32 *)(lbl_805ae0f0 + 0x170) = 0.0f;

    {
        u8 *sub = *(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0) * 0x78;
        *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(sub + 4);
        *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(sub + 8) - 60.0f;
    }

    pouchGetPtr();
    if (pouchCheckCardKnown((*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)]) != 0) {
        pausewinSetMessageCard(
            *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
            (*(s32 **)(lbl_805ae0f0 + 0x18c))[0]
        );
    } else {
        pausewinSetMessage(
            *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
            0,
            lbl_80336f8c + 0x1dd
        );
    }
    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
    *(u8 *)(lbl_805ae0f0 + 0x1ac) = 0;
}

void func_80191d54(u8 *entry);
extern void func_80192a98(u8 *entry);
extern void func_801936b8(u8 *entry);
extern s32 pouchCheckHaveItem(s32 itemId);

void pluswinMapsWinOpen(void);
void pluswinMapsWinOpen(void) {
    u8 *bg = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
    s32 i;

    for (i = 0; i < 48; i++) {
        f32 x = (*(f32 *)(bg + 0xc) - 420.0f) / 2.0f + (*(f32 *)(bg + 4) + 70.0f * (f32)(i % 6));
        f32 y = *(f32 *)(bg + 8) - 65.0f * (f32)(i / 6) - 55.0f;
        if (i == 0) {
            *(s8 *)(lbl_805ae0f0 + 0xa0 + i) = (s8)pausewinEntry(
                x, y, 0.0f, 0.0f,
                0, 0x10, 100,
                NULL, (void *)func_80191d54, (void *)func_80192a98, NULL, NULL
            );
        } else {
            *(s8 *)(lbl_805ae0f0 + 0xa0 + i) = (s8)pausewinEntry(
                x, y, 0.0f, 0.0f,
                0, 0x10, 100,
                NULL, NULL, (void *)func_80192a98, NULL, NULL
            );
        }
        pausewinAppear(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
        *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0 + i) * 0x78) |= 0x20U;
        *(s32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0 + i) * 0x78 + 0x5c) = i + 0xea;
    }

    {
        f32 titleW = 180.0f;
        *(s8 *)(lbl_805ae0f0 + 0xa0 + i) = (s8)pausewinEntry(
            -titleW / 2.0f, *(f32 *)(bg + 8) - 12.0f, titleW, 30.0f,
            3, 0, 0,
            NULL, NULL, (void *)func_80193498, NULL, NULL
        );
        pausewinAppear(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
    }

    {
        f32 btnW = 150.0f;
        f32 btnH = 30.0f;
        *(s8 *)(lbl_805ae0f0 + 0xa0 + (i + 1)) = (s8)pausewinEntry(
            *(f32 *)(bg + 4) + *(f32 *)(bg + 0xc) - btnW - 20.0f,
            *(f32 *)(bg + 8) - 12.0f,
            btnW, btnH,
            1, 0, 100,
            NULL, NULL, (void *)func_801936b8, NULL, NULL
        );
        pausewinAppear(*(s8 *)(lbl_805ae0f0 + 0xa0 + (i + 1)));
    }

    for (i = 0; i < 8; i++) {
        if (i != 7) {
            pausewinDisappear(*(s32 *)(lbl_805ae0f0 + 4 + i * 4));
        }
    }
    pausewinDisappear(*(s32 *)(lbl_805ae0f0 + 0x2c));
    pausewinMoveTo(*(s32 *)(lbl_805ae0f0 + 0x20), *(f32 *)(bg + 4) + 10.0f, *(f32 *)(bg + 8) - 10.0f);
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x20) * 0x78) &= ~0x100U;

    *(s32 *)(lbl_805ae0f0 + 0x164) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x168) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x160) = 0;
    *(f32 *)(lbl_805ae0f0 + 0x16c) = 0.0f;
    *(f32 *)(lbl_805ae0f0 + 0x170) = 0.0f;

    *(f32 *)(lbl_805ae0f0 + 0x90) = (*(f32 *)(bg + 0xc) - 420.0f) / 2.0f + *(f32 *)(bg + 4) - 10.0f;
    *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(bg + 8) - 55.0f - 32.5f;

    if (pouchCheckHaveItem(*(s32 *)(lbl_805ae0f0 + 0x164) + 0xea) != 0) {
        pausewinSetMessage(
            *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
            *(s32 *)(lbl_805ae0f0 + 0x164) + 0xea,
            NULL
        );
    } else {
        pausewinSetMessage(
            *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
            0,
            lbl_80336f8c + 0x1dd
        );
    }
    *(s32 *)(lbl_805ae0f0 + 0x180) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
    *(u8 *)(lbl_805ae0f0 + 0x1ac) = 0;
}

void func_80190444(u8 *entry);
extern void func_80190eb8(u8 *entry);
extern void func_80191128(u8 *entry);
extern void func_80191350(u8 *entry);
extern s32 pouchCheckRecipeKnown(s32 itemId);

void pluswinRecipesWinOpen(void);
void pluswinRecipesWinOpen(void) {
    u8 *bg = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
    s32 i;
    s32 j;

    for (i = 0; i < 96; i++) {
        (*(s32 **)(lbl_805ae0f0 + 0x18c))[i] = i + 0x78;
    }
    for (i = 0; i < 95; i++) {
        for (j = i + 1; j < 96; j++) {
            if (*(u16 *)((u8 *)itemDataTable + (*(s32 **)(lbl_805ae0f0 + 0x18c))[i] * 0x2c + 0x2a) > *(u16 *)((u8 *)itemDataTable + (*(s32 **)(lbl_805ae0f0 + 0x18c))[j] * 0x2c + 0x2a)) {
                s32 tmp = (*(s32 **)(lbl_805ae0f0 + 0x18c))[i];
                (*(s32 **)(lbl_805ae0f0 + 0x18c))[i] = (*(s32 **)(lbl_805ae0f0 + 0x18c))[j];
                (*(s32 **)(lbl_805ae0f0 + 0x18c))[j] = tmp;
            }
        }
    }

    for (i = 0; i < 96; i++) {
        f32 x = (*(f32 *)(bg + 0xc) - 420.0f) / 2.0f + (*(f32 *)(bg + 4) + 70.0f * (f32)(i % 6));
        f32 y = *(f32 *)(bg + 8) - 65.0f * (f32)(i / 6) - 55.0f;
        if (i == 0) {
            *(s8 *)(lbl_805ae0f0 + 0xa0 + i) = (s8)pausewinEntry(
                x, y, 0.0f, 0.0f,
                0, 0x11, 100,
                NULL, (void *)func_80190444, (void *)func_80190eb8, NULL, NULL
            );
        } else {
            *(s8 *)(lbl_805ae0f0 + 0xa0 + i) = (s8)pausewinEntry(
                x, y, 0.0f, 0.0f,
                0, 0x11, 100,
                NULL, NULL, (void *)func_80190eb8, NULL, NULL
            );
        }
        pausewinAppear(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
        *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0 + i) * 0x78) |= 0x20U;
        *(s32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0 + i) * 0x78 + 0x5c) = (*(s32 **)(lbl_805ae0f0 + 0x18c))[i];
    }

    {
        f32 titleW = 180.0f;
        *(s8 *)(lbl_805ae0f0 + 0xa0 + i) = (s8)pausewinEntry(
            -titleW / 2.0f, *(f32 *)(bg + 8) - 12.0f, titleW, 30.0f,
            3, 0, 0,
            NULL, NULL, (void *)func_80191128, NULL, NULL
        );
        pausewinAppear(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
    }

    *(s8 *)(lbl_805ae0f0 + 0xa0 + i + 1) = (s8)pausewinEntry(
        *(f32 *)(bg + 4) + *(f32 *)(bg + 0xc) - 150.0f - 20.0f,
        *(f32 *)(bg + 8) - 12.0f,
        150.0f, 30.0f,
        1, 0, 100,
        NULL, NULL, (void *)func_80191350, NULL, NULL
    );
    pausewinAppear(*(s8 *)(lbl_805ae0f0 + 0xa0 + i + 1));

    for (i = 0; i < 8; i++) {
        if (i != 6) {
            pausewinDisappear(*(s32 *)(lbl_805ae0f0 + 4 + i * 4));
        }
    }
    pausewinDisappear(*(s32 *)(lbl_805ae0f0 + 0x2c));
    pausewinMoveTo(*(s32 *)(lbl_805ae0f0 + 0x1c), *(f32 *)(bg + 4) + 10.0f, *(f32 *)(bg + 8) - 10.0f);
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x1c) * 0x78) &= ~0x100U;

    *(s32 *)(lbl_805ae0f0 + 0x164) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x168) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x160) = 0;
    *(f32 *)(lbl_805ae0f0 + 0x16c) = 0.0f;
    *(f32 *)(lbl_805ae0f0 + 0x170) = 0.0f;

    *(f32 *)(lbl_805ae0f0 + 0x90) = (*(f32 *)(bg + 0xc) - 420.0f) / 2.0f + *(f32 *)(bg + 4) - 10.0f;
    *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(bg + 8) - 55.0f - 32.5f;

    if (pouchCheckRecipeKnown((*(s32 **)(lbl_805ae0f0 + 0x18c))[0]) != 0) {
        pausewinSetMessage(
            *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
            (*(s32 **)(lbl_805ae0f0 + 0x18c))[0],
            NULL
        );
    } else {
        pausewinSetMessage(
            *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
            0,
            lbl_80336f8c + 0x1dd
        );
    }
    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
    *(u8 *)(lbl_805ae0f0 + 0x1ac) = 0;
}

void pluswinKeyItemDisp(u8 *entry) {
    s32 count = pouchCountKeyItems();
    s32 pages = (count + 7) / 8;
    s32 curPage = *(s32 *)(lbl_805ae0f0 + 0x164) / 8;
    PwColor colWhite = {0xff, 0xff, 0xff, 0};
    PwColor colGray = {0x80, 0x80, 0x80, 0};
    u32 sx, sy, sw, sh;
    s32 i;
    f32 mtx[3][4];
    f32 rotMtx[3][4];
    f32 scaleMtx[3][4];

    colWhite.a = (u8)*(s32 *)(entry + 0x34);
    colGray.a = (u8)*(s32 *)(entry + 0x34);

    GXGetScissor(&sx, &sy, &sw, &sh);
    func_80193888(
        (u16)(u32)(*(f32 *)(entry + 4) + 304.0f),
        (u16)(u32)(4.0f + (240.0f - *(f32 *)(entry + 8))),
        (u16)(u32)*(f32 *)(entry + 0xc),
        (u16)((u32)*(f32 *)(entry + 0x10) - 8)
    );

    for (i = 0; i < count; i++) {
        u16 itemId = *(u16 *)((u8 *)pouchGetPtr() + 0x20 + i * 2);
        u8 *item = (u8 *)itemDataTable + itemId * 0x2c;
        const char *name = msgSearch(*(const char **)(item + 0x10));
        f32 x = 30.0f + *(f32 *)(entry + 4);
        f32 y = *(f32 *)(lbl_805ae0f0 + 0x16c) + (*(f32 *)(entry + 8) - 6.0f - (f32)i * 33.0f);
        if (y - 32.0f > *(f32 *)(entry + 8)) {
            continue;
        }
        if (y + 32.0f < *(f32 *)(entry + 8) - *(f32 *)(entry + 0x10)) {
            continue;
        }

        PSMTXTrans(mtx, x, y - 26.0f, 0.0f);
        PSMTXScale(scaleMtx, 0.7f, 0.7f, 1.0f);
        PSMTXConcat(mtx, scaleMtx, mtx);

        if (itemId == 0x32 && (
            *(u8 *)(lbl_805ae930 + 0x39) == 0 ||
            *(u8 *)(lbl_805ae930 + 0x3a) == 0 ||
            (u16)(*(u16 *)(marioGetPtr() + 0x2c) - 0x1f) <= 2
        )) {
            iconDispGxCol(mtx, 0x10, *(u16 *)(item + 4), colGray);
        } else {
            iconDispGxCol(mtx, 0x10, *(u16 *)(item + 4), colWhite);
        }

        PSMTXTrans(mtx, 26.0f + x, y, 0.0f);
        {
            f32 w = (f32)FontGetMessageWidth(name);
            f32 maxW = *(f32 *)(entry + 0xc) - 30.0f - 52.0f;
            if (w > maxW) {
                PSMTXScale(scaleMtx, maxW / w, 1.0f, 1.0f);
            } else {
                PSMTXScale(scaleMtx, 1.0f, 1.0f, 1.0f);
            }
        }
        PSMTXConcat(mtx, scaleMtx, mtx);

        if (itemId == 0x32 && (*(u8 *)(lbl_805ae930 + 0x39) == 0 || *(u8 *)(lbl_805ae930 + 0x3a) == 0)) {
            PwGXColor c = *(PwGXColor *)&colGray;
            FontDrawStart_alpha((u8)*(s32 *)(entry + 0x34));
            FontDrawColor(c);
        } else {
            FontDrawStart_alpha((u8)*(s32 *)(entry + 0x34));
        }
        FontDrawMessageMtx(mtx, name);
    }

    func_80193888((u16)sx, (u16)sy, (u16)sw, (u16)sh);

    if (curPage > 0 && (*(u32 *)(gp + 0x14) & 0x1fU) < 20) {
        PSMTXTrans(mtx, 10.0f + (*(f32 *)(entry + 4) + *(f32 *)(entry + 0xc)), *(f32 *)(entry + 8), 0.0f);
        iconDispGxCol(mtx, 0x4010, 0x14c, colWhite);
    }
    if (pages - 1 > curPage && (*(u32 *)(gp + 0x14) & 0x1fU) < 20) {
        PSMTXTrans(mtx, 10.0f + (*(f32 *)(entry + 4) + *(f32 *)(entry + 0xc)), *(f32 *)(entry + 8) - *(f32 *)(entry + 0x10), 0.0f);
        PSMTXRotRad(rotMtx, 'z', 3.1415927f);
        PSMTXConcat(mtx, rotMtx, mtx);
        iconDispGxCol(mtx, 0x4010, 0x14c, colWhite);
    }
}


/* === MATCHED_PW_ADDITIONS === */
typedef struct PwWorkLayout {
    u8 pad0[4];
    s32 tabIds[8];
    s32 bgId;
    s32 msgId;
    s32 unk2c;
    u8 pad30[0x70];
    s8 subIds[98];
    u8 pad102[0x6a];
    f32 scrollY;
} PwWorkLayout;

extern u8 lbl_80429a68[];
extern u8 lbl_80429b34[];
extern u8 lbl_80429ba8[];
extern u8 lbl_80429bc8[];

static u32 pausewinCheckPressClose(void) {
    if (wpadGetButtonsPressed(0) & 0x10) {
        return 1;
    }
    return pausewinCheckPressBack();
}

void func_80190444(u8 *entry) {
    s32 cur = *(s32 *)(lbl_805ae0f0 + 0x164);
    s32 col;
    s32 row;
    s32 page;
    s32 prevArrow = *(s32 *)(lbl_805ae0f0 + 0x1a8);
    u8 *bg;
    s32 i;
    (void)entry;

    row = (cur % 24) / 6;
    col = (cur % 24) % 6;
    page = cur / 24;

    if (pausewinCheckPressBack()) {
        spsndSFXOn(lbl_80336f8c + 0xbf);
        func_801901b0();
        return;
    }

    if (pausewinCheckPressClose()) {
        for (i = 0; i < 0x62; i++) {
            pausewinDelete(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
        }
        pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x1c));
        pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x24));
        pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x28));
        *(u8 *)(lbl_805ae0f0 + 0x1ac) = 1;
        return;
    }

    if (pausewinCheckPressOk()) {
        if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
            row = ((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1) ? row + 4 : row - 4;
            spsndSFXOn(lbl_80336f8c + 0x132);
        }
    } else if (pausewinCheckMoveLeft()) {
        if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
            *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
            col = 5;
        } else if (--col < 0) {
            col = 5;
            if (page == 0) {
                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
            } else if (page < 3) {
                if (row < 3) {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                } else {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                }
            } else {
                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
            }
        }
    } else if (pausewinCheckMoveRight()) {
        if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
            *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
            col = 0;
        } else if (++col >= 6) {
            col = 0;
            if (page == 0) {
                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
            } else if (page < 3) {
                if (row < 2) {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                } else {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                }
            } else {
                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
            }
        }
    } else if (pausewinCheckMoveUp()) {
        if (*(s32 *)(lbl_805ae0f0 + 0x1a8) == 0) {
            row--;
        } else if (page > 0 && page < 3) {
            *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
        }
    } else if (pausewinCheckMoveDown()) {
        if (*(s32 *)(lbl_805ae0f0 + 0x1a8) == 0) {
            row++;
        } else if (page > 0 && page < 3) {
            *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
        }
    }

    if (col >= 6) {
        col = 0;
    }
    if (col < 0) {
        col = 5;
    }
    if (row < 0) {
        row = 0;
        if (page > 0) {
            row = 3;
            page--;
        }
    }
    if (row >= 4) {
        row = 3;
        if (page < 3) {
            row = 0;
            page++;
        }
    }

    *(s32 *)(lbl_805ae0f0 + 0x164) = (row * 6 + col) + page * 24;
    if (*(s32 *)(lbl_805ae0f0 + 0x164) >= 0x60) {
        *(s32 *)(lbl_805ae0f0 + 0x164) = 0x5f;
    }
    if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
        if (*(s32 *)(lbl_805ae0f0 + 0x164) / 24 == 0) {
            if (!((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1)) {
                *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
            }
        } else if (*(s32 *)(lbl_805ae0f0 + 0x164) / 24 == 3) {
            if ((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1) {
                *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
            }
        }
    }

    if (cur != *(s32 *)(lbl_805ae0f0 + 0x164) || prevArrow != *(s32 *)(lbl_805ae0f0 + 0x1a8)) {
        spsndSFXOn(lbl_80336f8c + 0x132);
        if (*(s32 *)(lbl_805ae0f0 + 0x1a8) & 1) {
            if (*(s32 *)(lbl_805ae0f0 + 0x1a8) & 2) {
                pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, lbl_80336f8c + 0x14c);
            } else {
                pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, lbl_80336f8c + 0x155);
            }
        } else if (pouchCheckRecipeKnown((*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)])) {
            pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, (*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)], NULL);
        } else {
            pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, lbl_80336f8c + 0x1dd);
        }
    }

    bg = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
    *(f32 *)(lbl_805ae0f0 + 0x170) = 4.0f * (65.0f * (f32)page);
    *(f32 *)(lbl_805ae0f0 + 0x16c) += (*(f32 *)(lbl_805ae0f0 + 0x170) - *(f32 *)(lbl_805ae0f0 + 0x16c)) / 6.0f;
    *(f32 *)(lbl_805ae0f0 + 0x90) = (*(f32 *)(bg + 4) + 70.0f * (f32)col + (*(f32 *)(bg + 0xc) - 420.0f) / 2.0f) - 10.0f;
    *(f32 *)(lbl_805ae0f0 + 0x94) = (*(f32 *)(bg + 8) - 65.0f * (f32)row) - 55.0f - 32.5f;
    if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
        *(f32 *)(lbl_805ae0f0 + 0x90) = 200.0f;
        *(f32 *)(lbl_805ae0f0 + 0x94) = 130.0f + -220.0f * (f32)(*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1);
    }

    for (i = 0; i < 96; i++) {
        *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + ((PwWorkLayout *)lbl_805ae0f0)->subIds[i] * 0x78 + 8) =
            ((*(f32 *)(*(u8 **)(lbl_805ae930 + 4) + ((PwWorkLayout *)lbl_805ae0f0)->bgId * 0x78 + 8) - 65.0f * (f32)(i / 6)) - 55.0f) +
            *(f32 *)(lbl_805ae0f0 + 0x16c);
    }
}

void pluswinKeyItemMain(u8 *entry) {
    s32 count = pouchCountKeyItems();
    s32 cur;
    s32 row;
    s32 page;
    s32 pages;
    s32 prevArrow;
    char msg[0x40];

    pages = (count + 7) / 8;
    cur = *(s32 *)(lbl_805ae0f0 + 0x164);
    row = cur % 8;
    page = cur / 8;
    prevArrow = *(s32 *)(lbl_805ae0f0 + 0x1a8);

    if (*(void **)(lbl_805ae0f0 + 0x184) != NULL) {
        if (evtCheckID(*(s32 *)(lbl_805ae0f0 + 0x188))) {
            return;
        }
        *(void **)(lbl_805ae0f0 + 0x184) = NULL;
        if (*(s32 *)(lbl_805ae0f0 + 0x1a4) != 0) {
            pausewinDelete(*(s8 *)(lbl_805ae0f0 + 0xa0));
            pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x10));
            pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x24));
            pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x28));
            *(u8 *)(lbl_805ae0f0 + 0x1ac) = 1;
            return;
        }
    }

    if (pausewinCheckPressBack()) {
        spsndSFXOn(lbl_80336f8c + 0xbf);
        pausewinDelete(*(s8 *)(lbl_805ae0f0 + 0xa0));
        {
            s32 j;
            s32 off;
            for (j = 0, off = 0; j < 8; off += 4, j++) {
                if (j != 3) {
                    pausewinAppear(*(s32 *)(lbl_805ae0f0 + 4 + off));
                }
            }
        }
        pausewinAppear(*(s32 *)(lbl_805ae0f0 + 0x2c));
        {
            s32 id = *(s32 *)(lbl_805ae0f0 + 0x10);
            if (id != -1) {
                u8 *e = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
                if (*(u16 *)e & 1U) {
                    *(f32 *)(e + 0x14) = *(f32 *)(e + 4);
                    *(f32 *)(e + 0x18) = *(f32 *)(e + 8);
                    *(f32 *)(e + 0x1c) = *(f32 *)(e + 0x24);
                    *(f32 *)(e + 0x20) = *(f32 *)(e + 0x28);
                    *(s32 *)(e + 0x3c) = 30;
                    *(s32 *)(e + 0x38) = 0;
                }
            }
        }
        *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x10) * 0x78) |= 0x100U;
        *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x10) * 0x78 + 0x24) - 25.0f;
        *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x10) * 0x78 + 0x28) - 30.0f;
        sprintf(msg, lbl_80336f8c + 0x87, *(s32 *)(lbl_805ae0f0 + 0x88));
        pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, msg);
        return;
    }

    if (pouchCountKeyItems() == 0) {
        return;
    }

    if (pausewinCheckMoveUp()) {
        if (*(s32 *)(lbl_805ae0f0 + 0x1a8) == 0) {
            row--;
        } else if (page > 0 && pages - 1 > page) {
            *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
        }
    } else if (pausewinCheckMoveDown()) {
        if (*(s32 *)(lbl_805ae0f0 + 0x1a8) == 0) {
            row++;
        } else if (page > 0 && pages - 1 > page) {
            *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
        }
    } else if (pausewinCheckMoveLeft() || pausewinCheckMoveRight()) {
        if (pages > 1) {
            if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
            } else if (pages > 0) {
                if (page == 0) {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                } else if (pages - 1 > page) {
                    if (row < 4) {
                        *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                    } else {
                        *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                    }
                } else {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                }
            }
        }
    } else if (pausewinCheckPressOk()) {
        if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
            row = ((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1) ? row + 8 : row - 8;
            spsndSFXOn(lbl_80336f8c + 0x132);
        } else if (*(u16 *)((u8 *)pouchGetPtr() + *(s32 *)(lbl_805ae0f0 + 0x164) * 2 + 0x20) == 0x24) {
            spsndSFXOn(lbl_80336f8c + 0xaa);
            *(void **)(lbl_805ae0f0 + 0x184) = evtEntryType(lbl_80429a68, 0, 0, 0);
            *(s32 *)(lbl_805ae0f0 + 0x188) = *(s32 *)(*(u8 **)(lbl_805ae0f0 + 0x184) + 0x158);
        } else if (*(u16 *)((u8 *)pouchGetPtr() + *(s32 *)(lbl_805ae0f0 + 0x164) * 2 + 0x20) == 0x32) {
            if (*(u8 *)(lbl_805ae930 + 0x39) != 0 && *(u8 *)(lbl_805ae930 + 0x3a) != 0 &&
                (u16)(*(u16 *)((u8 *)marioGetPtr() + 0x2c) + 0xffe1U) > 2) {
                spsndSFXOn(lbl_80336f8c + 0xaa);
                *(void **)(lbl_805ae0f0 + 0x184) = evtEntryType(lbl_80429b34, 0, 0, 0);
                *(s32 *)(lbl_805ae0f0 + 0x188) = *(s32 *)(*(u8 **)(lbl_805ae0f0 + 0x184) + 0x158);
            } else if (*(u8 *)(lbl_805ae930 + 0x39) == 0) {
                *(void **)(lbl_805ae0f0 + 0x184) = evtEntryType(lbl_80429ba8, 0, 0, 0);
                *(s32 *)(lbl_805ae0f0 + 0x188) = *(s32 *)(*(u8 **)(lbl_805ae0f0 + 0x184) + 0x158);
            } else {
                *(void **)(lbl_805ae0f0 + 0x184) = evtEntryType(lbl_80429bc8, 0, 0, 0);
                *(s32 *)(lbl_805ae0f0 + 0x188) = *(s32 *)(*(u8 **)(lbl_805ae0f0 + 0x184) + 0x158);
            }
        }
    } else if (pausewinCheckPressClose()) {
        pausewinDelete(*(s8 *)(lbl_805ae0f0 + 0xa0));
        pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x10));
        pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x24));
        pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x28));
        *(u8 *)(lbl_805ae0f0 + 0x1ac) = 1;
        return;
    }

    if (row < 0) {
        row = 0;
        if (page > 0) {
            row = 7;
            page--;
        }
    }
    if (row >= 8) {
        row = 7;
        if (page < pages - 1) {
            row = 0;
            page++;
        }
    }

    *(s32 *)(lbl_805ae0f0 + 0x164) = page * 8 + row;
    if (*(s32 *)(lbl_805ae0f0 + 0x164) >= count) {
        *(s32 *)(lbl_805ae0f0 + 0x164) = count - 1;
        row = *(s32 *)(lbl_805ae0f0 + 0x164) % 8;
    }
    if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
        if (*(s32 *)(lbl_805ae0f0 + 0x164) / 8 == 0) {
            if (!((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1)) {
                *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
            }
        } else if (*(s32 *)(lbl_805ae0f0 + 0x164) / 8 == pages - 1) {
            if ((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1) {
                *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
            }
        }
    }

    if (cur != *(s32 *)(lbl_805ae0f0 + 0x164) || prevArrow != *(s32 *)(lbl_805ae0f0 + 0x1a8)) {
        spsndSFXOn(lbl_80336f8c + 0x132);
        if (*(s32 *)(lbl_805ae0f0 + 0x1a8) & 1) {
            if (*(s32 *)(lbl_805ae0f0 + 0x1a8) & 2) {
                pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, lbl_80336f8c + 0x14c);
            } else {
                pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, lbl_80336f8c + 0x155);
            }
        } else {
            u8 *win = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78;
            u16 item = *(u16 *)((u8 *)pouchGetPtr() + *(s32 *)(lbl_805ae0f0 + 0x164) * 2 + 0x20);
            pausewinSetMessage(win, item, NULL);
        }
    }

    *(f32 *)(lbl_805ae0f0 + 0x170) = 8.0f * (33.0f * (f32)page);
    *(f32 *)(lbl_805ae0f0 + 0x16c) += (*(f32 *)(lbl_805ae0f0 + 0x170) - *(f32 *)(lbl_805ae0f0 + 0x16c)) / 6.0f;
    *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(entry + 4);
    *(f32 *)(lbl_805ae0f0 + 0x94) = (*(f32 *)(entry + 8) - 33.0f * (f32)row) - 24.0f;
    if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
        *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(entry + 4) + *(f32 *)(entry + 0xc);
        *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(entry + 8) - *(f32 *)(entry + 0x10) * (f32)(*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1);
    }
}

typedef struct PwMinusEntry {
    s32 id;
    s32 unk4;
    f32 alpha;
} PwMinusEntry;

typedef struct PwMinusWork {
    u32 flags;
    s32 animPoseId;
    u8 *tplFile;
    f32 alpha;
    PwMinusEntry entries[8];
    s32 count;
} PwMinusWork;

typedef struct PwMinusPos {
    f32 x;
    f32 y;
    f32 pad[3];
} PwMinusPos;

extern void PSMTXIdentity(f32 mtx[3][4]);
extern void gxsubDrawQuadMtx(f32 w, f32 h, const f32 mtx[3][4], PwColor col);
extern void func_80040eb4(s32 id, const f32 mtx[3][4], PwColor col);
extern void gxsubEnableTexAlpha(void);
extern void func_80193a04(const char *msg, s32 idx, f32 alpha);
extern s32 guideCanSearch(void);

static void drawMinusBtn(s32 idx, f32 alpha) {
    f32 mtx[3][4];
    gxsubInit_Tpl(*(void **)(*(u8 **)(*(u8 **)(lbl_805ae0f4 + 8) + 0xa4)));
    PSMTXTrans(mtx, lbl_8042a068[idx].x + 5.0f, lbl_8042a068[idx].y + 15.0f * (1.0f - alpha) - 5.0f, 0.0f);
    gxsubEnableTexAlpha();
    gxsubDrawTextureMtx(idx, mtx, (PwColor){ 0, 0, 0, (u8)(s32)(96.0f * alpha) });
    PSMTXTrans(mtx, lbl_8042a068[idx].x, lbl_8042a068[idx].y + 15.0f * (1.0f - alpha), 0.0f);
    gxsubEnableTexAlpha();
    gxsubDrawTextureMtx(idx, mtx, (PwColor){ 255, 255, 255, (u8)(s32)(255.0f * alpha) });
}

void minuswinDisp(s32 camId, void *param) {
    f32 mtx[3][4];
    f32 scaleMtx[3][4];
    u8 *cam;
    s32 i;
    (void)param;

    cam = camGetPtr(camId);
    if (*(s32 *)(lbl_805ae0f4 + 4) == -1) {
        return;
    }

    if (camId == 11) {
        f32 h = (f32)*(u16 *)(gp + 0x1a);
        f32 w = h * *(f32 *)(cam + 0x18c);
        PSMTXIdentity(mtx);
        gxsubInit();
        gxsubDrawQuadMtx(w, h, mtx, (PwColor){ 0, 0, 0, (u8)(s32)(160.0f * *(f32 *)(lbl_805ae0f4 + 0xc)) });
    }

    PSMTXTrans(mtx, 0.0f, -20.0f, 0.0f);
    PSMTXScale(scaleMtx, 0.8f, 0.8f, 0.8f);
    PSMTXConcat(mtx, scaleMtx, mtx);
    func_80040eb4(*(s32 *)(lbl_805ae0f4 + 4), mtx, (PwColor){ 255, 255, 255, 255 });

    if (camId != 11) {
        return;
    }

    for (i = 0; i < ((PwMinusWork *)lbl_805ae0f4)->count; i++) {
        PwMinusEntry *e = &((PwMinusWork *)lbl_805ae0f4)->entries[i];
        switch (e->id) {
        case 0:
            drawMinusBtn(5, e->alpha);
            func_80193a04(lbl_80336f8c + 0x304, 5, e->alpha);
            break;
        case 1:
            drawMinusBtn(6, e->alpha);
            func_80193a04(lbl_80336f8c + 0x2fb, 6, e->alpha);
            break;
        case 2:
            drawMinusBtn(6, e->alpha);
            func_80193a04(lbl_80336f8c + 0x30d, 6, e->alpha);
            break;
        case 3:
            drawMinusBtn(6, e->alpha);
            func_80193a04(lbl_80336f8c + 0x316, 6, e->alpha);
            break;
        case 4:
            if (evtGetValue(NULL, -170000000) >= 0x10) {
                if (*(u32 *)(gp + 8) == 4) {
                    drawMinusBtn(8, e->alpha);
                    func_80193a04(lbl_80336f8c + 0x31f, 8, e->alpha);
                } else {
                    drawMinusBtn(3, e->alpha);
                    func_80193a04(lbl_80336f8c + 0x31f, 3, e->alpha);
                }
            }
            break;
        case 5:
            drawMinusBtn(1, e->alpha);
            func_80193a04(lbl_80336f8c + 0x328, 1, e->alpha);
            break;
        case 6:
            drawMinusBtn(2, e->alpha);
            func_80193a04(lbl_80336f8c + 0x331, 2, e->alpha);
            break;
        case 7:
            if ((evtGetValue(NULL, -170000000) <= 0 || evtGetValue(NULL, -170000000) >= 0xc) && guideCanSearch()) {
                drawMinusBtn(4, e->alpha);
                func_80193a04(lbl_80336f8c + 0x33a, 4, e->alpha);
            }
            break;
        case 8:
            if (pouchCheckHaveItem(0xdd)) {
                drawMinusBtn(0, e->alpha);
                func_80193a04(lbl_80336f8c + 0x343, 0, e->alpha);
            } else {
                drawMinusBtn(0, e->alpha);
                func_80193a04(lbl_80336f8c + 0x2ef, 0, e->alpha);
            }
            break;
        case 9:
            drawMinusBtn(1, e->alpha);
            func_80193a04(lbl_80336f8c + 0x34c, 1, e->alpha);
            break;
        case 10:
            drawMinusBtn(1, e->alpha);
            func_80193a04(lbl_80336f8c + 0x355, 1, e->alpha);
            break;
        case 11:
            drawMinusBtn(1, e->alpha);
            func_80193a04(lbl_80336f8c + 0x35e, 1, e->alpha);
            break;
        case 12:
            drawMinusBtn(7, e->alpha);
            func_80193a04(lbl_80336f8c + 0x367, 7, e->alpha);
            break;
        }
    }

    PSMTXTrans(mtx, 0.0f, -20.0f, 0.0f);
    iconDispGxCol(mtx, 0x10, (u16)((s8)*(u8 *)((u8 *)marioGetPtr() + 0x38) + 0x16a), (PwColor){ 255, 255, 255, (u8)(s32)(255.0f * ((PwMinusWork *)lbl_805ae0f4)->alpha) });
}

}


extern "C" {
extern void func_8018f200(u8 *entry);
extern void *smartAlloc(u32, s32);
extern void *memcpy(void *, const void *, u32);
extern void animPoseSetDispCallback(s32, void *, s32);
extern void animPoseSetMaterialEvtColor(s32, void *);
extern u32 GXGetTexBufferSize(u16, u16, u32, u8, u8);
extern void func_8018ea4c(s32, void *);

#define pwItemDataGet(id) (&itemDataTable[(id)])
static inline void pwAppearInl(s32 id) {
    if (id != -1) {
        u8 *e = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
        if (*(u16 *)e & 1) {
            *(s32 *)(e + 0x3c) = 10;
            *(s32 *)(e + 0x38) = 0;
        }
    }
}

static inline void pwDisappearInl(s32 id) {
    if (id != -1) {
        u8 *e = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
        if (*(u16 *)e & 1) {
            if (*(s32 *)(e + 0x3c) != 0) {
                *(s32 *)(e + 0x3c) = 20;
                *(s32 *)(e + 0x38) = 0;
                *(u16 *)e |= 2;
            } else {
                _pausewinDelete(id);
            }
        }
    }
}

static u16 pwCardGetTexWidth(u32 idx) {
    u8 *tex = *(u8 **)(lbl_805ae930 + 8);
    u8 texObj[0x20];
    if (tex != 0) {
        TPLGetGXTexObjFromPalette(*(void **)(*(u8 **)(tex + 0xa4)), texObj, idx);
    }
    return GXGetTexObjWidth(texObj);
}

static u16 pwCardGetTexHeight(u32 idx) {
    u8 *tex = *(u8 **)(lbl_805ae930 + 8);
    u8 texObj[0x20];
    if (tex != 0) {
        TPLGetGXTexObjFromPalette(*(void **)(*(u8 **)(tex + 0xa4)), texObj, idx);
    }
    return GXGetTexObjHeight(texObj);
}

void pluswinCardBgMain(u8 *entry) {
    s32 prevSel;
    s32 col;
    s32 row;
    s32 page;
    s32 prevArrow = *(s32 *)(lbl_805ae0f0 + 0x1a8);

    pouchGetPtr();
    prevSel = *(s32 *)(lbl_805ae0f0 + 0x164);
    col = (prevSel % 16) / 8;
    row = (prevSel % 16) % 8;
    page = prevSel / 16;

    switch (*(s32 *)(lbl_805ae0f0 + 0x160)) {
        case 0: {
            if ((wpadGetButtonsPressed(0) >> 8) & 1) {
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
                    row = ((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1) ? row + 8 : row - 8;
                    spsndSFXOn(lbl_80336f8c + 0x132);
                } else if (pouchCheckCardKnown((*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)])) {
                    f32 w = (f32)pwCardGetTexWidth(0x21);
                    f32 h = (f32)pwCardGetTexHeight(0x21);
                    *(s32 *)(lbl_805ae0f0 + 0x120) = pausewinEntry(
                        -w / 2.0f, h / 2.0f + 35.0f, 0.0f, 0.0f,
                        0, itemDataTable[(*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)]].iconId - 0x67, 200,
                        0, (void *)func_8018efb0, (void *)func_8018f200, 0, (void *)func_8018d1ac
                    );
                    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x120) * 0x78) |= 0x10;
                    spsndSFXOn(lbl_80336f8c + 0xaa);
                    *(s32 *)(lbl_805ae0f0 + 0x160) = 10;
                }
            } else if ((wpadGetButtonsPressed(0) >> 9) & 1) {
                spsndSFXOn(lbl_80336f8c + 0xbf);
                func_8018cf18();
                return;
            } else if (pausewinCheckPressClose()) {
                s32 i;
                for (i = 0; i < 2; i++) {
                    pwDisappearInl(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
                }
                pwDisappearInl(*(s32 *)(lbl_805ae0f0 + 0x18));
                pwDisappearInl(*(s32 *)(lbl_805ae0f0 + 0x24));
                pwDisappearInl(*(s32 *)(lbl_805ae0f0 + 0x28));
                *(u8 *)(lbl_805ae0f0 + 0x1ac) = 1;
                return;
            } else if ((wpadGetButtonsHeldRepeat(0) >> 3) & 1) {
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
                    col = 1;
                } else {
                    col--;
                    if (col < 0) {
                        col = 1;
                        if (page == 0) {
                            *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                        } else if (page < 15) {
                            if (row < 3) {
                                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                            } else {
                                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                            }
                        } else {
                            *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                        }
                    }
                }
            } else if ((wpadGetButtonsHeldRepeat(0) >> 2) & 1) {
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
                    col = 0;
                } else {
                    col++;
                    if (col >= 2) {
                        col = 0;
                        if (page == 0) {
                            *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                        } else if (page < 15) {
                            if (row < 4) {
                                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                            } else {
                                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                            }
                        } else {
                            *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                        }
                    }
                }
            } else if ((wpadGetButtonsHeldRepeat(0) >> 1) & 1) {
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) == 0) {
                    row--;
                } else if (page > 0 && page < 15) {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
                }
            } else if (wpadGetButtonsHeldRepeat(0) & 1) {
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) == 0) {
                    row++;
                } else if (page > 0 && page < 15) {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
                }
            }

            if (col >= 2) {
                col = 0;
            }
            if (col < 0) {
                col = 1;
            }
            if (row < 0) {
                row = 0;
                if (page > 0) {
                    row = 7;
                    page--;
                }
            }
            if (row >= 8) {
                row = 7;
                if (page < 15) {
                    row = 0;
                    page++;
                }
            }

            *(s32 *)(lbl_805ae0f0 + 0x164) = (col * 8 + row) + page * 16;
            if (*(s32 *)(lbl_805ae0f0 + 0x164) >= 256) {
                *(s32 *)(lbl_805ae0f0 + 0x164) = 255;
                col = (*(s32 *)(lbl_805ae0f0 + 0x164) % 16) / 8;
                row = (*(s32 *)(lbl_805ae0f0 + 0x164) % 16) % 8;
            }
            if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
                s32 curPage = *(s32 *)(lbl_805ae0f0 + 0x164) / 16;
                if (curPage == 0) {
                    if (!((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1)) {
                        *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
                    }
                } else if (curPage == 15) {
                    if ((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1) {
                        *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
                    }
                }
            }

            if (prevSel != *(s32 *)(lbl_805ae0f0 + 0x164) || prevArrow != *(s32 *)(lbl_805ae0f0 + 0x1a8)) {
                spsndSFXOn(lbl_80336f8c + 0x132);
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) & 1) {
                    if (*(s32 *)(lbl_805ae0f0 + 0x1a8) & 2) {
                        pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, lbl_80336f8c + 0x14c);
                    } else {
                        pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, lbl_80336f8c + 0x155);
                    }
                } else if (pouchCheckCardKnown((*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)])) {
                    pausewinSetMessageCard(
                        *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
                        (*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)]
                    );
                } else {
                    pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, lbl_80336f8c + 0x1dd);
                }
            }
            break;
        }
        case 10: {
            u8 *itemInfo = (u8 *)itemDataTable + (*(s32 **)(lbl_805ae0f0 + 0x18c))[prevSel] * 0x2c;
            u8 *fp;
            if (!animGroupBaseAsync(*(const char **)(itemInfo + 8), 0, 0)) {
                break;
            }
            if (!fileAsyncf(0, 0, lbl_80336f8c + 0x22a, getSpmarioDVDRoot())) {
                break;
            }
            fp = (u8 *)fileAllocf(0, lbl_80336f8c + 0x22a, getSpmarioDVDRoot());
            *(void **)(lbl_805ae0f0 + 0x17c) = smartAlloc(*(u32 *)(*(u8 **)(fp + 0xa4) + 4), 1);
            memcpy(**(void ***)(lbl_805ae0f0 + 0x17c), *(void **)(*(u8 **)(fp + 0xa4)), *(u32 *)(*(u8 **)(fp + 0xa4) + 4));
            fileFree(fp);
            *(s32 *)(lbl_805ae0f0 + 0x174) = animPoseEntry(*(const char **)(itemInfo + 8), 0);
            animPoseSetAnim(*(s32 *)(lbl_805ae0f0 + 0x174), *(const char **)(itemInfo + 0xc), 1);
            animPoseMain(*(s32 *)(lbl_805ae0f0 + 0x174));
            animPoseSetFlagF0On(*(s32 *)(lbl_805ae0f0 + 0x174), 0x60000000U);
            switch ((*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)]) {
                case 0x1ca:
                case 0x1cb:
                    animPoseSetDispCallback(*(s32 *)(lbl_805ae0f0 + 0x174), (void *)func_8018c8dc, *(s32 *)(lbl_805ae0f0 + 0x174));
                    break;
                case 0x1cc:
                case 0x1cd:
                case 0x209:
                case 0x20a:
                    animPoseSetDispCallback(*(s32 *)(lbl_805ae0f0 + 0x174), (void *)func_8018c7dc, *(s32 *)(lbl_805ae0f0 + 0x174));
                    break;
                case 0x1ce:
                case 0x20b:
                    animPoseSetDispCallback(*(s32 *)(lbl_805ae0f0 + 0x174), (void *)func_8018c85c, *(s32 *)(lbl_805ae0f0 + 0x174));
                    break;
                case 0x1c5:
                    animPoseSetDispCallback(*(s32 *)(lbl_805ae0f0 + 0x174), (void *)func_8018c95c, *(s32 *)(lbl_805ae0f0 + 0x174));
                    break;
            }
            { if (itemDataTable[(*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)]].flag27 & 2) {
                PwColor colBlack = {0, 0, 0, 0xff};
                animPoseSetMaterialEvtColor(*(s32 *)(lbl_805ae0f0 + 0x174), &colBlack);
                animPoseSetFlagF0On(*(s32 *)(lbl_805ae0f0 + 0x174), 0x2000);
            } }
            *(void **)(lbl_805ae0f0 + 0x178) = smartAlloc(GXGetTexBufferSize(0xa0, 0xa0, 5, 0, 0), 1);
            dispEntry(1, 4, func_8018ea4c, 0, 0.0f);
            pwAppearInl(*(s32 *)(lbl_805ae0f0 + 0x120));
            *(u16 *)(lbl_805ae0f0 + 0) = 1;
            *(s32 *)(lbl_805ae0f0 + 0x160) += 1;
            break;
        }
        case 11: {
            dispEntry(1, 4, func_8018ea4c, 0, 0.0f);
            if ((wpadGetButtonsPressed(0) >> 9) & 1) {
                spsndSFXOn(lbl_80336f8c + 0xbf);
                *(s32 *)(lbl_805ae0f0 + 0x160) += 1;
                pwDisappearInl(*(s32 *)(lbl_805ae0f0 + 0x120));
            }
            break;
        }
        case 12: {
            if (*(s32 *)(lbl_805ae0f0 + 0x174) == -1) {
                *(u16 *)(lbl_805ae0f0 + 0) = 0;
                *(s32 *)(lbl_805ae0f0 + 0x160) = 0;
            }
            break;
        }
    }

    *(f32 *)(lbl_805ae0f0 + 0x170) = 8.0f * (26.0f * (f32)page);
    *(f32 *)(lbl_805ae0f0 + 0x16c) += (*(f32 *)(lbl_805ae0f0 + 0x170) - *(f32 *)(lbl_805ae0f0 + 0x16c)) / 6.0f;
    *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(entry + 4) + ((f32)col * *(f32 *)(entry + 0xc)) / 2.0f;
    *(f32 *)(lbl_805ae0f0 + 0x94) = (*(f32 *)(entry + 8) - 26.0f * (f32)row) - 60.0f;
    if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
        *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(entry + 4) + *(f32 *)(entry + 0xc);
        *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(entry + 8) - *(f32 *)(entry + 0x10) * (f32)(*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1);
    }
}
extern void func_80192d78(u8 *entry);
extern void pouchRegisterMapFound(s32);

void func_80191d54(u8 *entry) {
    s32 prevSel = *(s32 *)(lbl_805ae0f0 + 0x164);
    s32 col = (prevSel % 24) % 6;
    s32 row = (prevSel % 24) / 6;
    s32 page = prevSel / 24;
    s32 prevArrow = *(s32 *)(lbl_805ae0f0 + 0x1a8);
    (void)entry;

    switch (*(s32 *)(lbl_805ae0f0 + 0x160)) {
        case 0: {
            if ((wpadGetButtonsPressed(0) >> 8) & 1) {
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
                    row = ((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1) ? row + 4 : row - 4;
                    spsndSFXOn(lbl_80336f8c + 0x132);
                } else if (pouchCheckHaveItem(*(s32 *)(lbl_805ae0f0 + 0x164) + 0xea)) {
                    f32 w = (f32)pwCardGetTexWidth(0x15);
                    f32 h = (f32)pwCardGetTexHeight(0x15);
                    *(s32 *)(lbl_805ae0f0 + 0x120) = pausewinEntry(
                        -w / 2.0f, h / 2.0f + 30.0f, 0.0f, 0.0f,
                        0, 0x15, 100,
                        0, 0, (void *)func_80192d78, 0, (void *)func_8019345c
                    );
                    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x120) * 0x78) |= 0x10;
                    pouchRegisterMapFound(*(s32 *)(lbl_805ae0f0 + 0x164) + 0xea);
                    spsndSFXOn(lbl_80336f8c + 0xaa);
                    *(s32 *)(lbl_805ae0f0 + 0x160) = 10;
                } else {
                    spsndSFXOn(lbl_80336f8c + 0x2c2);
                }
            } else if ((wpadGetButtonsPressed(0) >> 9) & 1) {
                spsndSFXOn(lbl_80336f8c + 0xbf);
                func_80191ac0();
                return;
            } else if (pausewinCheckPressClose()) {
                s32 i;
                for (i = 0; i < 0x32; i++) {
                    pwDisappearInl(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
                }
                pwDisappearInl(*(s32 *)(lbl_805ae0f0 + 0x20));
                pwDisappearInl(*(s32 *)(lbl_805ae0f0 + 0x24));
                pwDisappearInl(*(s32 *)(lbl_805ae0f0 + 0x28));
                *(u8 *)(lbl_805ae0f0 + 0x1ac) = 1;
                return;
            } else if ((wpadGetButtonsHeldRepeat(0) >> 3) & 1) {
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
                    col = 5;
                } else {
                    col--;
                    if (col < 0) {
                        col = 5;
                        if (page == 0) {
                            *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                        } else if (page < 1) {
                            if (row < 3) {
                                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                            } else {
                                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                            }
                        } else {
                            *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                        }
                    }
                }
            } else if ((wpadGetButtonsHeldRepeat(0) >> 2) & 1) {
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
                    col = 0;
                } else {
                    col++;
                    if (col >= 6) {
                        col = 0;
                        if (page == 0) {
                            *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                        } else if (page < 1) {
                            if (row < 2) {
                                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                            } else {
                                *(s32 *)(lbl_805ae0f0 + 0x1a8) = 3;
                            }
                        } else {
                            *(s32 *)(lbl_805ae0f0 + 0x1a8) = 1;
                        }
                    }
                }
            } else if ((wpadGetButtonsHeldRepeat(0) >> 1) & 1) {
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) == 0) {
                    row--;
                } else if (page > 0 && page < 1) {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
                }
            } else if (wpadGetButtonsHeldRepeat(0) & 1) {
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) == 0) {
                    row++;
                } else if (page > 0 && page < 1) {
                    *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
                }
            }

            if (col >= 6) {
                col = 0;
            }
            if (col < 0) {
                col = 5;
            }
            if (row < 0) {
                row = 0;
                if (page > 0) {
                    row = 3;
                    page--;
                }
            }
            if (row >= 4) {
                row = 3;
                if (page < 1) {
                    row = 0;
                    page++;
                }
            }

            *(s32 *)(lbl_805ae0f0 + 0x164) = (row * 6 + col) + page * 24;
            if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
                s32 curPage = *(s32 *)(lbl_805ae0f0 + 0x164) / 24;
                if (curPage == 0) {
                    if (!((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1)) {
                        *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
                    }
                } else if (curPage == 1) {
                    if ((*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1) & 1) {
                        *(s32 *)(lbl_805ae0f0 + 0x1a8) ^= 2;
                    }
                }
            }

            if (prevSel != *(s32 *)(lbl_805ae0f0 + 0x164) || prevArrow != *(s32 *)(lbl_805ae0f0 + 0x1a8)) {
                spsndSFXOn(lbl_80336f8c + 0x132);
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) & 1) {
                    if (*(s32 *)(lbl_805ae0f0 + 0x1a8) & 2) {
                        pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, lbl_80336f8c + 0x14c);
                    } else {
                        pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, lbl_80336f8c + 0x155);
                    }
                } else if (pouchCheckHaveItem(*(s32 *)(lbl_805ae0f0 + 0x164) + 0xea)) {
                    pausewinSetMessage(
                        *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
                        *(s32 *)(lbl_805ae0f0 + 0x164) + 0xea,
                        0
                    );
                } else {
                    pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, lbl_80336f8c + 0x1dd);
                }
            }

            {
                u8 *bg = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
                s32 i;
                *(f32 *)(lbl_805ae0f0 + 0x90) = ((*(f32 *)(bg + 4) + 70.0f * (f32)col) + (*(f32 *)(bg + 0xc) - 420.0f) / 2.0f) - 10.0f;
                *(f32 *)(lbl_805ae0f0 + 0x94) = ((*(f32 *)(bg + 8) - 65.0f * (f32)row) - 55.0f) - 32.5f;
                if (*(s32 *)(lbl_805ae0f0 + 0x1a8) != 0) {
                    *(f32 *)(lbl_805ae0f0 + 0x90) = 200.0f;
                    *(f32 *)(lbl_805ae0f0 + 0x94) = 130.0f + -220.0f * (f32)(*(s32 *)(lbl_805ae0f0 + 0x1a8) >> 1);
                }
                for (i = 0; i < 48; i++) {
                    *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0 + i) * 0x78 + 8) =
                        ((*(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78 + 8) - 65.0f * (f32)(i / 6)) - 55.0f) +
                        *(f32 *)(lbl_805ae0f0 + 0x16c);
                }
            }
            break;
        }
        case 10: {
            if (*(void **)(lbl_805ae0f0 + 0x180) == 0) {
                if (fileAsyncf(4, 0, lbl_80336f8c + 0x2d5, getSpmarioDVDRoot(), prevSel)) {
                    *(void **)(lbl_805ae0f0 + 0x180) = fileAllocf(4, lbl_80336f8c + 0x2d5, getSpmarioDVDRoot(), *(s32 *)(lbl_805ae0f0 + 0x164));
                    pwAppearInl(*(s32 *)(lbl_805ae0f0 + 0x120));
                    *(s32 *)(lbl_805ae0f0 + 0x160) += 1;
                }
            }
            break;
        }
        case 11: {
            *(f32 *)(lbl_805ae0f0 + 0x90) = -180.0f;
            *(f32 *)(lbl_805ae0f0 + 0x94) = 150.0f;
            if ((wpadGetButtonsPressed(0) >> 9) & 1) {
                spsndSFXOn(lbl_80336f8c + 0xbf);
                *(s32 *)(lbl_805ae0f0 + 0x160) += 1;
            }
            break;
        }
        case 12: {
            pwDisappearInl(*(s32 *)(lbl_805ae0f0 + 0x120));
            *(s32 *)(lbl_805ae0f0 + 0x160) = 0;
            break;
        }
    }

    *(f32 *)(lbl_805ae0f0 + 0x170) = 4.0f * (65.0f * (f32)page);
    *(f32 *)(lbl_805ae0f0 + 0x16c) += (*(f32 *)(lbl_805ae0f0 + 0x170) - *(f32 *)(lbl_805ae0f0 + 0x16c)) / 6.0f;
}


typedef struct {
    u8 dir[4];
    s32 (*check)(void);
} PluswinNav;

typedef struct {
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    s32 prio;
    s32 type;
    s32 flags;
    void *cbInit;
    void *cbMain;
    void *cbDisp;
    void *cbUnk1;
    void *cbUnk2;
} PluswinBtnPos;

typedef struct {
    u8 r, g, b, a;
} PwColor4;

extern PluswinNav lbl_80429930[];
extern PluswinBtnPos lbl_80429720[];
extern s32 charPixlItemWinIsClosed(void);
extern void charPixlItemWinOpen(s32 tab, s32 mode);
extern void pluswinKeyItemWinOpen(void);
extern void pluswinChapterWinOpen(void);
extern void pluswinCardsWinOpen(void);
extern void pluswinRecipesWinOpen(void);
extern void pluswinMapsWinOpen(void);

s32 pluswinMain(void);

s32 pluswinMain(void) {
    switch (*(s32 *)(lbl_805ae0f0 + 0x84)) {
        case 0: {
            s32 prevSel = *(s32 *)(lbl_805ae0f0 + 0x88);
            if (((wpadGetButtonsPressed(0) >> 8) & 1) && charPixlItemWinIsClosed() != 0) {
                if (*(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 4 + prevSel * 4) * 0x78) & 4) {
                    break;
                }
                switch (prevSel) {
                    case 0:
                        charPixlItemWinOpen(0, 1);
                        return 1;
                    case 1:
                        charPixlItemWinOpen(1, 1);
                        return 1;
                    case 2:
                        charPixlItemWinOpen(2, 1);
                        return 1;
                    case 3:
                        spsndSFXOn(lbl_80336f8c + 0xaa);
                        pluswinKeyItemWinOpen();
                        *(s32 *)(lbl_805ae0f0 + 0x84) = 10;
                        break;
                    case 4:
                        spsndSFXOn(lbl_80336f8c + 0xaa);
                        pluswinChapterWinOpen();
                        *(s32 *)(lbl_805ae0f0 + 0x84) = 20;
                        break;
                    case 5:
                        spsndSFXOn(lbl_80336f8c + 0xaa);
                        pluswinCardsWinOpen();
                        *(s32 *)(lbl_805ae0f0 + 0x84) = 30;
                        break;
                    case 6:
                        spsndSFXOn(lbl_80336f8c + 0xaa);
                        pluswinRecipesWinOpen();
                        *(s32 *)(lbl_805ae0f0 + 0x84) = 40;
                        break;
                    case 7:
                        spsndSFXOn(lbl_80336f8c + 0xaa);
                        pluswinMapsWinOpen();
                        *(s32 *)(lbl_805ae0f0 + 0x84) = 50;
                        break;
                }
            } else if (((wpadGetButtonsPressed(0) & 0x10) ? 1 : ((wpadGetButtonsPressed(0) >> 9) & 1)) != 0) {
                s64 diff = *(s64 *)(gp + 0xf8) - *(s64 *)(lbl_805ae0f0 + 0x1b0);
                s64 ms = diff / (s64)((*(u32 *)0x800000f8 >> 2) / 1000U);
                if (ms > 500) {
                    spsndSFXOn(lbl_80336f8c + 0xbf);
                    return -1;
                }
            } else if ((wpadGetButtonsHeldRepeat(0) >> 3) & 1) {
                do {
                    *(s32 *)(lbl_805ae0f0 + 0x88) = lbl_80429930[*(s32 *)(lbl_805ae0f0 + 0x88)].dir[0];
                } while (lbl_80429930[*(s32 *)(lbl_805ae0f0 + 0x88)].check() == 0);
            } else if ((wpadGetButtonsHeldRepeat(0) >> 2) & 1) {
                do {
                    *(s32 *)(lbl_805ae0f0 + 0x88) = lbl_80429930[*(s32 *)(lbl_805ae0f0 + 0x88)].dir[1];
                } while (lbl_80429930[*(s32 *)(lbl_805ae0f0 + 0x88)].check() == 0);
            } else if ((wpadGetButtonsHeldRepeat(0) >> 1) & 1) {
                do {
                    *(s32 *)(lbl_805ae0f0 + 0x88) = lbl_80429930[*(s32 *)(lbl_805ae0f0 + 0x88)].dir[2];
                } while (lbl_80429930[*(s32 *)(lbl_805ae0f0 + 0x88)].check() == 0);
            } else if (wpadGetButtonsHeldRepeat(0) & 1) {
                do {
                    *(s32 *)(lbl_805ae0f0 + 0x88) = lbl_80429930[*(s32 *)(lbl_805ae0f0 + 0x88)].dir[3];
                } while (lbl_80429930[*(s32 *)(lbl_805ae0f0 + 0x88)].check() == 0);
            }

            if (prevSel != *(s32 *)(lbl_805ae0f0 + 0x88)) {
                spsndSFXOn(lbl_80336f8c + 0xd4);
                if (*(s32 *)(lbl_805ae0f0 + 0x84) == 0) {
                    char msg[0x40];
                    sprintf(msg, lbl_80336f8c + 0x87, *(s32 *)(lbl_805ae0f0 + 0x88));
                    pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, msg);
                }
                *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 4 + prevSel * 4) * 0x78) &= ~0x10;
                *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 4 + prevSel * 4) * 0x78) &= ~0x100;
                *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 4 + *(s32 *)(lbl_805ae0f0 + 0x88) * 4) * 0x78) |= 0x10;
                *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 4 + *(s32 *)(lbl_805ae0f0 + 0x88) * 4) * 0x78) |= 0x100;
                *(s32 *)(lbl_805ae0f0 + 0x8c) = prevSel;
                *(s32 *)(lbl_805ae0f0 + 0x190) = 0;
                *(PwColor4 *)(lbl_805ae0f0 + 0x194) = *(PwColor4 *)(lbl_805ae0f0 + 0x19c);
                *(PwColor4 *)(lbl_805ae0f0 + 0x198) = *(PwColor4 *)(lbl_805ae0f0 + 0x1a0);
            }

            if (*(s32 *)(lbl_805ae0f0 + 0x84) == 0) {
                if (*(s32 *)(lbl_805ae0f0 + 0x88) < 3) {
                    *(f32 *)(lbl_805ae0f0 + 0x90) = lbl_80429720[*(s32 *)(lbl_805ae0f0 + 0x88)].x - 25.0f;
                    *(f32 *)(lbl_805ae0f0 + 0x94) = lbl_80429720[*(s32 *)(lbl_805ae0f0 + 0x88)].y - 30.0f;
                } else {
                    *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 4 + *(s32 *)(lbl_805ae0f0 + 0x88) * 4) * 0x78 + 0x24) - 25.0f;
                    *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 4 + *(s32 *)(lbl_805ae0f0 + 0x88) * 4) * 0x78 + 0x28) - 30.0f;
                }
            }
            break;
        }
        case 10: {
            if (!(*(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0) * 0x78) & 1)) {
                if (*(s32 *)(lbl_805ae0f0 + 0x1a4) != 0) {
                    *(s32 *)(lbl_805ae930 + 0x30) = 3;
                    *(s32 *)(lbl_805ae930 + 0x2c) = *(s32 *)(lbl_805ae0f0 + 0x1a4);
                    return -2;
                }
                if (*(u8 *)(lbl_805ae0f0 + 0x1ac) != 0) {
                    *(s32 *)(lbl_805ae930 + 0x30) = 3;
                    return -3;
                }
                *(s32 *)(lbl_805ae0f0 + 0x84) = 0;
            }
            break;
        }
        case 20: {
            if (!(*(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa9) * 0x78) & 1)) {
                if (*(u8 *)(lbl_805ae0f0 + 0x1ac) != 0) {
                    *(s32 *)(lbl_805ae930 + 0x30) = 4;
                    return -3;
                }
                *(s32 *)(lbl_805ae0f0 + 0x84) = 0;
            }
            break;
        }
        case 30: {
            if (!(*(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0) * 0x78) & 1)) {
                if (*(u8 *)(lbl_805ae0f0 + 0x1ac) != 0) {
                    *(s32 *)(lbl_805ae930 + 0x30) = 5;
                    return -3;
                }
                *(s32 *)(lbl_805ae0f0 + 0x84) = 0;
            }
            break;
        }
        case 40: {
            if (!(*(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0) * 0x78) & 1)) {
                if (*(u8 *)(lbl_805ae0f0 + 0x1ac) != 0) {
                    *(s32 *)(lbl_805ae930 + 0x30) = 6;
                    return -3;
                }
                *(s32 *)(lbl_805ae0f0 + 0x84) = 0;
            }
            break;
        }
        case 50: {
            if (!(*(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0) * 0x78) & 1)) {
                if (*(u8 *)(lbl_805ae0f0 + 0x1ac) != 0) {
                    *(s32 *)(lbl_805ae930 + 0x30) = 7;
                    return -3;
                }
                *(s32 *)(lbl_805ae0f0 + 0x84) = 0;
            }
            break;
        }
    }
    *(f32 *)(lbl_805ae0f0 + 0x98) += (*(f32 *)(lbl_805ae0f0 + 0x90) - *(f32 *)(lbl_805ae0f0 + 0x98)) / 4.0f;
    *(f32 *)(lbl_805ae0f0 + 0x9c) += (*(f32 *)(lbl_805ae0f0 + 0x94) - *(f32 *)(lbl_805ae0f0 + 0x9c)) / 4.0f;
    dispEntry(11, 4, (void (*)(s32, void *))pluswinCursorDisp, NULL, 599.0f);
    return 0;
}


typedef struct { f32 x, y, z; } PwVec3;
extern u8 *animPoseGetAnimDataPtr(s32 id);
extern void GXGetViewportv(f32 *vp);
extern void GXGetProjectionv(f32 *proj);
extern void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
extern void C_MTXPerspective(f32 m[4][4], f32 fovY, f32 aspect, f32 n, f32 f);
extern void C_MTXLookAt(f32 m[3][4], const PwVec3 *camPos, const PwVec3 *camUp, const PwVec3 *target);
extern void GXClearBoundingBox(void);
extern void GXReadBoundingBox(u16 *left, u16 *top, u16 *right, u16 *bottom);
extern void GXSetDstAlpha(u8 enable, u8 alpha);
extern void animPoseSetGXFunc(s32 id, void (*func)(void *, s32, s32), s32 user);
extern void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
extern void GXSetTexCopyDst(u16 wd, u16 ht, s32 fmt, u8 mipmap);
extern void GXCopyTex(void *dest, u8 clear);
extern void GXPixModeSync(void);
extern void GXSetProjection(const f32 m[4][4], s32 type);
extern void GXSetProjectionv(const f32 *proj);
extern f64 tan(f64 x);
extern void sysWaitDrawSync(void);
extern void GXSetColorUpdate(u8 enable);
extern void GXSetAlphaUpdate(u8 enable);
extern void GXSetZMode(u8 cmp_enable, s32 func, u8 update_enable);
extern void PSMTXCopy(const f32 src[3][4], void *dst);
extern void PSMTXIdentity(f32 m[3][4]);
extern void animPoseDrawMtx(s32 id, f32 mtx[3][4], f32 unk, s32 pass, f32 scale);

void func_8018ea4c(s32 camId, void *user) {
    (void)user;
    u8 *data;
    f32 vp[6];
    f32 proj[7];
    u32 scX, scY, scW, scH;
    f32 projMtx[4][4];
    f32 viewMtx[3][4];
    f32 transMtx[3][4];
    f32 rotMtx[3][4];
    f32 scaleMtx[3][4];
    PwVec3 minV, maxV;
    PwVec3 target;
    f32 w, h, cx, cy, z;
    f32 tx, ty, scl, rotY;
    s32 itemId, idx;
    u16 bbL, bbT, bbR, bbB;

    data = animPoseGetAnimDataPtr(*(s32 *)(lbl_805ae0f0 + 0x174));
    minV.x = *(f32 *)(data + 0x44);
    minV.y = *(f32 *)(data + 0x48);
    minV.z = *(f32 *)(data + 0x4c);
    maxV.x = *(f32 *)(data + 0x50);
    maxV.y = *(f32 *)(data + 0x54);
    maxV.z = *(f32 *)(data + 0x58);
    w = maxV.x - minV.x;
    h = maxV.y - minV.y;
    cx = (maxV.x + minV.x) / 2.0f;
    cy = (maxV.y + minV.y) / 2.0f;

    GXGetViewportv(vp);
    GXGetProjectionv(proj);
    GXGetScissor(&scX, &scY, &scW, &scH);

    u32 vpW = 160;
    u32 vpH = 160;
    GXSetViewport(0.0f, 0.0f, (f32)vpW, (f32)vpH, 0.0f, 1.0f);
    GXSetScissor(1, 1, vpW - 2, vpH - 2);
    C_MTXPerspective(projMtx, 25.0f, 1.0f, 1.0f, 1000.0f);
    GXSetProjection(projMtx, 0);

    if (w / (f32)vpW > h / (f32)vpH) {
        f32 t = (f32)tan(0.21816615760326385);
        z = (maxV.x - cx) / t;
    } else {
        f32 t = (f32)tan(0.21816615760326385);
        z = ((608.0f * (maxV.y - cy)) / 480.0f) / t;
    }

    {
        PwVec3 up = { 0.0f, 1.0f, 0.0f };
        PwVec3 camPos;
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 0.0f;
        target.x = cx;
        target.y = cy;
        camPos.x = cx;
        camPos.y = cy;
        camPos.z = z;
        C_MTXLookAt(viewMtx, &camPos, &up, &target);
    }

    itemId = *(s32 *)(*(u8 **)(lbl_805ae0f0 + 0x18c) + *(s32 *)(lbl_805ae0f0 + 0x164) * 4);
    if (itemId == 0x185) {
        itemId = 0x183;
    }
    idx = itemId - 0x11a;
    if (idx < 0 || idx >= 0x200) {
        __assert2(lbl_80336f8c, 0x124b, lbl_80336f8c + 0x272, lbl_80336f8c + 0x293);
    }
    {
        f32 *tbl = *(f32 **)(*(u8 **)(lbl_805ae0f0 + 0x17c)) + idx * 4;
        tx = tbl[0];
        ty = tbl[1];
        scl = tbl[2];
        rotY = tbl[3];
    }
    if (itemId == 0x1cc) {
        scl *= 0.800000011920929f;
    }
    PSMTXTrans(transMtx, tx, ty, 0.0f);
    PSMTXRotRad(rotMtx, 'y', 0.01745329238474369f * rotY);
    PSMTXScale(scaleMtx, scl, scl, scl);
    PSMTXConcat(transMtx, rotMtx, transMtx);
    PSMTXConcat(transMtx, scaleMtx, transMtx);
    PSMTXConcat(viewMtx, transMtx, viewMtx);

    sysWaitDrawSync();
    GXClearBoundingBox();
    camGetPtr(camId);
    PSMTXCopy(viewMtx, camGetCurPtr() + 0x54);

    if (*(s32 *)(*(u8 **)(lbl_805ae0f0 + 0x18c) + *(s32 *)(lbl_805ae0f0 + 0x164) * 4) == 0x1da) {
        GXSetColorUpdate(0);
        GXSetAlphaUpdate(1);
        GXSetDstAlpha(1, 0xff);
        PSMTXIdentity(transMtx);
        animPoseSetGXFunc(*(s32 *)(lbl_805ae0f0 + 0x174), (void (*)(void *, s32, s32))func_8018e9cc, 0);
        animPoseDrawMtx(*(s32 *)(lbl_805ae0f0 + 0x174), transMtx, 0.0f, 1, 1.0f);
        animPoseDrawMtx(*(s32 *)(lbl_805ae0f0 + 0x174), transMtx, 0.0f, 2, 1.0f);
        animPoseDrawMtx(*(s32 *)(lbl_805ae0f0 + 0x174), transMtx, 0.0f, 3, 1.0f);
        GXSetColorUpdate(1);
        GXSetAlphaUpdate(0);
        animPoseSetGXFunc(*(s32 *)(lbl_805ae0f0 + 0x174), NULL, 0);
    }

    if (pwItemDataGet((*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)])->flag27 & 2) {
        GXSetDstAlpha(1, 0xff);
    }
    PSMTXIdentity(transMtx);
    animPoseDrawMtx(*(s32 *)(lbl_805ae0f0 + 0x174), transMtx, 0.0f, 1, 1.0f);
    animPoseDrawMtx(*(s32 *)(lbl_805ae0f0 + 0x174), transMtx, 0.0f, 2, 1.0f);
    animPoseDrawMtx(*(s32 *)(lbl_805ae0f0 + 0x174), transMtx, 0.0f, 3, 1.0f);
    GXSetDstAlpha(0, 0xff);

    sysWaitDrawSync();
    GXReadBoundingBox(&bbL, &bbT, &bbR, &bbB);
    GXSetTexCopySrc(0, 0, 160, 160);
    GXSetTexCopyDst(160, 160, 5, 0);
    GXSetZMode(1, 3, 1);
    GXCopyTex(**(void ***)(lbl_805ae0f0 + 0x178), 1);
    GXPixModeSync();
    GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
    GXSetProjectionv(proj);
    GXSetScissor(scX, scY, scW, scH);
}


extern s32 func_801471e8(void);
extern s32 marioChkInScreen(s32 x, s32 y);

void pluswinOpen(s32 startIdx, s32 fromMinus) {
    s32 i;
    s32 slot = 0;
    u8 *mp = (u8 *)marioGetPtr();
    char msg[0x40];

    memset(lbl_805ae0f0, 0, 0x1b8);

    for (i = 0; (u32)i < 11; i++) {
        f32 y = lbl_80429720[i].y;
        if (fromMinus != 0 && (s32)i < 3) {
            y -= 30.0f;
        }
        if (i == 1 && pouchCountPixls() == 0) {
            *(s32 *)(lbl_805ae0f0 + 4 + i * 4) = -1;
            continue;
        }
        if (i == 5 && pouchCountCardsKnown() == 0) {
            *(s32 *)(lbl_805ae0f0 + 4 + i * 4) = -1;
            continue;
        }
        if (i == 6 && pouchCountRecipesKnown() == 0) {
            *(s32 *)(lbl_805ae0f0 + 4 + i * 4) = -1;
            continue;
        }
        if (i == 7 && pouchCountMapsOwned() == 0) {
            *(s32 *)(lbl_805ae0f0 + 4 + i * 4) = -1;
            continue;
        }
        if ((s32)i >= 3 && (s32)i <= 7) {
            y = 135.0f - 50.0f * (f32)slot;
            slot++;
        }
        *(s32 *)(lbl_805ae0f0 + 4 + i * 4) = pausewinEntry(
            lbl_80429720[i].x, y, lbl_80429720[i].w, lbl_80429720[i].h,
            lbl_80429720[i].type, lbl_80429720[i].flags, lbl_80429720[i].prio,
            lbl_80429720[i].cbInit, lbl_80429720[i].cbMain, lbl_80429720[i].cbDisp,
            lbl_80429720[i].cbUnk1, lbl_80429720[i].cbUnk2
        );
        pausewinAppear(*(s32 *)(lbl_805ae0f0 + 4 + i * 4));
    }

    if (pouchCountChars() == 0 || func_801472b4() == 0) {
        *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 4) * 0x78) |= 4U;
    }
    if (*(s32 *)(lbl_805ae0f0 + 8) != -1 && func_801471e8() == 0) {
        *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 8) * 0x78) |= 4U;
    }
    if (marioChkInScreen(*(s32 *)(mp + 0x128), *(s32 *)(mp + 0x12c)) == 0) {
        *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0xc) * 0x78) |= 4U;
    }
    if ((u16)(*(u16 *)((u8 *)marioGetPtr() + 0x2c) + 0xffe1U) <= 2) {
        *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 4) * 0x78) |= 4U;
        if (*(s32 *)(lbl_805ae0f0 + 8) != -1) {
            *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 8) * 0x78) |= 4U;
        }
        *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0xc) * 0x78) |= 4U;
    }

    if (fromMinus != 0) {
        for (i = 0; i < 3; i++) {
            s32 id = *(s32 *)(lbl_805ae0f0 + 4 + i * 4);
            if (id != -1) {
                u8 *e = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
                if (*(u16 *)e & 1U) {
                    *(f32 *)(e + 0x2c) = 1.0f;
                    *(s32 *)(e + 0x34) = 0xff;
                    *(s32 *)(e + 0x3c) = 0xc;
                    *(s32 *)(e + 0x38) = 0;
                }
            }
            pausewinMoveTo(*(s32 *)(lbl_805ae0f0 + 4 + i * 4), lbl_80429720[i].x, lbl_80429720[i].y);
        }
    }

    *(s32 *)(lbl_805ae0f0 + 0x84) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x88) = startIdx;
    *(f32 *)(lbl_805ae0f0 + 0x90) = *(f32 *)(lbl_805ae0f0 + 0x98) = lbl_80429720[*(s32 *)(lbl_805ae0f0 + 0x88)].x;
    *(f32 *)(lbl_805ae0f0 + 0x94) = *(f32 *)(lbl_805ae0f0 + 0x9c) = lbl_80429720[*(s32 *)(lbl_805ae0f0 + 0x88)].y;
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 4 + *(s32 *)(lbl_805ae0f0 + 0x88) * 4) * 0x78) |= 0x10U;
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 4 + *(s32 *)(lbl_805ae0f0 + 0x88) * 4) * 0x78) |= 0x100U;

    hudHide();
    *(s32 *)(lbl_805ae0f0 + 0x8c) = *(s32 *)(lbl_805ae0f0 + 0x88);
    *(s32 *)(lbl_805ae0f0 + 0x190) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x1a8) = 0;
    *(void **)(lbl_805ae0f0 + 0x18c) = __memAlloc(1, 0x400);

    {
        typedef struct { u8 r, g, b, a; } Color4;
        typedef struct { Color4 c0; Color4 c1; } ColorPair;
        typedef struct { u8 pad0[0x88]; s32 sel; u8 pad1[0x194 - 0x8c]; Color4 c0; Color4 c1; } PwColWork;
        {
            PwColWork *w = (PwColWork *)lbl_805ae0f0;
            const Color4 *c = &((const ColorPair *)lbl_80336b90)[w->sel].c0;
            w->c0.r = c->r; w->c0.g = c->g; w->c0.b = c->b; w->c0.a = c->a;
        }
        {
            PwColWork *w = (PwColWork *)lbl_805ae0f0;
            const Color4 *c = &((const ColorPair *)lbl_80336b90)[w->sel].c0;
            w->c1.r = c->r; w->c1.g = c->g; w->c1.b = c->b; w->c1.a = c->a;
        }
    }

    if (fromMinus == 0) {
        func_8023cfe8(0, 0x32, 0xfa);
        func_8023cfe8(1, 0x32, 0xfa);
        func_8023b680(0x32, 0xfa);
        spsndSFXOn(lbl_80336f8c + 0x74);
        spsndSetFlag(0x80);
    }

    sprintf(msg, lbl_80336f8c + 0x87, *(s32 *)(lbl_805ae0f0 + 0x88));
    pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, msg);
    *(s64 *)(lbl_805ae0f0 + 0x1b0) = *(s64 *)(gp + 0xf8);
}

}

extern "C" {
extern f64 cos(f64);
extern void windowDispGX_ItemBox(s32 type, PwGXColor col, f32 x, f32 y, f32 w, f32 h, f32 r);
}

void pausewinDisp(s32 camId, void *param) {
    s32 i;
    f32 mtx[3][4];
    f32 wobbleMtx[3][4];
    PwGXColor col;
    u32 scX, scY, scW, scH;
    (void)camId;
    (void)param;

    for (i = 0; i < *(s32 *)lbl_805ae930; i++) {
        s32 id = (*(s32 **)(lbl_805ae930 + 0x18))[i];
        u8 *e;
        s32 isCard;
        if (id == -1) {
            continue;
        }
        e = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
        if (!(*(u16 *)e & 1U)) {
            continue;
        }
        if (*(u16 *)e & 0x20U) {
            GXGetScissor(&scX, &scY, &scW, &scH);
            func_80193888(0, 0x5a, 0x260, 0x102);
        }
        isCard = 0;
        switch (*(s32 *)(e + 0x40)) {
            case 0: {
                f32 sy, sx;
                if (*(s32 *)(e + 0x44) >= 0 && *(s32 *)(e + 0x44) < 0x10) {
                    isCard = 1;
                }
                sy = (f32)sin((f64)((f32)*(u32 *)(gp + 0x14) / 6.0f));
                sx = (f32)cos((f64)((f32)*(u32 *)(gp + 0x14) / 6.0f));
                PSMTXTrans(wobbleMtx, 3.0f * -sx, sy, 0.0f);

                if ((*(u16 *)e & 0x10U) || isCard != 0) {
                    PSMTXTrans(mtx, *(f32 *)(e + 4) + *(f32 *)(e + 0xc) / 2.0f, *(f32 *)(e + 8) - *(f32 *)(e + 0x10) / 2.0f, 0.0f);
                    col = (PwGXColor){0, 0, 0, (u8)((*(s32 *)(e + 0x34) * 0x60) / 0xff)};
                    if (*(s32 *)(e + 0x44) < 0x37) {
                        gxsubInit_Tpl(**(void ***)(*(u8 **)(lbl_805ae930 + 8) + 0xa4));
                        if (isCard != 0) {
                            gxsubEnableTexAlpha();
                        }
                        if (*(u16 *)e & 0x100U) {
                            PSMTXConcat(mtx, wobbleMtx, mtx);
                        }
                        gxsubDrawTextureMtx(*(s32 *)(e + 0x44), mtx, *(PwColor *)&col);
                    } else if (*(s32 *)(e + 0x44) < 0x58) {
                        gxsubInit_Tpl(**(void ***)(*(u8 **)(lbl_805ae930 + 0x10) + 0xa4));
                        gxsubDrawTextureMtx(*(s32 *)(e + 0x44) - 0x37, mtx, *(PwColor *)&col);
                    }
                }

                if ((*(u16 *)e & 0x10U) || isCard != 0) {
                    PSMTXTrans(mtx, (*(f32 *)(e + 4) + *(f32 *)(e + 0xc) / 2.0f) - 5.0f, 5.0f + (*(f32 *)(e + 8) - *(f32 *)(e + 0x10) / 2.0f), 0.0f);
                    if (*(u16 *)e & 0x100U) {
                        PSMTXConcat(mtx, wobbleMtx, mtx);
                    }
                } else {
                    PSMTXTrans(mtx, *(f32 *)(e + 4) + *(f32 *)(e + 0xc) / 2.0f, *(f32 *)(e + 8) - *(f32 *)(e + 0x10) / 2.0f, 0.0f);
                }

                col = *(PwGXColor *)(e + 0x30);
                col.a = (u8)*(s32 *)(e + 0x34);
                if (*(u16 *)e & 4U) {
                    col.r = (u8)((s32)col.r / 3);
                    col.g = (u8)((s32)col.g / 3);
                    col.b = (u8)((s32)col.b / 3);
                } else if (*(u16 *)e & 0x40U) {
                    col.r *= 0.75f;
                    col.g *= 0.75f;
                    col.b *= 0.75f;
                } else if (!(*(u16 *)e & 0x10U) && isCard != 0 && *(s32 *)(lbl_805ae930 + 0x1c) == 0x32) {
                    col.r *= 0.75f;
                    col.g *= 0.75f;
                    col.b *= 0.75f;
                }

                if (*(s32 *)(e + 0x44) < 0x37) {
                    gxsubInit_Tpl(**(void ***)(*(u8 **)(lbl_805ae930 + 8) + 0xa4));
                    if (isCard != 0) {
                        gxsubEnableTexAlpha();
                    }
                    gxsubDrawTextureMtx(*(s32 *)(e + 0x44), mtx, *(PwColor *)&col);
                } else if (*(s32 *)(e + 0x44) < 0x58) {
                    gxsubInit_Tpl(**(void ***)(*(u8 **)(lbl_805ae930 + 0x10) + 0xa4));
                    gxsubDrawTextureMtx(*(s32 *)(e + 0x44) - 0x37, mtx, *(PwColor *)&col);
                }
                break;
            }
            case 1: {
                col = (PwGXColor){0xff, 0xff, 0xff, (u8)*(s32 *)(e + 0x34)};
                if (*(u16 *)e & 8U) {
                    col.a = (u8)(col.a >> 1);
                }
                windowDispGX_ItemBox(0, col, *(f32 *)(e + 4), *(f32 *)(e + 8), *(f32 *)(e + 0xc), *(f32 *)(e + 0x10), 8.0f);
                break;
            }
        }

        col = (PwGXColor){0, 0, 0, (u8)(0xff - *(s32 *)(e + 0x34))};
        if ((*(u16 *)e & 0x10U) || isCard != 0) {
            gxsubInit();
            gxsubDrawLineSquare(10, col, *(f32 *)(e + 4) - 5.0f, 5.0f + *(f32 *)(e + 8), (5.0f + *(f32 *)(e + 0xc)) * *(f32 *)(e + 0x2c), (5.0f + *(f32 *)(e + 0x10)) * *(f32 *)(e + 0x2c));
        } else {
            gxsubInit();
            gxsubDrawLineSquare(10, col, *(f32 *)(e + 4), *(f32 *)(e + 8), *(f32 *)(e + 0xc) * *(f32 *)(e + 0x2c), *(f32 *)(e + 0x10) * *(f32 *)(e + 0x2c));
        }

        if (*(s32 *)(e + 0x34) != 0 && *(void (**)(u8 *))(e + 0x6c) != NULL) {
            (*(void (**)(u8 *))(e + 0x6c))(e);
        }
        if (*(u16 *)e & 0x20U) {
            func_80193888((u16)scX, (u16)scY, (u16)scW, (u16)scH);
        }
    }
}

extern "C" {
extern void func_8019c33c(s32 idx, void *target, void *eye, void *pos);
extern f32 PSVECDistance(const void *a, const void *b);
extern void C_MTXOrtho(f32 m[4][4], f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
extern void PSMTXMultVec(const f32 m[3][4], const void *src, void *dst);
extern void PSMTX44MultVec(const f32 m[4][4], const void *src, void *dst);
}

extern "C" void func_80192d78(u8 *entry) {
    f32 mtx[3][4];
    f32 scaleMtx[3][4];
    f32 lookMtx[3][4];
    f32 orthoMtx[4][4];
    u8 texObj[0x20];
    f32 w, h;
    PwGXColor col = {0xff, 0xff, 0xff, 0xff};
    col.a = (u8)*(s32 *)(entry + 0x34);

    w = (f32)pwCardGetTexWidth(0x17);
    h = (f32)pwCardGetTexHeight(0x17);

    GXSetCullMode(0);
    {
        PwGXColor fog = {0xff, 0xff, 0xff, 0xff};
        GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, fog);
    }
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetChanMatColor(4, col);
    GXSetNumTexGens(3);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetTexCoordGen2(1, 1, 4, 0x3c, 0, 0x7d);
    GXSetTexCoordGen2(2, 1, 4, 0x3c, 0, 0x7d);

    TPLGetGXTexObjFromPalette(**(void ***)(*(u8 **)(lbl_805ae0f0 + 0x180) + 0xa4), texObj, 0);
    GXLoadTexObj(texObj, 0);
    if (*(void **)(lbl_805ae930 + 8) != NULL) {
        TPLGetGXTexObjFromPalette(**(void ***)(*(u8 **)(lbl_805ae930 + 8) + 0xa4), texObj, 0x16);
    }
    GXLoadTexObj(texObj, 1);
    if (*(void **)(lbl_805ae930 + 8) != NULL) {
        TPLGetGXTexObjFromPalette(**(void ***)(*(u8 **)(lbl_805ae930 + 8) + 0xa4), texObj, 0x17);
    }
    GXLoadTexObj(texObj, 2);

    GXSetNumTevStages(3);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 8);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);
    GXSetTevSwapMode(0, 0, 0);

    GXSetTevOrder(1, 1, 1, 0xff);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevColorIn(1, 0xf, 8, 0, 0xf);
    GXSetTevAlphaIn(1, 7, 7, 7, 0);
    GXSetTevSwapMode(1, 0, 0);

    GXSetTevOrder(2, 2, 2, 4);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    GXSetTevColorIn(2, 0xf, 0xf, 0xf, 0);
    GXSetTevAlphaIn(2, 7, 4, 5, 7);
    GXSetTevSwapMode(2, 0, 0);

    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 7, 0);
    GXSetCullMode(0);

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xd, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);

    PSMTXTrans(mtx, *(f32 *)(entry + 4) + *(f32 *)(entry + 0xc) / 2.0f, *(f32 *)(entry + 8) - *(f32 *)(entry + 0x10) / 2.0f, 0.0f);
    PSMTXConcat((const f32 (*)[4])((u8 *)camGetCurPtr() + 0x54), mtx, mtx);
    PSMTXScale(scaleMtx, w, h, 1.0f);
    PSMTXConcat(mtx, scaleMtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);

    GXBegin(0x80, 0, 4);
    *(volatile f32 *)0xCC008000 = -0.5f;
    *(volatile f32 *)0xCC008000 = -0.5f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 1.0f;

    *(volatile f32 *)0xCC008000 = 0.5f;
    *(volatile f32 *)0xCC008000 = -0.5f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 1.0f;
    *(volatile f32 *)0xCC008000 = 1.0f;

    *(volatile f32 *)0xCC008000 = 0.5f;
    *(volatile f32 *)0xCC008000 = 0.5f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 1.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;

    *(volatile f32 *)0xCC008000 = -0.5f;
    *(volatile f32 *)0xCC008000 = 0.5f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;
    *(volatile f32 *)0xCC008000 = 0.0f;

    {
        PwVec3 target, eye, pos;
        PwVec3 up = {0.0f, 1.0f, 0.0f};
        f32 dist, top, right, fov, aspect;
        func_8019c33c(*(s32 *)(lbl_805ae0f0 + 0x164), &target, &eye, &pos);
        C_MTXLookAt(lookMtx, &eye, &up, &target);
        fov = 25.0f;
        dist = PSVECDistance(&eye, &target);
        aspect = 1.2666666507720947f;
        top = dist * (f32)tan((f64)(0.01745329238474369f * (fov / 2.0f)));
        right = top * aspect;
        C_MTXOrtho(orthoMtx, top, -top, -right, right, 1.0f, 100.0f);
        PSMTXMultVec(lookMtx, &pos, &pos);
        PSMTX44MultVec(orthoMtx, &pos, &pos);
        pos.x = pos.x * 152.0f;
        pos.y = pos.y * 120.0f;
        pos.y = pos.y + 30.0f;
        pos.z = 0.0f;
        PSMTXTrans(mtx, pos.x, pos.y, pos.z);
        iconDispGxCol(mtx, 0x40, 0x147, *(PwColor *)&col);
    }
}

extern "C" {
extern void pluswinChapterCtrlMain(u8 *entry);
extern const char *lbl_80429ce8[];
}

static inline void pwDisappearSimple(s32 id) {
    if (id != -1) {
        u8 *e = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
        if (*(u16 *)e & 1U) {
            *(s32 *)(e + 0x3c) = 0x14;
            *(s32 *)(e + 0x38) = 0;
        }
    }
}

static inline void pwAppearInl2(s32 id) {
    if (id != -1) {
        u8 *e = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
        if (*(u16 *)e & 1U) {
            *(s32 *)(e + 0x3c) = 10;
            *(s32 *)(e + 0x38) = 0;
        }
    }
}

static inline void pwMoveToInl2(s32 id, f32 x, f32 y) {
    if (id != -1) {
        u8 *e = *(u8 **)(lbl_805ae930 + 4) + id * 0x78;
        if (*(u16 *)e & 1U) {
            *(f32 *)(e + 0x14) = *(f32 *)(e + 4);
            *(f32 *)(e + 0x18) = *(f32 *)(e + 8);
            *(f32 *)(e + 0x1c) = x;
            *(f32 *)(e + 0x20) = y;
            *(s32 *)(e + 0x3c) = 0x1e;
            *(s32 *)(e + 0x38) = 0;
        }
    }
}

extern "C" void pluswinChapterWinOpen(void) {
    u8 *bg = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
    const s32 *req = lbl_80429be8;
    s32 i;
    s32 j;
    char msg[0x40];

    for (i = 0; i < 9; i++, req += 4) {
        f32 x = -224.0f + (f32)(i / 4) * 336.0f;
        f32 y = (140.0f - (f32)(i % 4) * 60.0f) - 10.0f;
        if (i < 8) {
            if (evtGetValue(NULL, -170000000) < *req) {
                *(s8 *)(lbl_805ae0f0 + 0xa0 + i) = -1;
            } else {
                *(s8 *)(lbl_805ae0f0 + 0xa0 + i) = (s8)pausewinEntry(x, y, 0.0f, 0.0f, 0, i + 8, 100, 0, 0, (void *)pluswinChapterButtonDisp, 0, 0);
                *(s32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0 + i) * 0x78 + 0x5c) = i;
            }
        } else {
            f32 w2;
            x = (f32)pwCardGetTexWidth(0x33);
            w2 = (f32)pwCardGetTexWidth(0x33);
            *(s8 *)(lbl_805ae0f0 + 0xa0 + i) = (s8)pausewinEntry(-x / 2.0f, (w2 / 2.0f + 30.0f) - 10.0f, 0.0f, 0.0f, 0, 0x33, 100, 0, 0, 0, 0, 0);
        }
        pwAppearInl2(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
    }

    *(s8 *)(lbl_805ae0f0 + 0xa0 + i) = (s8)pausewinEntry(0.0f, 0.0f, 0.0f, 0.0f, 2, 0, 0, 0, (void *)pluswinChapterCtrlMain, (void *)pluswinChapterCtrlDisp, 0, 0);
    pwAppearInl2(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));

    *(s8 *)(lbl_805ae0f0 + 0xa0 + (i + 1)) = (s8)pausewinEntry(-140.0f, -100.0f, 280.0f, 32.0f, 3, 0, 150, 0, 0, (void *)pluswinChapterTitleDisp, 0, 0);
    pwAppearInl2(*(s8 *)(lbl_805ae0f0 + 0xa0 + (i + 1)));

    for (j = 0; j < 8; j++) {
        if (j != 4) {
            pwDisappearSimple(*(s32 *)(lbl_805ae0f0 + 4 + j * 4));
        }
    }
    pwDisappearSimple(*(s32 *)(lbl_805ae0f0 + 0x2c));

    pwMoveToInl2(*(s32 *)(lbl_805ae0f0 + 0x14), *(f32 *)(bg + 4) + 10.0f, *(f32 *)(bg + 8) - 10.0f);
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x14) * 0x78) &= ~0x100U;

    if (evtGetValue(NULL, -170000000) >= lbl_80429be8[0]) {
        const char *mapName = (const char *)(gp + 0x44);
        s32 k;
        for (k = 0; k < 8; k++) {
            if (strncmp(lbl_80429ce8[k], mapName, 2) == 0) {
                break;
            }
        }
        if (k < 8) {
            *(s32 *)(lbl_805ae0f0 + 0x164) = k;
        } else {
            *(s32 *)(lbl_805ae0f0 + 0x164) = 8;
        }
    } else {
        *(s32 *)(lbl_805ae0f0 + 0x164) = 8;
    }

    *(s32 *)(lbl_805ae0f0 + 0x168) = 0;
    *(s32 *)(lbl_805ae0f0 + 0x160) = 0;
    *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0 + *(s32 *)(lbl_805ae0f0 + 0x164)) * 0x78) |= 0x10U;

    if (*(s32 *)(lbl_805ae0f0 + 0x164) < 8) {
        u8 *bg2 = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
        f32 texW = (f32)pwCardGetTexWidth(8);
        *(f32 *)(lbl_805ae0f0 + 0x90) = (((*(f32 *)(bg2 + 4) + *(f32 *)(bg2 + 0xc) / 5.0f) + (3.0f * *(f32 *)(bg2 + 0xc)) / 5.0f * (f32)(*(s32 *)(lbl_805ae0f0 + 0x164) / 4)) - texW / 2.0f) - 20.0f;
        *(f32 *)(lbl_805ae0f0 + 0x94) = ((*(f32 *)(bg2 + 8) - 60.0f * (f32)(*(s32 *)(lbl_805ae0f0 + 0x164) % 4)) - 80.0f) - 10.0f;
    } else {
        u8 *bg2 = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
        *(f32 *)(lbl_805ae0f0 + 0x90) = 180.0f + *(f32 *)(bg2 + 4);
        *(f32 *)(lbl_805ae0f0 + 0x94) = (*(f32 *)(bg2 + 8) - 100.0f) - 10.0f;
    }

    if (*(s32 *)(lbl_805ae0f0 + 0x164) < 8) {
        sprintf(msg, lbl_80336f8c + 0x1a4, *(s32 *)(lbl_805ae0f0 + 0x164) + 1,
            pluswinCheckChapterUnlocked(*(s32 *)(lbl_805ae0f0 + 0x164), 3) == 0 ? (lbl_80336f8c + 0x66) : (lbl_80336f8c + 0x1a1));
        pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, msg);
    } else {
        const char *m;
        if (evtGetValue(NULL, -170000000) < 9) {
            m = lbl_80336f8c + 0x1b4;
        } else {
            m = (evtGetValue(NULL, -170000000) < 0xb1) ? (lbl_80336f8c + 0x1c3) : (lbl_80336f8c + 0x1cf);
        }
        pausewinSetMessage(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78, 0, m);
    }
    *(u8 *)(lbl_805ae0f0 + 0x1ac) = 0;
}

extern "C" {
extern void GXInitTexObj(void *obj, void *image_ptr, u16 width, u16 height, s32 format, s32 wrap_s, s32 wrap_t, u8 mipmap);
extern void GXInitTexObjLOD(void *obj, s32 min_filt, s32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, s32 max_aniso);
extern void GXLoadTexMtxImm(const f32 mtx[][4], u32 id, s32 type);
extern void GXSetTevColor(s32 id, PwColor color);
extern void GXSetTevKAlphaSel(s32 stage, s32 sel);
}

extern "C" void func_8018f200(u8 *entry) {
    u32 scX, scY, scW, scH;
    u8 texObj[0x20];
    f32 mtx[3][4];
    f32 smtx[3][4];
    f32 t1[3][4];
    f32 s1[3][4];
    f32 t2[3][4];
    char buf[0x80];
    s32 i;

    GXGetScissor(&scX, &scY, &scW, &scH);
    func_80193888(
        (u16)((u32)(18.0f + (304.0f + *(f32 *)(entry + 4))) - 5),
        (u16)((u32)(47.0f + (240.0f - *(f32 *)(entry + 8))) - 5),
        (u16)(u32)(*(f32 *)(entry + 0xc) - 36.0f),
        (u16)(u32)(*(f32 *)(entry + 0x10) - 134.0f)
    );

    GXSetCullMode(0);
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, (PwGXColor){ 255, 255, 255, 255 });

    GXInitTexObj(texObj, **(void ***)(lbl_805ae0f0 + 0x178), 160, 160, 5, 0, 0, 0);
    GXInitTexObjLOD(texObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(texObj, 0);
    GXSetNumTexGens(8);

    for (i = 0; i < 8; i++) {
        f32 scale = 1.0f - 0.04f * (f32)(7 - i);
        PSMTXTrans(t1, 0.5f, 0.5f, 0.0f);
        PSMTXScale(s1, scale, scale, scale);
        PSMTXTrans(t2, -0.5f, -0.5f, 0.0f);
        PSMTXConcat(t1, s1, t1);
        PSMTXConcat(t1, t2, t1);
        GXLoadTexMtxImm(t1, (u32)(0x1e + i * 3), 1);
        GXSetTexCoordGen2(i, 1, 4, (u32)(0x1e + i * 3), 0, 0x7d);
    }

    GXSetTevColor(1, (PwColor){ 255, 255, 0, 255 });
    GXSetTevColor(2, (PwColor){ 0, 0, 0, (u8)*(u32 *)(entry + 0x34) });

    GXSetNumTevStages(10);
    for (i = 0; i < 8; i++) {
        GXSetTevOrder(i, i, 0, 0xff);
        GXSetTevColorOp(i, 0, 0, 0, 1, 0);
        GXSetTevAlphaOp(i, 0, 0, 0, 1, 0);
        GXSetTevColorIn(i, 0xf, 0xf, 0xf, 2);
        {
            s32 d = 0;
            if (i == 0) {
                d = 7;
            }
            GXSetTevAlphaIn(i, 7, 4, 6, d);
        }
        GXSetTevKAlphaSel(i, 7);
    }

    GXSetTevOrder(8, 7, 0, 0xff);
    GXSetTevColorOp(8, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(8, 0, 0, 0, 1, 0);
    GXSetTevColorIn(8, 0, 8, 9, 0xf);
    GXSetTevAlphaIn(8, 0, 7, 4, 4);

    GXSetTevOrder(9, 0xff, 0xff, 0xff);
    GXSetTevColorOp(9, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(9, 0, 0, 0, 1, 0);
    GXSetTevColorIn(9, 0xf, 0xf, 0xf, 0);
    GXSetTevAlphaIn(9, 7, 0, 2, 7);

    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 3, 1);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xd, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);

    PSMTXTrans(
        mtx,
        (*(f32 *)(entry + 4) + *(f32 *)(entry + 0xc) / 2.0f) - 5.0f,
        5.0f + (20.0f + (*(f32 *)(entry + 8) - *(f32 *)(entry + 0x10) / 2.0f)),
        0.0f
    );
    PSMTXConcat((f32 (*)[4])((u8 *)camGetCurPtr() + 0x54), mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    GXBegin(0x80, 0, 4);
    {
        volatile f32 *wg = (volatile f32 *)0xCC008000;
        f32 sz = 160.0f;
        *wg = -sz / 2.0f; *wg = -sz / 2.0f; *wg = 0.0f; *wg = 0.0f; *wg = 1.0f;
        *wg =  sz / 2.0f; *wg = -sz / 2.0f; *wg = 0.0f; *wg = 1.0f; *wg = 1.0f;
        *wg =  sz / 2.0f; *wg =  sz / 2.0f; *wg = 0.0f; *wg = 1.0f; *wg = 0.0f;
        *wg = -sz / 2.0f; *wg =  sz / 2.0f; *wg = 0.0f; *wg = 0.0f; *wg = 0.0f;
    }

    func_80193888((u16)scX, (u16)scY, (u16)scW, (u16)scH);

    sprintf(buf, lbl_80336f8c + 0x261, *(s32 *)(lbl_805ae0f0 + 0x164) + 1);
    {
        f32 w1 = (f32)FontGetMessageWidth(buf);
        PSMTXTrans(
            mtx,
            ((*(f32 *)(entry + 4) + *(f32 *)(entry + 0xc) / 2.0f) - w1 / 2.0f) - 5.0f,
            5.0f + (*(f32 *)(entry + 8) - 6.0f),
            0.0f
        );
    }
    FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));
    FontDrawMessageMtx(mtx, buf);

    {
        const char *name = msgSearch(*(const char **)((u8 *)itemDataTable + (*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)] * 0x2c + 0x10));
        f32 w2 = (f32)FontGetMessageWidth(name);
        f32 maxW = *(f32 *)(entry + 0xc) - 40.0f;
        if (w2 > maxW) {
            PSMTXScale(smtx, maxW / w2, 1.0f, 1.0f);
            w2 = maxW;
        } else {
            PSMTXScale(smtx, 1.0f, 1.0f, 1.0f);
        }
        PSMTXTrans(
            mtx,
            ((*(f32 *)(entry + 4) + *(f32 *)(entry + 0xc) / 2.0f) - w2 / 2.0f) - 5.0f,
            5.0f + (*(f32 *)(entry + 8) - 228.0f),
            0.0f
        );
        PSMTXConcat(mtx, smtx, mtx);
        FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));
        FontDrawMessageMtx(mtx, name);
    }

    {
        PwColor c3 = { 255, 255, 255, 0 };
        s32 iconId = *(u16 *)((u8 *)itemDataTable + (*(s32 **)(lbl_805ae0f0 + 0x18c))[*(s32 *)(lbl_805ae0f0 + 0x164)] * 0x2c + 4);
        c3.a = (u8)*(u32 *)(entry + 0x34);
        PSMTXTrans(
            mtx,
            (*(f32 *)(entry + 4) + *(f32 *)(entry + 0xc) / 2.0f) - 5.0f,
            5.0f + (*(f32 *)(entry + 8) - 220.0f),
            0.0f
        );
        gxsubInit_Tpl(**(void ***)(*(u8 **)(lbl_805ae930 + 8) + 0xa4));
        gxsubDrawTextureMtx(iconId - 0x6a, mtx, c3);
    }
}

extern "C" {
extern s32 pouchGetLevel(void);
extern s32 pouchGetHp(void);
extern s32 pouchGetMaxHp(void);
extern s32 pouchGetAttack(void);
extern s32 pouchGetXp(void);
extern s32 pouchGetNextLevelXp(void);
extern s32 pouchGetCoin(void);
extern void FontDrawStart(void);
extern const char *lbl_80429990[];
extern const u16 lbl_80336b88[3];
}

extern "C" void pluswinStatsDisp(u8 *entry);
extern "C" void pluswinStatsDisp(u8 *entry) {
    PwGXColor colText = { 0, 0, 0, 255 };
    PwColor colWhite = { 255, 255, 255, 255 };
    u8 *mp = (u8 *)marioGetPtr();
    f32 mtxBg[3][4];
    f32 mtx[3][4];
    f32 smtx[3][4];
    char buf[0x100];
    char tmp1[0x20];
    char tmp2[0x20];
    s32 i;

    colText.a = (u8)*(u32 *)(entry + 0x34);
    colWhite.a = (u8)*(u32 *)(entry + 0x34);
    gxsubInit_Tpl(**(void ***)(*(u8 **)(lbl_805ae930 + 8) + 0xa4));

    if (*(u32 *)(mp + 0x10) & 0x1f) {
        PSMTXTrans(mtxBg, (*(f32 *)(entry + 4) + *(f32 *)(entry + 0xc)) - 30.0f, *(f32 *)(entry + 8) - 25.0f, 0.0f);
        gxsubDrawTextureMtx(0x1a, mtxBg, colWhite);
    }

    FontDrawStart();
    FontDrawColor(colText);

    for (i = 0; i < 7; i++) {
        const char *label = msgSearch(lbl_80429990[i]);
        f32 w = (f32)FontGetMessageWidth(label);
        f32 maxW = 140.0f;
        if (w > maxW) {
            PSMTXTrans(mtx, (*(f32 *)(entry + 4) + 105.0f) - maxW / 2.0f, 12.0f + ((*(f32 *)(entry + 8) - 33.0f * (f32)i) - 25.0f), 0.0f);
            PSMTXScale(smtx, maxW / w, 1.0f, 1.0f);
            PSMTXConcat(mtx, smtx, mtx);
        } else {
            PSMTXTrans(mtx, (*(f32 *)(entry + 4) + 105.0f) - w / 2.0f, 12.0f + ((*(f32 *)(entry + 8) - 33.0f * (f32)i) - 25.0f), 0.0f);
        }
        FontDrawMessageMtx(mtx, label);

        switch (i) {
            case 0:
                sprintf(buf, lbl_80336f8c + 0xee, pausewinNumberToString(pouchGetLevel(), -1));
                break;
            case 1:
                strcpy(tmp1, pausewinNumberToString(pouchGetHp(), -1));
                strcpy(tmp2, pausewinNumberToString(pouchGetMaxHp(), -1));
                sprintf(buf, lbl_80336f8c + 0xf1, tmp1, (*(s32 *)(gp + 8) == 0) ? (lbl_80336f8c + 0xf8) : (lbl_80336f8c + 0xfb), tmp2);
                break;
            case 2:
                sprintf(buf, lbl_80336f8c + 0xee, pausewinNumberToString(pouchGetAttack(), -1));
                break;
            case 3:
                sprintf(buf, lbl_80336f8c + 0xee, pausewinNumberToString(pouchGetXp(), -1));
                break;
            case 4:
                if (pouchGetLevel() == 99) {
                    sprintf(buf, lbl_80336f8c + 0xfd);
                } else {
                    sprintf(buf, lbl_80336f8c + 0xee, pausewinNumberToString(pouchGetNextLevelXp(), -1));
                }
                break;
            case 5: {
                const char *unit;
                if (*(s32 *)(gp + 8) == 0) {
                    unit = msgSearch(lbl_80336f8c + 0x106);
                } else {
                    unit = lbl_80336f8c + 0x66;
                }
                sprintf(buf, lbl_80336f8c + 0x10f, pausewinNumberToString(pouchGetCoin(), -1), unit);
                break;
            }
            case 6: {
                s64 secs = *(s64 *)(gp + 0x100) / (s64)(*(u32 *)0x800000f8 >> 2);
                s32 hours, mins;
                if (secs > 3599999LL) {
                    hours = 999;
                    mins = 59;
                } else {
                    hours = (s32)(secs / 3600);
                    mins = (s32)((secs % 3600) / 60);
                }
                strcpy(tmp1, pausewinNumberToString(hours, -1));
                strcpy(tmp2, pausewinNumberToString(mins, 2));
                sprintf(buf, lbl_80336f8c + 0xf1, tmp1, (*(s32 *)(gp + 8) == 0) ? (lbl_80336f8c + 0x114) : (lbl_80336f8c + 0x117), tmp2);
                break;
            }
        }

        if (i == 2) {
            u16 powerItems[3] = { 0xdb, 0xd9, 0xd8 };
            f32 w2 = (f32)FontGetMessageWidth(buf);
            f32 xOff = pouchCheckHaveItem(0xda) ? 254.0f : 265.0f;
            if (w2 > 24.0f) {
                PSMTXScale(smtx, 24.0f / w2, 1.0f, 1.0f);
                w2 = 24.0f;
            } else {
                PSMTXScale(smtx, 1.0f, 1.0f, 1.0f);
            }
            PSMTXTrans(mtx, (*(f32 *)(entry + 4) + xOff) - w2 * 0.5f, 12.0f + ((*(f32 *)(entry + 8) - 33.0f * (f32)i) - 25.0f), 0.0f);
            PSMTXConcat(mtx, smtx, mtx);
            FontDrawMessageMtx(mtx, buf);

            if (pouchCheckHaveItem(0xda)) {
                f32 stepX = 10.0f;
                s32 cnt = 0;
                s32 j;
                if (!pouchCheckHaveItem(0xdb)) {
                    stepX = 20.0f;
                }
                for (j = 0; j < 3; j++) {
                    if (pouchCheckHaveItem(powerItems[j])) {
                        PSMTXTrans(mtx, (205.0f + *(f32 *)(entry + 4)) + stepX * (f32)cnt, (12.0f + ((*(f32 *)(entry + 8) - 33.0f * (f32)i) - 25.0f)) - 33.0f, 0.0f);
                        iconDispGxCol(mtx, 0x10, *(u16 *)((u8 *)itemDataTable + powerItems[j] * 0x2c + 4), colWhite);
                        cnt++;
                    }
                }
            }

            if (pouchCheckHaveItem(0xda)) {
                sprintf(buf, lbl_80336f8c + 0xee, pausewinNumberToString(pouchGetAttack() * 2, -1));
                w2 = (f32)FontGetMessageWidth(buf);
                if (w2 > 24.0f) {
                    PSMTXScale(smtx, 24.0f / w2, 1.0f, 1.0f);
                    w2 = 24.0f;
                } else {
                    PSMTXScale(smtx, 1.0f, 1.0f, 1.0f);
                }
                PSMTXTrans(mtx, (*(f32 *)(entry + 4) + 302.0f) + (24.0f - w2) * 0.5f, 12.0f + ((*(f32 *)(entry + 8) - 33.0f * (f32)i) - 25.0f), 0.0f);
                PSMTXConcat(mtx, smtx, mtx);
                FontDrawStart();
                FontDrawColor(colText);
                FontDrawMessageMtx(mtx, buf);

                PSMTXTrans(mtx, 286.0f + *(f32 *)(entry + 4), (12.0f + ((*(f32 *)(entry + 8) - 33.0f * (f32)i) - 25.0f)) - 33.0f, 0.0f);
                iconDispGxCol(mtx, 0x10, 0x16c, colWhite);
                FontDrawStart();
                FontDrawColor(colText);
            }
        } else {
            f32 w2 = (f32)FontGetMessageWidth(buf);
            f32 maxW2 = 110.0f;
            if (w2 > maxW2) {
                PSMTXTrans(mtx, (*(f32 *)(entry + 4) + 265.0f) - maxW2 / 2.0f, 12.0f + ((*(f32 *)(entry + 8) - 33.0f * (f32)i) - 25.0f), 0.0f);
                PSMTXScale(smtx, maxW2 / w2, 1.0f, 1.0f);
            } else {
                PSMTXTrans(mtx, (*(f32 *)(entry + 4) + 265.0f) - w2 / 2.0f, 12.0f + ((*(f32 *)(entry + 8) - 33.0f * (f32)i) - 25.0f), 0.0f);
                PSMTXScale(smtx, 1.0f, 1.0f, 1.0f);
            }
            PSMTXConcat(mtx, smtx, mtx);
            FontDrawMessageMtx(mtx, buf);
        }
    }
}

void pluswinCardBgDisp(u8 *entry) {
    u32 sx, sy, sw, sh;
    PwColor col;
    u16 iconId;
    u8 *pouch;
    s32 i;
    f32 mtx[3][4];
    f32 scaleMtx[3][4];
    char buf[64];
    f32 arrowMtx[3][4];
    f32 rotMtx[3][4];
    s32 start, end;
    s32 curPage;
    f32 rowStep;

    {
        extern const u8 lbl_805b3990;
        extern const u8 lbl_805b3991;
        extern const u8 lbl_805b3992;
        col.a = (u8)*(u32 *)(entry + 0x34);
        col.r = lbl_805b3990;
        col.g = lbl_805b3991;
        col.b = lbl_805b3992;
    }
    rowStep = 26.0f;
    pouch = (u8 *)pouchGetPtr();

    GXGetScissor(&sx, &sy, &sw, &sh);
    func_80193888(
        (u16)(u32)(304.0f + *(f32 *)(entry + 4)),
        (u16)(u32)(240.0f - *(f32 *)(entry + 8)),
        (u16)(u32)*(f32 *)(entry + 0xc),
        (u16)(u32)*(f32 *)(entry + 0x10)
    );

    gxsubInit_Tpl(*(void **)(*(u8 **)(*(u8 **)(lbl_805ae930 + 8) + 0xa4)));

    for (i = 0; i < 2; i++) {
        f32 colX = (*(f32 *)(entry + 0xc) / 2.0f) * (f32)i + *(f32 *)(entry + 4);
        f32 rowY = *(f32 *)(entry + 8) - 20.0f;

        PSMTXTrans(mtx, 30.0f + colX, rowY, 0.0f);
        gxsubDrawTextureMtx(0x24, mtx, col);

        PSMTXTrans(mtx, 70.0f + colX, rowY, 0.0f);
        gxsubDrawTextureMtx(0x26, mtx, col);

        PSMTXTrans(mtx, 190.0f + colX, rowY, 0.0f);
        gxsubDrawTextureMtx(0x25, mtx, col);

        PSMTXTrans(mtx, 225.0f + colX, rowY, 0.0f);
        gxsubDrawTextureMtx(0x27, mtx, col);
    }

    FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));

    for (i = 0; i < 2; i++) {
        f32 colX = (*(f32 *)(entry + 0xc) / 2.0f) * (f32)i + *(f32 *)(entry + 4);
        f32 rowY = *(f32 *)(entry + 8) - 14.0f;
        const char *msg;
        f32 w;
        f32 maxW = 30.0f;

        msg = msgSearch(lbl_80336f8c + 0x23a);
        if (*(u32 *)(gp + 8) == 4) {
            msg = lbl_80336f8c + 0x243;
        }
        w = 0.5f * (f32)FontGetMessageWidth(msg);
        if (w > maxW) {
            PSMTXTrans(mtx, (30.0f + colX) - maxW / 2.0f, rowY, 0.0f);
            PSMTXScale(scaleMtx, (0.5f * maxW) / w, 0.5f, 1.0f);
        } else {
            PSMTXTrans(mtx, (30.0f + colX) - w / 2.0f, rowY, 0.0f);
            PSMTXScale(scaleMtx, 0.5f, 0.5f, 1.0f);
        }
        PSMTXConcat(mtx, scaleMtx, mtx);
        FontDrawMessageMtx(mtx, msg);

        msg = msgSearch(lbl_80336f8c + 0x246);
        w = 0.5f * (f32)FontGetMessageWidth(msg);
        if (w > maxW) {
            PSMTXTrans(mtx, (70.0f + colX) - maxW / 2.0f, rowY, 0.0f);
            PSMTXScale(scaleMtx, (0.5f * maxW) / w, 0.5f, 1.0f);
        } else {
            PSMTXTrans(mtx, (70.0f + colX) - w / 2.0f, rowY, 0.0f);
            PSMTXScale(scaleMtx, 0.5f, 0.5f, 1.0f);
        }
        PSMTXConcat(mtx, scaleMtx, mtx);
        FontDrawMessageMtx(mtx, msg);

        msg = msgSearch(lbl_80336f8c + 0x24f);
        w = 0.5f * (f32)FontGetMessageWidth(msg);
        if (w > maxW) {
            PSMTXTrans(mtx, (190.0f + colX) - maxW / 2.0f, rowY, 0.0f);
            PSMTXScale(scaleMtx, (0.5f * maxW) / w, 0.5f, 1.0f);
        } else {
            PSMTXTrans(mtx, (190.0f + colX) - w / 2.0f, rowY, 0.0f);
            PSMTXScale(scaleMtx, 0.5f, 0.5f, 1.0f);
        }
        PSMTXConcat(mtx, scaleMtx, mtx);
        FontDrawMessageMtx(mtx, msg);

        msg = msgSearch(lbl_80336f8c + 0x258);
        w = 0.5f * (f32)FontGetMessageWidth(msg);
        if (w > maxW) {
            PSMTXTrans(mtx, (225.0f + colX) - maxW / 2.0f, rowY, 0.0f);
            PSMTXScale(scaleMtx, (0.5f * maxW) / w, 0.5f, 1.0f);
        } else {
            PSMTXTrans(mtx, (225.0f + colX) - w / 2.0f, rowY, 0.0f);
            PSMTXScale(scaleMtx, 0.5f, 0.5f, 1.0f);
        }
        PSMTXConcat(mtx, scaleMtx, mtx);
        FontDrawMessageMtx(mtx, msg);
    }

    func_80193888(
        (u16)(u32)(304.0f + *(f32 *)(entry + 4)),
        (u16)(u32)(30.0f + (240.0f - *(f32 *)(entry + 8))),
        (u16)(u32)*(f32 *)(entry + 0xc),
        (u16)((u32)*(f32 *)(entry + 0x10) - 0x2c)
    );

    start = *(s32 *)(lbl_805ae0f0 + 0x164) - 0x40;
    end = *(s32 *)(lbl_805ae0f0 + 0x164) + 0x40;
    if (start < 0) {
        start = 0;
    }
    if (end > 0x100) {
        end = 0x100;
    }

    for (i = start; i < end; i++) {
        s32 inPage = i % 16;
        s32 colIdx = inPage / 8;
        s32 rowIdx = inPage % 8;
        s32 page = i / 16;
        f32 cardX = ((f32)colIdx * *(f32 *)(entry + 0xc)) / 2.0f + *(f32 *)(entry + 4);
        f32 cardY = *(f32 *)(lbl_805ae0f0 + 0x16c) + ((*(f32 *)(entry + 8) - (f32)rowIdx * rowStep) - (8.0f * rowStep) * (f32)page);
        u8 *item = (u8 *)itemDataTable + (*(s32 **)(lbl_805ae0f0 + 0x18c))[i] * 0x2c;
        const char *name;

        if (cardY > 32.0f + *(f32 *)(entry + 8)) {
            continue;
        }
        if (cardY < (*(f32 *)(entry + 8) - *(f32 *)(entry + 0x10)) - 32.0f) {
            continue;
        }

        iconId = *(u16 *)(item + 4);
        name = msgSearch(*(const char **)(item + 0x10));
        if (!pouchCheckCardKnown((*(s32 **)(lbl_805ae0f0 + 0x18c))[i])) {
            name = msgSearch(lbl_80336f8c + 0x221);
        }

        sprintf(buf, lbl_80336f8c + 0x261, i + 1);
        PSMTXTrans(mtx, (30.0f + cardX) - (0.8f * (f32)FontGetMessageWidth(buf)) / 2.0f, cardY - 32.0f, 0.0f);
        PSMTXScale(scaleMtx, 0.8f, 1.0f, 1.0f);
        PSMTXConcat(mtx, scaleMtx, mtx);
        FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));
        FontDrawMessageMtx(mtx, buf);

        PSMTXTrans(mtx, (70.0f + cardX) - 15.0f, cardY - 32.0f, 0.0f);
        {
            f32 w = (f32)FontGetMessageWidth(name);
            f32 maxW = *(f32 *)(entry + 0xc) / 2.0f - 138.0f;
            if (w > maxW) {
                PSMTXScale(scaleMtx, maxW / w, 1.0f, 1.0f);
            } else {
                PSMTXScale(scaleMtx, 1.0f, 1.0f, 1.0f);
            }
        }
        PSMTXConcat(mtx, scaleMtx, mtx);
        FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));
        FontDrawMessageMtx(mtx, name);

        if (pouchCheckCardKnown((*(s32 **)(lbl_805ae0f0 + 0x18c))[i])) {
            PSMTXTrans(mtx, 190.0f + cardX, (cardY - 32.0f) - 12.0f, 0.0f);
            gxsubInit_Tpl(*(void **)(*(u8 **)(*(u8 **)(lbl_805ae930 + 8) + 0xa4)));
            gxsubDrawTextureMtx(iconId - 0x6a, mtx, col);
        }

        if (pouchCheckCardKnown((*(s32 **)(lbl_805ae0f0 + 0x18c))[i])) {
            sprintf(
                buf,
                lbl_80336f8c + 0x266,
                (*(s32 *)(gp + 8) == 0) ? (lbl_80336f8c + 0x26d) : (lbl_80336f8c + 0x270),
                pouch[(*(s32 **)(lbl_805ae0f0 + 0x18c))[i] - 0xe]
            );
            PSMTXTrans(mtx, (225.0f + cardX) - (0.8f * (f32)FontGetMessageWidth(buf)) / 2.0f, cardY - 36.0f, 0.0f);
            PSMTXScale(scaleMtx, 0.8f, 0.8f, 1.0f);
            PSMTXConcat(mtx, scaleMtx, mtx);
            FontDrawStart_alpha((u8)*(u32 *)(entry + 0x34));
            FontDrawMessageMtx(mtx, buf);
        }
    }

    func_80193888((u16)sx, (u16)sy, (u16)sw, (u16)sh);

    curPage = *(s32 *)(lbl_805ae0f0 + 0x164) / 16;
    if (curPage > 0 && (*(u32 *)(gp + 0x14) & 0x1fU) < 20) {
        PSMTXTrans(arrowMtx, 10.0f + (*(f32 *)(entry + 4) + *(f32 *)(entry + 0xc)), *(f32 *)(entry + 8), 0.0f);
        iconDispGxCol(arrowMtx, 0x4010, 0x14c, col);
    }
    if (curPage < 15 && (*(u32 *)(gp + 0x14) & 0x1fU) < 20) {
        PSMTXTrans(arrowMtx, 10.0f + (*(f32 *)(entry + 4) + *(f32 *)(entry + 0xc)), *(f32 *)(entry + 8) - *(f32 *)(entry + 0x10), 0.0f);
        PSMTXRotRad(rotMtx, 'z', 3.1415927f);
        PSMTXConcat(arrowMtx, rotMtx, arrowMtx);
        iconDispGxCol(arrowMtx, 0x4010, 0x14c, col);
    }

    if (*(u16 *)lbl_805ae0f0 != 0) {
        typedef struct { f32 x, y, z; } PwVec3;
        extern const PwVec3 lbl_80336f5c;
        PwVec3 pos = lbl_80336f5c;
        pos.x = *(f32 *)(lbl_805ae0f0 + 0x98);
        pos.y = *(f32 *)(lbl_805ae0f0 + 0x9c);
        iconDispGx(&pos, 0x14, 0xb3, 1.0f);
    }
}

typedef struct {
    u8 up;
    u8 down;
    u8 left;
    u8 right;
    s32 (*checkFn)(void);
} PwChapterNav;

typedef struct {
    u8 pad0[0x590];
    s32 prog[8][4];
    u8 pad1[0x6b0 - 0x610];
    PwChapterNav nav[9];
    const char *prefixes[8];
} PwChapterData;

static s32 pwCheckChapterLevelUnlockedLocal(const s32 (*tbl)[4], s32 ch, s32 lv) {
    s32 req = tbl[ch][lv];
    if (req == -1) {
        if (evtGetValue(NULL, -129998897) == 0) {
            return 0;
        }
    } else if (req == -2) {
        if (evtGetValue(NULL, -129998896) == 0) {
            return 0;
        }
    } else {
        if (evtGetValue(NULL, -170000000) < req) {
            return 0;
        }
    }
    return 1;
}

void pluswinChapterCtrlMain(u8 *entry) {
    typedef struct {
        u8 r, g, b, a;
    } PwChapterColor;
    extern const PwChapterColor lbl_80336c78[];
    const PwChapterData *jt = (const PwChapterData *)jumptable_80429658;

    (void)entry;

    switch (*(s32 *)(lbl_805ae0f0 + 0x160)) {
    case 0: {
        s32 prevSel = *(s32 *)(lbl_805ae0f0 + 0x164);

        if (pausewinCheckPressBack()) {
            spsndSFXOn(lbl_80336f8c + 0xbf);
            pluswinCloseChapters();
            return;
        }

        if (pausewinCheckPressClose()) {
            s32 i;
            for (i = 0; i < 11; i++) {
                pausewinDelete(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
            }
            pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x14));
            pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x24));
            pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x28));
            *(u8 *)(lbl_805ae0f0 + 0x1ac) = 1;
            return;
        }

        if (evtGetValue(NULL, -170000000) < jt->prog[0][0]) {
            return;
        }

        if (pausewinCheckPressOk()) {
            u8 *pw = lbl_805ae0f0;
            if (*(s32 *)(pw + 0x164) < 8) {
                u8 *g = gp;
                const char *mapName = (const char *)(g + 0x44);
                s32 i;
                for (i = 0; i < 8; i++) {
                    if (strncmp(jt->prefixes[i], mapName, 2) == 0) {
                        break;
                    }
                }
                if (i < 8) {
                    s8 ch = *(s8 *)(g + 0x46);
                    if (ch >= '1' && ch <= '4') {
                        *(s32 *)(pw + 0x168) = ch - '1';
                    }
                } else {
                    *(s32 *)(pw + 0x168) = 0;
                }

                if (!pwCheckChapterLevelUnlockedLocal(jt->prog, *(s32 *)(lbl_805ae0f0 + 0x164), *(s32 *)(lbl_805ae0f0 + 0x168))) {
                    pausewinSetMessage(
                        *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
                        0,
                        lbl_80336f8c + 0x1dd
                    );
                } else {
                    char msgBuf[0x40];
                    if (*(s32 *)(lbl_805ae0f0 + 0x164) == 5 && *(s32 *)(lbl_805ae0f0 + 0x168) == 0 &&
                        evtGetValue(NULL, -170000000) >= 0x118 && evtGetValue(NULL, -170000000) < 0x1a5) {
                        strcpy(msgBuf, lbl_80336f8c + 0x1e6);
                    } else if (*(s32 *)(lbl_805ae0f0 + 0x164) == 5 && *(s32 *)(lbl_805ae0f0 + 0x168) == 1 &&
                               evtGetValue(NULL, -170000000) >= 0x118 && evtGetValue(NULL, -170000000) < 0x1a5) {
                        strcpy(msgBuf, lbl_80336f8c + 0x1f7);
                    } else {
                        const char *suffix = pluswinCheckChapterUnlocked(
                                                 *(s32 *)(lbl_805ae0f0 + 0x164),
                                                 *(s32 *)(lbl_805ae0f0 + 0x168)
                                             ) == 0
                                                 ? (lbl_80336f8c + 0x66)
                                                 : (lbl_80336f8c + 0x1a1);
                        sprintf(
                            msgBuf,
                            lbl_80336f8c + 0x208,
                            *(s32 *)(lbl_805ae0f0 + 0x164) + 1,
                            *(s32 *)(lbl_805ae0f0 + 0x168) + 1,
                            suffix
                        );
                    }
                    pausewinSetMessage(
                        *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
                        0,
                        msgBuf
                    );
                }
                spsndSFXOn(lbl_80336f8c + 0xaa);
                *(s32 *)(lbl_805ae0f0 + 0x160) = 10;
            }
        } else if (pausewinCheckMoveLeft()) {
            s32 i = 0;
            const PwChapterNav *nav = jt->nav;
            do {
                *(s32 *)(lbl_805ae0f0 + 0x164) = nav[*(s32 *)(lbl_805ae0f0 + 0x164)].up;
                i++;
                if (nav[*(s32 *)(lbl_805ae0f0 + 0x164)].checkFn() != 0) {
                    break;
                }
            } while (i < 10);
        } else if (pausewinCheckMoveRight()) {
            s32 i = 0;
            const PwChapterNav *nav = jt->nav;
            do {
                *(s32 *)(lbl_805ae0f0 + 0x164) = nav[*(s32 *)(lbl_805ae0f0 + 0x164)].down;
                i++;
                if (nav[*(s32 *)(lbl_805ae0f0 + 0x164)].checkFn() != 0) {
                    break;
                }
            } while (i < 10);
        } else if (pausewinCheckMoveUp()) {
            s32 i = 0;
            const PwChapterNav *nav = jt->nav;
            do {
                *(s32 *)(lbl_805ae0f0 + 0x164) = nav[*(s32 *)(lbl_805ae0f0 + 0x164)].left;
                i++;
                if (nav[*(s32 *)(lbl_805ae0f0 + 0x164)].checkFn() != 0) {
                    break;
                }
            } while (i < 10);
        } else if (pausewinCheckMoveDown()) {
            s32 i = 0;
            const PwChapterNav *nav = jt->nav;
            do {
                *(s32 *)(lbl_805ae0f0 + 0x164) = nav[*(s32 *)(lbl_805ae0f0 + 0x164)].right;
                i++;
                if (nav[*(s32 *)(lbl_805ae0f0 + 0x164)].checkFn() != 0) {
                    break;
                }
            } while (i < 10);
        }

        if (prevSel != *(s32 *)(lbl_805ae0f0 + 0x164)) {
            if (*(s32 *)(lbl_805ae0f0 + 0x164) < 8) {
                char msgBuf[0x40];
                const char *suffix = pluswinCheckChapterUnlocked(*(s32 *)(lbl_805ae0f0 + 0x164), 3) == 0
                                         ? (lbl_80336f8c + 0x66)
                                         : (lbl_80336f8c + 0x1a1);
                sprintf(msgBuf, lbl_80336f8c + 0x1a4, *(s32 *)(lbl_805ae0f0 + 0x164) + 1, suffix);
                pausewinSetMessage(
                    *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
                    0,
                    msgBuf
                );
            } else {
                const char *msg;
                if (evtGetValue(NULL, -170000000) < 9) {
                    msg = lbl_80336f8c + 0x1b4;
                } else {
                    msg = (evtGetValue(NULL, -170000000) < 0xb1)
                              ? (lbl_80336f8c + 0x1c3)
                              : (lbl_80336f8c + 0x1cf);
                }
                pausewinSetMessage(
                    *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
                    0,
                    msg
                );
            }
            *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0 + prevSel) * 0x78) &= ~0x10U;
            *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s8 *)(lbl_805ae0f0 + 0xa0 + *(s32 *)(lbl_805ae0f0 + 0x164)) * 0x78) |= 0x10U;
            spsndSFXOn(lbl_80336f8c + 0x132);
        }

        if (*(s32 *)(lbl_805ae0f0 + 0x164) < 8) {
            u8 *win = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
            u8 texObj[0x20];
            if (*(u8 **)(lbl_805ae930 + 8) != NULL) {
                TPLGetGXTexObjFromPalette(*(void **)(*(u8 **)(*(u8 **)(lbl_805ae930 + 8) + 0xa4)), texObj, 8);
            }
            {
                u16 w = GXGetTexObjWidth(texObj);
                *(f32 *)(lbl_805ae0f0 + 0x90) =
                    ((*(f32 *)(win + 4) + *(f32 *)(win + 0xc) / 5.0f) +
                     ((3.0f * *(f32 *)(win + 0xc)) / 5.0f) * (f32)(*(s32 *)(lbl_805ae0f0 + 0x164) / 4)) -
                    (f32)w / 2.0f - 20.0f;
                *(f32 *)(lbl_805ae0f0 + 0x94) =
                    (*(f32 *)(win + 8) - 60.0f * (f32)(*(s32 *)(lbl_805ae0f0 + 0x164) % 4)) - 80.0f - 10.0f;
            }
        } else {
            u8 *win = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
            *(f32 *)(lbl_805ae0f0 + 0x90) = 180.0f + *(f32 *)(win + 4);
            *(f32 *)(lbl_805ae0f0 + 0x94) = (*(f32 *)(win + 8) - 100.0f) - 10.0f;
        }
        break;
    }

    case 10: {
        s32 i;
        for (i = 0; i < 9; i++) {
            if (i != *(s32 *)(lbl_805ae0f0 + 0x164)) {
                pausewinDisappear(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
            }
        }

        for (i = 0; i < 4; i++) {
            s32 idx = i * 2;
            if (!pwCheckChapterLevelUnlockedLocal(jt->prog, *(s32 *)(lbl_805ae0f0 + 0x164), i)) {
                *(s32 *)(lbl_805ae0f0 + 0x120 + idx * 4) =
                    pausewinEntry(-250.0f + 130.0f * (f32)i, 80.0f, 0.0f, 0.0f, 0, 0x57, 100, NULL, NULL, NULL, NULL, NULL);
            } else {
                *(s32 *)(lbl_805ae0f0 + 0x120 + idx * 4) = pausewinEntry(
                    -250.0f + 130.0f * (f32)i,
                    80.0f,
                    0.0f,
                    0.0f,
                    0,
                    0x37 + *(s32 *)(lbl_805ae0f0 + 0x164) * 4 + i,
                    100,
                    NULL,
                    NULL,
                    pluswinChapterLevelPreviewDisp,
                    NULL,
                    NULL
                );
                *(s32 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x120 + idx * 4) * 0x78 + 0x5c) = i;
            }
            pausewinAppear(*(s32 *)(lbl_805ae0f0 + 0x120 + idx * 4));

            {
                u8 texObj1[0x20];
                u8 texObj2[0x20];
                f32 w1, w2;
                if (*(u8 **)(lbl_805ae930 + 0x10) != NULL) {
                    TPLGetGXTexObjFromPalette(*(void **)(*(u8 **)(*(u8 **)(lbl_805ae930 + 0x10) + 0xa4)), texObj1, 0);
                }
                w1 = (f32)GXGetTexObjWidth(texObj1);
                if (*(u8 **)(lbl_805ae930 + 8) != NULL) {
                    TPLGetGXTexObjFromPalette(*(void **)(*(u8 **)(*(u8 **)(lbl_805ae930 + 8) + 0xa4)), texObj2, 0x1b);
                }
                w2 = (f32)GXGetTexObjWidth(texObj2);
                *(s32 *)(lbl_805ae0f0 + 0x124 + idx * 4) = pausewinEntry(
                    (-250.0f + 130.0f * (f32)i) + (w1 - w2) / 2.0f,
                    -50.0f,
                    0.0f,
                    0.0f,
                    0,
                    0x1b,
                    100,
                    NULL,
                    NULL,
                    pluswinChapterLevelDisp,
                    NULL,
                    NULL
                );
            }
            pausewinAppear(*(s32 *)(lbl_805ae0f0 + 0x124 + idx * 4));
            {
                u8 *win = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x124 + idx * 4) * 0x78;
                const PwChapterColor *col = &lbl_80336c78[*(s32 *)(lbl_805ae0f0 + 0x164)];
                *(u8 *)(win + 0x30) = col->r;
                *(u8 *)(win + 0x31) = col->g;
                *(u8 *)(win + 0x32) = col->b;
                *(u8 *)(win + 0x33) = col->a;
                *(s32 *)(win + 0x5c) = *(s32 *)(lbl_805ae0f0 + 0x164);
                *(s32 *)(win + 0x60) = i;
            }
        }

        *(u16 *)(*(u8 **)(lbl_805ae930 + 4) +
                 *(s32 *)(lbl_805ae0f0 + 0x120 + (*(s32 *)(lbl_805ae0f0 + 0x168) * 2 + 1) * 4) * 0x78) |= 0x10U;
        pausewinMoveTo(*(s8 *)(lbl_805ae0f0 + 0xa0 + *(s32 *)(lbl_805ae0f0 + 0x164)), -224.0f, 140.0f);
        *(s32 *)(lbl_805ae0f0 + 0x160) += 1;
    }
    /* fallthrough */

    case 11: {
        s32 prevSub = *(s32 *)(lbl_805ae0f0 + 0x168);

        if (pausewinCheckMoveLeft()) {
            *(s32 *)(lbl_805ae0f0 + 0x168) -= 1;
            if (*(s32 *)(lbl_805ae0f0 + 0x168) < 0) {
                *(s32 *)(lbl_805ae0f0 + 0x168) = 3;
            }
        } else if (pausewinCheckMoveRight()) {
            *(s32 *)(lbl_805ae0f0 + 0x168) += 1;
            if (*(s32 *)(lbl_805ae0f0 + 0x168) > 3) {
                *(s32 *)(lbl_805ae0f0 + 0x168) = 0;
            }
        } else if (pausewinCheckPressBack()) {
            char msgBuf[0x40];
            const char *suffix = pluswinCheckChapterUnlocked(*(s32 *)(lbl_805ae0f0 + 0x164), 3) == 0
                                     ? (lbl_80336f8c + 0x66)
                                     : (lbl_80336f8c + 0x1a1);
            sprintf(msgBuf, lbl_80336f8c + 0x1a4, *(s32 *)(lbl_805ae0f0 + 0x164) + 1, suffix);
            pausewinSetMessage(
                *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
                0,
                msgBuf
            );
            spsndSFXOn(lbl_80336f8c + 0xbf);
            *(s32 *)(lbl_805ae0f0 + 0x160) = 12;
        }

        if (prevSub != *(s32 *)(lbl_805ae0f0 + 0x168)) {
            if (!pwCheckChapterLevelUnlockedLocal(jt->prog, *(s32 *)(lbl_805ae0f0 + 0x164), *(s32 *)(lbl_805ae0f0 + 0x168))) {
                pausewinSetMessage(
                    *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
                    0,
                    lbl_80336f8c + 0x1dd
                );
            } else {
                char msgBuf[0x40];
                if (*(s32 *)(lbl_805ae0f0 + 0x164) == 5 && *(s32 *)(lbl_805ae0f0 + 0x168) == 0 &&
                    evtGetValue(NULL, -170000000) >= 0x118 && evtGetValue(NULL, -170000000) < 0x1a5) {
                    strcpy(msgBuf, lbl_80336f8c + 0x1e6);
                } else if (*(s32 *)(lbl_805ae0f0 + 0x164) == 5 && *(s32 *)(lbl_805ae0f0 + 0x168) == 1 &&
                           evtGetValue(NULL, -170000000) >= 0x118 && evtGetValue(NULL, -170000000) < 0x1a5) {
                    strcpy(msgBuf, lbl_80336f8c + 0x1f7);
                } else {
                    const char *suffix = pluswinCheckChapterUnlocked(
                                             *(s32 *)(lbl_805ae0f0 + 0x164),
                                             *(s32 *)(lbl_805ae0f0 + 0x168)
                                         ) == 0
                                             ? (lbl_80336f8c + 0x66)
                                             : (lbl_80336f8c + 0x1a1);
                    sprintf(
                        msgBuf,
                        lbl_80336f8c + 0x208,
                        *(s32 *)(lbl_805ae0f0 + 0x164) + 1,
                        *(s32 *)(lbl_805ae0f0 + 0x168) + 1,
                        suffix
                    );
                }
                pausewinSetMessage(
                    *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x28) * 0x78,
                    0,
                    msgBuf
                );
            }
            *(u16 *)(*(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x120 + (prevSub * 2 + 1) * 4) * 0x78) &= ~0x10U;
            *(u16 *)(*(u8 **)(lbl_805ae930 + 4) +
                     *(s32 *)(lbl_805ae0f0 + 0x120 + (*(s32 *)(lbl_805ae0f0 + 0x168) * 2 + 1) * 4) * 0x78) |= 0x10U;
            spsndSFXOn(lbl_80336f8c + 0x132);
        }

        *(f32 *)(lbl_805ae0f0 + 0x90) = -250.0f + 130.0f * (f32)*(s32 *)(lbl_805ae0f0 + 0x168);
        *(f32 *)(lbl_805ae0f0 + 0x94) = -65.0f;
        break;
    }

    case 12: {
        s32 i;
        for (i = 0; i < 9; i++) {
            if (i != *(s32 *)(lbl_805ae0f0 + 0x164)) {
                pausewinAppear(*(s8 *)(lbl_805ae0f0 + 0xa0 + i));
            }
        }
        for (i = 0; i < 4; i++) {
            pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x120 + i * 8));
            pausewinDelete(*(s32 *)(lbl_805ae0f0 + 0x124 + i * 8));
        }
        {
            f32 y = (140.0f - 60.0f * (f32)(*(s32 *)(lbl_805ae0f0 + 0x164) % 4)) - 10.0f;
            f32 x = -224.0f + 336.0f * (f32)(*(s32 *)(lbl_805ae0f0 + 0x164) / 4);
            pausewinMoveTo(*(s8 *)(lbl_805ae0f0 + 0xa0 + *(s32 *)(lbl_805ae0f0 + 0x164)), x, y);
        }
        {
            u8 *win = *(u8 **)(lbl_805ae930 + 4) + *(s32 *)(lbl_805ae0f0 + 0x24) * 0x78;
            u8 texObj[0x20];
            if (*(u8 **)(lbl_805ae930 + 8) != NULL) {
                TPLGetGXTexObjFromPalette(*(void **)(*(u8 **)(*(u8 **)(lbl_805ae930 + 8) + 0xa4)), texObj, 8);
            }
            {
                u16 w = GXGetTexObjWidth(texObj);
                *(f32 *)(lbl_805ae0f0 + 0x90) =
                    ((*(f32 *)(win + 4) + *(f32 *)(win + 0xc) / 5.0f) +
                     ((3.0f * *(f32 *)(win + 0xc)) / 5.0f) * (f32)(*(s32 *)(lbl_805ae0f0 + 0x164) / 4)) -
                    (f32)w / 2.0f - 20.0f;
                *(f32 *)(lbl_805ae0f0 + 0x94) =
                    (*(f32 *)(win + 8) - 60.0f * (f32)(*(s32 *)(lbl_805ae0f0 + 0x164) % 4)) - 80.0f - 10.0f;
            }
        }
        *(s32 *)(lbl_805ae0f0 + 0x160) += 1;
        break;
    }

    case 13: {
        s32 i;
        s32 (*subWins)[2] = (s32 (*)[2])(lbl_805ae0f0 + 0x120);
        for (i = 0; i < 4; i++) {
            if (*(u16 *)(*(u8 **)(lbl_805ae930 + 4) + subWins[i][0] * 0x78) & 1U) {
                break;
            }
            if (*(u16 *)(*(u8 **)(lbl_805ae930 + 4) + subWins[i][1] * 0x78) & 1U) {
                break;
            }
        }
        if (i >= 4) {
            *(s32 *)(lbl_805ae0f0 + 0x160) = 0;
        }
        break;
    }
    }
}
