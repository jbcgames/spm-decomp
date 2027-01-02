#include <common.h>
#include <spm/system.h>

extern "C" {
void *memset(void *, int, u32);

typedef struct {
    f32 time;
    s32 type;
    f32 speed;
} GuraSpawnEntry;

typedef struct {
    u8 pad_00[0x0c];
    f32 baseTime;
    u8 pad_10[0x5c54];
    GuraSpawnEntry entries[256];
    u8 pad_6864[0x918];
    s32 round;
    s32 life;
    u8 pad_7184[0xb0];
    s32 bonusCooldown;
} GuraWork;

typedef struct {
    f32 minTime;
    f32 maxTime;
    s32 type;
    s32 count;
    s32 prob;
} GuraWaveDef;

typedef struct {
    s32 weight;
    s32 value;
} GuraRandEntry;

extern GuraWork *lbl_80f65bbc;
extern GuraWaveDef lbl_80e58048[];
extern const f32 lbl_80cf2248[];
extern const f64 lbl_80cf2398[];
extern const char lbl_80cf1e34[];

s32 func_80ca8818(GuraRandEntry *table);

#define F(off) (lbl_80cf2248[(off) / 4])
#define D(off) (lbl_80cf2398[(off) / 8])

static inline f32 getSpeedRate(s32 round) {
    f32 tbl[20] = {
        80.0f, 90.0f, 100.0f, 110.0f, 115.0f, 120.0f, 125.0f, 130.0f, 135.0f, 138.0f,
        141.0f, 144.0f, 147.0f, 150.0f, 152.0f, 154.0f, 156.0f, 158.0f, 160.0f, 170.0f
    };
    if (round >= 20) {
        return F(0xec);
    }
    return F(0x108) * tbl[round];
}

static inline f32 calcSpeed(s32 type) {
    GuraWork *wp = lbl_80f65bbc;
    s32 round = wp->round;
    f32 spd;
    if (round >= 20) {
        spd = F(0xec);
    } else {
        spd = F(0x6c) * getSpeedRate(round);
        s32 life = wp->life;
        if (life >= 2) {
            spd += (f32)life * (F(0x38) * (F(0x10c) - (f32)(round + 1)));
        }
        if (type == 1) {
            spd *= F(0x110);
        }
        if (spd > F(0xec)) {
            spd = F(0xec);
        }
    }
    return spd;
}

void func_80c94268(void);
void func_80c94268(void) {
    GuraSpawnEntry *entry = lbl_80f65bbc->entries;
    s32 entryCount = 0;
    GuraWaveDef *def = lbl_80e58048;
    s32 i;
    s32 type;
    s32 bonusFlag = 0;
    s32 cnt;

    if (lbl_80f65bbc->bonusCooldown > 0) {
        lbl_80f65bbc->bonusCooldown--;
    } else if (irand(99) >= 90) {
        bonusFlag = 1;
        lbl_80f65bbc->bonusCooldown = 2;
    }

    memset(entry, 0, 0xc00);

    f32 totalCount = F(0x0c);
    if (def->count != 0)
    while ((cnt = def->count) != 0) {
        type = def->type;
        totalCount += (f32)cnt;
        f32 tmpProb;
        if (type < 7 && type >= 4) { tmpProb = 0.0f; }
        for (i = 0; i < cnt; i++) {
            f32 prob = (f32)def->prob;
            if (type >= 7 || type < 4) {
                if (bonusFlag) {
                    prob += F(0x78) - F(0xa4) * (f32)(lbl_80f65bbc->round + 1);
                }
                prob += F(0xa4) * (f32)lbl_80f65bbc->round;
                if (lbl_80f65bbc->life >= 2) {
                    f64 a = D(0x10) - D(0x18) * (f64)(lbl_80f65bbc->round + 1); prob = (f32)((f64)prob + a * (f64)(lbl_80f65bbc->life - 1));
                }
            }
            if ((f32)irand(99) < prob) {
                entry->time = lbl_80f65bbc->baseTime + (def->minTime + frand(def->maxTime - def->minTime));
                entry->type = type;
                entry->speed = calcSpeed(type);
                entryCount++;
                entry++;
                if (entryCount >= 256) {
                    __assert2(lbl_80cf1e34 + 0x2ea, 0xa50, lbl_80cf1e34 + 0x2f3, lbl_80cf1e34 + 0x30d);
                }
            }
        }
        def++;
    }

    s32 items[15];
    GuraRandEntry t0[4] = { { 90, 0 }, { 8, 1 }, { 2, 2 }, { 0, 0 } };
    GuraRandEntry t1[3] = { { 60, 0 }, { 40, 1 }, { 0, 0 } };
    GuraRandEntry t2[3] = { { 80, 0 }, { 20, 1 }, { 0, 0 } };
    GuraRandEntry t3[6] = { { 5, 0 }, { 25, 1 }, { 30, 2 }, { 20, 3 }, { 20, 4 }, { 0, 0 } };
    GuraRandEntry t4[5] = { { 20, 0 }, { 35, 1 }, { 35, 2 }, { 10, 3 }, { 0, 0 } };
    GuraRandEntry t5[5] = { { 30, 0 }, { 35, 1 }, { 25, 2 }, { 10, 3 }, { 0, 0 } };
    GuraRandEntry t6[5] = { { 50, 0 }, { 35, 1 }, { 10, 2 }, { 5, 3 }, { 0, 0 } };

    s32 n7 = func_80ca8818(t0);
    s32 n9, n8;
    switch (lbl_80f65bbc->life) {
        case 0:
        case 1:
            n9 = func_80ca8818(t1);
            n8 = func_80ca8818(t3);
            break;
        case 2:
            n9 = func_80ca8818(t2);
            n8 = func_80ca8818(t4);
            break;
        case 3:
            n9 = func_80ca8818(t2);
            n8 = func_80ca8818(t5);
            break;
        default:
            n9 = func_80ca8818(t2);
            n8 = func_80ca8818(t6);
            break;
    }

    totalCount += F(0xd4);
    for (s32 i = 0; i < 15; i++) {
        items[i] = -1;
    }
    s32 itemCount = 0;
    for (s32 i = 0; i < n7; i++) {
        items[itemCount] = 7;
        itemCount++;
    }
    for (s32 i = 0; i < n9; i++) {
        items[itemCount] = 9;
        itemCount++;
    }
    for (s32 i = 0; i < n8; i++) {
        items[itemCount] = 8;
        itemCount++;
    }

    for (i = 0; i < itemCount; i++) {
        if (entryCount >= 256) {
            break;
        }
        type = items[i];
        f32 minT, maxT;
        switch (type) {
            case 9:
                minT = F(0x114);
                maxT = F(0x118);
                break;
            case 8:
                minT = F(0x68);
                maxT = F(0x118);
                break;
            default:
                minT = F(0x68);
                maxT = F(0x11c);
                break;
        }
        entry->time = lbl_80f65bbc->baseTime + (minT + frand(maxT - minT));
        entry->type = type;
        entry->speed = calcSpeed(type);
        entry++;
        entryCount++;
    }

    if (!(totalCount < F(0x120))) {
        __assert2(lbl_80cf1e34 + 0x2ea, 0xadd, lbl_80cf1e34 + 0x320, lbl_80cf1e34 + 0x33b, totalCount, 256);
    }
}

}
