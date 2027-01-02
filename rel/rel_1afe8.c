#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mapdrv.h>
#include <spm/hitdrv.h>
#include <spm/camdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <msl/string.h>
#include <msl/math.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const char lbl_80ccfde8[];
extern const f32 lbl_80ccff60[];
extern Vec3 lbl_80ccfbe0;
extern Vec3 lbl_80ccfbec;
extern Vec3 lbl_80ccfbf8;
extern Vec3 lbl_80ccfc04;
extern Vec3 lbl_80ccfc10;
extern Vec3 lbl_80ccfc1c;
extern Vec3 lbl_80ccfc28;
extern Vec3 lbl_80ccfc34;
extern Vec3 lbl_80ccfc40;
extern Vec3 lbl_80ccfc4c;
extern Vec3 lbl_80ccfc58;
extern Vec3 lbl_80ccfc64;
extern u8 *lbl_80f65010;

extern void func_801502bc(void);
extern void sincosf(f32 x, f32 *s, f32 *c);

#define F_10    lbl_80ccff60[0]
#define F_0     lbl_80ccff60[1]
#define F_1     lbl_80ccff60[2]
#define F_M1    lbl_80ccff60[3]
#define F_90    lbl_80ccff60[4]
#define F_270   lbl_80ccff60[5]
#define F_4     lbl_80ccff60[6]
#define F_M4    lbl_80ccff60[7]
#define F_D2R   lbl_80ccff60[8]
#define F_60    lbl_80ccff60[9]
#define F_40    lbl_80ccff60[10]
#define F_HALF  lbl_80ccff60[11]

void func_80c608e4(void);
void func_80c60a2c(void);
s32 func_80c60f34(EvtEntry *entry, bool firstRun);
s32 func_80c61368(u8 *arg0, HitObj *hit);
void func_80c61428(EvtEntry *entry, s32 dir);

void func_80c608e4(void) {
    u8 *obj = (u8 *)mapGetMapObj(lbl_80ccfde8);
    *(f32 *)(obj + 0xb8) = *(f32 *)(lbl_80f65010 + 0x04);
    *(f32 *)(obj + 0xc8) = *(f32 *)(lbl_80f65010 + 0x08);
    *(f32 *)(obj + 0xd8) = *(f32 *)(lbl_80f65010 + 0x0c);
    *(f32 *)(obj + 0xbc) = *(f32 *)(lbl_80f65010 + 0x10);
    *(f32 *)(obj + 0xcc) = *(f32 *)(lbl_80f65010 + 0x14);
    *(f32 *)(obj + 0xdc) = *(f32 *)(lbl_80f65010 + 0x18);
    *(f32 *)(obj + 0xc0) = *(f32 *)(lbl_80f65010 + 0x1c);
    *(f32 *)(obj + 0xd0) = *(f32 *)(lbl_80f65010 + 0x20);
    *(f32 *)(obj + 0xe0) = *(f32 *)(lbl_80f65010 + 0x24);
    *(f32 *)(obj + 0xc4) = (*(f32 *)(lbl_80f65010 + 0x4c) - *(f32 *)(lbl_80f65010 + 0x58)) / F_10;
    *(f32 *)(obj + 0xd4) = (*(f32 *)(lbl_80f65010 + 0x50) - *(f32 *)(lbl_80f65010 + 0x5c)) / F_10;
    *(f32 *)(obj + 0xe4) = (*(f32 *)(lbl_80f65010 + 0x54) - *(f32 *)(lbl_80f65010 + 0x60)) / F_10;
    *(u32 *)obj |= 0x00200100U;
    mapObjRotate(lbl_80ccfde8 + 0x0b, F_0, F_0, *(f32 *)(lbl_80f65010 + 0xb4));
    mapObjRotate(lbl_80ccfde8 + 0x18, F_0, F_0, *(f32 *)(lbl_80f65010 + 0xb4));
}

