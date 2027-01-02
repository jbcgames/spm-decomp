#include <common.h>

extern "C" {

typedef struct Work805ae190 {
    s32 count;
    u8 *entries;
} Work805ae190;

extern Work805ae190 *lbl_805ae190;
extern void evtDeleteID(s32 id);
extern void hitDelete(u8 *name);
extern void effSoftDelete(void *eff);

s32 func_801e7cd8(u8 *evt, s32 isFirstCall);

s32 func_801e7cd8(u8 *evt, s32 isFirstCall)
{
    s32 j;
    u8 *entry;
    s32 i;
    u8 *npc = *(u8 **)(evt + 0x168);

    (void)isFirstCall;
    if (*(s32 *)(npc + 0x520) != 0)
    {
        evtDeleteID(*(s32 *)(npc + 0x520));
        *(s32 *)(npc + 0x520) = 0;
        entry = lbl_805ae190->entries;
        for (i = 0; i < lbl_805ae190->count; i++, entry += 0x220)
        {
            if (*(u16 *)(entry + 2) & 1U)
            {
                u8 *hit = entry + 0x2c;
                *(u16 *)(entry + 2) &= ~1U;
                for (j = 0; j < 4; j++, hit += 0x10)
                {
                    hitDelete(hit);
                }
                effSoftDelete(*(void **)(entry + 0x21c));
                *(void **)(entry + 0x21c) = NULL;
            }
        }
    }
    return 2;
}

} // extern "C"
