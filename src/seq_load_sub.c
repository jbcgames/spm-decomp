#include <common.h>
typedef f32 Mtx34[3][4];
#include <msl/string.h>

typedef struct { u8 r, g, b, a; } GXColor;
typedef struct { u32 dummy[8]; } GXTexObj;
typedef struct TPLHeader TPLHeader;
#define GXWGFifoF32 (*(volatile f32 *)0xCC008000)
#define GXPosition3f32(x, y, z) do { GXWGFifoF32 = (x); GXWGFifoF32 = (y); GXWGFifoF32 = (z); } while (0)
#define GXTexCoord2f32(u, v) do { GXWGFifoF32 = (u); GXWGFifoF32 = (v); } while (0)

extern "C" {

typedef struct {
    u8 left;
    u8 right;
    u8 up;
    u8 down;
    s32 id;
    f32 x;
    f32 y;
} LoadCursorNav;

typedef struct {
    GXColor c0;
    GXColor c1;
} LoadColorPair;

typedef struct {
    f32 x;
    f32 y;
    f32 vx;
    f32 vy;
} LoadBgScroll;

typedef struct {
    u8 unk_0[0x98];
    s32 lw[16];
    u8 unk_d8[0x80];
    s32 id;
} LoadEvtEntry;

typedef struct {
    u32 flags;          // 0x00
    s32 state;          // 0x04
    void * tplFile;     // 0x08
    s32 cursor;         // 0x0c
    s32 colorTimer;     // 0x10
    s32 prevCursor;     // 0x14
    f32 targetX;        // 0x18
    f32 targetY;        // 0x1c
    f32 curX;           // 0x20
    f32 curY;           // 0x24
    u32 unk_28;         // 0x28
    LoadEvtEntry * evt; // 0x2c
    s32 evtId;          // 0x30
    s32 copySrc;        // 0x34
    s32 copyDst;        // 0x38
    u8 unk_3c[8];       // 0x3c
    const char * msg;   // 0x44
    GXColor col0;       // 0x48
    GXColor col1;       // 0x4c
    GXColor curCol0;    // 0x50
    GXColor curCol1;    // 0x54
    u32 unk_58;         // 0x58
} LoadWork;

typedef struct {
    u16 flags;
    u8 pad[0x25b6];
} LoadSaveFile;

typedef struct {
    u8 unk_0[0x8];
    s32 language;
    u8 unk_c[0x14];
    char saveName[0x20];
    s32 saveFileId;
    u8 unk_44[0x98];
    s32 unk_dc;
} LoadSpmarioGlobals;

typedef struct {
    u8 unk_0[0x54];
    Mtx34 cameraMtx;
} LoadCamEntry;

extern LoadSpmarioGlobals * gp;
extern s32 lbl_805ae098;
extern LoadWork * lbl_805ae0d0;
extern s32 lbl_804e5658[];
extern s32 lbl_804e5c48[];
extern s32 lbl_804e5d40[];

extern void fileFree(void *);
extern s32 fileAsyncf(s32, void *, const char *, ...);
extern void * fileAllocf(s32, const char *, ...);
extern const char * getSpmarioDVDRoot(void);
extern u32 wpadGetButtonsPressed(s32);
extern u32 wpadGetButtonsHeldRepeat(s32);
extern s32 fadeIsFinish(void);
extern void fadeEntry(s32, s32, GXColor);
extern LoadSaveFile * nandGetSaveFiles(void);
extern void nandLoadSave(s32);
extern LoadEvtEntry * evtEntryType(void *, s32, s32, s32);
extern s32 evtCheckID(s32);
extern s32 evtGetValue(void *, s32);
extern void spsndSFXOn(const char *);
extern void func_80182be8(void);
extern s32 func_80182cc8(void);
extern void func_80182cbc(void);
extern const char * func_80182bdc(void);
extern void initNewSaveFile(void);
extern void swInit(void);
extern void dispEntry(s32, s32, void (*)(s32, void *), void *, f32);
extern LoadCamEntry * camGetCurPtr(void);

extern void TPLGetGXTexObjFromPalette(TPLHeader *, GXTexObj *, u32);
extern void GXLoadTexObj(GXTexObj *, s32);
extern u16 GXGetTexObjWidth(GXTexObj *);
extern u16 GXGetTexObjHeight(GXTexObj *);
extern void GXSetNumTexGens(u8);
extern void GXSetTexCoordGen2(s32, s32, s32, u32, u8, u32);
extern void GXLoadPosMtxImm(Mtx34, u32);
extern void GXSetCurrentMtx(u32);
extern void GXBegin(u8, u8, u16);
extern void GXSetNumChans(u8);
extern void GXSetChanCtrl(s32, u8, s32, s32, u32, s32, s32);
extern void GXSetNumTevStages(u8);
extern void GXSetTevOrder(s32, s32, s32, s32);
extern void GXSetTevColorOp(s32, s32, s32, s32, u8, s32);
extern void GXSetTevAlphaOp(s32, s32, s32, s32, u8, s32);
extern void GXSetTevColorIn(s32, s32, s32, s32, s32);
extern void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
extern void GXSetTevSwapMode(s32, s32, s32);
extern void GXSetCullMode(s32);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32, s32);
extern void GXSetVtxAttrFmt(u8, s32, s32, s32, u8);
extern void GXSetBlendMode(s32, s32, s32, s32);
extern void GXSetZCompLoc(u8);
extern void GXSetAlphaCompare(s32, u8, s32, s32, u8);
extern void GXSetZMode(u8, s32, u8);
extern void PSMTXTrans(Mtx34, f32, f32, f32);
extern void PSMTXConcat(Mtx34, Mtx34, Mtx34);
void loadInit(void);
void loadExit(void);
s32 loadMain(void);
void func_8017e320(TPLHeader * tpl, u32 texId, f32 x, f32 y);
void func_8017e5f8(TPLHeader * tpl, u32 baseTexId);
void func_8017e880(s32 camId, void * param);

