#include <common.h>

extern "C" {

typedef struct Npc80235494 {
    s32 id;
    s32 field_4;
    u8 pad[0x508];
    s32 work[8];
} Npc80235494;

extern u8 *npcIdToPtr(s32 id);
extern u8 *npcGetPartById(u8 *npc, s32 partId);
extern void func_80235534(u8 *npc);

void func_80235494(Npc80235494 *npc);

void func_80235494(Npc80235494 *npc)
{
    s32 i;

    for (i = 1; i <= 3; i++)
    {
        u8 *other = npcIdToPtr(npc->work[i]);
        u8 *part;
        *(s32 *)(other + 0x51c) = npc->work[1];
        *(s32 *)(other + 0x520) = npc->work[2];
        *(s32 *)(other + 0x524) = npc->work[3];
        *(s32 *)(other + 0x528) = npc->field_4;
        *(void **)(other + 0x6ac) = (void *)func_80235534;
        part = npcGetPartById(other, 1);
        *(u32 *)(part + 0x2c) &= ~6U;
    }
}

} // extern "C"
