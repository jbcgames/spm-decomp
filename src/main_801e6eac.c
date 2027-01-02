#include <common.h>

extern "C" {

typedef struct Work805ae190 {
    s32 count;
    u8 *entries;
} Work805ae190;

extern Work805ae190 *lbl_805ae190;
extern s32 evtGetValue(u8 *evt, s32 expr);

static inline u8 *findEntry801e6eac(s32 id)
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

s32 func_801e6eac(u8 *evt, s32 isFirstCall);

s32 func_801e6eac(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    s32 id = evtGetValue(evt, args[0]);
    s32 val = evtGetValue(evt, args[1]);
    u8 *entry = findEntry801e6eac(id);

    (void)isFirstCall;
    if (entry != NULL)
    {
        *(s8 *)(entry + 1) = (s8)val;
    }
    return 2;
}

} // extern "C"
