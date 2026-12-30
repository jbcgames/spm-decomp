#include <common.h>
typedef f32 Mtx34[3][4];
typedef f32 Mtx44[4][4];
typedef struct { f32 x, y, z; } LoadVec3;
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
    u16 flags;          // 0x00
    u8 pad_02[0x26];    // 0x02
    char name[0x20];    // 0x28
    u8 pad_48[0xc0];    // 0x48
    s64 playTime;       // 0x108
    u8 pad_110[0x38];   // 0x110
    u32 storyProgress;  // 0x148
    u8 pad_14c[0x19c8]; // 0x14c
    s32 score;          // 0x1b14
    u8 pad_1b18[0xaa0]; // 0x1b18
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
    u32 unk_00;          // 0x00
    u32 unk_04;          // 0x04
    u16 unk_08;          // 0x08
    u16 unk_0a;          // 0x0a
    u32 unk_0c;          // 0x0c
    u32 unk_10;          // 0x10
    u32 unk_14;          // 0x14
    u16 unk_18;          // 0x18
    u16 unk_1a;          // 0x1a
    u16 unk_1c;          // 0x1c
    u16 unk_1e;          // 0x1e
    u32 unk_20[12];      // 0x20
    u32 unk_50;          // 0x50
    Mtx34 cameraMtx;     // 0x54
    f32 unk_84[4];       // 0x84
    Mtx44 projection;    // 0x94
    u32 unk_d4;          // 0xd4
    u32 unk_d8[4];       // 0xd8
    f32 unk_e8[6];       // 0xe8
    u32 unk_100[3];      // 0x100
    f32 unk_10c;         // 0x10c
    u32 unk_110[2];      // 0x110
    f32 unk_118[7];      // 0x118
    u32 unk_134[9];      // 0x134
    s32 projType;        // 0x158
    u32 unk_15c[9];      // 0x15c
    f32 unk_180[3];      // 0x180
    f32 aspect;          // 0x18c
    f32 unk_190[2];      // 0x190
    u32 unk_198[10];     // 0x198
    f32 unk_1c0[4];      // 0x1c0
    u32 unk_1d0[10];     // 0x1d0
    f32 unk_1f8[4];      // 0x1f8
    u32 unk_208[13];     // 0x208
    u32 unk_23c;         // 0x23c
    u32 unk_240[23];     // 0x240
    f32 unk_29c[3];      // 0x29c
    u32 unk_2a8;         // 0x2a8
    u32 unk_2ac;         // 0x2ac
    u32 unk_2b0[5];      // 0x2b0
    f32 unk_2c4[2];      // 0x2c4
    u32 unk_2cc[3];      // 0x2cc
    f32 unk_2d8[4];      // 0x2d8
    u32 unk_2e8;         // 0x2e8
} LoadCamEntry;

typedef struct {
    u8 unk_0[0xa4];
    TPLHeader ** data;
} LoadFileEntry;

typedef struct {
    s32 texId;
    f32 x;
    f32 y;
} LoadBtnEntry;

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
extern void PSMTXScale(Mtx34, f32, f32, f32);
extern void PSMTXRotRad(Mtx34, char, f32);
extern LoadCamEntry * camGetPtr(s32);
extern void GXGetViewportv(f32 *);
extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
extern void GXGetProjectionv(f32 *);
extern void GXSetProjectionv(const f32 *);
extern void GXSetProjection(Mtx44, s32);
extern f32 intplGetValue(s32, s32, s32, f32, f32);
extern void gxsubInit_Colour(void);
extern void gxsubDrawQuadGradient(f32, f32, f32, f32, GXColor *, GXColor *);
extern void gxsubInit_Tpl(TPLHeader *);
extern void gxsubEnableTexAlpha(void);
extern void gxsubDrawTextureMtx(s32, Mtx34, GXColor *);
extern void iconDispGxCol(Mtx34, s32, u16, GXColor *);
extern void iconDispGx(LoadVec3 *, s32, u16, f32);
extern void FontDrawStart(void);
extern void FontDrawEdge(void);
extern void FontDrawColor(GXColor *);
extern void FontDrawMessageMtx(Mtx34, const char *);
extern u16 FontGetMessageWidth(const char *);
extern const char * msgSearch(const char *);
extern const char * pausewinNumberToString(s32, s32);
extern s32 sprintf(char *, const char *, ...);
extern void windowDispGX_ItemBox(s32, GXColor *, f32, f32, f32, f32, f32);
extern f64 fmod(f64, f64);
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

