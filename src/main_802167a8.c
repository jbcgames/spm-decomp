#include <common.h>

extern "C" {

typedef struct Npc802167A8 {
    u8 pad_00[0x10];
    u32 flags10;    // 0x10
    u8 pad_14[0x488];
    s32 unk_49c;    // 0x49c
    u8 pad_4a0[0x4];
    f32 unk_4a4;    // 0x4a4
    u8 pad_4a8[0x24c];
    void * unk_6f4; // 0x6f4
} Npc802167A8;

typedef struct Part802167A8 {
    u8 pad_00[0x4c];
    void * unk_4c;     // 0x4c
    u8 pad_50[0x338];
    Npc802167A8 * npc; // 0x388
} Part802167A8;

extern u8 lbl_804ade88[];

extern void func_801c2558(Part802167A8 * part);
extern void * marioGetPtr(void);

void func_802167a8(Part802167A8 * part);

void func_802167a8(Part802167A8 * part) {
    u8 * base = lbl_804ade88;
    func_801c2558(part);
    void * p;
    Npc802167A8 * npc = part->npc;
    switch (npc->unk_49c) {
        case 0x19: p = base + 0x618; break;
        case 0x1b: p = base + 0x6b8; break;
        case 0x1d: p = base + 0x758; break;
        case 0x1d6: p = base + 0x7f8; break;
        case 0x1d7: p = base + 0x860; break;
        case 0x1a: p = base + 0x8c8; break;
        case 0x1c: p = base + 0x900; break;
        case 0x1e: p = base + 0x938; break;
        case 0x1f: p = base + 0x970; break;
        default: p = NULL; break;
    }
    npc->unk_6f4 = p;
    part->unk_4c = p;

    u32 flags = npc->flags10;
    if (flags & 1) {
        switch (npc->unk_49c) {
            case 0x19: p = base + 0x650; break;
            case 0x1b: p = base + 0x6f0; break;
            case 0x1d: p = base + 0x790; break;
            case 0x1d6: p = base + 0x818; break;
            case 0x1d7: p = base + 0x880; break;
            case 0x1a: p = base + 0x8c8; break;
            case 0x1c: p = base + 0x900; break;
            case 0x1e: p = base + 0x938; break;
            case 0x1f: p = base + 0x970; break;
            default: p = NULL; break;
        }
        npc->unk_6f4 = p;
        part->unk_4c = p;
    } else if (flags & 2) {
        switch (npc->unk_49c) {
            case 0x19: p = base + 0x684; break;
            case 0x1b: p = base + 0x724; break;
            case 0x1d: p = base + 0x7c4; break;
            case 0x1d6: p = base + 0x83c; break;
            case 0x1d7: p = base + 0x8a4; break;
            case 0x1a: p = base + 0x8c8; break;
            case 0x1c: p = base + 0x900; break;
            case 0x1e: p = base + 0x938; break;
            case 0x1f: p = base + 0x970; break;
            default: p = NULL; break;
        }
        npc->unk_6f4 = p;
        part->unk_4c = p;
    }

    npc = part->npc;
    marioGetPtr();
    npc->unk_4a4 = 0.0f;
}

}
