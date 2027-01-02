#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/gxsub.h>

extern "C" {

typedef struct {
    u16 flags;      // 0x00
    u8 pad02[2];    // 0x02
    f32 x;          // 0x04
    f32 y;          // 0x08
    f32 w;          // 0x0c
    f32 h;          // 0x10
    u8 f14[0x80];   // 0x14
    s32 f94;        // 0x94
    s32 f98;        // 0x98
} Rel273d0Entry;    // size 0x9c

typedef struct {
    u8 pad00[4];
    s32 count;
    Rel273d0Entry *entries;
} Rel273d0Work;

extern Rel273d0Work *lbl_80f65660;
extern const char lbl_80cdf43c[];
extern GXColor lbl_80cddf00;
extern const f32 lbl_80cdf610[];

void __assert2(const char *, s32, const char *, const char *, ...);
s32 func_80c6c94c(s32, void *);

s32 func_80c6cccc(s32 arg0, u16 arg1, f32 x, f32 y, f32 w, f32 h);
void func_80c6ce24(s32 camId, void *param);

s32 func_80c6cccc(s32 arg0, u16 arg1, f32 x, f32 y, f32 w, f32 h) {
    Rel273d0Work *wp = lbl_80f65660;
    s32 i;
    Rel273d0Entry *e;
    for (i = 0, e = wp->entries; i < wp->count; i++, e++) {
        if (!(e->flags & 1)) {
            break;
        }
    }
    if (i >= lbl_80f65660->count) {
        __assert2(lbl_80cdf43c + 0x66, 0x131, lbl_80cdf43c + 0x6f, lbl_80cdf43c + 0x7b);
    }

    e->flags = (u16)(arg1 | 1);
    e->x = x;
    e->y = y;
    e->w = w;
    e->h = h;
    e->f94 = 0;
    e->f98 = func_80c6c94c(arg0, e->f14);
    e->h = (f32)(e->f98 * 0x18 + 0x32);
    return i;
}

void func_80c6ce24(s32 camId, void *param) {
    Mtx34 mtx;
    (void)camId;
    (void)param;
    PSMTXIdentity(mtx);
    gxsubInit();
    {
        GXColor col = lbl_80cddf00;
        gxsubDrawQuadMtx(mtx, lbl_80cdf610[0], lbl_80cdf610[1], &col);
    }
}

}
