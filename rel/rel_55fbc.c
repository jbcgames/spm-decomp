#include <common.h>
#include <spm/system.h>

extern "C" {
void *memset(void *, int, u32);

typedef struct {
    s32 id;          // 0x00
    Vec3 pos0;       // 0x04 (0x58)
    Vec3 pos1;       // 0x10 (0x64)
    Vec3 targetPos;  // 0x1c (0x70)
    u8 pad_28[0x0c]; // 0x28
    s32 type;        // 0x34 (0x88)
    s32 gridIdx;     // 0x38 (0x8c)
    Vec3 rot;        // 0x3c (0x90)
    u8 pad_48[0x0c]; // 0x48
    s32 unk_54;      // 0x54 (0xa8)
    s32 bonusId;     // 0x58 (0xac)
    u8 pad_5c[0x08]; // 0x5c
} CardEntry; // size 0x64

typedef struct {
    s32 id;          // 0x00 (0x824)
    s32 type;        // 0x04 (0x828)
    u8 pad_08[0x28]; // 0x08
    Vec3 scale;      // 0x30 (0x854)
    s32 cardId;      // 0x3c (0x860)
    u32 flags;       // 0x40 (0x864)
    void *unk_44;    // 0x44 (0x868)
    u8 pad_48[0x18]; // 0x48
} BonusItem; // size 0x60

typedef struct {
    u8 pad_00[0x48];
    s32 cardCount;        // 0x48
    s32 nextCardCount;    // 0x4c
    s32 unk_50;           // 0x50
    CardEntry cards[20];  // 0x54 .. 0x824 (20 * 0x64 = 0x7d0)
    BonusItem bonus[2];   // 0x824 .. 0x8e4
    u8 pad_8e4[0x250];
    s32 stage;            // 0xb34
    u8 pad_b38[0x960];
    s32 stageCounts[32];  // 0x1498
} CardGameWork;

typedef struct {
    s32 stage;
    s32 prob;
} StageProbEntry;

extern CardGameWork *lbl_80f65bcc;
extern const f32 lbl_80cf2810[];
extern const char lbl_80cf25bc[];
extern Vec3 lbl_80e58a68;
extern u8 lbl_80e58a78[];
extern u8 lbl_80e58a88[];

s32 func_80c9d0f8(s32 count);
s32 func_80ca8898(StageProbEntry *table, s32 stage);

#define F(off) (lbl_80cf2810[(off) / 4])

static inline void spawnCard(s32 type) {
    CardEntry *card;
    s32 i;
    for (i = 0; i < 20; i++) {
        card = &lbl_80f65bcc->cards[i];
        if (card->type < 0) {
            break;
        }
    }
    if (i >= 20) {
        __assert2(lbl_80cf25bc + 0x19f, 0x8ef, lbl_80cf25bc + 0x1d2, lbl_80cf25bc + 0x1e7);
    }
    card->type = type;
    card->id = i;
    Vec3 rot = lbl_80e58a68;
    card->rot = rot;
    card->unk_54 = 0;
}

static inline CardEntry *getCardById(s32 id) {
    CardEntry *card = lbl_80f65bcc->cards;
    for (s32 i = 0; i < 20; i++) {
        if (card->type != -1 && card->id == id) {
            return card;
        }
        card++;
    }
    return NULL;
}

void func_80c9b8b8(void);
void func_80c9b8b8(void) {
    s32 i, j;
    for (i = 0; i < 20; i++) {
        if (lbl_80f65bcc->cards[i].type >= 0) {
            lbl_80f65bcc->cards[i].type = -1;
        }
    }

    lbl_80f65bcc->cardCount = lbl_80f65bcc->nextCardCount;

    s32 pool[13];
    s32 picked[13];
    memset(picked, -1, sizeof(picked));
    for (i = 0; i < 13; i++) {
        pool[i] = i;
        picked[i] = -1;
    }

    for (i = 0; i < lbl_80f65bcc->cardCount / 2; i++) {
        s32 idx;
        do {
            s32 ok;
            do {
                ok = 1;
                idx = irand(12);
                for (j = 0; j < i; j++) {
                    if (picked[j] == pool[idx]) {
                        ok = 0;
                        break;
                    }
                }
            } while (!ok);
            picked[i] = pool[idx];
        } while (picked[i] == -1);
        pool[idx] = -1;
    }

    for (i = 0; i < lbl_80f65bcc->cardCount / 2; i++) {
        spawnCard(picked[i]);
        spawnCard(picked[i]);
    }

    for (i = 0; i < lbl_80f65bcc->cardCount; i++) {
        CardEntry *card = &lbl_80f65bcc->cards[i];
        s32 ok;
        do {
            ok = 1;
            s32 pos = irand(23);
            for (j = 0; j < i; j++) {
                if (pos == lbl_80f65bcc->cards[j].gridIdx) {
                    ok = 0;
                    break;
                }
            }
            card->gridIdx = pos;
        } while (!ok);

        card->targetPos.x = (F(0xb0) * (f32)(card->gridIdx % 6) - F(0xb4)) + frand(F(0xb8)) - F(0xbc);
        card->targetPos.y = (F(0xb0) * (f32)(card->gridIdx / 6) + frand(F(0xb8)) - F(0xbc)) - F(0x20);
        card->targetPos.z = F(0xc0) * (f32)i + F(0x6c);

        card->pos0 = (Vec3){ -400.0f, 90.0f, F(0xc0) * (f32)i + F(0x6c) };
        card->pos1 = (Vec3){ -400.0f, 90.0f, F(0xc0) * (f32)i + F(0x6c) };
    }

    lbl_80f65bcc->nextCardCount = lbl_80f65bcc->stageCounts[lbl_80f65bcc->stage];
    lbl_80f65bcc->unk_50 = func_80c9d0f8(lbl_80f65bcc->nextCardCount);

    s32 bonusIdx = 0;
    for (i = 0; i < 2; i++) {
        BonusItem *b = &lbl_80f65bcc->bonus[i];
        memset(b, 0, sizeof(BonusItem));
        b->type = -1;
        b->id = i + 1;
        b->scale = (Vec3){ 0.0f, 0.0f, 2.0f };
    }

    {
        s32 stage = lbl_80f65bcc->stage;
        StageProbEntry tbl[6] = {
            { 1, 100 }, { 10, 60 }, { 20, 50 }, { 29, 40 }, { 30, 30 }, { -1, -1 }
        };
        s32 prob = func_80ca8898(tbl, stage);
        if (irand(99) < prob) {
            BonusItem *b = &lbl_80f65bcc->bonus[0];
            s32 idx;
            do {
                idx = irand(lbl_80f65bcc->cardCount - 1);
            } while (lbl_80f65bcc->cards[idx].bonusId > 0);
            b->cardId = lbl_80f65bcc->cards[idx].id;
            if (getCardById(b->cardId) != NULL) {
                b->flags |= 3;
                b->type = 0;
                getCardById(b->cardId)->bonusId = b->id;
                b->unk_44 = lbl_80e58a78;
                bonusIdx = 1;
            }
        }
    }

    {
        s32 stage = lbl_80f65bcc->stage;
        StageProbEntry tbl[6] = {
            { 1, 100 }, { 10, 40 }, { 20, 30 }, { 29, 20 }, { 30, 10 }, { -1, -1 }
        };
        s32 prob = func_80ca8898(tbl, stage);
        if (irand(99) < prob) {
            BonusItem *b = &lbl_80f65bcc->bonus[bonusIdx];
            s32 idx;
            do {
                idx = irand(lbl_80f65bcc->cardCount - 1);
            } while (lbl_80f65bcc->cards[idx].bonusId > 0);
            b->cardId = lbl_80f65bcc->cards[idx].id;
            if (getCardById(b->cardId) != NULL) {
                b->flags |= 3;
                b->type = 1;
                getCardById(b->cardId)->bonusId = b->id;
                b->unk_44 = lbl_80e58a88;
            }
        }
    }
}

}