void func_80c60a2c(void) {
    Mtx34 rotMtx;
    Mtx34 tmpMtx;
    Mtx34 mtx;
    Vec3 pos;
    Vec3 tmp;
    Vec3 camDir;
    Vec3 cross;
    Vec3 up;
    f32 s, c;
    f32 zSign;
    f32 zOff;
    f32 scale;
    f32 ang;
    u8 *mp = (u8 *)marioGetPtr();

    scale = marioGetScale();
    zSign = F_1;
    zOff = F_0;

    mtx[0][0] = *(f32 *)(mp + 0x1364) * scale;
    mtx[1][0] = *(f32 *)(mp + 0x1368) * scale;
    mtx[2][0] = *(f32 *)(mp + 0x136c) * scale;
    mtx[0][1] = *(f32 *)(mp + 0x1370) * scale;
    mtx[1][1] = *(f32 *)(mp + 0x1374) * scale;
    mtx[2][1] = *(f32 *)(mp + 0x1378) * scale;
    mtx[0][2] = *(f32 *)(mp + 0x137c) * scale;
    mtx[1][2] = *(f32 *)(mp + 0x1380) * scale;
    mtx[2][2] = *(f32 *)(mp + 0x1384) * scale;
    mtx[0][3] = F_0;
    mtx[1][3] = F_0;
    mtx[2][3] = F_0;

    if ((s32)marioCheck3d() == 1) {
        if (*(f32 *)(lbl_80f65010 + 0x14) < F_0) {
            ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmpMtx, F_1, F_1, F_M1);
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mtx, tmpMtx, mtx);
            zSign *= F_M1;
        }
        pos = *(Vec3 *)(mp + 0x5c);
        ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65010 + 0x04), &tmp, *(f32 *)(mp + 0x8c));
        ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&pos, &tmp, &pos);
        ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65010 + 0x10), &tmp, *(f32 *)(mp + 0x90));
        ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&pos, &tmp, &pos);
        ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65010 + 0x1c), &tmp, *(f32 *)(mp + 0x94));
        ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&pos, &tmp, &pos);

        {
            u8 *cam = (u8 *)camGetPtr(5);
            ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECSubtract)((Vec3 *)(cam + 0x15c), &pos, &camDir);
            camDir.z = F_0;
            ((void (*)(const Vec3 *, Vec3 *))PSVECNormalize)(&camDir, &camDir);
            up.x = *(f32 *)(mp + 0x1370);
            up.y = *(f32 *)(mp + 0x1374);
            up.z = F_0;
            ((void (*)(const Vec3 *, Vec3 *))PSVECNormalize)(&up, &up);
            ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECCrossProduct)(&camDir, &up, &cross);
        }

        if ((*(s16 *)(lbl_80f65010 + 2) == 1 && zSign > F_0 && cross.z > F_0) ||
            (*(s16 *)(lbl_80f65010 + 2) == 0 && zSign < F_0 && cross.z < F_0)) {
            ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmpMtx, F_1, F_1, F_M1);
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mtx, tmpMtx, mtx);
            zSign *= F_M1;
        }

        if (*(s16 *)(lbl_80f65010 + 2) == 0) {
            if (zSign > F_0) {
                func_801502bc();
                *(f32 *)(mp + 0x178) = F_90;
                *(f32 *)(mp + 0x174) = F_90;
            } else {
                func_801502bc();
            }
        } else {
            if (zSign > F_0) {
                func_801502bc();
            } else {
                func_801502bc();
                *(f32 *)(mp + 0x178) = F_90;
                *(f32 *)(mp + 0x174) = F_90;
            }
        }
    }

    ang = reviseAngle(*(f32 *)(mp + 0x180));
    if (ang >= F_90 && ang <= F_270) {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmpMtx, F_1, F_1, F_M1);
        ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mtx, tmpMtx, mtx);
        zSign *= F_M1;
    }

    if ((s32)marioCheck3d() == 1) {
        zOff = (zSign < F_0) ? F_4 : F_M4;
        ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(tmpMtx, F_0, F_0, zOff);
        ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(tmpMtx, mtx, mtx);
    }

    ((void (*)(Mtx34, const Vec3 *, f32))PSMTXRotAxisRad)(rotMtx, (Vec3 *)(mp + 0x1370),
        F_D2R * reviseAngle(*(f32 *)(mp + 0x180) - *(f32 *)(mp + 0x170)));
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(rotMtx, mtx, mtx);

    if ((s32)marioCheck3d() == 1) {
        sincosf(*(f32 *)(mp + 0x170), &s, &c);
        {
            f32 r = -__fabsf(zOff);
            ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(tmpMtx, s * r, F_0, c * r);
            ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(tmpMtx, mtx, mtx);
        }
    }

    pos = *(Vec3 *)(lbl_80f65010 + 0x4c);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65010 + 0x04), &tmp, *(f32 *)(mp + 0x8c));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&pos, &tmp, &pos);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65010 + 0x10), &tmp, *(f32 *)(mp + 0x90));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&pos, &tmp, &pos);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65010 + 0x1c), &tmp, *(f32 *)(mp + 0x94));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&pos, &tmp, &pos);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(tmpMtx, pos.x, pos.y, pos.z);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(tmpMtx, mtx, *(Mtx34 *)(mp + 0x130c));
}

