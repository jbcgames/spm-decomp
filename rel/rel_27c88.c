#include <common.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>
#include <msl/string.h>

extern "C" {

typedef struct {
    s32 f00; // 0x00
    s32 f04; // 0x04
    s32 f08; // 0x08
    s32 f0c; // 0x0c
    s32 f10; // 0x10
    s32 f14; // 0x14
} Rel27c88Slot; // size 0x18

typedef struct {
    u8 f00;                // 0x00
    u8 pad01[3];           // 0x01
    u32 count;             // 0x04
    void *entries;         // 0x08
    Rel27c88Slot slots[3]; // 0x0c
    u8 pad54[0x44];        // 0x54
} Rel27c88Work;            // size 0x98

extern Rel27c88Work *lbl_80f65660;
extern const f32 lbl_80cdf610[];

void func_801561d4(s32, s32);
void func_80c6ce24(s32, void *);
void func_80c6ce8c(s32, void *);

s32 func_80c6d584(EvtEntry *evt, s32 isFirstCall);

s32 func_80c6d584(EvtEntry *evt, s32 isFirstCall) {
    s32 i;
    (void)evt;

    if (isFirstCall) {
        lbl_80f65660 = (Rel27c88Work *)__memAlloc(1, 0x98);
        memset(lbl_80f65660, 0, 0x98);
        lbl_80f65660->f00 = 0;
        lbl_80f65660->count = 4;
        lbl_80f65660->entries = __memAlloc(1, lbl_80f65660->count * 0x9c);
        memset(lbl_80f65660->entries, 0, lbl_80f65660->count * 0x9c);

        for (i = 0; i < 3; i++) {
            u8 *tribe = (u8 *)npcGetTribe(i + 0x144);
            lbl_80f65660->slots[i].f00 = 0;
            lbl_80f65660->slots[i].f04 = 0;
            lbl_80f65660->slots[i].f08 = *(u8 *)(tribe + 0x18);
            lbl_80f65660->slots[i].f0c = *(u8 *)(tribe + 0x64);
            lbl_80f65660->slots[i].f14 = *(s16 *)(tribe + 0x38);
            lbl_80f65660->slots[i].f10 = 0xff;
        }

        func_801561d4(0x1, 8);
        func_801561d4(0x2, 8);
        func_801561d4(0x4, 8);
        func_801561d4(0x8, 8);
        func_801561d4(0x10, 8);
        func_801561d4(0x20, 8);
        func_801561d4(0x40, 8);
        func_801561d4(0x80, 8);
        func_801561d4(0x100, 8);
        func_801561d4(0x200, 8);
        func_801561d4(0x400, 8);
        func_801561d4(0x800, 8);
        func_801561d4(0x1000, 8);
        func_801561d4(0x4000, 8);
        func_801561d4(0x8000, 8);
    }

    for (i = 0; i < 3; i++) {
        if (lbl_80f65660->slots[i].f00 & 0x8000) {
            if (lbl_80f65660->slots[i].f10 > 0) {
                lbl_80f65660->slots[i].f10 -= 8;
                if (lbl_80f65660->slots[i].f10 < 0) {
                    lbl_80f65660->slots[i].f10 = 0;
                }
            }
        }
    }

    if (lbl_80f65660->f00 != 0) {
        __memFree(1, lbl_80f65660->entries);
        __memFree(1, lbl_80f65660);
        return 2;
    }

    dispEntry(0xb, 4, lbl_80cdf610[0x04 / 4], func_80c6ce24, NULL);
    dispEntry(0xb, 4, lbl_80cdf610[0x54 / 4], func_80c6ce8c, NULL);
    return 0;
}

}
