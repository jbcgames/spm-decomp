#define dispEntry _unused_dispEntry
#define iconDispGxCol _unused_iconDispGxCol
#define iconNumberDispGx _unused_iconNumberDispGx
#define PSMTXTrans _unused_PSMTXTrans
#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXConcat _unused_PSMTXConcat
#define PSMTXScale _unused_PSMTXScale
#define memset _unused_memset

#include <common.h>
#include <wii/mtx.h>
#include <wii/gx.h>

#undef dispEntry
#undef iconDispGxCol
#undef iconNumberDispGx
#undef PSMTXTrans
#undef PSMTXRotRad
#undef PSMTXConcat
#undef PSMTXScale
#undef memset

typedef struct {
    s32 state;
    u8 pad_04[0x30];
} GaugeItem5E10C;

typedef struct {
    s32 type;
    s32 count;
    s32 max;
    GaugeItem5E10C items[10];
} Gauge5E10C;

typedef struct {
    s32 targetScore;
    s32 dispScore;
    Vec3 pos;
    u32 flags;
    s32 diff;
} ScoreDisp5E10C;

typedef struct {
    Vec3 pos;
    s32 num;
} NumDisp5E10C;

typedef struct {
    u8 pad_00[0x8];
    s32 language;
} Gp5E10C;

extern "C" {
extern f32 lbl_80cf49c0[];
extern Gp5E10C * gp;

void * memset(void * dst, s32 val, u32 size);
void dispEntry(s32 camId, s32 renderMode, f32 order, void * cb, void * param);
void func_80ca35c8(Gauge5E10C * g, GaugeItem5E10C * item, f32 dt);
void func_80ca2f84(s32 camId, void * param);
void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void PSMTXScale(Mtx34 m, f32 x, f32 y, f32 z);
void iconDispGxCol(Mtx34 m, s32 flags, s32 iconId, GXColor col);
void iconNumberDispGx(Mtx34 m, s32 num, s32 digits, s32 mode, GXColor col, s32 flags);

void func_80ca3a08(Gauge5E10C * g, f32 dt);
void func_80ca3aa0(Gauge5E10C * g);
void func_80ca3af0(Gauge5E10C * g);
s32 func_80ca3b4c(Gauge5E10C * g);
s32 func_80ca3b54(Gauge5E10C * g);
void func_80ca3b5c(ScoreDisp5E10C * s);
void func_80ca3bd0(ScoreDisp5E10C * s, u32 flags);
void func_80ca3c50(ScoreDisp5E10C * s, f32 dt);
void func_80ca3d98(ScoreDisp5E10C * s, s32 delta);
void func_80ca3dc4(ScoreDisp5E10C * s, s32 val);
void func_80ca3dec(s32 camId, ScoreDisp5E10C * s);
void func_80ca402c(Vec3 * pos, s32 num);
void func_80ca4338(NumDisp5E10C * n, Vec3 pos);
void func_80ca435c(s32 camId, NumDisp5E10C * n);
void func_80ca4368(s32 camId, s32 num);
}

void func_80ca3a08(Gauge5E10C * g, f32 dt) {
    s32 i;
    for (i = 0; i < 10; i++) {
        func_80ca35c8(g, &g->items[i], dt);
    }
    dispEntry(11, 4, lbl_80cf49c0[12], (void *)func_80ca2f84, g);
}

void func_80ca3aa0(Gauge5E10C * g) {
    if (g->count > 0) {
        if (g->type == 0) {
            g->count--;
            g->items[g->count].state = 0x300;
        } else {
            g->count--;
            g->items[g->count].state = 0x500;
        }
    }
}

void func_80ca3af0(Gauge5E10C * g) {
    if (g->count < g->max) {
        if (g->type == 0) {
            g->items[g->count].state = 0x100;
            g->count++;
        } else {
            g->items[g->count].state = 0x400;
            g->count++;
        }
    }
}

s32 func_80ca3b4c(Gauge5E10C * g) {
    return g->count;
}

s32 func_80ca3b54(Gauge5E10C * g) {
    return g->max;
}

void func_80ca3b5c(ScoreDisp5E10C * s) {
    memset(s, 0, sizeof(ScoreDisp5E10C));
    {
        Vec3 defPos = { -190.0f, 150.0f, 0.0f };
        s->pos = defPos;
    }
    s->targetScore = 0;
    s->flags = 0;
}

void func_80ca3bd0(ScoreDisp5E10C * s, u32 flags) {
    memset(s, 0, sizeof(ScoreDisp5E10C));
    {
        Vec3 defPos = { -190.0f, 150.0f, 0.0f };
        s->pos = defPos;
    }
    s->targetScore = 0;
    s->flags = flags;
}

void func_80ca3c50(ScoreDisp5E10C * s, f32 dt) {
    if (s->flags & 1) {
        if (s->dispScore < s->targetScore) {
            s32 step = ((s32)((f32)s->diff * dt) + 9) / 10 * 10;
            s->dispScore += step;
            if (s->dispScore > s->targetScore) {
                s->dispScore = s->targetScore;
            }
        } else if (s->dispScore > s->targetScore) {
            f32 d = (f32)s->diff * dt;
            s32 step = -(((s32)__fabs(d) + 9) / 10) * 10;
            s->dispScore += step;
            if (s->dispScore < s->targetScore) {
                s->dispScore = s->targetScore;
            }
        }
    } else {
        s->dispScore = s->targetScore;
    }
    dispEntry(11, 4, lbl_80cf49c0[1], (void *)func_80ca3dec, s);
}

