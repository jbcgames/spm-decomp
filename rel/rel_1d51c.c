#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mapdrv.h>
#include <spm/camdrv.h>
#include <spm/system.h>
#include <spm/fairy.h>
#include <spm/guide.h>
#include <msl/math.h>

typedef struct { f32 x, y, z, w; } Quat;

#ifdef __cplusplus
extern "C" {
#endif

extern const char lbl_80ccfde8[];
extern const f32 lbl_80ccff60[];
extern u8 *lbl_80f65010;
extern f32 lbl_80f65014;
extern f32 lbl_80f65018;

#define F_10    lbl_80ccff60[0]
#define F_0     lbl_80ccff60[1]
#define F_1     lbl_80ccff60[2]
#define F_90    lbl_80ccff60[4]
#define F_270   lbl_80ccff60[5]
#define F_D2R   lbl_80ccff60[8]
#define F_HALF  lbl_80ccff60[11]
#define F_M10   lbl_80ccff60[15]
#define F_20    lbl_80ccff60[27]
#define F_M5    lbl_80ccff60[44]
#define F_5     lbl_80ccff60[45]
#define F_01    lbl_80ccff60[46]
#define F_M90   lbl_80ccff60[47]

s32 func_80c62e18(EvtEntry *entry, bool firstRun);
s32 func_80c63130(EvtEntry *entry, bool firstRun);
s32 func_80c633a8(EvtEntry *entry, bool firstRun);
s32 func_80c634d4(EvtEntry *entry, bool firstRun);
void func_80c63534(s32 camId, u8 *cam);
void func_80c63630(void);
s32 func_80c6369c(EvtEntry *entry, bool firstRun);

s32 func_80c62e18(EvtEntry *entry, bool firstRun) {
    Mtx34 mtx1;
    Mtx34 rotMtx;
    Mtx34 invMtx;
    Quat qCur;
    Quat qDst;
    Quat qOut;
    u8 *obj;
    f32 step;
    f32 target;
    f32 oldAngle;

    (void)entry;
    (void)firstRun;

    marioGetPtr();
    obj = (u8 *)mapGetMapObj(lbl_80ccfde8 + 0x168);

    if (*(s16 *)(lbl_80f65010 + 2) == 0) {
        step = F_M5;
        target = F_M10;
    } else {
        target = F_10;
        step = F_5;
    }

    oldAngle = *(f32 *)(lbl_80f65010 + 0xc4);
    *(f32 *)(lbl_80f65010 + 0xc4) = reviseAngle(oldAngle + step);

    if (*(u16 *)lbl_80f65010 & 1) {
        *(f32 *)(lbl_80f65010 + 0xc8) = F_20;
        if (target < F_0) {
            *(f32 *)(lbl_80f65010 + 0xcc) -= F_HALF;
            if (*(f32 *)(lbl_80f65010 + 0xcc) < target) {
                *(f32 *)(lbl_80f65010 + 0xcc) = target;
            }
        } else {
            *(f32 *)(lbl_80f65010 + 0xcc) += F_HALF;
            if (*(f32 *)(lbl_80f65010 + 0xcc) > target) {
                *(f32 *)(lbl_80f65010 + 0xcc) = target;
            }
        }
    } else {
        if ((oldAngle < F_90 && *(f32 *)(lbl_80f65010 + 0xc4) > F_270) ||
            (oldAngle > F_270 && *(f32 *)(lbl_80f65010 + 0xc4) < F_90)) {
            *(f32 *)(lbl_80f65010 + 0xc8) *= F_HALF;
            if (*(f32 *)(lbl_80f65010 + 0xc8) < F_5) {
                *(f32 *)(lbl_80f65010 + 0xc8) = F_0;
                *(f32 *)(lbl_80f65010 + 0xc4) = F_0;
                *(f32 *)(lbl_80f65010 + 0xcc) = F_0;
                ((void (*)(Mtx34))PSMTXIdentity)(*(Mtx34 *)(lbl_80f65010 + 0xd0));
                return EVT_RET_CONTINUE;
            }
        }
        *(f32 *)(lbl_80f65010 + 0xcc) = F_0;
    }

    mtx1[0][0] = *(f32 *)(lbl_80f65010 + 0x04);
    mtx1[1][0] = *(f32 *)(lbl_80f65010 + 0x08);
    mtx1[2][0] = *(f32 *)(lbl_80f65010 + 0x0c);
    mtx1[0][1] = *(f32 *)(lbl_80f65010 + 0x10);
    mtx1[1][1] = *(f32 *)(lbl_80f65010 + 0x14);
    mtx1[2][1] = *(f32 *)(lbl_80f65010 + 0x18);
    mtx1[0][2] = *(f32 *)(lbl_80f65010 + 0x1c);
    mtx1[1][2] = *(f32 *)(lbl_80f65010 + 0x20);
    mtx1[2][2] = *(f32 *)(lbl_80f65010 + 0x24);
    mtx1[0][3] = F_0;
    mtx1[1][3] = F_0;
    mtx1[2][3] = F_0;
    ((void (*)(const Mtx34, Mtx34))PSMTXInverse)(mtx1, invMtx);

    ((void (*)(Quat *, const Mtx34))QUATMtx)(&qCur, *(Mtx34 *)(lbl_80f65010 + 0xd0));
    ((void (*)(Quat *, const Mtx34))QUATMtx)(&qDst, invMtx);
    ((void (*)(const Quat *, const Quat *, Quat *, f32))QUATSlerp)(&qCur, &qDst, &qOut, F_01);
    ((void (*)(Mtx34, const Quat *))PSMTXQuat)(*(Mtx34 *)(lbl_80f65010 + 0xd0), &qOut);
    ((void (*)(const Mtx34, Mtx34))PSMTXCopy)(*(Mtx34 *)(lbl_80f65010 + 0xd0), *(Mtx34 *)(obj + 0xb8));

    {
        f32 s = (f32)sin(F_D2R * *(f32 *)(lbl_80f65010 + 0xc4));
        ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rotMtx, 'Z', F_D2R * (*(f32 *)(lbl_80f65010 + 0xc8) * s + *(f32 *)(lbl_80f65010 + 0xcc)));
    }
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(rotMtx, *(Mtx34 *)(obj + 0xb8), *(Mtx34 *)(obj + 0xb8));
    *(u32 *)obj |= 0x00200100U;
    return 0;
}

