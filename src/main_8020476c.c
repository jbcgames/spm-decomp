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

static inline void * getAnim0(s32 id, u8 * base) {
    switch (id) {
        case 0x45: return base + 0x248;
        case 0x46: return base + 0x2e0;
        case 0x47: return base + 0x348;
        case 0x48: return base + 0x3e0;
        case 0x49: return base + 0x448;
        case 0x4a: return base + 0x4e0;
        case 0x4b: return base + 0x548;
        case 0x4c: return base + 0x5e0;
        case 0x14e: return base + 0x648;
        case 0x14f: return base + 0x668;
        default: return lbl_80439b70;
    }
}

static inline void * getAnim1(s32 id, u8 * base) {
    switch (id) {
        case 0x45: return base + 0x280;
        case 0x46: return base + 0x2e0;
        case 0x47: return base + 0x380;
        case 0x48: return base + 0x3e0;
        case 0x49: return base + 0x480;
        case 0x4a: return base + 0x4e0;
        case 0x4b: return base + 0x580;
        case 0x4c: return base + 0x5e0;
        case 0x14e: return base + 0x648;
        case 0x14f: return base + 0x668;
        default: return lbl_80439b70;
    }
}

static inline void * getAnim2(s32 id, u8 * base) {
    switch (id) {
        case 0x45: return base + 0x2b0;
        case 0x46: return base + 0x314;
        case 0x47: return base + 0x3b0;
        case 0x48: return base + 0x414;
        case 0x49: return base + 0x4b0;
        case 0x4a: return base + 0x514;
        case 0x4b: return base + 0x5b0;
        case 0x4c: return base + 0x614;
        case 0x14e: return base + 0x648;
        case 0x14f: return base + 0x668;
        default: return lbl_80439b70;
    }
}

void func_8020476c(Part8020476C * part, s32 arg1);

void func_8020476c(Part8020476C * part, s32 arg1) {
    u8 * base = lbl_8048f3c8;
    {
        Npc8020476C * n = part->npc;
        if (n->unk_10 & 3) {
            n->unk_88 |= 0x80;
            part->unk_98 &= ~0x80;
        } else {
            n->unk_88 &= ~0x80;
            part->unk_98 |= 0x80;
        }
    }
    {
        Npc8020476C * npc = part->npc;
        if ((npc->unk_08 & 0x00400000) == 0) {
            void * anim = getAnim0(npc->unk_49c, base);
            npc->unk_6f4 = anim;
            part->unk_4c = anim;
            if (npc->unk_10 & 1) {
                anim = getAnim1(npc->unk_49c, base);
                npc->unk_6f4 = anim;
                part->unk_4c = anim;
            } else if (npc->unk_10 & 2) {
                anim = getAnim2(npc->unk_49c, base);
                npc->unk_6f4 = anim;
                part->unk_4c = anim;
            }
        }
    }
    Npc8020476C * npc = part->npc;
    marioGetPtr();
    if (npc->unk_10 & 3) {
        npc->unk_4a4 = 0.0f;
    } else {
        npc->unk_4a4 = 0.0f;
    }
    func_801c2558(part, arg1);
}

}
