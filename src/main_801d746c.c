#include <common.h>
#include <spm/evtmgr.h>
#include <spm/system.h>

typedef struct {
    u8 pad_00[0x5C];
    f32 pos_x; // 0x5C
    f32 pos_y; // 0x60
    f32 pos_z; // 0x64
} Mario801D746C;

typedef struct {
    u8 pad_00[0x2C];
    u32 flag2c; // 0x2C
    u8 pad_30[0xC4];
    f32 unk_f4; // 0xF4
    f32 unk_f8; // 0xF8
} NpcPart801D746C;

typedef struct {
    u8 pad_00[0x2A0];
    f32 pos_x; // 0x2A0
    f32 pos_y; // 0x2A4
    f32 pos_z; // 0x2A8
    u8 pad_2ac[0x40];
    s32 unk_2ec; // 0x2EC
    u8 pad_2f0[0x22C];
    f32 unk_51c; // 0x51C
    s32 unk_520; // 0x520
    s32 unk_524; // 0x524
    s32 unk_528; // 0x528
    s32 unk_52c; // 0x52C
} Npc801D746C;

extern "C" {
Mario801D746C * marioGetPtr(void);
NpcPart801D746C * npcGetPartById(Npc801D746C * npc, s32 id);
s32 spsndSFXOn_3D(const char * name, f32 * pos);
s32 func_801d746c(EvtEntry * evt, bool isFirstCall);
}

