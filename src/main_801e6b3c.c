#include <common.h>

extern "C" {

typedef struct Work805ae190 {
    s32 count;
    u8 *entries;
} Work805ae190;

extern Work805ae190 *lbl_805ae190;
extern s32 evtGetValue(u8 *evt, s32 expr);
extern void hitDelete(u8 *name);
extern void effSoftDelete(void *eff);

static inline u8 *findEntry801e6b3c(s32 id)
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

s32 func_801e6b3c(u8 *evt, s32 isFirstCall);

s32 func_801e6b3c(u8 *evt, s32 isFirstCall)
{
    s32 id = evtGetValue(evt, *(s32 *)(*(u8 **)(evt + 0x14)));
    u8 *entry = findEntry801e6b3c(id);
    s32 i;
    u8 *hit;

    (void)isFirstCall;
    *(u16 *)(entry + 2) &= ~1U;
    hit = entry + 0x2c;
    for (i = 0; i < 4; i++, hit += 0x10)
    {
        hitDelete(hit);
    }
    effSoftDelete(*(void **)(entry + 0x21c));
    *(void **)(entry + 0x21c) = NULL;
    return 2;
}

} // extern "C"
