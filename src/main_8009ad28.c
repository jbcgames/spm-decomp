#include <common.h>

typedef struct {
    u16 flags;
    u8 pad02[0xa];
    void *userdata;
    void *mainFunc;
    const char *name;
} EffEntry8009ad28;

typedef struct {
    s32 state;
    f32 timer;
    f32 x;
    f32 y;
    f32 vx;
    f32 vy;
} PartA8009ad28;

typedef struct {
    s32 state;
    f32 timer;
    u8 pad08[0x8];
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1c;
} PartC8009ad28;

typedef struct {
    u8 pad00[0x4];
    s32 state;
    f32 timer;
    u8 pad0c[0x8];
    f32 f14;
    f32 f18;
    f32 f1c;
} PartF8009ad28;

typedef struct {
    s32 mode;
    f32 scale;
    u8 flag8;
    u8 pad09[0x3];
    f32 x;
    f32 y;
    f32 z;
    s32 unk18;
    s32 unk1c;
    void *animA;
    f32 lenA;
    s32 unk28;
    s32 unk2c;
    PartA8009ad28 partA[8];
    void *animB;
    f32 lenB;
    s32 unkF8;
    s32 unkFC;
    PartA8009ad28 partB[6];
    void *animC;
    f32 lenC;
    s32 unk198;
    u8 pad19c[0x4];
    void *animD1;
    void *animD2;
    f32 lenD1;
    f32 lenD2;
    s32 unk1b0;
    s32 unk1b4;
    s32 unk1b8;
    s32 unk1bc;
    u8 pad1c0[0x10];
    s32 unk1d0;
    u8 pad1d4[0x10];
    void *animE;
    f32 lenE;
    s32 unk1ec;
    s32 unk1f0;
    PartC8009ad28 partE[8];
    void *animF;
    f32 lenF;
    s32 unk2fc;
    s32 unk300;
    PartF8009ad28 partF[16];
    u8 flag504;
    u8 pad505[0x7];
    f32 f50c;
} Work8009ad28;

extern "C" {
EffEntry8009ad28 *effEntry(void);
void *__memAlloc(s32 heap, u32 size);
void func_8009b1b8(EffEntry8009ad28 *eff);
void *func_8005fc64(const char *a, const char *b);
s32 func_8005fe84(void *anim);
f32 frand(f32 max);

EffEntry8009ad28 *func_8009ad28(s32 mode, f32 x, f32 y, f32 z);
}

EffEntry8009ad28 *func_8009ad28(s32 mode, f32 x, f32 y, f32 z) {
    s32 i;
    EffEntry8009ad28 *eff = effEntry();
    eff->name = "jigen_darkness";
    Work8009ad28 *wp = (Work8009ad28 *)__memAlloc(4, sizeof(Work8009ad28));
    eff->userdata = wp;
    eff->mainFunc = (void *)func_8009b1b8;
    eff->flags |= 2;

    wp->mode = mode;
    wp->flag8 = 0;
    wp->scale = 3.0f;
    wp->x = x;
    wp->y = y;
    wp->z = z;
    wp->unk18 = 0;
    wp->unk1c = 0;

    wp->animA = func_8005fc64("jigen_derkness", "A");
    wp->lenA = (f32)func_8005fe84(wp->animA);
    wp->unk28 = 0;
    wp->unk2c = 0;
    for (i = 0; i < 8; i++) {
        wp->partA[i].state = 1;
        f32 len = wp->lenA;
        f32 rx = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
        f32 ry = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
        wp->partA[i].x = rx;
        wp->partA[i].y = ry;
        wp->partA[i].vx = -rx / len;
        wp->partA[i].vy = -ry / len;
        wp->partA[i].timer = (f32)(-i * 12);
    }

    wp->animB = func_8005fc64("jigen_derkness", "B");
    wp->lenB = (f32)func_8005fe84(wp->animB);
    wp->unkF8 = 0;
    wp->unkFC = 0;
    for (i = 0; i < 6; i++) {
        wp->partB[i].state = 1;
        f32 rx = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
        f32 ry = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
        wp->partB[i].x = rx;
        wp->partB[i].y = ry;
        wp->partB[i].vx = 0.0f;
        wp->partB[i].vy = 0.0f;
        wp->partB[i].timer = (f32)(-i * 16);
    }

    wp->animC = func_8005fc64("jigen_derkness", "C");
    wp->lenC = (f32)func_8005fe84(wp->animC);
    wp->unk198 = 0;
    wp->unk1b4 = 0;
    wp->unk1b0 = 0;
    wp->unk1b8 = 0;

    wp->animD1 = func_8005fc64("jigen_derkness", "D1");
    wp->animD2 = func_8005fc64("jigen_derkness", "D2");
    wp->lenD1 = (f32)func_8005fe84(wp->animD1);
    wp->lenD2 = (f32)func_8005fe84(wp->animD2);
    wp->unk1bc = 0;
    wp->unk1d0 = 0;

    wp->animE = func_8005fc64("jigen_derkness", "E");
    wp->lenE = (f32)func_8005fe84(wp->animE);
    wp->unk1f0 = 0;
    wp->unk1ec = 0;
    for (i = 0; i < 8; i++) {
        wp->partE[i].state = 0;
        wp->partE[i].f10 = 60.0f + frand(60.0f);
        wp->partE[i].f14 = -1.3f;
        wp->partE[i].f18 = frand(360.0f);
        wp->partE[i].f1c = -5.0f;
        wp->partE[i].timer = (f32)(-i * 10);
    }

    wp->animF = func_8005fc64("jigen_derkness", "F");
    wp->lenF = (f32)func_8005fe84(wp->animE);
    wp->unk2fc = 0;
    wp->unk300 = 0;
    for (i = 0; i < 16; i++) {
        wp->partF[i].state = 0;
        wp->partF[i].f14 = 5.0f + frand(30.0f);
        wp->partF[i].f18 = 6.0f + frand(8.0f);
        wp->partF[i].f1c = frand(360.0f);
        wp->partF[i].timer = 0.0f;
    }

    wp->flag504 = 0;
    wp->f50c = 0.0f;
    return eff;
}