s32 func_80c63130(EvtEntry *entry, bool firstRun) {
    EvtVar *args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    u8 *gw = (u8 *)guideGetWork();
    s32 total = fairyGetNum() + fairyGetNumExtra();
    f32 t, ty, invT;
    s32 i;

    if (firstRun) {
        *(f32 *)(gw + 0x98) = *(f32 *)(gw + 0x40);
        *(f32 *)(gw + 0x9c) = *(f32 *)(gw + 0x44);
        *(f32 *)(gw + 0xa0) = *(f32 *)(gw + 0x48);
        for (i = 0; i < total; i++) {
            u8 *fp = (u8 *)fairyIdToPtr(i);
            if (fp != NULL) {
                *(f32 *)(fp + 0xb0) = *(f32 *)(fp + 0x48);
                *(f32 *)(fp + 0xb4) = *(f32 *)(fp + 0x4c);
                *(f32 *)(fp + 0xb8) = *(f32 *)(fp + 0x50);
            }
        }
        *(s32 *)((u8 *)entry + 0x74) = 0;
    }

    t = intplGetValue(11, F_0, F_1, *(s32 *)((u8 *)entry + 0x74), 30);
    if (t < F_HALF) {
        ty = F_0;
    } else {
        ty = (t - F_HALF) / F_HALF;
    }

    invT = F_1 - t;
    *(f32 *)(gw + 0x40) = *(f32 *)(gw + 0x98) + t * (x - *(f32 *)(gw + 0x98));
    *(f32 *)(gw + 0x48) = *(f32 *)(gw + 0xa0) + t * (z - *(f32 *)(gw + 0xa0));
    *(f32 *)(gw + 0x44) = *(f32 *)(gw + 0x9c) + ty * (y - *(f32 *)(gw + 0x9c));
    {
        Vec3 sc = { invT, invT, invT };
        *(Vec3 *)(gw + 0x64) = sc;
    }

    for (i = 0; i < total; i++) {
        u8 *fp = (u8 *)fairyIdToPtr(i);
        if (fp != NULL) {
            *(f32 *)(fp + 0x48) = *(f32 *)(fp + 0xb0) + t * (x - *(f32 *)(fp + 0xb0));
            *(f32 *)(fp + 0x50) = *(f32 *)(fp + 0xb8) + t * (z - *(f32 *)(fp + 0xb8));
            *(f32 *)(fp + 0x4c) = *(f32 *)(fp + 0xb4) + ty * (y - *(f32 *)(fp + 0xb4));
            {
                Vec3 sc = { invT, invT, invT };
                *(Vec3 *)(fp + 0x80) = sc;
            }
        }
    }

    (*(s32 *)((u8 *)entry + 0x74))++;
    if (*(s32 *)((u8 *)entry + 0x74) > 30) {
        return EVT_RET_CONTINUE;
    }
    return 0;
}