static LoadCursorNav lbl_804288a0[7] = {
    { 1, 1, 4, 2, 0, -275.0f,  110.0f },
    { 0, 0, 6, 3, 1,   15.0f,  110.0f },
    { 3, 3, 0, 4, 2, -275.0f,  -40.0f },
    { 2, 2, 1, 6, 3,   15.0f,  -40.0f },
    { 6, 5, 2, 0, 4, -280.0f, -190.0f },
    { 4, 6, 2, 0, 4,  -80.0f, -190.0f },
    { 5, 4, 3, 1, 4,  120.0f, -190.0f },
};

static LoadCursorNav lbl_80428910[7] = {
    { 1, 1, 6, 2, 4,   0.0f,    0.0f },
    { 0, 0, 6, 3, 4,   0.0f,    0.0f },
    { 3, 3, 0, 6, 4,   0.0f,    0.0f },
    { 2, 2, 1, 6, 4,   0.0f,    0.0f },
    { 0, 0, 0, 0, 0,   0.0f,    0.0f },
    { 0, 0, 0, 0, 0,   0.0f,    0.0f },
    { 6, 6, 3, 1, 4, 120.0f, -150.0f },
};

static LoadColorPair lbl_80428980[6] = {
    { { 255, 155,   0, 255 }, { 235, 255,  96, 255 } },
    { { 255,  83, 174, 255 }, { 169, 231, 212, 255 } },
    { { 124, 235,  71, 255 }, { 251, 222,  98, 255 } },
    { {  56, 104, 255, 255 }, { 246, 192, 212, 255 } },
    { { 154,  38, 255, 255 }, { 149, 214, 227, 255 } },
    { {  38, 199, 225, 255 }, { 204, 215, 174, 255 } },
};

static s32 evt_load_confirm[26] = { 1 };
static s32 evt_load_intro[16] = { 1 };

static LoadBgScroll lbl_80428a58[8] = {
    {  70.0f, -150.0f,  1.0f,  0.0f },
    { 190.0f, -240.0f,  0.0f, -0.8f },
    { 250.0f, -290.0f, -0.6f,  0.0f },
    {  70.0f, -300.0f,  0.0f,  0.4f },
    { 250.0f,  -50.0f, -0.4f,  0.0f },
    { 350.0f, -180.0f,  0.0f,  0.6f },
    { 510.0f, -330.0f,  0.2f,  0.0f },
    { 480.0f, -300.0f,  0.0f,  1.0f },
};