s32 func_801d746c(EvtEntry * evt, bool isFirstCall) {
    (void)isFirstCall;
    Mario801D746C * mario = marioGetPtr();
    Npc801D746C * npc = (Npc801D746C *)evt->ownerNPC;
    NpcPart801D746C * part;
    s32 inInner;
    s32 inOuter;
    s32 state;

    if (npc->unk_2ec == 0 && npc->unk_528 == 0) {
        if (distABf(npc->pos_x, npc->pos_y, mario->pos_x, mario->pos_y) > 200.0f) {
            npc->unk_524 = 0;
        } else {
            npc->unk_524 = 1;
        }
        if (1.25f == npc->unk_51c) {
            part = npcGetPartById(npc, 3);
            part->flag2c |= 0x00800000;
            part->flag2c &= ~0x6;
            part = npcGetPartById(npc, 4);
            part->flag2c |= 0x00800000;
            part->flag2c &= ~0x6;
            part = npcGetPartById(npc, 5);
            part->flag2c |= 0x00800000;
            part->flag2c &= ~0x6;
            part = npcGetPartById(npc, 6);
            part->flag2c |= 0x00800000;
            part->flag2c &= ~0x6;
        } else {
            part = npcGetPartById(npc, 3);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
            part = npcGetPartById(npc, 4);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
            part = npcGetPartById(npc, 5);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
            part = npcGetPartById(npc, 6);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
        }
    } else if (npc->unk_2ec == 1 && npc->unk_528 == 0) {
        if (distABf(npc->pos_z, npc->pos_y, mario->pos_z, mario->pos_y) > 200.0f) {
            npc->unk_524 = 0;
        } else if (distABf(npc->pos_x, 0.0f, mario->pos_x, 0.0f) > 140.0f) {
            npc->unk_524 = 0;
        } else {
            npc->unk_524 = 1;
        }
        if (1.25f == npc->unk_51c) {
            part = npcGetPartById(npc, 3);
            part->flag2c |= 0x00800000;
            part->flag2c &= ~0x6;
            part = npcGetPartById(npc, 4);
            part->flag2c |= 0x00800000;
            part->flag2c &= ~0x6;
            part = npcGetPartById(npc, 5);
            part->flag2c |= 0x00800000;
            part->flag2c &= ~0x6;
            part = npcGetPartById(npc, 6);
            part->flag2c |= 0x00800000;
            part->flag2c &= ~0x6;
        } else {
            part = npcGetPartById(npc, 3);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
            part = npcGetPartById(npc, 4);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
            part = npcGetPartById(npc, 5);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
            part = npcGetPartById(npc, 6);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
        }
    } else {
        npc->unk_520 = 0;
        if (npc->unk_528 == 0) {
            npc->unk_520 = 1;
        } else {
            npc->unk_51c = 0.0f;
        }
        part = npcGetPartById(npc, 3);
        part->flag2c &= ~0x00800000;
        part->flag2c |= 0x6;
        part = npcGetPartById(npc, 4);
        part->flag2c &= ~0x00800000;
        part->flag2c |= 0x6;
        part = npcGetPartById(npc, 5);
        part->flag2c &= ~0x00800000;
        part->flag2c |= 0x6;
        part = npcGetPartById(npc, 6);
        part->flag2c &= ~0x00800000;
        part->flag2c |= 0x6;
    }

    if (npc->unk_520 != 0) {
        if (0.0f == npc->unk_51c) {
            spsndSFXOn_3D("baria1\0baria2\0baria3\0baria4\0baria5\0SFX_E_BARRIERMAN_BARRIER1" + 0x23, &npc->pos_x);
        }
        npc->unk_51c += 0.1f;
        if (1.25f <= npc->unk_51c) {
            npc->unk_51c = 1.25f;
        }
    } else {
        if (1.25f == npc->unk_51c) {
            spsndSFXOn_3D("SFX_E_BARRIERMAN_CANCEL1", &npc->pos_x);
        }
        npc->unk_51c -= 0.1f;
        if (0.0f >= npc->unk_51c) {
            npc->unk_51c = 0.0f;
        }
    }

    part = npcGetPartById(npc, 2);
    part->unk_f4 = npc->unk_51c;
    part->unk_f8 = npc->unk_51c;

    if (npc->unk_2ec == 0) {
        inInner = 0;
        if (80.0f > __fabsf(mario->pos_x - npc->pos_x) && 80.0f > __fabsf(mario->pos_y - npc->pos_y)) {
            inInner = 1;
        }
        inOuter = 0;
        if (120.0f > __fabsf(mario->pos_x - npc->pos_x) && 120.0f > __fabsf(mario->pos_y - npc->pos_y)) {
            inOuter = 1;
        }
    } else {
        inInner = 0;
        inOuter = 0;
        if (50.0f > __fabsf(mario->pos_x - npc->pos_x)) {
            if (80.0f > __fabsf(mario->pos_z - npc->pos_z) && 80.0f > __fabsf(mario->pos_y - npc->pos_y)) {
                inInner = 1;
            }
            if (120.0f > __fabsf(mario->pos_z - npc->pos_z) && 120.0f > __fabsf(mario->pos_y - npc->pos_y)) {
                inOuter = 1;
            }
        }
    }

    if (inInner != 0 && inOuter != 0) {
        state = 2;
    } else {
        state = (inOuter != 0) ? 1 : 0;
    }

    switch (state) {
        case 0:
            npc->unk_52c = state;
            break;
        case 1:
            if (npc->unk_52c == 2) {
                part = npcGetPartById(npc, 3);
                part->flag2c &= ~0x00800000;
                part->flag2c |= 0x6;
                part = npcGetPartById(npc, 4);
                part->flag2c &= ~0x00800000;
                part->flag2c |= 0x6;
                part = npcGetPartById(npc, 5);
                part->flag2c &= ~0x00800000;
                part->flag2c |= 0x6;
                part = npcGetPartById(npc, 6);
                part->flag2c &= ~0x00800000;
                part->flag2c |= 0x6;
            }
            break;
        case 2:
            part = npcGetPartById(npc, 3);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
            part = npcGetPartById(npc, 4);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
            part = npcGetPartById(npc, 5);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
            part = npcGetPartById(npc, 6);
            part->flag2c &= ~0x00800000;
            part->flag2c |= 0x6;
            npc->unk_52c = state;
            break;
    }

    return 0;
}