s32 func_80c633a8(EvtEntry *entry, bool firstRun) {
    u8 *gw = (u8 *)guideGetWork();
    s32 i;
    s32 total = fairyGetNum() + fairyGetNumExtra();
    f32 t;

    if (firstRun) {
        *(s32 *)((u8 *)entry + 0x74) = 0;
    }

    t = intplGetValue(11, F_0, F_1, *(s32 *)((u8 *)entry + 0x74), 15);
    {
        Vec3 sc = { t, t, t };
        *(Vec3 *)(gw + 0x64) = sc;
    }
    for (i = 0; i < total; i++) {
        u8 *fp = (u8 *)fairyIdToPtr(i);
        if (fp != NULL) {
            Vec3 sc = { t, t, t };
            *(Vec3 *)(fp + 0x80) = sc;
        }
    }

    (*(s32 *)((u8 *)entry + 0x74))++;
    if (*(s32 *)((u8 *)entry + 0x74) > 15) {
        return EVT_RET_CONTINUE;
    }
    return 0;
}

s32 func_80c634d4(EvtEntry *entry, bool firstRun) {
    u8 *cam = (u8 *)camGetPtr(5);
    u8 *mp = (u8 *)marioGetPtr();
    (void)entry;
    (void)firstRun;
    lbl_80f65014 = *(f32 *)(cam + 0x16c) - *(f32 *)(mp + 0x60);
    lbl_80f65018 = F_0;
    return EVT_RET_CONTINUE;
}

void func_80c63534(s32 camId, u8 *cam) {
    u8 *mp = (u8 *)marioGetPtr();
    (void)camId;
    if (*(u16 *)(mp + 0x2c) == 0x49) {
        *(f32 *)(cam + 0x1ac) += lbl_80f65018;
        *(f32 *)(cam + 0x1a0) += lbl_80f65018;
    } else {
        Vec3 v;
        ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(mp + 0x1370), &v, lbl_80f65014);
        ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), &v, &v);
        {
            f32 diff = v.y - *(f32 *)(cam + 0x1ac);
            if (__fabsf(diff - lbl_80f65018) > F_5) {
                f32 next = lbl_80f65018 + (diff - lbl_80f65018) * F_HALF;
                *(f32 *)(cam + 0x1ac) += next;
                *(f32 *)(cam + 0x1a0) += next;
                lbl_80f65018 = next;
            } else {
                *(f32 *)(cam + 0x1ac) += diff;
                *(f32 *)(cam + 0x1a0) += diff;
                lbl_80f65018 = diff;
            }
        }
    }
}

void func_80c63630(void) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 z = F_0;
    if (!(*(u32 *)(mp + 4) & 0x40U)) {
        switch (*(s16 *)(lbl_80f65010 + 2)) {
            case 0:
                z = F_M90;
                break;
            case 1:
                break;
        }
        *(f32 *)(mp + 0x64) = z;
        *(f32 *)(mp + 0xe8) = z;
        *(f32 *)(mp + 0xf4) = z;
    }
}

s32 func_80c6369c(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    ((void (*)(f32))func_80058840)(evtGetFloat(entry, entry->pCurData[0]));
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
