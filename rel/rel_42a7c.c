#include <common.h>
#include <spm/system.h>

extern "C" {

typedef struct {
    f32 f00;
    f32 f04;
    s32 f08;
    s32 count;
} Rel42a7cWave; // size 0x10

typedef struct {
    u8 pad00000[0x1f8cc];
    s32 f1f8cc;                  // 0x1f8cc
    u8 pad1f8d0[8];              // 0x1f8d0
    f32 f1f8d8;                  // 0x1f8d8
    s32 f1f8dc;                  // 0x1f8dc
    s32 f1f8e0;                  // 0x1f8e0
    s32 f1f8e4;                  // 0x1f8e4
    u8 pad1f8e8[0x9b4];          // 0x1f8e8
    Rel42a7cWave *waves[10];     // 0x2029c
} Rel42a7cWork;

typedef struct {
    s32 vals[6];
} Rel42a7cTbl6;

typedef struct {
    s32 vals[10];
} Rel42a7cTbl10;

extern Rel42a7cWork *lbl_80f65bac;
extern const f32 lbl_80cf17b8[];
extern const f64 lbl_80cf18c8;
extern const Rel42a7cTbl6 lbl_80cf1380;
extern const Rel42a7cTbl6 lbl_80cf1398;
extern const Rel42a7cTbl10 lbl_80cf13b0;

s32 func_80c88ec8(f32, s32, s32, s32);
s32 func_80ca8818(void *);

void func_80c88378(void);

void func_80c88378(void) {
    Rel42a7cWave *p;
    s32 i;
    s32 arr[15];

    lbl_80f65bac->f1f8d8 = lbl_80cf17b8[0];
    p = lbl_80f65bac->waves[lbl_80f65bac->f1f8cc];
    while (p->count > 0) {
        for (i = 0; i < p->count; i++) {
            f32 t = p->f00 + frand(p->f04 - p->f00);
            if (func_80c88ec8(t, p->f08, 1, -1)) {
                lbl_80f65bac->f1f8dc++;
                lbl_80f65bac->f1f8e0++;
                lbl_80f65bac->f1f8e4++;
                if (t > lbl_80f65bac->f1f8d8) {
                    lbl_80f65bac->f1f8d8 = t;
                }
            }
        }
        p++;
    }

    Rel42a7cTbl10 tblC;
    Rel42a7cTbl6 tblA;
    Rel42a7cTbl6 tblB;
    tblA = lbl_80cf1380;
    tblB = lbl_80cf1398;
    tblC = lbl_80cf13b0;

    s32 n0 = func_80ca8818(&tblA);
    s32 n1 = func_80ca8818(&tblB);
    s32 n2 = func_80ca8818(&tblC);

    for (i = 0; i < 15; i++) {
        arr[i] = -1;
    }

    s32 total = 0;
    for (i = 0; i < n0; i++) {
        arr[total] = 0;
        total++;
    }
    for (i = 0; i < n1; i++) {
        arr[total] = 1;
        total++;
    }
    for (i = 0; i < n2; i++) {
        arr[total] = 2;
        total++;
    }

    s32 counts[3];
    counts[0] = 0;
    counts[1] = 0;
    counts[2] = 0;

    for (i = 0; i < total; i++) {
        s32 kind = arr[i];
        s32 tries;
        f32 t;

        if (kind >= 3) {
            kind = 0;
        }

        tries = 0;
        while (1) {
            switch (kind) {
                case 2:
                    switch (counts[2]) {
                        case 0:
                        case 2:
                            t = lbl_80cf17b8[0x04 / 4] + frand(lbl_80cf17b8[0x08 / 4]);
                            break;
                        case 1:
                            t = lbl_80cf17b8[0x08 / 4] + frand(lbl_80cf17b8[0x08 / 4]);
                            break;
                        default:
                            t = lbl_80cf17b8[0x0c / 4] + frand(lbl_80cf17b8[0x10 / 4]);
                            break;
                    }
                    break;

                case 1:
                    if (counts[1] == 0) {
                        t = lbl_80cf17b8[0x04 / 4] + frand(lbl_80cf17b8[0x08 / 4]);
                    } else {
                        t = lbl_80cf17b8[0x0c / 4] + frand(lbl_80cf17b8[0x10 / 4]);
                    }
                    break;

                default:
                    t = lbl_80cf17b8[0x0c / 4] + frand(lbl_80cf17b8[0x10 / 4]);
                    break;
            }

            if (!(t >= (f64)lbl_80f65bac->f1f8d8 - lbl_80cf18c8)) {
                break;
            }
            tries++;
            if (tries > 500) {
                t = lbl_80cf17b8[0];
                break;
            }
        }

        counts[kind]++;
        if (func_80c88ec8(t, 3, 1, kind)) {
            lbl_80f65bac->f1f8dc++;
            lbl_80f65bac->f1f8e0++;
            lbl_80f65bac->f1f8e4++;
        }
    }
}

}
