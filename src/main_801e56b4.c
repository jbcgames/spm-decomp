#include <common.h>

extern "C" {

typedef struct Work805ae190 {
    s32 count;
    u8 *entries;
} Work805ae190;

extern Work805ae190 *lbl_805ae190;
extern void *memset(void *dst, s32 val, u32 size);
extern void *__memAlloc(s32 heap, s32 size);

s32 func_801e56b4(u8 *evt, s32 isFirstCall);

s32 func_801e56b4(u8 *evt, s32 isFirstCall)
{
    (void)evt;
    (void)isFirstCall;
    memset(lbl_805ae190, 0, sizeof(Work805ae190));
    lbl_805ae190->count = 0x20;
    lbl_805ae190->entries = (u8 *)__memAlloc(1, lbl_805ae190->count * 0x220);
    memset(lbl_805ae190->entries, 0, (u32)(lbl_805ae190->count * 0x220));
    return 2;
}

} // extern "C"
