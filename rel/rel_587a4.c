#define func_801ca2d8 func_801ca2d8_unused
#include <common.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>

#undef func_801ca2d8

extern "C" {
void func_801ca2d8(void *);

typedef struct {
    s32 id;            // 0x000
    u8 pad004[4];      // 0x004
    u32 flag8;         // 0x008
    u32 flagC;         // 0x00c
    u8 pad010[0x14];   // 0x010
    char name[0x20];   // 0x024
    u8 pad044[0x44];   // 0x044
    u32 flag88;        // 0x088
    u8 pad08c[0x85];   // 0x08c
    u8 f111;           // 0x111
    u8 pad112[0x182];  // 0x112
    void *f294;        // 0x294
    u8 pad298[0xd8];   // 0x298
    void *f370;        // 0x370
    u8 pad374[0x1c];   // 0x374
    s32 f390;          // 0x390
    u8 pad394[0x174];  // 0x394
    s32 f508;          // 0x508
} Rel587a4Npc;

typedef struct {
    u8 pad000[0x98];   // 0x000
    u32 flag98;        // 0x098
    u8 pad09c[0x85];   // 0x09c
    u8 f121;           // 0x121
    u8 pad122[0x186];  // 0x122
    s32 f2a8[10];      // 0x2a8
} Rel587a4Part;

typedef struct {
    u8 pad000[0x08];   // 0x000
    u16 f008;          // 0x008
    u8 pad00a[0xda];   // 0x00a
    u32 f0e4;          // 0x0e4
    u8 pad0e8[0x120];  // 0x0e8
    u32 f208;          // 0x208
    Vec3 f20c;         // 0x20c
    Vec3 f218;         // 0x218
    Vec3 f224;         // 0x224
    Vec3 f230;         // 0x230
    u8 pad23c[4];      // 0x23c
    u64 f240;          // 0x240
    u32 f248;          // 0x248
    u32 f24c;          // 0x24c
    u32 f250;          // 0x250
} Rel587a4Cam;

typedef struct {
    u32 f00;           // 0x00
    s32 f04;           // 0x04
    s32 f08;           // 0x08
    u8 pad0c[0x44];    // 0x0c
    s32 f50;           // 0x50
    s32 f54;           // 0x54
    s32 f58;           // 0x58
    f32 f5c;           // 0x5c
} Rel587a4Setup;       // size 0x60

typedef struct {
    s32 state;              // 0x000
    s32 f004;               // 0x004
    s32 character;          // 0x008
    u8 pad00c[4];           // 0x00c
    s32 f010;               // 0x010
    u8 pad014[0x1c];        // 0x014
    s32 f030;               // 0x030
    Rel587a4Npc *npc34;     // 0x034
    Rel587a4Npc *npc38;     // 0x038
    Rel587a4Npc *npc3c[10]; // 0x03c..0x064
    u8 pad064[0x54];        // 0x064
    Rel587a4Npc *npcB8;     // 0x0b8
    Rel587a4Npc *npcBC;     // 0x0bc
    s32 f0c0;               // 0x0c0
    u8 pad0c4[8];           // 0x0c4
    u8 f0cc[0x220];         // 0x0cc
    const char *f2ec;       // 0x2ec
    u8 f2f0[0x1c];          // 0x2f0
    u8 f30c[0x88];          // 0x30c
    u8 f394[0xd8];          // 0x394
    u8 f46c[0x7d0];         // 0x46c
    u8 fc3c[0x3c];          // 0xc3c
    u8 fc78[0x28];          // 0xc78
} Rel587a4Work;             // size 0xca0

extern s32 lbl_80f65bdc;
extern s32 lbl_80f65bd8;
extern Rel587a4Work *lbl_80f65bd0;
extern const char lbl_80cf2eec[];
extern Vec3 lbl_80cf2e60;
extern const f32 lbl_80cf30a8[];
extern Vec3 lbl_80cf2de8;
extern Vec3 lbl_80cf2df4;
extern Vec3 lbl_80cf2e00;
extern Vec3 lbl_80cf2e0c;
extern Vec3 lbl_80cf2e18;
extern Vec3 lbl_80cf2e24;
extern Vec3 lbl_80cf2e30;
extern Vec3 lbl_80cf2e3c;
extern Vec3 lbl_80cf2e54;
extern Vec3 lbl_80cf2e48;
extern u8 lbl_80e5a748[];

void func_80ca3490(void *, s32, s32, s32, s32);
void func_80ca3bd0(void *, s32);
void func_80ca5d6c(void *);
void func_80ca6134(void *);
void func_80ca69d8(void *);
void func_80ca7088(void *, s32);
void func_80ca4338(void *, Vec3);
void func_80ca0654(void);

s32 func_80c9e0a0(EvtEntry *evt, s32 isFirstCall);

s32 func_80c9e0a0(EvtEntry *evt, s32 isFirstCall) {
    EvtScriptCode *args = evt->pCurData;
    s32 arg0;
    s32 arg1;
    s32 arg2;
    s32 arg3;
    MarioWork *mp;
    Rel587a4Setup setup;
    Rel587a4Setup *pSetup = &setup;
    arg0 = args[0];
    arg1 = args[1];
    arg2 = args[2];
    arg3 = args[3];
    mp = marioGetPtr();

    if (isFirstCall) {
        lbl_80f65bdc = 0;
        lbl_80f65bd0 = (Rel587a4Work *)__memAlloc(1, sizeof(Rel587a4Work));
        memset(lbl_80f65bd0, 0, sizeof(Rel587a4Work));
        lbl_80f65bd0->state = 0;
        lbl_80f65bd0->f004 = 0;
        lbl_80f65bd0->f030 = 1;
        lbl_80f65bd0->character = marioGetPtr()->character;
        func_80ca3490(lbl_80f65bd0->f0cc, 0, 0, 3, 3);
        lbl_80f65bd0->f2ec = lbl_80cf2eec + 9;
        func_80ca3bd0(lbl_80f65bd0->f2f0, 1);
        func_80ca5d6c(lbl_80f65bd0->f30c);
        func_80ca6134(lbl_80f65bd0->f394);
        func_80ca69d8(lbl_80f65bd0->f46c);
        func_80ca7088(lbl_80f65bd0->fc3c, 2);
        func_80ca4338(lbl_80f65bd0->fc78, lbl_80cf2e60);
        lbl_80f65bd0->f010 = 1;
        lbl_80f65bd8 = 0;
    }

    switch (lbl_80f65bd0->state) {
        case 0: {
            s32 i;
            Rel587a4Part *part1;
            Rel587a4Part *part2;

            lbl_80f65bd0->state++;
            marioCtrlOff();
            *(u32 *)((u8 *)mp + 8) |= 1;
            lbl_80f65bd0->f0c0 = 0;
            evt->tempS[1] = 0;
            evt->tempS[2] = 0;
            evt->tempS[3] = 0;
            evt->tempS[4] = 0;

            memset(&setup, 0, sizeof(setup));
            setup.f04 = 0xfa0;
            setup.f08 = 0xfa0;
            setup.f50 = -1;
            setup.f58 = 0x00ffffff;
            setup.f5c = lbl_80cf30a8[1];
            setup.f54 = 0;

            switch (lbl_80f65bd0->character) {
                case 3: {
                    Vec3 p = lbl_80cf2de8;
                    lbl_80f65bd0->npcB8 = (Rel587a4Npc *)npcEntryFromSetupEnemy(0, &p, 0x1ac, (MiscSetupDataV6 *)pSetup);
                    break;
                }
                case 2: {
                    Vec3 p = lbl_80cf2df4;
                    lbl_80f65bd0->npcB8 = (Rel587a4Npc *)npcEntryFromSetupEnemy(0, &p, 0x1ae, (MiscSetupDataV6 *)pSetup);
                    break;
                }
                case 1: {
                    Vec3 p = lbl_80cf2e00;
                    lbl_80f65bd0->npcB8 = (Rel587a4Npc *)npcEntryFromSetupEnemy(0, &p, 0x1ad, (MiscSetupDataV6 *)pSetup);
                    break;
                }
                default: {
                    Vec3 p = lbl_80cf2e0c;
                    lbl_80f65bd0->npcB8 = (Rel587a4Npc *)npcEntryFromSetupEnemy(0, &p, 0x1ab, (MiscSetupDataV6 *)pSetup);
                    break;
                }
            }

            lbl_80f65bd0->npcB8->f508 = 1;
            func_801ca2d8((NPCEntry *)lbl_80f65bd0->npcB8);
            lbl_80f65bd0->npcB8->flag8 |= 0x10000;
            lbl_80f65bd0->npcB8->f294 = (void *)func_80ca0654;
            lbl_80f65bd0->npcB8->flag88 |= 0x40000000;
            evt->tempS[1] = lbl_80f65bd0->npcB8->f390;

            {
                Vec3 p = lbl_80cf2e18;
                lbl_80f65bd0->npcBC = (Rel587a4Npc *)npcEntryFromSetupEnemy(0, &p, 0x1ac, (MiscSetupDataV6 *)pSetup);
            }
            lbl_80f65bd0->npcBC->f508 = 1;
            func_801ca2d8((NPCEntry *)lbl_80f65bd0->npcBC);
            lbl_80f65bd0->npcBC->flag8 |= 0x810000;
            lbl_80f65bd0->npcBC->f294 = (void *)func_80ca0654;
            lbl_80f65bd0->npcBC->flag88 |= 0x40000000;
            evt->tempS[2] = lbl_80f65bd0->npcBC->f390;

            {
                Vec3 p = lbl_80cf2e24;
                lbl_80f65bd0->npc34 = (Rel587a4Npc *)npcEntryFromSetupEnemy(0, &p, 0x1af, (MiscSetupDataV6 *)pSetup);
            }
            part1 = (Rel587a4Part *)npcGetPartById((NPCEntry *)lbl_80f65bd0->npc34, 1);
            lbl_80f65bd0->npc34->f508 = -1;
            func_801ca2d8((NPCEntry *)lbl_80f65bd0->npc34);
            lbl_80f65bd0->npc34->flag8 |= 0x10000;
            lbl_80f65bd0->npc34->flag88 |= 0x40000000;
            part1->flag98 |= 0x40000000;
            lbl_80f65bd0->npc34->f111 = 1;
            part1->f121 = 1;
            lbl_80f65bd0->npc34->flag8 &= ~8;
            lbl_80f65bd0->npc34->flagC |= 0x804100;
            evt->tempS[3] = lbl_80f65bd0->npc34->f390;

            {
                Vec3 p = lbl_80cf2e30;
                lbl_80f65bd0->npc38 = (Rel587a4Npc *)npcEntryFromSetupEnemy(0, &p, 0x1af, (MiscSetupDataV6 *)pSetup);
            }
            part2 = (Rel587a4Part *)npcGetPartById((NPCEntry *)lbl_80f65bd0->npc38, 1);
            lbl_80f65bd0->npc38->f508 = -1;
            func_801ca2d8((NPCEntry *)lbl_80f65bd0->npc38);
            lbl_80f65bd0->npc38->flag8 |= 0x10000;
            lbl_80f65bd0->npc38->flag88 |= 0x40000000;
            part2->flag98 |= 0x40000000;
            lbl_80f65bd0->npc38->f111 = 1;
            part2->f121 = 1;
            lbl_80f65bd0->npc38->flag8 &= ~8;
            lbl_80f65bd0->npc38->flagC |= 0x804100;
            part2->flag98 |= 0x80;
            evt->tempS[5] = lbl_80f65bd0->npc38->f390;

            for (i = 0; i < 10; i++) {
                Vec3 p = lbl_80cf2e3c;
                lbl_80f65bd0->npc3c[i] = (Rel587a4Npc *)npcEntryFromSetupEnemy(0, &p, 0x1b0, (MiscSetupDataV6 *)pSetup);
                lbl_80f65bd0->npc3c[i]->f508 = -1;
                func_801ca2d8((NPCEntry *)lbl_80f65bd0->npc3c[i]);
                lbl_80f65bd0->npc3c[i]->flag8 |= 0x10004;
                evt->tempS[4] = lbl_80f65bd0->npc3c[i]->f390;
                lbl_80f65bd0->npc3c[i]->flag88 |= 0x42000000;
                lbl_80f65bd0->npc3c[i]->flag8 &= ~8;
                lbl_80f65bd0->npc3c[i]->flagC |= 0x4100;
                part1->f2a8[i] = lbl_80f65bd0->npc3c[i]->id;
                lbl_80f65bd0->npc3c[i]->f370 = lbl_80e5a748;
            }
        }
        case 1:
            if (evt->tempS[1] != 0) {
                if (evtCheckID(evt->tempS[1])) {
                    return 0;
                }
                evt->tempS[1] = 0;
            }
            if (evt->tempS[2] != 0) {
                if (evtCheckID(evt->tempS[2])) {
                    return 0;
                }
                evt->tempS[2] = 0;
            }
            if (evt->tempS[3] != 0) {
                if (evtCheckID(evt->tempS[3])) {
                    return 0;
                }
                evt->tempS[3] = 0;
            }
            if (evt->tempS[4] != 0) {
                if (evtCheckID(evt->tempS[4])) {
                    return 0;
                }
                evt->tempS[4] = 0;
            }
            if (evt->tempS[5] != 0) {
                if (evtCheckID(evt->tempS[5])) {
                    return 0;
                }
                evt->tempS[5] = 0;
            }
            lbl_80f65bd0->state++;
            break;

        case 2: {
            Rel587a4Cam *cam = (Rel587a4Cam *)camGetPtr(5);
            volatile Vec3 t1;
            volatile Vec3 p1;
            Vec3 v2 = lbl_80cf2e48;
            Vec3 v1 = lbl_80cf2e54;
            f32 z1, y1, x1, z2, y2, x2;
            z1 = v1.z; y1 = v1.y; x1 = v1.x;
            z2 = v2.z; y2 = v2.y; x2 = v2.x;
            cam->f20c.x = x1; cam->f20c.y = y1; cam->f20c.z = z1;
            cam->f218.x = x2; cam->f218.y = y2; cam->f218.z = z2;
            cam->f224.x = x1; cam->f224.y = y1; cam->f224.z = z1;
            cam->f230.x = x2; cam->f230.y = y2; cam->f230.z = z2;
            cam->f240 = *(u64 *)((u8 *)gp + 0xf8);
            cam->f248 = 0;
            cam->f24c = 0xb;
            cam->f0e4 = 0;
            cam->f008 = 2;
            cam->f250 = 0;
            t1.x = x2; t1.y = y2; t1.z = z2;
            p1.x = x1; p1.y = y1; p1.z = z1;
            cam->f208 = 1;
            if (seqGetSeq() != 2) {
                return 0;
            }
            lbl_80f65bd0->state++;
            break;
        }

        default:
            evtSetValue(evt, arg0, (s32)lbl_80f65bd0->npcB8->name);
            evtSetValue(evt, arg1, (s32)lbl_80f65bd0->npcBC->name);
            evtSetValue(evt, arg2, (s32)lbl_80f65bd0->npc34->name);
            evtSetValue(evt, arg3, (s32)lbl_80f65bd0->npc38->name);
            return 2;
    }

    return 0;
}

}
