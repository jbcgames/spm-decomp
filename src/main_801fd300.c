#include <common.h>
#include <msl/string.h>
#include <wii/mtx.h>

typedef struct {
    /* 0x0000 */ s32 unk0000;
    /* 0x0004 */ s32 unk0004;
    /* 0x0008 */ s32 unk0008;
    /* 0x000C */ s32 unk000c;
    /* 0x0010 */ Vec3 unk0010[680];
    /* 0x1FF0 */ u8 pad1ff0[0x1540];
    /* 0x3530 */ f32 unk3530;
    /* 0x3534 */ f32 unk3534;
    /* 0x3538 */ s32 unk3538;
    /* 0x353C */ s32 unk353c;
    /* 0x3540 */ s32 unk3540;
    /* 0x3544 */ s32 unk3544[68];
    /* 0x3654 */ f32 unk3654;
    /* 0x3658 */ f32 unk3658;
    /* 0x365C */ f32 unk365c;
    /* 0x3660 */ f32 unk3660;
    /* 0x3664 */ f32 unk3664;
    /* 0x3668 */ f32 unk3668;
    /* 0x366C */ f32 unk366c;
    /* 0x3670 */ f32 unk3670;
    /* 0x3674 */ f32 unk3674;
    /* 0x3678 */ f32 unk3678;
    /* 0x367C */ f32 unk367c;
    /* 0x3680 */ f32 unk3680;
    /* 0x3684 */ f32 unk3684;
    /* 0x3688 */ f32 unk3688;
    /* 0x368C */ f32 unk368c;
    /* 0x3690 */ Vec3 unk3690;
    /* 0x369C */ Vec3 unk369c;
    /* 0x36A8 */ Vec3 unk36a8;
    /* 0x36B4 */ Vec3 unk36b4;
    /* 0x36C0 */ f32 unk36c0;
    /* 0x36C4 */ f32 unk36c4;
    /* 0x36C8 */ f32 unk36c8;
    /* 0x36CC */ f32 unk36cc;
    /* 0x36D0 */ u8 pad36d0[0x10];
    /* 0x36E0 */ u8 unk36e0;
    /* 0x36E1 */ u8 pad36e1[3];
    /* 0x36E4 */ f32 unk36e4;
    /* 0x36E8 */ f32 unk36e8;
    /* 0x36EC */ f32 unk36ec;
} Work801fd300;

typedef struct {
    /* 0x00 */ u8 pad00[0x2C];
    /* 0x2C */ u32 flags;
} NpcPart801fd300;

typedef struct {
    /* 0x000 */ u8 pad000[0x2A0];
    /* 0x2A0 */ Vec3 position;
    /* 0x2AC */ u8 pad2ac[0x34];
    /* 0x2E0 */ Vec3 unk2e0;
    /* 0x2EC */ s32 unk2ec;
    /* 0x2F0 */ u8 pad2f0[0x220];
    /* 0x510 */ s32 unk510;
    /* 0x514 */ s32 unk514;
    /* 0x518 */ Work801fd300 *extraWork;
} Npc801fd300;

typedef struct {
    /* 0x000 */ u8 pad000[0x168];
    /* 0x168 */ Npc801fd300 *ownerNPC;
} Evt801fd300;

extern "C" {
void *__memAlloc(s32 heap, u32 size);
NpcPart801fd300 *npcGetPartById(Npc801fd300 *npc, s32 id);
s32 irand(s32 max);
s32 func_801fd300(Evt801fd300 *evt);
}

s32 func_801fd300(Evt801fd300 *evt) {
    Npc801fd300 *npc = evt->ownerNPC;
    Work801fd300 *work;
    s32 i;

    work = (Work801fd300 *)__memAlloc(1, sizeof(Work801fd300));
    npc->extraWork = work;
    memset(work, 0, sizeof(Work801fd300));
    work->unk000c = 30;

    for (i = 0; i < 680; i++) {
        work->unk0010[i] = npc->position;
    }

    work->unk3534 = 0.0f;
    work->unk3530 = 0.0f;
    work->unk3538 = 0;
    work->unk353c = 0;
    work->unk3540 = 30;

    for (i = 1; i < 17; i++) {
        npcGetPartById(npc, i);
        work->unk3544[i] = i * 30;
    }

    work->unk3678 = npc->position.x - 200.0f;
    work->unk367c = npc->position.x + 200.0f;
    work->unk3680 = npc->position.y + 100.0f;
    work->unk3684 = npc->position.y - 100.0f;
    work->unk3688 = npc->position.z - 100.0f;
    work->unk368c = npc->position.z + 100.0f;
    work->unk3664 = 0.0f;
    work->unk3674 = 0.0f;
    work->unk366c = (f32)irand(359);
    work->unk3670 = (f32)irand(359);
    work->unk3690 = npc->position;
    work->unk369c = npc->unk2e0;
    work->unk36e0 = 0xFF;
    work->unk36e4 = 255.0f;
    work->unk36c0 = 150.0f;

    if (npc->unk514 == 1) {
        work->unk0000 = 1;
        work->unk0004 = 17;
    } else {
        work->unk0000 = 1;
        work->unk0004 = 9;
    }

    if (npc->unk514 != 1) {
        work->unk36e8 = 0.0f;
        work->unk36ec = 0.0f;
        work->unk36cc = 1.0f;
        work->unk36c4 = 60.0f;

        switch (npc->unk510) {
            case 0:
                work->unk369c.y += work->unk36c4;
                npc->position.y += work->unk36c4;
                break;
            case 1:
                work->unk369c.y -= work->unk36c4;
                npc->position.y -= work->unk36c4;
                break;
            case 2:
                if (npc->unk2ec == 0) {
                    work->unk369c.x += work->unk36c4;
                    npc->position.x += work->unk36c4;
                } else {
                    work->unk369c.z += work->unk36c4;
                    npc->position.z += work->unk36c4;
                }
                break;
            case 3:
                if (npc->unk2ec == 0) {
                    work->unk369c.x -= work->unk36c4;
                    npc->position.x -= work->unk36c4;
                } else {
                    work->unk369c.z -= work->unk36c4;
                    npc->position.z -= work->unk36c4;
                }
                break;
        }
    }

    switch (npc->unk514) {
        case 1:
            work->unk365c = 15.0f;
            work->unk3660 = 35.0f;
            break;
        case 2:
            work->unk365c = 30.0f;
            work->unk3660 = 50.0f;
            break;
        case 3:
            work->unk365c = 25.0f;
            work->unk3660 = 25.0f;
            break;
    }

    work->unk3654 = work->unk3658 = work->unk365c;
    {
        Vec3 zero = {0};
        work->unk36b4 = zero;
    }
    work->unk36a8 = npc->position;

    for (i = work->unk0000 + 1; i < work->unk0004; i++) {
        npcGetPartById(npc, i)->flags |= 0x01000000;
    }

    return 2;
}
