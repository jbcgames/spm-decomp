#include <common.h>

extern "C" {

typedef struct Entry801effa8 {
    u8 pad[0x18];
    u8 *mobj;
    u8 *npc;
} Entry801effa8;

typedef struct Work805ae9fc {
    u8 pad[8];
    Entry801effa8 entries[1];
} Work805ae9fc;

extern Work805ae9fc *lbl_805ae9fc;
extern void evtSetValue(u8 *evt, s32 expr, s32 val);

s32 func_801effa8(u8 *evt, s32 isFirstCall);

s32 func_801effa8(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    Entry801effa8 *e = &lbl_805ae9fc->entries[*(s32 *)(npc + 0x510)];
    s32 *args = *(s32 **)(evt + 0x14);

    (void)isFirstCall;
    if (e == NULL)
    {
        evtSetValue(evt, args[0], 0);
        return 2;
    }
    evtSetValue(evt, args[0], (s32)(e->mobj + 8));
    return 2;
}

} // extern "C"
