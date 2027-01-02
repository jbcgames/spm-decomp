#include <common.h>
#include <msl/stdio.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct Rel62744Work {
    s32 f00;
    s32 f04;
    u8 pad_08[0x0c];
    s32 f14;
    s32 f18;
    f32 f1c;
    f32 f20;
    f32 f24;
    GXColor col1;
    GXColor col2;
    s32 f30;
    s32 f34;
    s32 f38;
} Rel62744Work;

typedef struct Names4 {
    const char * a[4];
} Names4;

typedef struct TableEntry {
    s32 key;
    s32 val;
} TableEntry;

extern const Names4 lbl_80cf48a8;
extern GXColor lbl_80cf48b8;
extern GXColor lbl_80cf48bc;
extern GXColor lbl_80cf48c0;
extern GXColor lbl_80cf48c4;
extern char lbl_80cf48d4[];
extern const f32 lbl_80cf49c0[];

void * camGetPtr(s32 id);
void gxsubInit(void);
void gxsubDrawQuadMtx(Mtx34 mtx, GXColor col, f32 w, f32 h);
const char * msgSearch(const char * name);
u16 FontGetMessageWidthLine(const char * msg, u16 * lines);
void windowDispGX_System(s32 type, f32 x, f32 y, f32 w, f32 h, u8 alpha);
void FontDrawStart(void);
void FontDrawColor(GXColor col);
void FontDrawMessage(s32 x, s32 y, const char * msg);
void iconDispGxCol(Mtx34 mtx, s32 unk, s32 iconId, GXColor col);
s32 irand(s32 max);

void func_80ca8040(Rel62744Work * wp);
void func_80ca804c(Rel62744Work * wp);
s32 func_80ca8058(Rel62744Work * wp);
void func_80ca8080(void);
void func_80ca8084(s32 camId, Rel62744Work * wp);
void func_80ca8800(Rel62744Work * wp, s32 val);
void func_80ca8808(Rel62744Work * wp, s32 val);
void func_80ca8810(Rel62744Work * wp, s32 val);
s32 func_80ca8818(TableEntry * table);
s32 func_80ca8898(TableEntry * table, s32 val);

void func_80ca8040(Rel62744Work * wp) {
    wp->f18 = 1;
}

void func_80ca804c(Rel62744Work * wp) {
    wp->f18 = 0;
}

s32 func_80ca8058(Rel62744Work * wp) {
    if (wp->f18 == 0) {
        return 0;
    }
    return wp->f04 != 0;
}

void func_80ca8080(void) {
}