void func_80ca3d98(ScoreDisp5E10C * s, s32 delta) {
    s->targetScore += delta;
    if (s->targetScore < 0) {
        s->targetScore = 0;
    }
    s->diff = s->targetScore - s->dispScore;
}

void func_80ca3dc4(ScoreDisp5E10C * s, s32 val) {
    s->targetScore = val;
    if (s->targetScore < 0) {
        s->targetScore = 0;
    }
    s->diff = s->targetScore - s->dispScore;
}

void func_80ca3dec(s32 camId, ScoreDisp5E10C * s) {
    Mtx34 trans;
    Mtx34 rot;
    Mtx34 mtx;
    GXColor col1 = { 0xff, 0xff, 0xff, 0xff };
    GXColor col2 = { 0xff, 0xff, 0xff, 0x80 };

    (void)camId;
    PSMTXTrans(trans, s->pos.x, s->pos.y, s->pos.z);
    iconDispGxCol(trans, 0x10, 0x192, col1);
    iconDispGxCol(trans, 0x10, 0x193, col2);

    {
        u16 icons[8] = { 0x173, 0x177, 0x177, 0x17b, 0x17f, 0x183, 0x187, 0x177 };
        switch (gp->language) {
            case 0:
            case 1:
                PSMTXTrans(trans, s->pos.x - lbl_80cf49c0[13], lbl_80cf49c0[14] + s->pos.y, lbl_80cf49c0[15] + s->pos.z);
                break;
            default:
                PSMTXTrans(trans, (s->pos.x - lbl_80cf49c0[13]) - lbl_80cf49c0[16], lbl_80cf49c0[16] + (lbl_80cf49c0[14] + s->pos.y), lbl_80cf49c0[15] + s->pos.z);
                break;
        }
        PSMTXRotRad(rot, 'z', lbl_80cf49c0[17]);
        PSMTXConcat(trans, rot, mtx);
        iconDispGxCol(mtx, 0x10, icons[gp->language], col1);
    }

    PSMTXTrans(trans, lbl_80cf49c0[18] + s->pos.x, lbl_80cf49c0[19] + s->pos.y, s->pos.z);
    iconNumberDispGx(trans, s->dispScore, 7, 3, col1, 0x40000);
}

void func_80ca402c(Vec3 * pos, s32 num) {
    Mtx34 trans;
    Mtx34 scale;
    Mtx34 rot;
    Mtx34 mtx;
    GXColor col1 = { 0xff, 0xff, 0xff, 0xff };
    GXColor col2 = { 0xff, 0xff, 0xff, 0x80 };

    PSMTXTrans(trans, pos->x, pos->y, pos->z);
    iconDispGxCol(trans, 0x10, 0x194, col1);
    iconDispGxCol(trans, 0x10, 0x195, col2);

    {
        u16 icons[8] = { 0x175, 0x179, 0x179, 0x17d, 0x181, 0x185, 0x189, 0x179 };
        switch (gp->language) {
            case 0:
            case 1:
                PSMTXTrans(trans, pos->x - lbl_80cf49c0[20], lbl_80cf49c0[14] + pos->y, lbl_80cf49c0[15] + pos->z);
                break;
            default:
                PSMTXTrans(trans, (pos->x - lbl_80cf49c0[20]) - lbl_80cf49c0[16], lbl_80cf49c0[16] + (lbl_80cf49c0[14] + pos->y), lbl_80cf49c0[15] + pos->z);
                break;
        }
        PSMTXRotRad(rot, 'z', lbl_80cf49c0[17]);
        PSMTXConcat(trans, rot, mtx);
        iconDispGxCol(mtx, 0x10, icons[gp->language], col1);
    }

    if (num < 10) {
        PSMTXTrans(trans, pos->x, lbl_80cf49c0[19] + pos->y, pos->z);
        iconNumberDispGx(trans, num, 1, 0, col1, 0x30000);
    } else if (num < 100) {
        PSMTXTrans(trans, lbl_80cf49c0[19] + pos->x, lbl_80cf49c0[19] + pos->y, pos->z);
        iconNumberDispGx(trans, num, 2, 0, col1, 0x30000);
    } else {
        PSMTXTrans(trans, lbl_80cf49c0[21] + pos->x, lbl_80cf49c0[22] + pos->y, pos->z);
        PSMTXScale(scale, lbl_80cf49c0[23], lbl_80cf49c0[23], lbl_80cf49c0[9]);
        PSMTXConcat(trans, scale, trans);
        iconNumberDispGx(trans, num, 3, 0, col1, 0x30000);
    }
}

void func_80ca4338(NumDisp5E10C * n, Vec3 pos) {
    n->pos = pos;
    n->num = 0;
}

void func_80ca435c(s32 camId, NumDisp5E10C * n) {
    (void)camId;
    func_80ca402c(&n->pos, n->num);
}

void func_80ca4368(s32 camId, s32 num) {
    Vec3 pos = { 50.0f, 150.0f, 0.0f };
    (void)camId;
    func_80ca402c(&pos, num);
}
