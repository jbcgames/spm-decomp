#include <common.h>

extern void func_801fa610(void);

s32 func_801fa668(u8 *evt);
s32 func_801fa668(u8 *evt) { u8 *n = *(u8 **)(evt + 0x168); *(f32 *)(n + 0x1a8) = 0.2f; *(void **)(n + 0x288) = (void *)func_801fa610; return 2; }