void loadInit(void)
{
    memset(lbl_805ae0d0, 0, sizeof(LoadWork));
    lbl_805ae0d0->state = 0;
    lbl_805ae0d0->tplFile = NULL;
    lbl_805ae0d0->cursor = 0;
    lbl_805ae0d0->prevCursor = lbl_805ae0d0->cursor;
    lbl_805ae0d0->colorTimer = 0;
    lbl_805ae0d0->col0 = lbl_80428980[lbl_805ae0d0->cursor].c0;
    lbl_805ae0d0->col1 = lbl_80428980[lbl_805ae0d0->cursor].c1;
    lbl_805ae0d0->curX = lbl_805ae0d0->targetX = lbl_804288a0[lbl_805ae0d0->cursor].x;
    lbl_805ae0d0->curY = lbl_805ae0d0->targetY = lbl_804288a0[lbl_805ae0d0->cursor].y;
    lbl_805ae0d0->msg = "filesel_09";
    if (lbl_805ae098 == -1) {
        lbl_805ae0d0->cursor = gp->saveFileId;
    } else {
        lbl_805ae0d0->cursor = lbl_805ae098;
    }
    lbl_805ae0d0->curX = lbl_805ae0d0->targetX = lbl_804288a0[lbl_805ae0d0->cursor].x;
    lbl_805ae0d0->curY = lbl_805ae0d0->targetY = lbl_804288a0[lbl_805ae0d0->cursor].y;
    lbl_805ae0d0->prevCursor = lbl_805ae0d0->cursor;
}

void loadExit(void)
{
    fileFree(lbl_805ae0d0->tplFile);
}

