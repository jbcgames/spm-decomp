#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern u8 *lbl_805ae9fc;
extern u8 lbl_8042a988[];

extern u8 *marioGetPtr(void);
extern void animPoseSetAnim(s32, const char *, s32);
extern u8 *npcEntryFromSetupEnemy(s32, Vec *, s32, void *);
extern s32 evtCheckID(s32);
extern void *npcGetScript(u8 *, s32);
extern u8 *evtEntry(void *, s32, s32);
extern void func_801ef874(u8 *);
extern s32 marioKeyOffChk(void);
extern s32 irand(s32);
extern f64 fabs(f64);

s32 func_801efa38(void);

s32 func_801efa38(void) {
    u8 *w = lbl_805ae9fc;
    u8 *mario = marioGetPtr();
    f32 dt;
    s32 i;

    if (!w) {
        return 2;
    }

    dt = *(u8 **)(w + 0x24) ? *(f32 *)(*(u8 **)(w + 0x24) + 0x444) : 0.0f;

    switch (*(s32 *)(w + 0)) {
        case 3:
            *(s32 *)(w + 0) = 4;
            for (i = 0; i < *(s32 *)(w + 4); i++) {
                u8 *e = w + 8 + i * 0x20;
                u8 *n;
                animPoseSetAnim(*(s32 *)(*(u8 **)(e + 0x18) + 0x48), "E_1", 1);
                n = npcEntryFromSetupEnemy(0, (Vec *)e, 0x66, lbl_8042a988);
                *(u8 **)(e + 0x1c) = n;
                *(s32 *)(n + 0x510) = i;
            }
        case 4: {
            s32 allDone = 1;
            for (i = 0; i < *(s32 *)(w + 4); i++) {
                u8 *e = w + 8 + i * 0x20;
                u8 *n = *(u8 **)(e + 0x1c);
                if (evtCheckID(*(s32 *)(n + 0x390))) {
                    allDone = 0;
                    break;
                }
            }
            if (allDone) {
                for (i = 0; i < *(s32 *)(w + 4); i++) {
                    u8 *e = w + 8 + i * 0x20;
                    u8 *n = *(u8 **)(e + 0x1c);
                    u8 *ev = evtEntry(npcGetScript(n, 1), 0, 0x20);
                    *(u8 **)(ev + 0x168) = n;
                    *(s32 *)(n + 0x394) = *(s32 *)(ev + 0x158);
                }
                *(s32 *)(w + 0) = 5;
            }
            break;
        }
        case 5:
            func_801ef874(w);
            *(f32 *)(w + 0x308) -= dt;
            if (*(f32 *)(w + 0x308) < 0.0f) {
                *(f32 *)(w + 0x308) = 0.0f;
            }
            if (*(f32 *)(w + 0x308) <= 0.0f) {
                *(f32 *)(w + 0x308) = 10.0f;
                if (!marioKeyOffChk()) {
                    for (i = 0; i < 100; i++) {
                        s32 idx = irand(*(s32 *)(w + 4) - 1);
                        u8 *n = *(u8 **)(w + 8 + idx * 0x20 + 0x1c);
                        if (!*(s32 *)(n + 0x514) && !*(s32 *)(n + 0x51c) &&
                            fabs((f64)(*(f32 *)(n + 0x2a0) - *(f32 *)(mario + 0x5c))) <= 300.0 &&
                            fabs((f64)(*(f32 *)(n + 0x2a4) - *(f32 *)(mario + 0x60))) <= 300.0 &&
                            *(s32 *)(n + 0x518) <= 0) {
                            *(s32 *)(n + 0x518) = 1;
                            break;
                        }
                    }
                }
            }
            break;
        case 6:
            *(s32 *)(w + 0) = 7;
        case 7: {
            s32 allIdle = 1;
            for (i = 0; i < *(s32 *)(w + 4); i++) {
                u8 *n = *(u8 **)(w + 8 + i * 0x20 + 0x1c);
                if (*(s32 *)(n + 0x518) > 0) {
                    allIdle = 0;
                    break;
                }
            }
            if (!allIdle) {
                func_801ef874(w);
                break;
            } else {
                s32 r = irand(1);
                *(s32 *)(w + 0) = 8;
                for (i = 0; i < *(s32 *)(w + 4); i++) {
                    u8 *n = *(u8 **)(w + 8 + i * 0x20 + 0x1c);
                    if ((i % 2) == r) {
                        *(s32 *)(n + 0x520) = i * 500;
                        *(s32 *)(n + 0x518) = 3;
                    } else {
                        *(s32 *)(n + 0x520) = 0;
                        *(s32 *)(n + 0x518) = 0;
                    }
                }
            }
        }
        case 8: {
            s32 allIdle = 1;
            func_801ef874(w);
            for (i = 0; i < *(s32 *)(w + 4); i++) {
                u8 *n = *(u8 **)(w + 8 + i * 0x20 + 0x1c);
                if (*(s32 *)(n + 0x518) > 0) {
                    allIdle = 0;
                    break;
                }
            }
            if (allIdle) {
                *(s32 *)(w + 0) = 5;
            }
            break;
        }
    }

    return 0;
}

}
