#include <common.h>
#include <wii/mtx.h>

extern "C" {

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 digits[6];
    f32 offsets[6];
    u8 pad3c[0x18];
    Vec3 pos;
    f32 f60;
} Entry64;

typedef struct {
    u8 pad00[0x98];
    s32 f98;
} EvtEntry613A4;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    u8 pad0c[0xc];
    s32 f18;
    u8 pad1c[0x14];
    s32 f30;
    s32 f34;
    s32 f38;
} Struct6178C;

extern const f32 lbl_80cf49c0[];
extern const f64 lbl_80cf4ac0[];
extern void * lbl_80e5f138;

void * memset(void * dst, s32 val, u32 size);
f64 pow(f64 x, f64 y);
EvtEntry613A4 * evtEntry(void * script, s32 prio, u8 flags);

void func_80ca6ca0(Entry64 * entries, Vec3 * pos, s32 val);
void func_80ca7048(s32 arg);
void func_80ca7088(Struct6178C * s, s32 a);

void func_80ca6ca0(Entry64 * entries, Vec3 * pos, s32 val) {
    s32 origVal = val;
    s32 j;
    Entry64 * e;
    s32 isNeg = 0;
    if (val < 0) {
        val -= val * 2;
        isNeg = 1;
    }

    s32 i;
    for (i = 0; i < 20; i++) {
        e = &entries[i];
        if (e->f08 <= 0) {
            break;
        }
    }
    if (i >= 20) {
        return;
    }

    memset(e, 0, sizeof(Entry64));
    e->f08 = 1;
    e->f00 = val;
    e->f04 = origVal;
    f32 x = pos->x;
    f32 y = pos->y;
    e->f60 = lbl_80cf49c0[1];
    e->pos.x = x;
    e->pos.z = pos->z;
    e->pos.y = y + lbl_80cf49c0[48];

    f32 w = lbl_80cf49c0[1];
    if (val < 0) {
        w = lbl_80cf49c0[9];
    }

    if (__fabs((f32)val) >= lbl_80cf49c0[49]) {
        w += lbl_80cf49c0[38];
    } else if (__fabs((f32)val) >= lbl_80cf49c0[12]) {
        w += lbl_80cf49c0[25];
    } else if (__fabs((f32)val) >= lbl_80cf49c0[41]) {
        w += lbl_80cf49c0[28];
    } else if (__fabs((f32)val) >= lbl_80cf49c0[19]) {
        w += lbl_80cf49c0[9];
    }

    e->pos.x += lbl_80cf49c0[50] * (lbl_80cf49c0[21] * w);

    s32 col = -1;
    e->digits[5] = -1;
    for (j = 4; j >= 0; j--) {
        s32 p = (s32)pow(lbl_80cf4ac0[1], (f64)j);
        e->digits[j] = (val % (p * 10)) / p;
        if (e->digits[j] > 0 && col < 0) {
            col = 0;
            if (isNeg) {
                e->digits[j + 1] = 10;
                e->offsets[j + 1] = lbl_80cf49c0[6] * (f32)col;
                col = 1;
            }
        }
        if (e->digits[j] == 0 && col < 0) {
            e->digits[j] = -1;
        } else {
            e->offsets[j] = lbl_80cf49c0[6] * (f32)col;
            col++;
        }
    }
}

void func_80ca7048(s32 arg) {
    EvtEntry613A4 * e = evtEntry(&lbl_80e5f138, 0, 0x20);
    e->f98 = arg;
}

void func_80ca7088(Struct6178C * s, s32 a) {
    s->f00 = a;
    s->f04 = 0;
    s->f08 = 0;
    s->f30 = 0;
    s->f34 = 0;
    s->f38 = 0;
    s->f18 = 0;
}

}