s32 func_80c60f34(EvtEntry *entry, bool firstRun) {
    Vec3 v;
    u8 *obj;
    s32 start;
    (void)firstRun;

    start = evtGetValue(entry, entry->pCurData[0]);
    lbl_80f65010 = (u8 *)__memAlloc(1, 0x100);
    memset(lbl_80f65010, 0, 0x100);

    obj = (u8 *)mapGetMapObj(lbl_80ccfde8);
    ((void (*)(const Mtx34, const Vec3 *, Vec3 *))PSMTXMultVec)(*(Mtx34 *)(obj + 0x28), (Vec3 *)(obj + 0x1c), &v);
    *(f32 *)(lbl_80f65010 + 0x58) = v.x;
    *(f32 *)(lbl_80f65010 + 0x5c) = v.y - F_10 * *(f32 *)(obj + 0x74);
    *(f32 *)(lbl_80f65010 + 0x60) = F_0;

    {
        Vec3 vx = lbl_80ccfbe0;
        *(Vec3 *)(lbl_80f65010 + 0x04) = vx;
    }
    {
        Vec3 vy = lbl_80ccfbec;
        *(Vec3 *)(lbl_80f65010 + 0x10) = vy;
    }
    {
        Vec3 vz = lbl_80ccfbf8;
        *(Vec3 *)(lbl_80f65010 + 0x1c) = vz;
    }
    *(Vec3 *)(lbl_80f65010 + 0x28) = *(Vec3 *)(lbl_80f65010 + 0x04);
    *(Vec3 *)(lbl_80f65010 + 0x34) = *(Vec3 *)(lbl_80f65010 + 0x10);
    *(Vec3 *)(lbl_80f65010 + 0x40) = *(Vec3 *)(lbl_80f65010 + 0x1c);

    *(s16 *)(lbl_80f65010 + 2) = (s16)start;
    switch (*(s16 *)(lbl_80f65010 + 2)) {
        case 0:
            *(Vec3 *)(lbl_80f65010 + 0x4c) = (Vec3) { -4715.0f, *(f32 *)(lbl_80f65010 + 0x5c), -90.0f };
            *(Vec3 *)(lbl_80f65010 + 0x6c) = (Vec3) { 1.0f, 0.0f, 0.0f };
            break;
        case 1:
            *(Vec3 *)(lbl_80f65010 + 0x4c) = (Vec3) { 4750.0f, *(f32 *)(lbl_80f65010 + 0x5c), 0.0f };
            *(Vec3 *)(lbl_80f65010 + 0x6c) = (Vec3) { -1.0f, 0.0f, 0.0f };
            break;
        default:
            __assert2(lbl_80ccfde8 + 0x25, 0x1b9, lbl_80ccfde8 + 0x2e, lbl_80ccfde8 + 0x30, start);
            break;
    }

    *(f32 *)(lbl_80f65010 + 0x64) = F_60;
    *(f32 *)(lbl_80f65010 + 0x68) = F_40;
    *(s32 *)(lbl_80f65010 + 0x7c) = 0;

    ((void (*)(const char *, const char *))hitBindMapObj)(lbl_80ccfde8 + 0x52, lbl_80ccfde8);
    ((void (*)(const char *, const char *))hitBindMapObj)(lbl_80ccfde8 + 0x5b, lbl_80ccfde8);
    func_80c608e4();
    ((void (*)(const char *))hitBindUpdate)(lbl_80ccfde8 + 0x52);
    ((void (*)(const char *))hitBindUpdate)(lbl_80ccfde8 + 0x5b);

    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65010 + 0x10), (Vec3 *)(lbl_80f65010 + 0x80), F_M1);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65010 + 0x10), (Vec3 *)(lbl_80f65010 + 0x8c), F_M1);

    ((void (*)(const char *, Vec3 *))mapObjGetPos)(lbl_80ccfde8 + 0x18, (Vec3 *)(lbl_80f65010 + 0x98));
    *(Vec3 *)(lbl_80f65010 + 0xb8) = *(Vec3 *)(lbl_80f65010 + 0x98);
    *(f32 *)(lbl_80f65010 + 0xb0) = *(f32 *)(lbl_80f65010 + 0x9c);
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECSubtract)((Vec3 *)(lbl_80f65010 + 0x98), (Vec3 *)(lbl_80f65010 + 0x58), (Vec3 *)(lbl_80f65010 + 0x98));

    ((void (*)(const char *, Vec3 *))mapObjGetPos)(lbl_80ccfde8 + 0x0b, (Vec3 *)(lbl_80f65010 + 0xa4));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(lbl_80f65010 + 0xb8), (Vec3 *)(lbl_80f65010 + 0xa4), (Vec3 *)(lbl_80f65010 + 0xb8));
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65010 + 0xb8), (Vec3 *)(lbl_80f65010 + 0xb8), F_HALF);
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECSubtract)((Vec3 *)(lbl_80f65010 + 0xb8), (Vec3 *)(lbl_80f65010 + 0x58), (Vec3 *)(lbl_80f65010 + 0xb8));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECSubtract)((Vec3 *)(lbl_80f65010 + 0xa4), (Vec3 *)(lbl_80f65010 + 0x58), (Vec3 *)(lbl_80f65010 + 0xa4));
    ((void (*)(Mtx34))PSMTXIdentity)(*(Mtx34 *)(lbl_80f65010 + 0xd0));
    return EVT_RET_CONTINUE;
}

