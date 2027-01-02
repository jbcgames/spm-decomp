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

extern const char lbl_80ccfa08[];
extern const f32 lbl_80ccfae8[];
extern u8 *lbl_80f65008;

#define F_10    lbl_80ccfae8[0]
#define F_0     lbl_80ccfae8[1]
#define F_1     lbl_80ccfae8[2]
#define F_90    lbl_80ccfae8[4]
#define F_270   lbl_80ccfae8[5]
#define F_D2R   lbl_80ccfae8[6]
#define F_M10   lbl_80ccfae8[22]
#define F_M5    lbl_80ccfae8[30]
#define F_5     lbl_80ccfae8[31]
#define F_20    lbl_80ccfae8[32]
#define F_HALF  lbl_80ccfae8[33]
#define F_01    lbl_80ccfae8[34]
#define F_M325  lbl_80ccfae8[35]

s32 func_80c60178(EvtEntry *entry, bool firstRun);
s32 func_80c60490(EvtEntry *entry, bool firstRun);
s32 func_80c60708(EvtEntry *entry, bool firstRun);
void func_80c60834(void);
s32 func_80c608b4(EvtEntry *entry, bool firstRun);

s32 func_80c60178(EvtEntry *entry, bool firstRun) {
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
    obj = (u8 *)mapGetMapObj(lbl_80ccfa08 + 0xd4);

    if (*(s16 *)(lbl_80f65008 + 2) == 0) {
        step = F_M5;
        target = F_M10;
    } else {
        target = F_10;
        step = F_5;
    }

    oldAngle = *(f32 *)(lbl_80f65008 + 0x94);
    *(f32 *)(lbl_80f65008 + 0x94) = reviseAngle(oldAngle + step);

    if (*(u16 *)lbl_80f65008 & 1) {
        *(f32 *)(lbl_80f65008 + 0x98) = F_20;
        if (target < F_0) {
            *(f32 *)(lbl_80f65008 + 0x9c) -= F_HALF;
            if (*(f32 *)(lbl_80f65008 + 0x9c) < target) {
                *(f32 *)(lbl_80f65008 + 0x9c) = target;
            }
        } else {
            *(f32 *)(lbl_80f65008 + 0x9c) += F_HALF;
            if (*(f32 *)(lbl_80f65008 + 0x9c) > target) {
                *(f32 *)(lbl_80f65008 + 0x9c) = target;
            }
        }
    } else {
        if ((oldAngle < F_90 && *(f32 *)(lbl_80f65008 + 0x94) > F_270) ||
            (oldAngle > F_270 && *(f32 *)(lbl_80f65008 + 0x94) < F_90)) {
            *(f32 *)(lbl_80f65008 + 0x98) *= F_HALF;
            if (*(f32 *)(lbl_80f65008 + 0x98) < F_5) {
                *(f32 *)(lbl_80f65008 + 0x98) = F_0;
                *(f32 *)(lbl_80f65008 + 0x94) = F_0;
                *(f32 *)(lbl_80f65008 + 0x9c) = F_0;
                ((void (*)(Mtx34))PSMTXIdentity)(*(Mtx34 *)(lbl_80f65008 + 0xa0));
                return EVT_RET_CONTINUE;
            }
        }
        *(f32 *)(lbl_80f65008 + 0x9c) = F_0;
    }

    mtx1[0][0] = *(f32 *)(lbl_80f65008 + 0x04);
    mtx1[1][0] = *(f32 *)(lbl_80f65008 + 0x08);
    mtx1[2][0] = *(f32 *)(lbl_80f65008 + 0x0c);
    mtx1[0][1] = *(f32 *)(lbl_80f65008 + 0x10);
    mtx1[1][1] = *(f32 *)(lbl_80f65008 + 0x14);
    mtx1[2][1] = *(f32 *)(lbl_80f65008 + 0x18);
    mtx1[0][2] = *(f32 *)(lbl_80f65008 + 0x1c);
    mtx1[1][2] = *(f32 *)(lbl_80f65008 + 0x20);
    mtx1[2][2] = *(f32 *)(lbl_80f65008 + 0x24);
    mtx1[0][3] = F_0;
    mtx1[1][3] = F_0;
    mtx1[2][3] = F_0;
    ((void (*)(const Mtx34, Mtx34))PSMTXInverse)(mtx1, invMtx);

    ((void (*)(Quat *, const Mtx34))QUATMtx)(&qCur, *(Mtx34 *)(lbl_80f65008 + 0xa0));
    ((void (*)(Quat *, const Mtx34))QUATMtx)(&qDst, invMtx);
    ((void (*)(const Quat *, const Quat *, Quat *, f32))QUATSlerp)(&qCur, &qDst, &qOut, F_01);
    ((void (*)(Mtx34, const Quat *))PSMTXQuat)(*(Mtx34 *)(lbl_80f65008 + 0xa0), &qOut);
    ((void (*)(const Mtx34, Mtx34))PSMTXCopy)(*(Mtx34 *)(lbl_80f65008 + 0xa0), *(Mtx34 *)(obj + 0xb8));

    {
        f32 s = (f32)sin(F_D2R * *(f32 *)(lbl_80f65008 + 0x94));
        ((void (*)(Mtx34, s8, f32))PSMTXRotRad)(rotMtx, 'Z', F_D2R * (*(f32 *)(lbl_80f65008 + 0x98) * s + *(f32 *)(lbl_80f65008 + 0x9c)));
    }
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(rotMtx, *(Mtx34 *)(obj + 0xb8), *(Mtx34 *)(obj + 0xb8));
    *(u32 *)obj |= 0x00200100U;
    return 0;
}

s32 func_80c60490(EvtEntry *entry, bool firstRun) {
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

s32 func_80c60708(EvtEntry *entry, bool firstRun) {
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

void func_80c60834(void) {
    u8 *mp = (u8 *)marioGetPtr();
    f32 z = F_0;
    if (!(*(u32 *)(mp + 4) & 0x40U)) {
        switch (*(s16 *)(lbl_80f65008 + 2)) {
            case 0:
                z = F_0;
                break;
            case 1:
                z = F_0;
                break;
            case 2:
                z = F_M325;
                break;
        }
        *(f32 *)(mp + 0x64) = z;
        *(f32 *)(mp + 0xe8) = z;
        *(f32 *)(mp + 0xf4) = z;
    }
}

s32 func_80c608b4(EvtEntry *entry, bool firstRun) {
    (void)firstRun;
    ((void (*)(f32))func_80058840)(evtGetFloat(entry, entry->pCurData[0]));
    return EVT_RET_CONTINUE;
}

#ifdef __cplusplus
}
#endif
