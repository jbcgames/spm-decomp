#include <common.h>
#include <spm/animdrv.h>
#include <spm/evtmgr.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <msl/string.h>

extern "C" {

typedef struct {
    f32 f00;
    u8 pad04[0x18];
} Rel43160Slot; // size 0x1c

typedef struct {
    const char *name;
    u8 pad04[0x38];
} Rel43160AnimEntry; // size 0x3c

typedef struct {
    s32 vals[10];
} Rel43160Probs;

typedef struct {
    s32 state;                   // 0x00000
    s32 f00004;                  // 0x00004
    s32 f00008;                  // 0x00008
    u8 pad0000c[0x1c];           // 0x0000c
    f32 f00028;                  // 0x00028
    f32 f0002c;                  // 0x0002c
    u8 pad00030[0x24];           // 0x00030
    u8 f00054[0x220];            // 0x00054
    const char *f00274;          // 0x00274
    u8 pad00278[0x250];          // 0x00278
    Rel43160Slot slots[500];     // 0x004c8
    u8 pad03b78[0x1bd50];        // 0x03b78
    s32 f1f8c8;                  // 0x1f8c8
    s32 f1f8cc;                  // 0x1f8cc
    s32 f1f8d0;                  // 0x1f8d0
    u8 pad1f8d4[0x18];           // 0x1f8d4
    u8 f1f8ec[0xa4];             // 0x1f8ec
    u8 f1f990[0xdc];             // 0x1f990
    Vec3 f1fa6c;                 // 0x1fa6c
    u8 f1fa78[0x824];            // 0x1fa78
    s32 f2029c[10];              // 0x2029c
    s32 f202c4;                  // 0x202c4
    s32 f202c8;                  // 0x202c8
    u8 pad202cc[4];              // 0x202cc
} Rel43160Work;                  // size 0x202d0

extern s32 lbl_80f65ba8;
extern Rel43160Work *lbl_80f65bac;
extern const f32 lbl_80cf17b8[];
extern Vec3 lbl_80cf1410;
extern Vec3 lbl_80cf13d8;
extern Rel43160Probs lbl_80cf13e8;
extern const char lbl_80cf1448[];
extern const Rel43160AnimEntry lbl_80e56fc0[9];
extern const s32 lbl_80e56f70[10][2];

void func_80ca3bd0(void *, s32);
void func_80ca6134(void *);
void func_80ca4338(void *, Vec3);
void func_80ca3490(void *, s32, s32, s32, s32);

s32 func_80c88a5c(EvtEntry *evt, s32 isFirstCall);

s32 func_80c88a5c(EvtEntry *evt, s32 isFirstCall) {
    s32 i;
    (void)evt;

    if (isFirstCall) {
        lbl_80f65ba8 = 0;
        lbl_80f65bac = (Rel43160Work *)__memAlloc(1, sizeof(Rel43160Work));
        memset(lbl_80f65bac, 0, sizeof(Rel43160Work));

        lbl_80f65bac->f00004 = 0;
        lbl_80f65bac->f1f8c8 = 1;
        lbl_80f65bac->f00028 = lbl_80cf17b8[0];
        lbl_80f65bac->f202c4 = -1;
        lbl_80f65bac->f202c8 = -1;
        lbl_80f65bac->f0002c = lbl_80cf17b8[0x14 / 4];
        lbl_80f65bac->f1f8cc = 0;

        func_80ca3bd0(lbl_80f65bac->f1f8ec, 1);
        func_80ca6134(lbl_80f65bac->f1f990);

        func_80ca4338(lbl_80f65bac->f1fa78, lbl_80cf1410);

        lbl_80f65bac->f1f8d0 = 0;
        {
            Vec3 v2 = lbl_80cf13d8;
            lbl_80f65bac->f1fa6c = v2;
        }

        Rel43160Slot *slot = lbl_80f65bac->slots;
        for (i = 0; i < 500; i++, slot++) {
            slot->f00 = lbl_80cf17b8[0x18 / 4];
        }

        for (i = 0; i < 9; i++) {
            animGroupBaseAsync(lbl_80e56fc0[i].name, 0, NULL);
        }
        animGroupBaseAsync(lbl_80cf1448, 0, NULL);
        animGroupBaseAsync(lbl_80cf1448 + 0xc, 0, NULL);

        s32 cd = 0;
        for (i = 0; i < 10; i++) {
            Rel43160Probs probs = lbl_80cf13e8;
            if (cd > 0) {
                lbl_80f65bac->f2029c[i] = lbl_80e56f70[i][0];
                cd--;
            } else if (irand(99) < probs.vals[i]) {
                lbl_80f65bac->f2029c[i] = lbl_80e56f70[i][0];
            } else {
                lbl_80f65bac->f2029c[i] = lbl_80e56f70[i][1];
                cd = 2;
            }
        }
    }

    switch (lbl_80f65bac->state) {
        case 0: {
            lbl_80f65bac->state++;
            lbl_80f65bac->f00008 = 1;
            Rel43160Work *w = lbl_80f65bac;
            func_80ca3490(w->f00054, 0, 0, 6, 3);
            w->f00274 = lbl_80cf1448 + 0x16;
            break;
        }

        case 1: {
            s32 ready = 1;
            for (i = 0; i < 9; i++) {
                if (animGroupBaseAsync(lbl_80e56fc0[i].name, 0, NULL) == 0) {
                    ready = 0;
                }
            }
            if (animGroupBaseAsync(lbl_80cf1448, 0, NULL) == 0) {
                ready = 0;
            }
            if (animGroupBaseAsync(lbl_80cf1448 + 0xc, 0, NULL) == 0) {
                ready = 0;
            }
            if (ready != 0) {
                lbl_80f65bac->f202c4 = animPoseEntry(lbl_80cf1448, 0);
                lbl_80f65bac->f202c8 = animPoseEntry(lbl_80cf1448 + 0xc, 0);
                lbl_80f65bac->state++;
            }
            break;
        }

        default:
            return 2;
    }

    return 0;
}

}
