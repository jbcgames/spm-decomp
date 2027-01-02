#define PSMTXConcat PSMTXConcat_unused
#define FontDrawColor FontDrawColor_unused
#include <common.h>
#include <msl/stdio.h>
#include <spm/fontmgr.h>
#include <spm/icondrv.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/msgdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/windowdrv.h>
#include <spm/wpadmgr.h>
#include <wii/gx.h>


#undef PSMTXConcat
#undef FontDrawColor

extern "C" {

typedef struct {
    const char *name; // 0x00
    s32 id;           // 0x04
} Rel27590Item;       // size 0x08

typedef struct {
    u16 flags;             // 0x00
    u8 pad02[2];           // 0x02
    f32 x;                 // 0x04
    f32 y;                 // 0x08
    f32 w;                 // 0x0c
    f32 h;                 // 0x10
    Rel27590Item items[16]; // 0x14..0x94
    s32 cursor;            // 0x94
    s32 itemCount;         // 0x98
} Rel27590Win;             // size 0x9c

typedef struct {
    s32 f00; // 0x00
    s32 f04; // 0x04
    s32 f08; // 0x08
    s32 f0c; // 0x0c
    s32 f10; // 0x10
    s32 f14; // 0x14
} Rel27590Slot; // size 0x18

typedef struct {
    u8 f00;                // 0x00
    u8 pad01[3];           // 0x01
    s32 count;             // 0x04
    Rel27590Win *entries;  // 0x08
    Rel27590Slot slots[3]; // 0x0c..0x54
    u32 f54;               // 0x54
} Rel27590Work;

typedef struct {
    s32 vals[3];
} Rel27590Order;

extern Rel27590Work *lbl_80f65660;
extern GXColor lbl_80cddf04;
extern GXColor lbl_80cddf14;
extern Rel27590Order lbl_80cddf08;
extern const f32 lbl_80cdf610[];
extern const char *lbl_80def2a8[];
extern const char lbl_80cdf43c[];

void *func_80c76d00(void);
void gxsubInit_Tpl(void *);
void PSMTXConcat(const Mtx34, const Mtx34, Mtx34);
void FontDrawColor(GXColor);
void gxsubDrawTextureMtx(s32, Mtx34, GXColor);

void func_80c6ce8c(s32 cameraId, void *param);

static inline GXColor withAlpha(GXColor c, u8 a) {
    c.a = a;
    return c;
}

void func_80c6ce8c(s32 cameraId, void *param) {
    char buf[0x100];
    Mtx34 mtx;
    MarioWork *mp = marioGetPtr();
    GXColor col = lbl_80cddf04;
    u16 w;
    Rel27590Win *win;
    s32 idx;
    s32 k;
    s32 i;
    s32 activeIdx;
    (void)cameraId;
    (void)param;

    windowDispGX_System(0xd, 0xff, lbl_80cdf610[0x08 / 4], lbl_80cdf610[0x0c / 4], lbl_80cdf610[0x10 / 4], lbl_80cdf610[0x14 / 4]);
    FontDrawStart();
    FontDrawColor(col);
    PSMTXTrans(mtx, lbl_80cdf610[0x18 / 4], lbl_80cdf610[0x1c / 4], lbl_80cdf610[0x20 / 4]);
    FontDrawMessageMtx(mtx, msgSearch(lbl_80def2a8[mp->character]));

    sprintf(buf, lbl_80cdf43c + 0x81, msgSearch(lbl_80cdf43c + 0x87), pouchGetLevel());
    w = FontGetMessageWidth(buf);
    PSMTXTrans(mtx, (f32)(-(s32)w) * lbl_80cdf610[0x24 / 4], lbl_80cdf610[0x1c / 4], lbl_80cdf610[0x20 / 4]);
    FontDrawMessageMtx(mtx, buf);

    sprintf(buf, lbl_80cdf43c + 0x92, msgSearch(lbl_80cdf43c + 0x9b), pouchGetHp(), pouchGetMaxHp());
    PSMTXTrans(mtx, lbl_80cdf610[0x28 / 4] - (f32)FontGetMessageWidth(buf), lbl_80cdf610[0x1c / 4], lbl_80cdf610[0x20 / 4]);
    FontDrawMessageMtx(mtx, buf);

    gxsubInit_Tpl(*(void **)(*(u8 **)((u8 *)func_80c76d00() + 0xa4)));

    for (i = 0; i < 3; i++) {
        Rel27590Order order = lbl_80cddf08;
        idx = order.vals[i];
        if (lbl_80f65660->slots[idx].f10 != 0 && !(lbl_80f65660->slots[idx].f00 & 0x10)) {
            f32 x = lbl_80cdf610[0x20 / 4];
            Mtx34 scaleMtx;

            if (lbl_80f65660->slots[idx].f00 & 0x20) {
                x = lbl_80cdf610[0x2c / 4];
            }
            PSMTXTrans(mtx, x + (f32)((1 - idx) * -150), lbl_80cdf610[0x30 / 4], lbl_80cdf610[0x20 / 4]);
            PSMTXScale(scaleMtx, lbl_80cdf610[0x24 / 4], lbl_80cdf610[0x24 / 4], lbl_80cdf610[0x24 / 4]);
            PSMTXConcat(mtx, scaleMtx, mtx);
            gxsubDrawTextureMtx(idx + 4, mtx, withAlpha(lbl_80cddf14, (u8)lbl_80f65660->slots[idx].f10));
        }
    }

    activeIdx = -1;
    win = lbl_80f65660->entries;
    {
        Rel27590Win *p = win;
        for (i = 0; i < lbl_80f65660->count; i++, p++) {
            if (p->flags & 1) {
                activeIdx = i;
            }
        }
    }

    for (k = 0; k < lbl_80f65660->count; k++, win++) {
        if (win->flags & 1) {
            Rel27590Item *item;
            s32 j;
            windowDispGX_System(0xd, 0xff, win->x, win->y, win->w, win->h);
            FontDrawStart();
            FontDrawColor(col);
            {
                item = win->items;
                for (j = 0; j < win->itemCount; item++, j++) {
                    Mtx34 textMtx;
                    f32 tw = (f32)FontGetMessageWidth(item->name);
                    f32 maxW = win->w - lbl_80cdf610[0x34 / 4];
                    PSMTXTrans(
                        textMtx,
                        lbl_80cdf610[0x38 / 4] + win->x,
                        (win->y - lbl_80cdf610[0x3c / 4] * (f32)j) - lbl_80cdf610[0x40 / 4],
                        lbl_80cdf610[0x20 / 4]
                    );
                    if (tw > maxW) {
                        Mtx34 smtx;
                        PSMTXScale(smtx, maxW / tw, lbl_80cdf610[0x44 / 4], lbl_80cdf610[0x44 / 4]);
                        PSMTXConcat(textMtx, smtx, textMtx);
                    }
                    FontDrawMessageMtx(textMtx, item->name);
                }
            }

            if (k == activeIdx && !(win->flags & 6)) {
                s32 prevCursor = win->cursor;
                if (lbl_80f65660->f54 & 0x800) {
                    if (wpadGetButtonsHeldRepeat(0) & 2) {
                        win->cursor++;
                    }
                    if (wpadGetButtonsHeldRepeat(0) & 1) {
                        win->cursor--;
                    }
                } else {
                    if (wpadGetButtonsHeldRepeat(0) & 2) {
                        win->cursor--;
                    }
                    if (wpadGetButtonsHeldRepeat(0) & 1) {
                        win->cursor++;
                    }
                }
                if (win->cursor < 0) {
                    win->cursor = win->itemCount - 1;
                }
                if (win->cursor >= win->itemCount) {
                    win->cursor = 0;
                }
                if (prevCursor != win->cursor) {
                    spsndSFXOn(lbl_80cdf43c + 0xa3);
                }
                if (wpadGetButtonsPressed(0) & 0x100) {
                    win->flags |= 2;
                    spsndSFXOn(lbl_80cdf43c + 0xbd);
                } else if (wpadGetButtonsPressed(0) & 0x200) {
                    if (!(win->flags & 0x20)) {
                        win->flags |= 4;
                        spsndSFXOn(lbl_80cdf43c + 0xd2);
                    }
                }
            }

            if (k != activeIdx || (gp->frameCounter % 30) < 15 || (win->flags & 6)) {
                Mtx34 curMtx;
                Mtx34 curScale;
                PSMTXTrans(
                    curMtx,
                    lbl_80cdf610[0x48 / 4] + win->x,
                    (win->y - lbl_80cdf610[0x3c / 4] * (f32)win->cursor) - lbl_80cdf610[0x4c / 4],
                    lbl_80cdf610[0x20 / 4]
                );
                PSMTXScale(curScale, lbl_80cdf610[0x50 / 4], lbl_80cdf610[0x50 / 4], lbl_80cdf610[0x50 / 4]);
                PSMTXConcat(curMtx, curScale, curMtx);
                iconDispGxCol(curMtx, 0x10, 0x160, col);
            }
        }
    }
}

}
