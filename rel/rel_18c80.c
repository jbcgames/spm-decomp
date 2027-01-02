#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mapdrv.h>
#include <spm/hitdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <msl/string.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const char lbl_80ccfa08[];
extern const f32 lbl_80ccfae8[];
extern Vec3 lbl_80ccf7e4;
extern Vec3 lbl_80ccf7f0;
extern Vec3 lbl_80ccf7fc;
extern u8 *lbl_80f65008;

#define F_10    lbl_80ccfae8[0]
#define F_0     lbl_80ccfae8[1]
#define F_1     lbl_80ccfae8[2]
#define F_M1    lbl_80ccfae8[3]
#define F_90    lbl_80ccfae8[4]
#define F_270   lbl_80ccfae8[5]
#define F_D2R   lbl_80ccfae8[6]
#define F_60    lbl_80ccfae8[7]
#define F_40    lbl_80ccfae8[8]

void func_80c5e57c(void);
void func_80c5e6c4(void);
s32 func_80c5e8f4(EvtEntry *entry, bool firstRun);
s32 func_80c5ecc0(u8 *arg0, HitObj *hit);

void func_80c5e57c(void) {
    u8 *obj = (u8 *)mapGetMapObj(lbl_80ccfa08);
    *(f32 *)(obj + 0xb8) = *(f32 *)(lbl_80f65008 + 0x04);
    *(f32 *)(obj + 0xc8) = *(f32 *)(lbl_80f65008 + 0x08);
    *(f32 *)(obj + 0xd8) = *(f32 *)(lbl_80f65008 + 0x0c);
    *(f32 *)(obj + 0xbc) = *(f32 *)(lbl_80f65008 + 0x10);
    *(f32 *)(obj + 0xcc) = *(f32 *)(lbl_80f65008 + 0x14);
    *(f32 *)(obj + 0xdc) = *(f32 *)(lbl_80f65008 + 0x18);
    *(f32 *)(obj + 0xc0) = *(f32 *)(lbl_80f65008 + 0x1c);
    *(f32 *)(obj + 0xd0) = *(f32 *)(lbl_80f65008 + 0x20);
    *(f32 *)(obj + 0xe0) = *(f32 *)(lbl_80f65008 + 0x24);
    *(f32 *)(obj + 0xc4) = (*(f32 *)(lbl_80f65008 + 0x28) - *(f32 *)(lbl_80f65008 + 0x34)) / F_10;
    *(f32 *)(obj + 0xd4) = (*(f32 *)(lbl_80f65008 + 0x2c) - *(f32 *)(lbl_80f65008 + 0x38)) / F_10;
    *(f32 *)(obj + 0xe4) = (*(f32 *)(lbl_80f65008 + 0x30) - *(f32 *)(lbl_80f65008 + 0x3c)) / F_10;
    *(u32 *)obj |= 0x00200100U;
    mapObjRotate(lbl_80ccfa08 + 0x0b, F_0, F_0, *(f32 *)(lbl_80f65008 + 0x90));
    mapObjRotate(lbl_80ccfa08 + 0x18, F_0, F_0, *(f32 *)(lbl_80f65008 + 0x90));
}

void func_80c5e6c4(void) {
    Mtx34 rotMtx;
    Mtx34 tmpMtx;
    Mtx34 mtx;
    Vec3 pos;
    Vec3 tmp;
    f32 scale;
    f32 ang;
    u8 *mp = (u8 *)marioGetPtr();

    scale = marioGetScale();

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

    if (*(f32 *)(lbl_80f65008 + 0x14) < F_0) {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmpMtx, F_1, F_1, F_M1);
        ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mtx, tmpMtx, mtx);
    }

    ang = reviseAngle(*(f32 *)(mp + 0x180));
    if (ang >= F_90 && ang <= F_270) {
        ((void (*)(Mtx34, f32, f32, f32))PSMTXScale)(tmpMtx, F_1, F_1, F_M1);
        ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(mtx, tmpMtx, mtx);
    }

    ((void (*)(Mtx34, const Vec3 *, f32))PSMTXRotAxisRad)(rotMtx, (Vec3 *)(mp + 0x1370),
        F_D2R * reviseAngle(*(f32 *)(mp + 0x180) - *(f32 *)(mp + 0x170)));
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(rotMtx, mtx, mtx);

    pos = *(Vec3 *)(mp + 0x5c);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65008 + 0x04), &tmp, *(f32 *)(mp + 0x8c));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&pos, &tmp, &pos);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65008 + 0x10), &tmp, *(f32 *)(mp + 0x90));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&pos, &tmp, &pos);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65008 + 0x1c), &tmp, *(f32 *)(mp + 0x94));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)(&pos, &tmp, &pos);
    ((void (*)(Mtx34, f32, f32, f32))PSMTXTrans)(tmpMtx, pos.x, pos.y, pos.z);
    ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(tmpMtx, mtx, *(Mtx34 *)(mp + 0x130c));
}

