#include <common.h>

extern "C" {

typedef struct Work805ae190 {
    s32 count;
    u8 *entries;
} Work805ae190;

extern Work805ae190 *lbl_805ae190;
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 func_801e717c(u8 *entry);

s32 func_801e7384(u8 *evt, s32 isFirstCall);

s32 func_801e7384(u8 *evt, s32 isFirstCall)
{
    s32 outVar = *(s32 *)(*(u8 **)(evt + 0x14));
    s32 i;
    u8 *entry;

    (void)isFirstCall;
    evtSetValue(evt, outVar, 0);
    entry = lbl_805ae190->entries;
    for (i = 0; i < lbl_805ae190->count; i++, entry += 0x220)
    {
        if ((*(u16 *)(entry + 2) & 1U) && func_801e717c(entry))
        {
            evtSetValue(evt, outVar, 1);
            return 2;
        }
    }
    return 2;
}

} // extern "C"
