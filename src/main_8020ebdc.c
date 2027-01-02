#include <common.h>

extern "C" {

typedef struct Vec3_EBDC {
    f32 x;
    f32 y;
    f32 z;
} Vec3_EBDC;

typedef struct Mario8020EBDC {
    u8 pad_00[0x5c];
    Vec3_EBDC pos; // 0x5c
} Mario8020EBDC;

typedef struct Cam8020EBDC {
    u32 flags; // 0x00
} Cam8020EBDC;

typedef struct Part8020EBDC {
    u16 id;        // 0x00
    u8 pad_02[0x6];
    Vec3_EBDC pos; // 0x08
    u8 pad_14[0x18];
    u32 flags2c;   // 0x2c
    u8 pad_30[0x278];
    s32 unk_2a8;   // 0x2a8
    s32 unk_2ac;   // 0x2ac
    u8 pad_2b0[0xc8];
    s32 unk_378;   // 0x378
} Part8020EBDC;

typedef struct Npc8020EBDC {
    u8 pad_00[0x8];
    u32 flags08;   // 0x08
    u8 pad_0c[0x2ec];
    s32 unk_2f8;   // 0x2f8
    u8 pad_2fc[0x9c];
    u32 unk_398;   // 0x398
    u8 pad_39c[0x174];
    s32 unk_510;   // 0x510
    u8 pad_514[0x4];
    s32 unk_518;   // 0x518
    u8 pad_51c[0x4];
    s32 unk_520;   // 0x520
    s32 unk_524;   // 0x524
    u8 pad_528[0x4];
    s32 unk_52c;   // 0x52c
    u8 pad_530[0x1b4];
    s32 unk_6e4;   // 0x6e4
} Npc8020EBDC;

extern const char lbl_80341428[];

extern Mario8020EBDC * marioGetPtr(void);
extern s32 func_8012b090(void);
extern Part8020EBDC * npcGetPartById(Npc8020EBDC * npc, s32 id);
extern void marioKeyOff(void);
extern void marioCtrlOff(void);
extern Cam8020EBDC * camGetPtr(s32 id);
extern void func_80143330(void);
extern void marioChgPose(const char * pose);
extern void spsndSFXOn_3D(const char * name, Vec3_EBDC * pos);
extern void func_8014b518(s32 a, f32 b);
extern void func_801cc150(Npc8020EBDC * npc, Part8020EBDC * part, Vec3_EBDC * pos, s32 a, s32 b, s32 c);

void func_8020ebdc(Npc8020EBDC * npc, Part8020EBDC * part);

void func_8020ebdc(Npc8020EBDC * npc, Part8020EBDC * part) {
    Mario8020EBDC * m = marioGetPtr();
    s32 cond1 = 0;

    if (npc->unk_518 == 3 && npc->unk_524 != 0 && npc->unk_520 == 0 && part->id == 4 && func_8012b090() != 0) {
        if (npc->unk_2f8 == 2) {
            return;
        }
        if (npc->unk_398 & 0x8000000a) {
            return;
        }
        cond1 = 1;
    }

    s32 cond2 = 0;
    if (part->id == 9 && npc->unk_518 == 8 && npc->unk_510 > 0 && part->unk_2a8 != 0 && func_8012b090() != 0) {
        cond2 = 1;
    }

    if (cond1 != 0) {
        npc->unk_520 = 1;
        npcGetPartById(npc, 1)->flags2c |= 6;
        npcGetPartById(npc, 2)->flags2c |= 6;
        npcGetPartById(npc, 3)->flags2c |= 6;
        npcGetPartById(npc, 4)->flags2c |= 6;
        if (npc->unk_510 <= 0) {
            npcGetPartById(npc, 6)->flags2c |= 6;
            npcGetPartById(npc, 7)->flags2c |= 6;
        } else {
            npcGetPartById(npc, 10)->flags2c |= 6;
            npcGetPartById(npc, 11)->flags2c |= 6;
            npcGetPartById(npc, 12)->flags2c |= 6;
            npcGetPartById(npc, 14)->flags2c |= 6;
            npcGetPartById(npc, 13)->flags2c |= 6;
            npcGetPartById(npc, 15)->flags2c |= 6;
            if ((npcGetPartById(npc, 8)->flags2c & 1) == 0) {
                npcGetPartById(npc, 8)->flags2c |= 6;
            }
            if ((npcGetPartById(npc, 9)->flags2c & 1) == 0) {
                npcGetPartById(npc, 9)->flags2c |= 6;
            }
        }
        npc->flags08 |= 0x800;
        marioKeyOff();
        marioCtrlOff();
        npc->unk_6e4 = 1;
        camGetPtr(0xb)->flags |= 0x4000;
        func_80143330();
    } else if (cond2 != 0) {
        if (part->unk_2ac == 0) {
            part->unk_2ac = 1;
            marioKeyOff();
            marioCtrlOff();
            npc->unk_6e4 = 1;
            camGetPtr(0xb)->flags |= 0x4000;
            func_80143330();
            marioChgPose(lbl_80341428 + 0x103);
            spsndSFXOn_3D(lbl_80341428 + 0x107, &m->pos);
        }
    } else {
        npc->unk_52c = 0;
        func_8014b518(0, 0.0f);
        func_801cc150(npc, part, &part->pos, 0, part->unk_378, 0);
    }
}

}
