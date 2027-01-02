#include <common.h>

extern void func_801f0b7c(u8 *p, const char *s);
extern void func_801cc644(u8 *p);
extern void func_801ccf74(u8 *p);
extern void func_801cd404(u8 *p);

void func_801f0ce0(u8 *p);
void func_801f0ce0(u8 *p) { func_801f0b7c(p, "lct_face"); }

void func_801f0cec(u8 *p);
void func_801f0cec(u8 *p) { func_801f0b7c(p, "lct_fist_l"); }

void func_801f0cfc(u8 *p);
void func_801f0cfc(u8 *p) { func_801f0b7c(p, "lct_fist_r"); }

void func_801f0d0c(u8 *p);
void func_801f0d0c(u8 *p) { *(f32 *)(p + 0xb8) = 0.0f; func_801cc644(p); }

void func_801f0d18(u8 *p);
void func_801f0d18(u8 *p) { *(f32 *)(p + 0xb8) = 0.0f; func_801ccf74(p); }

void func_801f0d24(u8 *p);
void func_801f0d24(u8 *p) { *(f32 *)(p + 0xb8) = 0.0f; func_801cd404(p); }