void func_80ca8084(s32 camId, Rel62744Work * wp) {
    char buf1[0x200];
    char buf2[0x200];
    Mtx34 mtx;
    Names4 msgs;
    u16 lines;
    f32 w;
    f32 w1;
    f32 w2;

    camGetPtr(camId);
    msgs = lbl_80cf48a8;
    PSMTXIdentity(mtx);
    gxsubInit();

    gxsubDrawQuadMtx(
        mtx,
        (GXColor){ 0, 0, 0, (u8)(lbl_80cf49c0[0x74 / 4] * wp->f1c) },
        lbl_80cf49c0[0x78 / 4],
        lbl_80cf49c0[0x7c / 4]
    );

    sprintf(buf1, msgSearch(lbl_80cf48d4 + 0x9d), msgSearch(msgs.a[wp->f00]));
    w = (f32)FontGetMessageWidthLine(buf1, &lines);
    lines++;
    windowDispGX_System(
        3,
        lbl_80cf49c0[0xdc / 4] + wp->f20,
        lbl_80cf49c0[0xe0 / 4],
        lbl_80cf49c0[0xe4 / 4],
        (f32)(lines <= 2 ? 0x8c : 0xa0),
        0xff
    );
    windowDispGX_System(
        3,
        lbl_80cf49c0[0xe8 / 4] + wp->f20,
        lbl_80cf49c0[0xec / 4],
        lbl_80cf49c0[0xf0 / 4],
        lbl_80cf49c0[0xf4 / 4],
        0xff
    );

    FontDrawStart();
    FontDrawColor(lbl_80cf48b8);
    FontDrawMessage((s32)(-w * lbl_80cf49c0[0x14 / 4] + wp->f20), 0x6d, buf1);

    sprintf(buf1, msgSearch(lbl_80cf48d4 + 0xaf), msgSearch(msgs.a[wp->f00]));
    sprintf(buf2, msgSearch(lbl_80cf48d4 + 0xc1), msgSearch(msgs.a[wp->f00]));
    w1 = (f32)FontGetMessageWidthLine(buf1, &lines);
    w2 = (f32)FontGetMessageWidthLine(buf2, &lines);
    if (w1 < w2) {
        w1 = w2;
    }
    w1 += lbl_80cf49c0[0x38 / 4];

    FontDrawStart();
    FontDrawColor(wp->col1);
    FontDrawMessage((s32)(-w1 * lbl_80cf49c0[0x14 / 4] + wp->f20) + 0x14, -0x2c, buf1);

    FontDrawStart();
    FontDrawColor(wp->col2);
    FontDrawMessage((s32)(-w1 * lbl_80cf49c0[0x14 / 4] + wp->f20) + 0x14, -0x50, buf2);

    if (wp->f14 == 1) {
        PSMTXTrans(mtx, (f32)((s32)(-w1 * lbl_80cf49c0[0x14 / 4] + wp->f20) - 5), lbl_80cf49c0[0xf8 / 4], lbl_80cf49c0[0x04 / 4]);
    } else {
        PSMTXTrans(mtx, (f32)((s32)(-w1 * lbl_80cf49c0[0x14 / 4] + wp->f20) - 5), lbl_80cf49c0[0xfc / 4], lbl_80cf49c0[0x04 / 4]);
    }
    iconDispGxCol(mtx, 0x14, 0xb3, lbl_80cf48bc);

    sprintf(buf1, msgSearch(lbl_80cf48d4 + 0xd3));
    w = (f32)FontGetMessageWidthLine(buf1, &lines);
    lines++;
    windowDispGX_System(
        3,
        lbl_80cf49c0[0xdc / 4] + wp->f24,
        lbl_80cf49c0[0xe0 / 4],
        lbl_80cf49c0[0xe4 / 4],
        (f32)(lines <= 2 ? 0x8c : 0xa0),
        0xff
    );
    windowDispGX_System(
        3,
        lbl_80cf49c0[0xe8 / 4] + wp->f24,
        lbl_80cf49c0[0xec / 4],
        lbl_80cf49c0[0xf0 / 4],
        lbl_80cf49c0[0xf4 / 4],
        0xff
    );

    FontDrawStart();
    FontDrawColor(lbl_80cf48c0);
    FontDrawMessage((s32)(-w * lbl_80cf49c0[0x14 / 4] + wp->f24), 0x6d, buf1);

    sprintf(buf1, msgSearch(lbl_80cf48d4 + 0xaf), msgSearch(msgs.a[wp->f00]));
    sprintf(buf2, msgSearch(lbl_80cf48d4 + 0xc1), msgSearch(msgs.a[wp->f00]));

    FontDrawStart();
    FontDrawColor(wp->col1);
    FontDrawMessage((s32)(-w1 * lbl_80cf49c0[0x14 / 4] + wp->f24) + 0x14, -0x2c, buf1);

    FontDrawStart();
    FontDrawColor(wp->col2);
    FontDrawMessage((s32)(-w1 * lbl_80cf49c0[0x14 / 4] + wp->f24) + 0x14, -0x50, buf2);

    if (wp->f14 == 1) {
        PSMTXTrans(mtx, (f32)((s32)(-w1 * lbl_80cf49c0[0x14 / 4] + wp->f24) - 5), lbl_80cf49c0[0xf8 / 4], lbl_80cf49c0[0x04 / 4]);
    } else {
        PSMTXTrans(mtx, (f32)((s32)(-w1 * lbl_80cf49c0[0x14 / 4] + wp->f24) - 5), lbl_80cf49c0[0xfc / 4], lbl_80cf49c0[0x04 / 4]);
    }
    iconDispGxCol(mtx, 0x14, 0xb3, lbl_80cf48c4);
}

void func_80ca8800(Rel62744Work * wp, s32 val) {
    wp->f30 = val;
}

void func_80ca8808(Rel62744Work * wp, s32 val) {
    wp->f34 = val;
}

void func_80ca8810(Rel62744Work * wp, s32 val) {
    wp->f38 = val;
}

s32 func_80ca8818(TableEntry * table) {
    if (table == NULL) {
        return 0;
    }

    s32 sum = 0;
    TableEntry * p = table;
    while (p->key > 0) {
        sum += p->key;
        p++;
    }

    s32 r = irand(sum - 1);
    while (table->key > 0) {
        r -= table->key;
        if (r < 0) {
            break;
        }
        table++;
    }
    return table->val;
}

s32 func_80ca8898(TableEntry * table, s32 val) {
    if (table == NULL) {
        return 0;
    }

    while (table->key >= 0) {
        if (val <= table->key) {
            break;
        }
        table++;
    }
    return table->val;
}

}
