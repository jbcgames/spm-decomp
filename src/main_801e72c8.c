#include <common.h>

extern "C" {

typedef struct Work805ae190 {
    s32 count;
    u8 *entries;
} Work805ae190;

extern Work805ae190 *lbl_805ae190;
extern s32 evtGetValue(u8 *evt, s32 expr);
extern void evtSetValue(u8 *evt, s32 expr, s32 val);
extern s32 func_801e717c(u8 *entry);

static inline u8 *findEntry801e72c8(s32 id)
{
    Work805ae190 *wp = lbl_805ae190;
    u8 *entry = wp->entries;
    s32 i;
    for (i = 0; i < wp->count; i++, entry += 0x220)
    {
        if ((*(u16 *)(entry + 2) & 1U) && *(s8 *)entry == id)
        {
            return entry;
        }
    }
    return NULL;
}

s32 func_801e72c8(u8 *evt, s32 isFirstCall);

s32 func_801e72c8(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 id = evtGetValue(evt, args[0]);
    s32 outVar = args[1];
    u8 *entry = findEntry801e72c8(id);

    (void)isFirstCall;
    if (func_801e717c(entry))
    {
        evtSetValue(evt, outVar, 1);
    }
    else
    {
        evtSetValue(evt, outVar, 0);
    }
    return 2;
}

} // extern "C"
