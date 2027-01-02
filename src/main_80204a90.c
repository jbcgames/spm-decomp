#include <common.h>

extern "C" {

typedef struct Npc80204A90 {
    u8 pad_00[0x8];
    u32 flags08;   // 0x08
    u8 pad_0c[0x4];
    u32 flags10;   // 0x10
    u8 pad_14[0x74];
    u32 flags88;   // 0x88
    u8 pad_8c[0x410];
    s32 unk_49c;   // 0x49c
    u8 pad_4a0[0x254];
    void * unk_6f4; // 0x6f4
} Npc80204A90;

typedef struct Part80204A90 {
    u8 pad_00[0x2c];
    u32 flags2c;       // 0x2c
    u8 pad_30[0x1c];
    void * unk_4c;     // 0x4c
    u8 pad_50[0x48];
    u32 flags98;       // 0x98
    u8 pad_9c[0x2ec];
    Npc80204A90 * npc; // 0x388
} Part80204A90;

extern u8 lbl_8048f3c8[];
extern u8 lbl_80439b70[];

extern void func_801c2558(Part80204A90 * part, s32 a1);

void func_80204a90(Part80204A90 * part, s32 a1);

void func_80204a90(Part80204A90 * part, s32 a1) {
    u8 * base = lbl_8048f3c8;
    Npc80204A90 * npc = part->npc;
    if (npc->flags08 & 0x800000) {
        part->flags2c |= 6;
    } else if (npc->flags10 & 3) {
        npc->flags88 |= 0x80;
        part->flags98 &= ~0x80;
        part->flags2c |= 6;
    } else {
        npc->flags88 &= ~0x80;
        part->flags98 |= 0x80;
        part->flags2c &= ~6;
    }

    npc = part->npc;
    if ((npc->flags08 & 0x400000) == 0) {
        void * p;
        switch (npc->unk_49c) {
            case 0x45: p = base + 0x248; break;
            case 0x46: p = base + 0x2e0; break;
            case 0x47: p = base + 0x348; break;
            case 0x48: p = base + 0x3e0; break;
            case 0x49: p = base + 0x448; break;
            case 0x4a: p = base + 0x4e0; break;
            case 0x4b: p = base + 0x548; break;
            case 0x4c: p = base + 0x5e0; break;
            case 0x14e: p = base + 0x648; break;
            case 0x14f: p = base + 0x668; break;
            default: p = lbl_80439b70; break;
        }
        npc->unk_6f4 = p;
        part->unk_4c = p;

        if (npc->flags10 & 1) {
            switch (npc->unk_49c) {
                case 0x45: p = base + 0x280; break;
                case 0x46: p = base + 0x2e0; break;
                case 0x47: p = base + 0x380; break;
                case 0x48: p = base + 0x3e0; break;
                case 0x49: p = base + 0x480; break;
                case 0x4a: p = base + 0x4e0; break;
                case 0x4b: p = base + 0x580; break;
                case 0x4c: p = base + 0x5e0; break;
                case 0x14e: p = base + 0x648; break;
                case 0x14f: p = base + 0x668; break;
                default: p = lbl_80439b70; break;
            }
            npc->unk_6f4 = p;
            part->unk_4c = p;
        } else if (npc->flags10 & 2) {
            switch (npc->unk_49c) {
                case 0x45: p = base + 0x2b0; break;
                case 0x46: p = base + 0x314; break;
                case 0x47: p = base + 0x3b0; break;
                case 0x48: p = base + 0x414; break;
                case 0x49: p = base + 0x4b0; break;
                case 0x4a: p = base + 0x514; break;
                case 0x4b: p = base + 0x5b0; break;
                case 0x4c: p = base + 0x614; break;
                case 0x14e: p = base + 0x648; break;
                case 0x14f: p = base + 0x668; break;
                default: p = lbl_80439b70; break;
            }
            npc->unk_6f4 = p;
            part->unk_4c = p;
        }
    }

    func_801c2558(part, a1);
}

}