static const char * lbl_80428ad8[4] = {
    "filesel_01",
    "filesel_02",
    "filesel_03",
    "filesel_04",
};

static u32 lbl_80428ae8[8] = {
    4, 53, 95, 125, 173, 220, 286, 353,
};

static f32 lbl_80428b08[4][4] = {
    {  0.0f, -90.0f, -180.0f, -135.0f },
    { 90.0f,   0.0f,  135.0f,  180.0f },
    {  0.0f, -45.0f,    0.0f,  -90.0f },
    { 45.0f,   0.0f,   90.0f,    0.0f },
};

static const LoadBtnEntry lbl_803366a8[3] = {
    { 5, -200.0f, -180.0f },
    { 6,    0.0f, -180.0f },
    { 7,  200.0f, -180.0f },
};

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

    lbl_805ae0d0->curX += (lbl_805ae0d0->targetX - lbl_805ae0d0->curX) / 4.0f;
    lbl_805ae0d0->curY += (lbl_805ae0d0->targetY - lbl_805ae0d0->curY) / 4.0f;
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
    LoadCursorNav * nav = &lbl_804288a0[lbl_805ae0d0->cursor];
    LoadCamEntry * cam11 = camGetPtr(11);
    LoadCamEntry savedCam;
    f32 savedViewport[6];
    f32 savedProj[7];
    Mtx34 mtx, scaleMtx, rotMtx;
    GXColor col0, col1;
    LoadSaveFile * files;
    f32 t, invT, h, w;
    s32 i, j;

    (void)camId;
    (void)param;

    if (lbl_805ae0d0->tplFile == NULL) {
        return;
    }
    if (lbl_805ae0d0->state >= 250 && lbl_805ae0d0->state < 300) {
        return;
    }
    if (lbl_805ae0d0->state >= 1000) {
        nav = &lbl_80428910[lbl_805ae0d0->cursor];
    }

    GXGetViewportv(savedViewport);
    GXGetProjectionv(savedProj);
    GXSetProjection(cam11->projection, cam11->projType);
    savedCam = *camGetCurPtr();
    *camGetCurPtr() = *cam11;

    lbl_805ae0d0->colorTimer++;
    if (lbl_805ae0d0->colorTimer > 23) {
        lbl_805ae0d0->colorTimer = 23;
    }

    t = intplGetValue(11, lbl_805ae0d0->colorTimer, 23, 0.0f, 1.0f);
    invT = 1.0f - t;

    {
        LoadColorPair * dst = &lbl_80428980[nav->id];
        LoadWork * wp = lbl_805ae0d0;
        GXColor curCol0, curCol1;
        col1.r = (u8)((f32)wp->col0.r * invT + (f32)dst->c0.r * t);
        col1.g = (u8)((f32)wp->col0.g * invT + (f32)dst->c0.g * t);
        col1.b = (u8)((f32)wp->col0.b * invT + (f32)dst->c0.b * t);
        col1.a = 255;

        col0.r = (u8)((f32)wp->col1.r * invT + (f32)dst->c1.r * t);
        col0.g = (u8)((f32)wp->col1.g * invT + (f32)dst->c1.g * t);
        col0.b = (u8)((f32)wp->col1.b * invT + (f32)dst->c1.b * t);
        col0.a = 255;

        wp->curCol0 = col1;
        lbl_805ae0d0->curCol1 = col0;

        h = 480.0f;
        w = h * cam11->aspect;
        gxsubInit_Colour();
        curCol0 = col0;
        curCol1 = col1;
        gxsubDrawQuadGradient(-w * 0.5f, h * 0.5f, w * 0.5f, h, &curCol1, &curCol0);
    }

    func_8017e5f8(*((LoadFileEntry *)lbl_805ae0d0->tplFile)->data, 24);

    files = nandGetSaveFiles();
    for (i = 0; i < 4; i++) {
        GXColor slotCol0 = { 255, 255, 255, 255 };
        GXColor slotCol1 = { 255, 0, 0, 255 };
        f32 sx, sy;

        if (i != lbl_805ae0d0->cursor || lbl_805ae0d0->colorTimer < 12) {
            slotCol0.r = (u8)((f32)slotCol0.r * 0.75f);
            slotCol0.g = (u8)((f32)slotCol0.g * 0.75f);
            slotCol0.b = (u8)((f32)slotCol0.b * 0.75f);
            slotCol1.r = (u8)((f32)slotCol1.r * 0.75f);
            slotCol1.g = (u8)((f32)slotCol1.g * 0.75f);
            slotCol1.b = (u8)((f32)slotCol1.b * 0.75f);
        }

        gxsubInit_Tpl(*((LoadFileEntry *)lbl_805ae0d0->tplFile)->data);
        sx = (f32)(i % 2) * 290.0f - 145.0f;
        sy = -150.0f * (f32)(i / 2) + 80.0f - 15.0f;

        PSMTXTrans(mtx, sx, sy, 0.0f);
        gxsubDrawTextureMtx(0, mtx, &slotCol0);

        PSMTXTrans(mtx, sx - 28.0f, sy + 55.0f, 0.0f);
        gxsubEnableTexAlpha();
        gxsubDrawTextureMtx(i + 1, mtx, &slotCol0);

        if (!(files[i].flags & 3)) {
            for (j = 0; j < 8; j++) {
                if (files[i].storyProgress >= lbl_80428ae8[j]) {
                    PSMTXTrans(mtx, (sx - 114.0f) + (f32)(j * 33) - 2.0f, sy - 38.0f, 0.0f);
                    PSMTXScale(scaleMtx, 0.75f, -0.75f, 0.75f);
                    PSMTXConcat(mtx, scaleMtx, mtx);
                    iconDispGxCol(mtx, 0x4010, (u16)(0x31 + j), &slotCol0);
                }
            }
        }

        FontDrawStart();
        {
            const char * label = msgSearch(lbl_80428ad8[i]);
            PSMTXTrans(mtx, (sx - 28.0f) - 110.0f, ((sy + 55.0f) + 36.0f) + 4.0f, 0.0f);
            PSMTXScale(scaleMtx, 0.8f, 0.8f, 0.8f);
            PSMTXConcat(mtx, scaleMtx, mtx);
            FontDrawEdge();
            FontDrawColor(&slotCol0);
            FontDrawMessageMtx(mtx, label);
        }

        if (files[i].flags & 2) {
            const char * msg;
            u16 mw;
            FontDrawStart();
            msg = msgSearch("filesel_08");
            mw = FontGetMessageWidth(msg);
            PSMTXTrans(mtx, sx - (f32)mw * 0.5f, sy + 20.0f, 0.0f);
            FontDrawColor(&slotCol1);
            FontDrawMessageMtx(mtx, msg);
        } else if (files[i].flags & 1) {
            const char * msg;
            u16 mw;
            FontDrawStart();
            msg = msgSearch("filesel_07");
            mw = FontGetMessageWidth(msg);
            PSMTXTrans(mtx, sx - (f32)mw * 0.5f, sy + 20.0f, 0.0f);
            FontDrawMessageMtx(mtx, msg);
        } else {
            f32 nameW;
            FontDrawStart();
            PSMTXTrans(mtx, (sx - 28.0f) - 80.0f, (sy + 55.0f) + 14.0f, 0.0f);
            nameW = (f32)FontGetMessageWidth(files[i].name);
            if (nameW > 160.0f) {
                PSMTXScale(scaleMtx, 160.0f / nameW, 1.0f, 1.0f);
                PSMTXConcat(mtx, scaleMtx, mtx);
            }
            FontDrawEdge();
            FontDrawColor(&slotCol0);
            FontDrawMessageMtx(mtx, files[i].name);

            if (files[i].storyProgress == 0) {
                const char * msg;
                u16 mw;
                FontDrawStart();
                msg = msgSearch("filesel_13");
                mw = FontGetMessageWidth(msg);
                PSMTXTrans(mtx, sx - (f32)mw * 0.5f, sy + 20.0f, 0.0f);
                FontDrawMessageMtx(mtx, msg);
            } else {
                f32 timeScale = 1.0f;
                const char * msg;
                f32 mw, y, w5, w6, y5;
                s64 secs;
                s32 hours, mins;
                char hourBuf[32];
                char minBuf[32];
                char buf[256];

                FontDrawStart();
                msg = msgSearch("filesel_06");
                mw = (f32)FontGetMessageWidth(msg);
                y = sy + 4.0f;
                if (mw > 130.0f) {
                    PSMTXTrans(mtx, sx - 110.0f, y, 0.0f);
                    PSMTXScale(scaleMtx, 130.0f / mw, 1.0f, 1.0f);
                    PSMTXConcat(mtx, scaleMtx, mtx);
                    timeScale = 130.0f / mw;
                } else {
                    PSMTXTrans(mtx, sx - 110.0f, y, 0.0f);
                }
                FontDrawMessageMtx(mtx, msg);

                secs = files[i].playTime / (s64)(*(u32 *)0x800000F8 >> 2);
                if (secs > 3599999) {
                    hours = 999;
                    mins = 59;
                } else {
                    hours = (s32)(secs / 3600);
                    mins = (s32)((secs % 3600) / 60);
                }
                strcpy(hourBuf, pausewinNumberToString(hours, -1));
                strcpy(minBuf, pausewinNumberToString(mins, 2));
                sprintf(buf, "%s%s%s", hourBuf, (gp->language == 0) ? "：" : ":", minBuf);
                PSMTXTrans(mtx, sx + 40.0f, y, 0.0f);
                FontDrawMessageMtx(mtx, buf);

                FontDrawStart();
                msg = msgSearch("filesel_05");
                w5 = (f32)FontGetMessageWidth(msg) * timeScale;
                w6 = (f32)FontGetMessageWidth(msgSearch("filesel_06")) * timeScale;
                y5 = sy + 30.0f;
                PSMTXTrans(mtx, (sx - 110.0f) + (w6 - w5) * 0.5f, y5, 0.0f);
                PSMTXScale(scaleMtx, timeScale, 1.0f, 1.0f);
                PSMTXConcat(mtx, scaleMtx, mtx);
                FontDrawMessageMtx(mtx, msg);

                sprintf(buf, "%s", pausewinNumberToString(files[i].score, -1));
                PSMTXTrans(mtx, sx + 40.0f, y5, 0.0f);
                FontDrawMessageMtx(mtx, buf);
            }
        }
    }

    gxsubInit_Tpl(*((LoadFileEntry *)lbl_805ae0d0->tplFile)->data);
    for (i = 0; i < 3; i++) {
        GXColor col = { 255, 255, 255, 255 };
        if (i == 0 && (lbl_805ae0d0->flags & 1)) {
            PSMTXTrans(mtx, lbl_803366a8[i].x, lbl_803366a8[i].y, 0.0f);
            {
                GXColor disCol = { 96, 96, 96, 255 };
                gxsubDrawTextureMtx(lbl_803366a8[i].texId, mtx, &disCol);
            }
        } else if (i == 1 && (lbl_805ae0d0->flags & 2)) {
            PSMTXTrans(mtx, lbl_803366a8[i].x, lbl_803366a8[i].y, 0.0f);
            {
                GXColor disCol = { 96, 96, 96, 255 };
                gxsubDrawTextureMtx(lbl_803366a8[i].texId, mtx, &disCol);
            }
        } else if (lbl_805ae0d0->cursor == i + 4 && lbl_805ae0d0->colorTimer > 12) {
            PSMTXTrans(mtx, lbl_803366a8[i].x, lbl_803366a8[i].y, 0.0f);
            {
                GXColor shdCol = { 0, 0, 0, 96 };
                gxsubDrawTextureMtx(lbl_803366a8[i].texId, mtx, &shdCol);
            }
            PSMTXTrans(mtx, lbl_803366a8[i].x - 5.0f, lbl_803366a8[i].y + 5.0f, 0.0f);
            gxsubDrawTextureMtx(lbl_803366a8[i].texId, mtx, &col);
        } else {
            col.r = (u8)((s32)col.r / 2);
            col.g = (u8)((s32)col.g / 2);
            col.b = (u8)((s32)col.b / 2);
            PSMTXTrans(mtx, lbl_803366a8[i].x, lbl_803366a8[i].y, 0.0f);
            gxsubDrawTextureMtx(lbl_803366a8[i].texId, mtx, &col);
        }
    }

    {
        GXColor winCol = { 255, 255, 255, 255 };
        const char * msg;
        f32 mw;

        windowDispGX_ItemBox(0x33, &winCol, -250.0f, 205.0f, 500.0f, 42.0f, 10.0f);
        FontDrawStart();
        msg = msgSearch(lbl_805ae0d0->msg);
        mw = (f32)FontGetMessageWidth(msg);
        if (mw > 450.0f) {
            PSMTXScale(scaleMtx, 450.0f / mw, 1.0f, 1.0f);
            PSMTXTrans(mtx, -450.0f * 0.5f, 197.0f, 0.0f);
            PSMTXConcat(mtx, scaleMtx, mtx);
        } else {
            PSMTXTrans(mtx, -mw * 0.5f, 197.0f, 0.0f);
        }
        FontDrawMessageMtx(mtx, msg);
    }

    if (lbl_805ae0d0->state > 2000 && lbl_805ae0d0->state < 3000 &&
        lbl_805ae0d0->copySrc < 4 && lbl_805ae0d0->copyDst < 4) {
        f32 ax = 0.0f;
        f32 ay;

        if ((f32)fmod(lbl_80428b08[lbl_805ae0d0->copySrc][lbl_805ae0d0->copyDst], 90.0) == 0.0f) {
            f32 srcRow = (f32)(lbl_805ae0d0->copySrc / 2);
            f32 dstRow = (f32)(lbl_805ae0d0->copyDst / 2);
            f32 srcCol = (f32)(lbl_805ae0d0->copySrc % 2);
            if (srcRow == dstRow) {
                ay = 120.0f - 140.0f * srcRow;
            } else {
                ax = 300.0f * srcCol - 150.0f;
                ay = 50.0f;
            }
        } else {
            ay = 50.0f;
        }
        ay -= 40.0f;

        gxsubInit_Tpl(*((LoadFileEntry *)lbl_805ae0d0->tplFile)->data);
        PSMTXTrans(mtx, ax, ay, 0.0f);
        PSMTXRotRad(rotMtx, 'z', 0.017453292f * lbl_80428b08[lbl_805ae0d0->copySrc][lbl_805ae0d0->copyDst]);
        PSMTXConcat(mtx, rotMtx, mtx);
        {
            GXColor arrowCol = { 255, 255, 255, 255 };
            gxsubDrawTextureMtx(15, mtx, &arrowCol);
        }
    }

    {
        LoadVec3 pos = { 0.0f, 0.0f, 1.0f };
        pos.x = lbl_805ae0d0->curX;
        pos.y = lbl_805ae0d0->curY;
        iconDispGx(&pos, 0x1c, 0xb3, 1.0f);
    }

    GXSetViewport(savedViewport[0], savedViewport[1], savedViewport[2], savedViewport[3], savedViewport[4], savedViewport[5]);
    GXSetProjectionv(savedProj);
    *camGetCurPtr() = savedCam;
}

}
