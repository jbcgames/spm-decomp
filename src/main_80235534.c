#include <common.h>

extern "C" {

typedef struct Npc80235534 {
    s32 id;
    u8 pad0[4];
    u32 flags;
    u8 pad1[0x504];
    s32 work[8];
} Npc80235534;

extern Npc80235534 *npcIdToPtr(s32 id);
extern u8 *npcGetWorkPtr(void);

void func_80235534(Npc80235534 *npc);

void func_80235534(Npc80235534 *npc)
{
    s32 i;
    s32 idx;

    for (i = 3; i <= 5; i++)
    {
        Npc80235534 *other = npcIdToPtr(npc->work[i]);
        if (other != NULL && (other->flags & 0x80000000U) == 0 && other->id != npc->id)
        {
            return;
        }
    }
    idx = npc->work[6];
    if (idx >= 1)
    {
        u8 *wp = npcGetWorkPtr();
        *(u32 *)(wp + 0x730 + (idx / 32) * 4) |= (1U << (idx % 32));
    }
}

} // extern "C"