s32 loadMain(void)
{
    u32 pressed = wpadGetButtonsPressed(0);
    u32 repeat = wpadGetButtonsHeldRepeat(0);
    LoadSaveFile * files;
    s32 i;
    s32 prev;

    if (!fadeIsFinish()) {
        repeat = 0;
        pressed = 0;
    }

    files = nandGetSaveFiles();
    for (i = 0; i < 4; i++) {
        if (!(files[i].flags & 1) || (files[i].flags & 2)) {
            break;
        }
    }
    if (i < 4) {
        lbl_805ae0d0->flags &= ~1;
    } else {
        lbl_805ae0d0->flags |= 1;
    }

    lbl_805ae0d0->flags &= ~2;
    files = nandGetSaveFiles();
    for (i = 0; i < 4; i++) {
        if (!(files[i].flags & 1) && !(files[i].flags & 2)) {
            break;
        }
    }
    if (i >= 4) {
        lbl_805ae0d0->flags |= 2;
    }

    switch (lbl_805ae0d0->state) {
        case 0:
            if (lbl_805ae0d0->tplFile == NULL) {
                const char * langs[8] = { "jp", "us", "uk", "ge", "fr", "sp", "it", "uk" };
                if (fileAsyncf(4, NULL, "%s/win/%s/filesel.tpl", getSpmarioDVDRoot(), langs[gp->language])) {
                    lbl_805ae0d0->tplFile = fileAllocf(4, "%s/win/%s/filesel.tpl", getSpmarioDVDRoot(), langs[gp->language]);
                } else {
                    break;
                }
            }
            {
                GXColor c = { 0, 0, 0, 255 };
                fadeEntry(1, 300, c);
            }
            lbl_805ae0d0->state = 5;
            break;

        case 5:
            lbl_805ae0d0->msg = "filesel_09";
            if (!fadeIsFinish()) {
                break;
            }
            lbl_805ae0d0->evt = evtEntryType(evt_load_intro, 0, 0, 0);
            lbl_805ae0d0->evtId = lbl_805ae0d0->evt->id;
            lbl_805ae0d0->state = 6;
            break;

        case 6:
            if (evtCheckID(lbl_805ae0d0->evtId)) {
                break;
            }
            lbl_805ae0d0->state = 10;
            break;

        case 10:
            lbl_805ae0d0->msg = "filesel_09";
            if (!fadeIsFinish()) {
                break;
            }
            prev = lbl_805ae0d0->cursor;
            if (pressed & 0x100) {
                if (prev < 4) {
                    LoadSaveFile * sf = nandGetSaveFiles();
                    u16 f = sf[lbl_805ae0d0->cursor].flags;
                    if (f & 2) {
                        spsndSFXOn("SFX_SYS_SELECT_NG1");
                        break;
                    }
                    if (f & 1) {
                        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                        lbl_805ae0d0->state = 200;
                        break;
                    }
                    spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                    lbl_805ae0d0->state = 300;
                    break;
                }
                switch (prev) {
                    case 4:
                        if (lbl_805ae0d0->flags & 1) {
                            spsndSFXOn("SFX_SYS_SELECT_NG1");
                        } else {
                            spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                            lbl_805ae0d0->state = 1000;
                            lbl_805ae0d0->cursor = 0;
                        }
                        break;
                    case 5:
                        if (lbl_805ae0d0->flags & 2) {
                            spsndSFXOn("SFX_SYS_SELECT_NG1");
                        } else {
                            spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                            lbl_805ae0d0->state = 2000;
                            lbl_805ae0d0->cursor = 0;
                        }
                        break;
                    case 6:
                        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                        lbl_805ae0d0->state = 100;
                        break;
                }
                break;
            }
            if (pressed & 0x200) {
                spsndSFXOn("SFX_SYS_MENU_CANCEL1");
                lbl_805ae0d0->state = 100;
                break;
            }
            if (repeat & 8) {
                lbl_805ae0d0->cursor = lbl_804288a0[prev].left;
            } else if (repeat & 4) {
                lbl_805ae0d0->cursor = lbl_804288a0[prev].right;
            } else if (repeat & 2) {
                lbl_805ae0d0->cursor = lbl_804288a0[prev].up;
            } else if (repeat & 1) {
                lbl_805ae0d0->cursor = lbl_804288a0[prev].down;
            }
            lbl_805ae0d0->targetX = lbl_804288a0[lbl_805ae0d0->cursor].x;
            lbl_805ae0d0->targetY = lbl_804288a0[lbl_805ae0d0->cursor].y;
            if (prev != lbl_805ae0d0->cursor) {
                spsndSFXOn("SFX_SYS_MENU_CURSOR_MOVE1");
                lbl_805ae0d0->prevCursor = prev;
                lbl_805ae0d0->colorTimer = 0;
                lbl_805ae0d0->col0 = lbl_805ae0d0->curCol0;
                lbl_805ae0d0->col1 = lbl_805ae0d0->curCol1;
            }
            break;

        case 100:
            {
                GXColor c = { 0, 0, 0, 255 };
                fadeEntry(2, 300, c);
            }
            lbl_805ae0d0->state++;
            break;

        case 101:
            if (!fadeIsFinish()) {
                break;
            }
            return -1;

        case 200:
            {
                GXColor c = { 0, 0, 0, 255 };
                fadeEntry(2, 300, c);
            }
            lbl_805ae0d0->state++;
            break;

        case 201:
            if (!fadeIsFinish()) {
                break;
            }
            func_80182be8();
            lbl_805ae0d0->state++;
            break;

        case 202:
            switch (func_80182cc8()) {
                case -1:
                    func_80182cbc();
                    {
                        GXColor c = { 0, 0, 0, 255 };
                        fadeEntry(1, 300, c);
                    }
                    lbl_805ae0d0->state = 10;
                    break;
                case 1:
                    func_80182cbc();
                    lbl_805ae0d0->state = 250;
                    break;
            }
            break;

        case 250:
            initNewSaveFile();
            swInit();
            strcpy(gp->saveName, func_80182bdc());
            gp->saveFileId = lbl_805ae0d0->cursor;
            gp->unk_dc = lbl_805ae0d0->cursor;
            {
                GXColor c = { 0, 0, 0, 255 };
                fadeEntry(0x12, 0, c);
            }
            lbl_805ae0d0->evt = evtEntryType(lbl_804e5658, 0, 0, 0);
            lbl_805ae0d0->evtId = lbl_805ae0d0->evt->id;
            lbl_805ae0d0->evt->lw[0] = 2;
            lbl_805ae0d0->state++;
            break;

        case 251:
            if (evtCheckID(lbl_805ae0d0->evtId)) {
                break;
            }
            return 1;

        case 300:
            lbl_805ae0d0->evt = evtEntryType(evt_load_confirm, 0, 0, 0);
            lbl_805ae0d0->evt->lw[0] = lbl_805ae0d0->cursor + 1;
            lbl_805ae0d0->evtId = lbl_805ae0d0->evt->id;
            lbl_805ae0d0->state++;
            break;

        case 301:
            if (evtCheckID(lbl_805ae0d0->evtId)) {
                break;
            }
            if (evtGetValue(NULL, -90000000) != 0) {
                lbl_805ae0d0->state = 10;
                break;
            }
            {
                GXColor c = { 0, 0, 0, 255 };
                fadeEntry(2, 300, c);
            }
            lbl_805ae0d0->state++;
            break;

        case 302:
            if (!fadeIsFinish()) {
                break;
            }
            gp->saveFileId = lbl_805ae0d0->cursor;
            nandLoadSave(lbl_805ae0d0->cursor);
            gp->unk_dc = lbl_805ae0d0->cursor;
            return 2;

        case 1000:
            lbl_805ae0d0->msg = "filesel_10";
            prev = lbl_805ae0d0->cursor;
            if (repeat & 8) {
                lbl_805ae0d0->cursor = lbl_80428910[prev].left;
            } else if (repeat & 4) {
                lbl_805ae0d0->cursor = lbl_80428910[prev].right;
            } else if (repeat & 2) {
                lbl_805ae0d0->cursor = lbl_80428910[prev].up;
            } else if (repeat & 1) {
                lbl_805ae0d0->cursor = lbl_80428910[prev].down;
            } else if (pressed & 0x200) {
                spsndSFXOn("SFX_SYS_MENU_CANCEL1");
                lbl_805ae0d0->cursor = 4;
                lbl_805ae0d0->state = 10;
                break;
            } else if (pressed & 0x100) {
                if (prev < 4) {
                    LoadSaveFile * sf = nandGetSaveFiles();
                    u16 f = sf[lbl_805ae0d0->cursor].flags;
                    if ((f & 2) || !(f & 1)) {
                        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                        lbl_805ae0d0->state++;
                    } else {
                        spsndSFXOn("SFX_SYS_SELECT_NG1");
                    }
                    break;
                }
                spsndSFXOn("SFX_SYS_MENU_CANCEL1");
                lbl_805ae0d0->cursor = 4;
                lbl_805ae0d0->state = 10;
                break;
            }
            lbl_805ae0d0->targetX = lbl_804288a0[lbl_805ae0d0->cursor].x;
            lbl_805ae0d0->targetY = lbl_804288a0[lbl_805ae0d0->cursor].y;
            if (prev != lbl_805ae0d0->cursor) {
                spsndSFXOn("SFX_SYS_MENU_CURSOR_MOVE1");
                lbl_805ae0d0->prevCursor = prev;
                lbl_805ae0d0->colorTimer = 0;
                lbl_805ae0d0->col0 = lbl_805ae0d0->curCol0;
                lbl_805ae0d0->col1 = lbl_805ae0d0->curCol1;
            }
            break;

        case 1001:
            lbl_805ae0d0->evt = evtEntryType(lbl_804e5c48, 0, 0, 0);
            lbl_805ae0d0->evt->lw[0] = lbl_805ae0d0->cursor;
            lbl_805ae0d0->evtId = lbl_805ae0d0->evt->id;
            lbl_805ae0d0->state++;
            break;

        case 1002:
            if (evtCheckID(lbl_805ae0d0->evtId)) {
                break;
            }
            lbl_805ae0d0->cursor = 4;
            lbl_805ae0d0->state = 10;
            break;

        case 2000:
            lbl_805ae0d0->msg = "filesel_11";
            prev = lbl_805ae0d0->cursor;
            if (repeat & 8) {
                lbl_805ae0d0->cursor = lbl_80428910[prev].left;
            } else if (repeat & 4) {
                lbl_805ae0d0->cursor = lbl_80428910[prev].right;
            } else if (repeat & 2) {
                lbl_805ae0d0->cursor = lbl_80428910[prev].up;
            } else if (repeat & 1) {
                lbl_805ae0d0->cursor = lbl_80428910[prev].down;
            } else if (pressed & 0x200) {
                spsndSFXOn("SFX_SYS_MENU_CANCEL1");
                lbl_805ae0d0->cursor = 5;
                lbl_805ae0d0->state = 10;
                break;
            } else if (pressed & 0x100) {
                if (prev < 4) {
                    LoadSaveFile * sf = nandGetSaveFiles();
                    u16 f = sf[lbl_805ae0d0->cursor].flags;
                    if (!(f & 2) && !(f & 1)) {
                        lbl_805ae0d0->copySrc = lbl_805ae0d0->cursor;
                        lbl_805ae0d0->copyDst = (lbl_805ae0d0->copySrc + 1) % 4;
                        lbl_805ae0d0->cursor = lbl_805ae0d0->copyDst;
                        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                        lbl_805ae0d0->state++;
                    } else {
                        spsndSFXOn("SFX_SYS_SELECT_NG1");
                    }
                    break;
                }
                spsndSFXOn("SFX_SYS_MENU_CANCEL1");
                lbl_805ae0d0->cursor = 5;
                lbl_805ae0d0->state = 10;
                break;
            }
            lbl_805ae0d0->targetX = lbl_804288a0[lbl_805ae0d0->cursor].x;
            lbl_805ae0d0->targetY = lbl_804288a0[lbl_805ae0d0->cursor].y;
            if (prev != lbl_805ae0d0->cursor) {
                spsndSFXOn("SFX_SYS_MENU_CURSOR_MOVE1");
                lbl_805ae0d0->prevCursor = prev;
                lbl_805ae0d0->colorTimer = 0;
                lbl_805ae0d0->col0 = lbl_805ae0d0->curCol0;
                lbl_805ae0d0->col1 = lbl_805ae0d0->curCol1;
            }
            break;

        case 2001:
            lbl_805ae0d0->msg = "filesel_12";
            prev = lbl_805ae0d0->cursor;
            if (repeat & 8) {
                do {
                    lbl_805ae0d0->cursor = lbl_80428910[lbl_805ae0d0->cursor].left;
                } while (lbl_805ae0d0->cursor == lbl_805ae0d0->copySrc);
            } else if (repeat & 4) {
                do {
                    lbl_805ae0d0->cursor = lbl_80428910[lbl_805ae0d0->cursor].right;
                } while (lbl_805ae0d0->cursor == lbl_805ae0d0->copySrc);
            } else if (repeat & 2) {
                do {
                    lbl_805ae0d0->cursor = lbl_80428910[lbl_805ae0d0->cursor].up;
                } while (lbl_805ae0d0->cursor == lbl_805ae0d0->copySrc);
            } else if (repeat & 1) {
                do {
                    lbl_805ae0d0->cursor = lbl_80428910[lbl_805ae0d0->cursor].down;
                } while (lbl_805ae0d0->cursor == lbl_805ae0d0->copySrc);
            } else if (pressed & 0x200) {
                spsndSFXOn("SFX_SYS_MENU_CANCEL1");
                lbl_805ae0d0->state--;
                break;
            } else if (pressed & 0x100) {
                if (lbl_805ae0d0->cursor < 4) {
                    nandGetSaveFiles();
                    spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                    lbl_805ae0d0->copyDst = lbl_805ae0d0->cursor;
                    lbl_805ae0d0->state++;
                    break;
                }
                spsndSFXOn("SFX_SYS_MENU_CANCEL1");
                lbl_805ae0d0->state--;
                break;
            }
            lbl_805ae0d0->targetX = lbl_804288a0[lbl_805ae0d0->cursor].x;
            lbl_805ae0d0->targetY = lbl_804288a0[lbl_805ae0d0->cursor].y;
            lbl_805ae0d0->copyDst = lbl_805ae0d0->cursor;
            if (prev != lbl_805ae0d0->cursor) {
                spsndSFXOn("SFX_SYS_MENU_CURSOR_MOVE1");
                lbl_805ae0d0->prevCursor = prev;
                lbl_805ae0d0->colorTimer = 0;
                lbl_805ae0d0->col0 = lbl_805ae0d0->curCol0;
                lbl_805ae0d0->col1 = lbl_805ae0d0->curCol1;
            }
            break;

        case 2002:
            lbl_805ae0d0->evt = evtEntryType(lbl_804e5d40, 0, 0, 0);
            lbl_805ae0d0->evt->lw[0] = lbl_805ae0d0->copySrc;
            lbl_805ae0d0->evt->lw[1] = lbl_805ae0d0->copyDst;
            files = nandGetSaveFiles();
            lbl_805ae0d0->evt->lw[2] = files[lbl_805ae0d0->copyDst].flags & 1;
            lbl_805ae0d0->evtId = lbl_805ae0d0->evt->id;
            lbl_805ae0d0->state++;
            break;

        case 2003:
            if (evtCheckID(lbl_805ae0d0->evtId)) {
                break;
            }
            lbl_805ae0d0->cursor = 5;
            lbl_805ae0d0->state = 10;
            break;
    }

    lbl_805ae0d0->curX += (lbl_805ae0d0->targetX - lbl_805ae0d0->curX) * 0.25f;
    lbl_805ae0d0->curY += (lbl_805ae0d0->targetY - lbl_805ae0d0->curY) * 0.25f;
    dispEntry(5, 4, func_8017e880, NULL, 1000.0f);
    return 0;
}