s32 func_80c61368(u8 *arg0, HitObj *hit) {
    const char *name = hitGetName(hit);
    u32 attr = hitGetAttr(hit);
    if (attr & *(u32 *)(arg0 + 4)) {
        return 0;
    }
    if (attr & 0x40000000U) {
        if (strncmp(name, lbl_80ccfde8 + 0x52, 8) == 0) {
            return 0;
        }
    } else {
        if (strncmp(name, lbl_80ccfde8 + 0x5b, 8) == 0) {
            return 0;
        }
    }
    return 1;
}

void func_80c61428(EvtEntry *entry, s32 dir) {
    u8 *mp = (u8 *)marioGetPtr();
    {
        Vec3 vx = lbl_80ccfc34;
        *(Vec3 *)(mp + 0x1364) = vx;
    }
    {
        Vec3 vy = lbl_80ccfc40;
        *(Vec3 *)(mp + 0x1370) = vy;
    }
    {
        Vec3 vz = lbl_80ccfc4c;
        *(Vec3 *)(mp + 0x137c) = vz;
    }
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)(mp + 0x5c), (Vec3 *)(mp + 0x8c), (Vec3 *)(mp + 0x5c));
    {
        Vec3 zero = { 0.0f, 0.0f, 0.0f };
        *(Vec3 *)(mp + 0x8c) = zero;
    }
    *(u16 *)lbl_80f65010 = 0;
    switch (dir) {
        case 0: {
            *(s16 *)(lbl_80f65010 + 2) = 0;
            {
                Vec3 d = lbl_80ccfc58;
                *(Vec3 *)(lbl_80f65010 + 0x6c) = d;
            }
            evtSetValue(entry, (EvtVar)0xf5de02e4, 0);
            break;
        }
        case 1: {
            *(s16 *)(lbl_80f65010 + 2) = 1;
            {
                Vec3 d = lbl_80ccfc64;
                *(Vec3 *)(lbl_80f65010 + 0x6c) = d;
            }
            evtSetValue(entry, (EvtVar)0xf5de02e4, 1);
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
