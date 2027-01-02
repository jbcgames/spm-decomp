#include <common.h>

extern void func_801cc644(u8 *p);
extern void func_801ccf74(u8 *p);
extern void func_801cd404(u8 *p);

void func_802016e4(u8 *p);
void func_802016e4(u8 *p) { *(f32 *)(p + 0x470) = 1.0f; func_801cc644(p); }

void func_802016f0(u8 *p);
void func_802016f0(u8 *p) { *(f32 *)(p + 0x470) = 1.0f; func_801ccf74(p); }

void func_802016fc(u8 *p);
void func_802016fc(u8 *p) { *(f32 *)(p + 0x470) = 1.0f; func_801cd404(p); }
