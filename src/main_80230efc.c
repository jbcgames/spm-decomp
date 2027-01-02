#include <common.h>

extern void func_801cc150(u8 *, u8 *, s32, s32, s32, s32);
extern void func_801cc644(void);
extern void func_801ccf74(void);
extern void func_801cd404(void);

void func_80230efc(u8 *a, u8 *b);
void func_80230efc(u8 *a, u8 *b) {
    func_801cc150(a, b, 0, 0, *(s32 *)(b + 0x378), 0);
}

void func_80230f10(u8 *p);
void func_80230f10(u8 *p) {
    *(f32 *)(p + 8) = *(f32 *)(p + 0x2ac);
    *(f32 *)(p + 0xc) = *(f32 *)(p + 0x2b0);
    *(f32 *)(p + 0x10) = *(f32 *)(p + 0x2b4);
}

void func_80230f2c(u8 *p);
void func_80230f2c(u8 *p) {
    *(f32 *)(p + 8) = 0.5f * (*(f32 *)(p + 0x2ac) + *(f32 *)(p + 0x2bc));
    *(f32 *)(p + 0xc) = 0.5f * (*(f32 *)(p + 0x2b0) + *(f32 *)(p + 0x2c0));
    *(f32 *)(p + 0x10) = 0.5f * (*(f32 *)(p + 0x2b4) + *(f32 *)(p + 0x2c4));
}

void func_80230f70(void);
void func_80230f70(void) { func_801cc644(); }

void func_80230f74(void);
void func_80230f74(void) { func_801ccf74(); }

void func_80230f78(void);
void func_80230f78(void) { func_801cd404(); }
