#include <common.h>

extern "C" {

extern u8 *lbl_805ae9f8;
extern void evtDeleteID(s32 id);
extern void __memFree(s32 heap, void *p);

void func_801e886c(void);

void func_801e886c(void)
{
    evtDeleteID(*(s32 *)(lbl_805ae9f8 + 4));
    __memFree(1, lbl_805ae9f8);
    lbl_805ae9f8 = NULL;
}

} // extern "C"
