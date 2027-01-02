#include <common.h>

extern "C" {

typedef struct Npc8020476C {
    u8 pad_00[0x8];
    u32 unk_08;      // 0x08
    u8 pad_0c[0x4];
    u32 unk_10;      // 0x10
    u8 pad_14[0x74];
    u32 unk_88;      // 0x88
    u8 pad_8c[0x410];
    s32 unk_49c;     // 0x49c
    u8 pad_4a0[0x4];
    f32 unk_4a4;     // 0x4a4
    u8 pad_4a8[0x24c];
    void * unk_6f4;  // 0x6f4
} Npc8020476C;

typedef struct Part8020476C {
    u8 pad_00[0x4c];
    void * unk_4c;       // 0x4c
    u8 pad_50[0x48];
    u32 unk_98;          // 0x98
    u8 pad_9c[0x2ec];
    Npc8020476C * npc;   // 0x388
} Part8020476C;

extern u8 lbl_8048f3c8[];
extern u8 lbl_80439b70[];
extern void * marioGetPtr(void);
extern void func_801c2558(Part8020476C * part, s32 arg1);

void func_80204d7c(Part8020476C * part, s32 arg1);

void func_80204d7c(Part8020476C * part, s32 arg1) {
    u8 * base = lbl_8048f3c8;
    Npc8020476C * npc = part->npc;
    if ((npc->unk_08 & 0x00400000) == 0) {
        void * anim;
        switch (npc->unk_49c) {
            case 0x45: anim = base + 0x248; break;
            case 0x46: anim = base + 0x2e0; break;
            case 0x47: anim = base + 0x348; break;
            case 0x48: anim = base + 0x3e0; break;
            case 0x49: anim = base + 0x448; break;
            case 0x4a: anim = base + 0x4e0; break;
            case 0x4b: anim = base + 0x548; break;
            case 0x4c: anim = base + 0x5e0; break;
            case 0x14e: anim = base + 0x648; break;
            case 0x14f: anim = base + 0x668; break;
            default: anim = lbl_80439b70; break;
        }
        npc->unk_6f4 = anim;
        part->unk_4c = anim;

        if (npc->unk_10 & 1) {
            switch (npc->unk_49c) {
                case 0x45: anim = base + 0x280; break;
                case 0x46: anim = base + 0x2e0; break;
                case 0x47: anim = base + 0x380; break;
                case 0x48: anim = base + 0x3e0; break;
                case 0x49: anim = base + 0x480; break;
                case 0x4a: anim = base + 0x4e0; break;
                case 0x4b: anim = base + 0x580; break;
                case 0x4c: anim = base + 0x5e0; break;
                case 0x14e: anim = base + 0x648; break;
                case 0x14f: anim = base + 0x668; break;
                default: anim = lbl_80439b70; break;
            }
            npc->unk_6f4 = anim;
            part->unk_4c = anim;
        } else if (npc->unk_10 & 2) {
            switch (npc->unk_49c) {
                case 0x45: anim = base + 0x2b0; break;
                case 0x46: anim = base + 0x314; break;
                case 0x47: anim = base + 0x3b0; break;
                case 0x48: anim = base + 0x414; break;
                case 0x49: anim = base + 0x4b0; break;
                case 0x4a: anim = base + 0x514; break;
                case 0x4b: anim = base + 0x5b0; break;
                case 0x4c: anim = base + 0x614; break;
                case 0x14e: anim = base + 0x648; break;
                case 0x14f: anim = base + 0x668; break;
                default: anim = lbl_80439b70; break;
            }
            npc->unk_6f4 = anim;
            part->unk_4c = anim;
        }
    }

    npc = part->npc;
    marioGetPtr();
    if (npc->unk_10 & 3) {
        npc->unk_4a4 = 0.0f;
    } else {
        npc->unk_4a4 = 0.0f;
    }
    func_801c2558(part, arg1);
}

}
