#include <common.h>

extern "C" {

typedef struct Vec3_6FEC {
    f32 x;
    f32 y;
    f32 z;
} Vec3_6FEC;

typedef struct Npc801F6FEC {
    u8 pad_00[0x8];
    u32 flags08;       // 0x08
    u8 pad_0c[0x3c];
    char name[0x454];  // 0x48
    s32 unk_49c;       // 0x49c
    u8 pad_4a0[0x74];
    s32 unk_514;       // 0x514
    u8 pad_518[0x4];
    s32 unk_51c;       // 0x51c
    u8 pad_520[0x8];
    s32 unk_528;       // 0x528
    u8 pad_52c[0x4];
    s32 unk_530;       // 0x530
    s32 unk_534;       // 0x534
    u8 pad_538[0x210];
} Npc801F6FEC; // size 0x748

// Fix pos offset at 0x2a0 by defining exact struct
typedef struct Npc801F6FEC_Full {
    u8 pad_00[0x8];
    u32 flags08;       // 0x08
    u8 pad_0c[0x3c];
    char name[0x258];  // 0x48
    Vec3_6FEC pos;     // 0x2a0
    u8 pad_2ac[0x1f0];
    s32 unk_49c;       // 0x49c
    u8 pad_4a0[0x74];
    s32 unk_514;       // 0x514
    u8 pad_518[0x4];
    s32 unk_51c;       // 0x51c
    u8 pad_520[0x8];
    s32 unk_528;       // 0x528
    u8 pad_52c[0x4];
    s32 unk_530;       // 0x530
    s32 unk_534;       // 0x534
    u8 pad_538[0x210];
} Npc801F6FEC_Full; // size 0x748

typedef struct NpcWork801F6FEC {
    u8 pad_00[0x4];
    s32 num;                 // 0x04
    Npc801F6FEC_Full * npcs; // 0x08
} NpcWork801F6FEC;

typedef struct Evt801F6FEC {
    u8 pad_00[0x14];
    s32 * pCurData;          // 0x14
    u8 pad_18[0x150];
    Npc801F6FEC_Full * npc;  // 0x168
} Evt801F6FEC;

extern NpcWork801F6FEC * npcGetWorkPtr(void);
extern s32 strcmp(const char * a, const char * b);
extern s32 rand(void);
extern void evtSetValue(Evt801F6FEC * evt, s32 expr, s32 val);

extern const char * const _pad_str_801f6fec = "moyou";

s32 func_801f6fec(Evt801F6FEC * evt);

s32 func_801f6fec(Evt801F6FEC * evt) {
    s32 num;
    s32 * args = evt->pCurData;
    NpcWork801F6FEC * wp = npcGetWorkPtr();
    Npc801F6FEC_Full * self = evt->npc;
    num = wp->num;
    Npc801F6FEC_Full * base = wp->npcs;
    Npc801F6FEC_Full * head = base;
    s32 changed = 0;
    s32 i;

    for (i = 0; i < num; i++, head++) {
        if ((head->flags08 & 1) && strcmp(head->name, "e_geso") == 0 && head->unk_49c == 0x13d && head->unk_514 == 0) {
            break;
        }
    }

    Npc801F6FEC_Full * cur = base;
    for (i = 0; i < num; i++, cur++) {
        if ((cur->flags08 & 1) && strcmp(cur->name, "e_geso") == 0 && cur->unk_49c == 0x13d && cur->unk_514 != 2 && cur->unk_528 != 2) {
            break;
        }
    }

    if (i >= num) {
        if (self == head) {
            if (head->unk_530 >= 3) {
                Npc801F6FEC_Full * list[80];
                head->unk_530 = 0;
                changed = 1;
                s32 count = 0;
                Npc801F6FEC_Full * p = wp->npcs;
                s32 n = wp->num;
                for (s32 j = 0; j < n; j++, p++) {
                    if ((head->flags08 & 1) && strcmp(p->name, "e_geso") == 0 && p->unk_49c == 0x13d && p->unk_514 == 1) {
                        list[count++] = p;
                    }
                }
                Npc801F6FEC_Full * pick = list[rand() % count];
                Vec3_6FEC tmp = pick->pos;
                pick->pos = head->pos;
                head->pos = tmp;
            }
        } else {
            if (head->unk_534 != self->unk_51c) {
                head->unk_534 = self->unk_51c;
                if (head->unk_530 < 3) {
                    head->unk_530++;
                    changed = 1;
                }
            }
        }
    }

    if (changed != 0) {
        evtSetValue(evt, args[0], 1);
    } else {
        evtSetValue(evt, args[0], 0);
    }

    return 2;
}

}