s32 func_80c5e8f4(EvtEntry *entry, bool firstRun) {
    u8 *obj;
    s32 start;
    (void)firstRun;

    start = evtGetValue(entry, entry->pCurData[0]);
    lbl_80f65008 = (u8 *)__memAlloc(1, 0xd0);
    memset(lbl_80f65008, 0, 0xd0);

    obj = (u8 *)mapGetMapObj(lbl_80ccfa08);
    ((void (*)(const Mtx34, const Vec3 *, Vec3 *))PSMTXMultVec)(*(Mtx34 *)(obj + 0x28), (Vec3 *)(obj + 0x1c), (Vec3 *)(lbl_80f65008 + 0x34));
    *(f32 *)(lbl_80f65008 + 0x3c) = F_0;

    {
        Vec3 vx = lbl_80ccf7e4;
        *(Vec3 *)(lbl_80f65008 + 0x04) = vx;
    }
    {
        Vec3 vy = lbl_80ccf7f0;
        *(Vec3 *)(lbl_80f65008 + 0x10) = vy;
    }
    {
        Vec3 vz = lbl_80ccf7fc;
        *(Vec3 *)(lbl_80f65008 + 0x1c) = vz;
    }

    *(s16 *)(lbl_80f65008 + 2) = (s16)start;
    switch (*(s16 *)(lbl_80f65008 + 2)) {
        case 0:
            *(Vec3 *)(lbl_80f65008 + 0x28) = (Vec3) { -4740.0f, *(f32 *)(lbl_80f65008 + 0x38), 0.0f };
            *(Vec3 *)(lbl_80f65008 + 0x48) = (Vec3) { 1.0f, 0.0f, 0.0f };
            break;
        case 1:
            *(Vec3 *)(lbl_80f65008 + 0x28) = (Vec3) { 0.0f, *(f32 *)(lbl_80f65008 + 0x38), 0.0f };
            *(Vec3 *)(lbl_80f65008 + 0x48) = (Vec3) { -1.0f, 0.0f, 0.0f };
            break;
        case 2:
            *(Vec3 *)(lbl_80f65008 + 0x28) = (Vec3) { 4720.0f, *(f32 *)(lbl_80f65008 + 0x38), -325.0f };
            *(Vec3 *)(lbl_80f65008 + 0x48) = (Vec3) { -1.0f, 0.0f, 0.0f };
            break;
        default:
            __assert2(lbl_80ccfa08 + 0x25, 0x106, lbl_80ccfa08 + 0x2e, lbl_80ccfa08 + 0x30, start);
            break;
    }

    *(f32 *)(lbl_80f65008 + 0x40) = F_60;
    *(f32 *)(lbl_80f65008 + 0x44) = F_40;

    ((void (*)(const char *, const char *))hitBindMapObj)(lbl_80ccfa08 + 0x52, lbl_80ccfa08);
    ((void (*)(const char *, const char *))hitBindMapObj)(lbl_80ccfa08 + 0x5b, lbl_80ccfa08);
    func_80c5e57c();
    ((void (*)(const char *))hitBindUpdate)(lbl_80ccfa08 + 0x52);
    ((void (*)(const char *))hitBindUpdate)(lbl_80ccfa08 + 0x5b);

    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65008 + 0x10), (Vec3 *)(lbl_80f65008 + 0x5c), F_M1);
    ((void (*)(const Vec3 *, Vec3 *, f32))PSVECScale)((Vec3 *)(lbl_80f65008 + 0x10), (Vec3 *)(lbl_80f65008 + 0x68), F_M1);

    ((void (*)(const char *, Vec3 *))mapObjGetPos)(lbl_80ccfa08 + 0x18, (Vec3 *)(lbl_80f65008 + 0x74));
    *(f32 *)(lbl_80f65008 + 0x8c) = *(f32 *)(lbl_80f65008 + 0x78);
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECSubtract)((Vec3 *)(lbl_80f65008 + 0x74), (Vec3 *)(lbl_80f65008 + 0x34), (Vec3 *)(lbl_80f65008 + 0x74));

    ((void (*)(const char *, Vec3 *))mapObjGetPos)(lbl_80ccfa08 + 0x0b, (Vec3 *)(lbl_80f65008 + 0x80));
    ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECSubtract)((Vec3 *)(lbl_80f65008 + 0x80), (Vec3 *)(lbl_80f65008 + 0x34), (Vec3 *)(lbl_80f65008 + 0x80));
    ((void (*)(Mtx34))PSMTXIdentity)(*(Mtx34 *)(lbl_80f65008 + 0xa0));
    return EVT_RET_CONTINUE;
}

s32 func_80c5ecc0(u8 *arg0, HitObj *hit) {
    const char *name = hitGetName(hit);
    u32 attr = hitGetAttr(hit);
    if (attr & *(u32 *)(arg0 + 4)) {
        return 0;
    }
    if (attr & 0x40000000U) {
        if (strncmp(name, lbl_80ccfa08 + 0x52, 8) == 0) {
            return 0;
        }
    } else {
        if (strncmp(name, lbl_80ccfa08 + 0x5b, 8) == 0) {
            return 0;
        }
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