void func_8017e320(TPLHeader * tpl, u32 texId, f32 x, f32 y)
{
    LoadCamEntry * cam = camGetCurPtr();
    GXTexObj texObj;
    Mtx34 mtx;
    f32 w, h;
    s32 i, j;

    TPLGetGXTexObjFromPalette(tpl, &texObj, texId);
    GXLoadTexObj(&texObj, 0);
    w = (f32)GXGetTexObjWidth(&texObj);
    h = (f32)GXGetTexObjHeight(&texObj);
    w *= 4.0f;
    h *= 4.0f;

    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            PSMTXTrans(mtx, (-304.0f + 608.0f * (f32)(i - 2)) + x, (240.0f - 480.0f * (f32)(j - 2)) + y, 0.0f);
            PSMTXConcat(cam->cameraMtx, mtx, mtx);
            GXLoadPosMtxImm(mtx, 0);
            GXSetCurrentMtx(0);
            GXBegin(0x80, 0, 4);
            GXPosition3f32(-w / 2.0f, -h / 2.0f, 0.0f);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(w / 2.0f, -h / 2.0f, 0.0f);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(w / 2.0f, h / 2.0f, 0.0f);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(-w / 2.0f, h / 2.0f, 0.0f);
            GXTexCoord2f32(0.0f, 0.0f);
        }
    }
}

void func_8017e5f8(TPLHeader * tpl, u32 baseTexId)
{
    u32 i;

    GXSetNumChans(0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xf, 0xf, 0xf, 0xc);
    GXSetTevAlphaIn(0, 7, 7, 7, 4);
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

    for (i = 0; i < 8; i++) {
        lbl_80428a58[i].x += lbl_80428a58[i].vx * 0.5f;
        lbl_80428a58[i].y += lbl_80428a58[i].vy * 0.5f;
        if (lbl_80428a58[i].x < 0.0f) {
            lbl_80428a58[i].x += 608.0f;
        }
        if (lbl_80428a58[i].x > 608.0f) {
            lbl_80428a58[i].x -= 608.0f;
        }
        if (lbl_80428a58[i].y < 0.0f) {
            lbl_80428a58[i].y += 480.0f;
        }
        if (lbl_80428a58[i].y > 480.0f) {
            lbl_80428a58[i].y -= 480.0f;
        }
        func_8017e320(tpl, baseTexId + i, lbl_80428a58[i].x, lbl_80428a58[i].y);
    }
}

void func_8017e880(s32 camId, void * param)
{
    (void)camId;
    (void)param;
}

}
