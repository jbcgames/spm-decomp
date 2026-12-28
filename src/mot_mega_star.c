#include <common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GXColorMin {
    u8 r, g, b, a;
} GXColorMin;

extern u8 * marioGetPtr(void);
extern void marioDropCatch(void);
extern void marioChgMot(s32 mot);
extern u8 * camGetPtr(s32 id);
extern f32 marioGetScale(void);
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXRotRad(f32 mtx[3][4], char axis, f32 rad);
extern void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 ab[3][4]);
extern void animPoseMain(s32 id);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetMaterialEvtColor(s32 id, GXColorMin col);
extern void animPoseDrawMtx(s32 id, const f32 mtx[3][4], f32 rotY, s32 mode, f32 scale);
extern u8 lbl_805b21b8;
extern u8 lbl_805b21b9;
extern u8 lbl_805b21ba;

void func_80118b6c(void);
void func_80117d20(s32 camId, u8 * mp);

void func_80118b6c(void) {
    u8 * mp = marioGetPtr();
    if (!(*(u32 *)mp & 0x40000000U)) {
        marioDropCatch();
        marioChgMot(0x44);
        *(u32 *)mp |= 0x10000000U;
    }
}

void func_80117d20(s32 camId, u8 * mp) {
    s32 animId = *(s32 *)(mp + 0x368);
    u8 * cam = camGetPtr(camId);
    f32 camRot = *(f32 *)(cam + 0x180);
    f32 rot = *(f32 *)(mp + 0x370) - camRot;
    s32 alpha = (s32)*(f32 *)(mp + 0x44);
    f32 transMtx[3][4];
    f32 scaleMtx[3][4];
    f32 rotMtx[3][4];
    f32 scale;
    PSMTXTrans(transMtx, *(f32 *)(mp + 0x5c), *(f32 *)(mp + 0x60), *(f32 *)(mp + 0x64));
    scale = marioGetScale();
    PSMTXScale(scaleMtx, *(f32 *)(mp + 0xbc) * scale, *(f32 *)(mp + 0xc0) * scale, *(f32 *)(mp + 0xc4) * scale);
    PSMTXRotRad(rotMtx, 'y', 0.017453292f * rot);
    PSMTXConcat(transMtx, rotMtx, transMtx);
    PSMTXConcat(transMtx, scaleMtx, transMtx);
    animPoseMain(animId);
    animPoseSetFlagF0On(animId, 0x2000U);
    animPoseSetMaterialEvtColor(animId, (GXColorMin){lbl_805b21b8, lbl_805b21b9, lbl_805b21ba, (u8)alpha});
    animPoseDrawMtx(animId, transMtx, 0.0f, 1, 1.0f);
    animPoseDrawMtx(animId, transMtx, 0.0f, 2, 1.0f);
    animPoseDrawMtx(animId, transMtx, 0.0f, 3, 1.0f);
}


typedef struct Vec3Ms { f32 x, y, z; } Vec3Ms;
extern f32 lbl_80332e70[];
extern f32 lbl_80332e80[];
extern void hitGetMapEntryBbox(s32 id, Vec3Ms *minOut, Vec3Ms *maxOut);
extern void func_80057da0(s32 camId, Vec3Ms *v0, Vec3Ms *v1, s32 a3, s32 a4);
extern void func_80057e4c(s32 camId, s32 a1, s32 a2);
void func_80117e88(s32 mode, u8 *cam);

void func_80117e88(s32 mode, u8 *cam) {
    u8 * mp = marioGetPtr();
    Vec3Ms minV;
    Vec3Ms maxV;

    switch (mode) {
        case 0: {
            f32 y = *(f32 *)(cam + 0x104) + lbl_80332e80[*(s8 *)(mp + 0x38)];
            *(f32 *)(cam + 0x1a0) = y;
            *(f32 *)(cam + 0x1ac) = y;
            *(f32 *)(cam + 0x1a4) = *(f32 *)(cam + 0x1b0) + lbl_80332e70[*(s8 *)(mp + 0x38)];
            hitGetMapEntryBbox(0, &minV, &maxV);
            if (*(f32 *)(cam + 0x1a8) + *(f32 *)(cam + 0xf8) < minV.x) {
                f32 x = minV.x - *(f32 *)(cam + 0xf8);
                *(f32 *)(cam + 0x19c) = x;
                *(f32 *)(cam + 0x1a8) = x;
            }
            if (*(f32 *)(cam + 0x1a8) + *(f32 *)(cam + 0xfc) > maxV.x) {
                f32 x = maxV.x - *(f32 *)(cam + 0xfc);
                *(f32 *)(cam + 0x19c) = x;
                *(f32 *)(cam + 0x1a8) = x;
            }
            break;
        }
    }
    if (*(u16 *)(mp + 0x2c) != 0x44 && !(*(u32 *)mp & 0x40000000U)) {
        typedef struct { f32 a[3]; } Vec3Arr;
        Vec3Arr v0, v1;
        v1 = *(Vec3Arr *)(cam + 0x168);
        v0 = *(Vec3Arr *)(cam + 0x15c);
        func_80057da0(*(s32 *)(mp + 0x120), (Vec3Ms *)&v0, (Vec3Ms *)&v1, 0, 0xb);
        func_80057e4c(*(s32 *)(mp + 0x120), 0x1f4, 0xb);
        *(s32 *)(cam + 0x25c) = 0;
    }
}


extern u8 lbl_80426480[];
extern const char lbl_80333268[];
extern u32 hitGetAttr(void *);
extern const char *mobjGetModelName(void *);
extern s32 strcmp(const char *, const char *);
extern u32 spsndSFXOn_3D(const char *, void *);
extern u8 *evtEntry(void *, s32, s32);
extern void spsndSFX_vol(u32, s32);
void func_80118bbc(u8 *hit, u32 interval);

void func_80118bbc(u8 *hit, u32 interval) {
    u8 *tbl = lbl_80426480;
    u8 *mp = marioGetPtr();
    u32 timer = (u32)(s32)*(f32 *)(mp + 0x44);
    u32 sfx = 0xffffffffU;
    u32 attr = (hit != 0) ? hitGetAttr(hit) : 0;
    if (timer % interval == 0) {
        if (*(u32 *)(mp + 4) & 0x00800000U) {
            sfx = spsndSFXOn_3D(lbl_80333268, mp + 0x5c);
        } else if (!(*(u32 *)mp & 0x40000000U)) {
            if (attr & 0x00100000U) {
                return;
            }
            if ((attr & 0x80000000U) && hit != 0 &&
                strcmp(mobjGetModelName(*(void **)(hit + 0x100)), lbl_80333268 + 0x15) == 0) {
                return;
            }
            if (*(u32 *)(mp + 4) & 0x100U) {
                sfx = spsndSFXOn_3D(((const char **)(void *)(tbl + 0x48))[*(s8 *)(mp + 0x38) * 2], mp + 0x5c);
            } else if ((attr & 0x100U) || ((*(u32 *)(mp + 4) & 0x4000U) && (attr & 0x200U))) {
                sfx = spsndSFXOn_3D(((const char **)(void *)(tbl + 0x68))[*(s8 *)(mp + 0x38) * 2], mp + 0x5c);
            } else {
                sfx = spsndSFXOn_3D(((const char **)(void *)(tbl + 0x28))[*(s8 *)(mp + 0x38) * 2], mp + 0x5c);
            }
        }
        if (*(u32 *)mp & 0x40000000U) {
            u8 *e = evtEntry(tbl, 0, 0);
            *(s32 *)(e + 0x98) = 5;
        }
    } else if (timer % (interval >> 1) == 0) {
        if (!(*(u32 *)(mp + 4) & 0x00800000U) && !(*(u32 *)mp & 0x40000000U)) {
            if (attr & 0x00100000U) {
                return;
            }
            if ((attr & 0x80000000U) && hit != 0 &&
                strcmp(mobjGetModelName(*(void **)(hit + 0x100)), lbl_80333268 + 0x15) == 0) {
                return;
            }
            if (*(u32 *)(mp + 4) & 0x100U) {
                sfx = spsndSFXOn_3D(((const char **)(void *)(tbl + 0x48))[*(s8 *)(mp + 0x38) * 2 + 1], mp + 0x5c);
            } else if ((attr & 0x100U) || ((*(u32 *)(mp + 4) & 0x4000U) && (attr & 0x200U))) {
                sfx = spsndSFXOn_3D(((const char **)(void *)(tbl + 0x68))[*(s8 *)(mp + 0x38) * 2 + 1], mp + 0x5c);
            } else {
                sfx = spsndSFXOn_3D(((const char **)(void *)(tbl + 0x28))[*(s8 *)(mp + 0x38) * 2 + 1], mp + 0x5c);
            }
        }
    }
    if ((*(u32 *)(mp + 4) & 0x4000U) && sfx != 0xffffffffU) {
        spsndSFX_vol(sfx, 0x58);
    }
}


extern const char lbl_80332f10[];
extern const char *lbl_80426418[][2];
extern const char *lbl_80426438[][2];
extern u8 lbl_805b21d8, lbl_805b21d9, lbl_805b21da, lbl_805b21db;
extern u8 lbl_805b21dc, lbl_805b21dd, lbl_805b21de, lbl_805b21df;

extern void marioClearJumpPara(void *p);
extern void marioSoundInit(void);
extern void func_80176918(void);
extern void func_80130c80(s32 a);
extern void func_801560f0(s32 a);
extern s32 camCheck3d(s32 camId);
extern void func_8012cf44(s32 a);
extern void func_80129d8c(void);
extern void marioChgPose(const char *name);
extern s32 func_8005869c(s32 camId);
extern void spmarioSystemLevel(s32 level);
extern void spsndBGMOn(s32 idx, const char *name);
extern void func_8023dc94(s32 a, s32 b, s32 c);
extern f32 func_801318f8(void);
extern void marioGetScreenPos(Vec3Ms pos, f32 *sx, f32 *sy, f32 *sz);
extern void *func_800cde84(s32 a, f32 x, f32 y, f32 z);
extern s32 func_800cead0(void *eff);
extern void func_80068708(const char *name, const char *m1, const char *m2, Vec3Ms pos, f32 scale);
extern u8 *func_80068254(const char *name);
extern u8 *guideGetWork(void);
extern s32 fairyGetNumExtra(void);
extern s32 fairyGetNum(void);
extern u8 *fairyIdToPtr(s32 idx);
extern void PSVECSubtract(const void *a, const void *b, void *out);
extern void PSVECNormalize(const void *a, void *out);
extern void func_8006ad9c(const char *name, const char *part, Vec3Ms *out);
extern void PSVECAdd(const void *a, const void *b, void *out);
extern void PSVECScale(const void *a, void *out, f32 s);
extern void fadeEntry(s32 type, s32 ms, GXColorMin col);
extern void spsndSFXOn(const char *name);
extern f64 tan(f64 x);
extern void effSoftDelete(void *eff);
extern s32 func_8006972c(const char *name);
extern s32 animPoseEntry(const char *name, s32 group);
extern void animPoseSetAnim(s32 id, const char *anim, s32 a);
extern f32 dispCalcZ(void *pos);
extern void dispEntry(s32 camId, s32 mode, f32 z, void *cb, void *param);
extern f32 reviseAngle(f32 ang);
extern f64 intplGetValue(s32 mode, s32 cur, s32 max, f32 start, f32 end);
extern void func_8012244c(s32 a);
extern s32 fadeIsFinish(void);
extern void animPoseRelease(s32 id);
extern void func_800698ac(const char *name);
extern void func_8012b018(s32 a, f32 b);

void func_80117fec(u8 *mp);
void func_80117fec(u8 *mp) {
    const f32 *tbl = lbl_80332e70;
    const char *frm = lbl_80332f10;
    if (*(u32 *)(mp + 0xc) & 1U) {
        *(u32 *)(mp + 0xc) &= ~1U;
        *(u32 *)mp &= ~0x000f0000U;
        *(u32 *)(mp + 4) &= ~1U;
        marioClearJumpPara(mp + 0xcd8);
        *(s32 *)(mp + 0x3c) = 0;
        *(f32 *)(mp + 0x50) = 0.0f;
        *(f32 *)(mp + 0x44) = 0.0f;
        *(s32 *)(mp + 0x360) = 0;
        *(s16 *)(mp + 0x42) = 0;
        marioSoundInit();
        *(f32 *)(mp + 0x3d0) = 0.0f;
        if (!(*(u32 *)mp & 0x10U)) {
            *(f32 *)(mp + 0x148) = 0.0f;
        }
        *(u32 *)mp &= ~0x8000U;
        func_80176918();
        func_80130c80(0xb);
        func_801560f0(8);
        *(u32 *)mp |= 0x10000000U;
        *(s32 *)(mp + 0x368) = 0;
        if (camCheck3d(*(s32 *)(mp + 0x120)) != 0) {
            func_8012cf44(0);
            func_80129d8c();
            *(s32 *)(mp + 0x368) = 1;
        }
        if (!(*(u32 *)(mp + 4) & 0x100U) && !(*(u32 *)(mp + 4) & 0x00400000U) && *(void **)(mp + 0x1c4) != NULL) {
            marioChgPose(lbl_80332f10 + 0xe);
        }
        return;
    }
    switch (*(s32 *)(mp + 0x3c)) {
        case 0: {
            Vec3Ms pos;
            f32 sx, sy, sz;
            if (func_8005869c(*(s32 *)(mp + 0x120)) == 0) {
                break;
            }
            if (*(s32 *)(mp + 0x368) != 0) {
                func_8012cf44(1);
            }
            spmarioSystemLevel(1);
            spsndBGMOn(0, lbl_80332f10 + 0x12);
            func_8023dc94(0, 0, 1000);
            func_8023dc94(2, 0, 1000);
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                    spsndSFXOn_3D(lbl_80332f10 + 0x20, mp + 0x5c);
                    break;
                case 1:
                    spsndSFXOn_3D(lbl_80332f10 + 0x36, mp + 0x5c);
                    break;
                case 2:
                    spsndSFXOn_3D(lbl_80332f10 + 0x4c, mp + 0x5c);
                    break;
                case 3:
                    spsndSFXOn_3D(lbl_80332f10 + 0x62, mp + 0x5c);
                    break;
            }
            {
                typedef struct { u32 a[3]; } Vec3U32;
                *(Vec3U32 *)&pos = *(Vec3U32 *)(mp + 0x5c);
            }
            pos.y += 0.5f * func_801318f8();
            marioGetScreenPos(pos, &sx, &sy, &sz);
            *(void **)(mp + 0x368) = func_800cde84(0, -304.0f + sx, 240.0f - sy, 0.0f);
            (*(s32 *)(mp + 0x3c))++;
            break;
        }
        case 1: {
            Vec3Ms minV, maxV;
            f32 w, halfW;
            s32 total, i;
            if (func_800cead0(*(void **)(mp + 0x368)) == 0) {
                break;
            }
            *(u32 *)(mp + 8) |= 1U;
            camGetPtr(*(s32 *)(mp + 0x120));
            w = (*(s8 *)(mp + 0x38) == 2) ? 200.0f : 150.0f;
            halfW = (w * 0.5f) * 1.375f;
            hitGetMapEntryBbox(0, &minV, &maxV);
            if (minV.x > *(f32 *)(mp + 0x5c) - halfW) {
                *(f32 *)(mp + 0x5c) = minV.x + halfW;
            }
            if (maxV.x < *(f32 *)(mp + 0x5c) + halfW) {
                *(f32 *)(mp + 0x5c) = maxV.x - halfW;
            }
            func_80068708(frm, lbl_80426418[*(s8 *)(mp + 0x38)][0], lbl_80426418[*(s8 *)(mp + 0x38)][1], *(Vec3Ms *)(mp + 0x5c), 1.0f);
            *(f32 *)(func_80068254(frm) + 0xe8) = 0.0f;
            *(s32 *)(func_80068254(frm) + 0xe0) = 12;
            *(s32 *)(func_80068254(frm) + 0xf8) = 7;
            *(u16 *)(func_80068254(frm) + 0) |= 0x400;
            if (camCheck3d(*(s32 *)(mp + 0x120)) != 0) {
                *(f32 *)(func_80068254(frm) + 0xf0) = 270.0f;
            } else {
                *(f32 *)(func_80068254(frm) + 0xf0) = *(f32 *)(mp + 0x184);
            }
            *(f32 *)(mp + 0x370) = *(f32 *)(mp + 0x184);
            *(f32 *)(func_80068254(frm) + 0xf0) = *(f32 *)(mp + 0x184);
            *(f32 *)(func_80068254(frm) + 0xdc) = 1.375f;
            {
                typedef struct { u32 a[3]; } Vec3U32;
                Vec3U32 tmp = *(Vec3U32 *)(&tbl[28]);
                *(Vec3Ms *)(mp + 0xbc) = *(Vec3Ms *)&tmp;
            }
            *(u8 *)(guideGetWork() + 2) |= 1;
            total = fairyGetNumExtra();
            total += fairyGetNum();
            for (i = 0; i < total; i++) {
                u8 *fp = fairyIdToPtr(i);
                if (fp != NULL) {
                    *(u16 *)fp |= 2;
                }
            }
            (*(s32 *)(mp + 0x3c))++;
            break;
        }
        case 2: {
            f32 dist = 3.0f;
            u8 *c1 = camGetPtr(*(s32 *)(mp + 0x120));
            u8 *c2 = camGetPtr(*(s32 *)(mp + 0x120));
            Vec3Ms dir, p1, p2, mid, eye;
            PSVECSubtract(c2 + 0x15c, c1 + 0x168, &dir);
            PSVECNormalize(&dir, &dir);
            func_8006ad9c(frm, lbl_80426438[*(s8 *)(mp + 0x38)][0], &p1);
            func_8006ad9c(frm, lbl_80426438[*(s8 *)(mp + 0x38)][1], &p2);
            PSVECAdd(&p1, &p2, &mid);
            PSVECScale(&mid, &mid, 0.5f);
            eye.x = dir.x * dist + mid.x;
            eye.y = dir.y * dist + mid.y;
            eye.z = dir.z * dist + mid.z;
            ((void (*)(s32, Vec3Ms, Vec3Ms, s32, s32))func_80057da0)(*(s32 *)(mp + 0x120), eye, mid, 0, 11);
            *(f32 *)(func_80068254(frm) + 0xe8) = 2.5f;
            if (*(s8 *)(mp + 0x38) == 2) {
                *(f32 *)(func_80068254(frm) + 0xe8) = 7.5f;
            }
            fadeEntry(0x18, 0, (GXColorMin){lbl_805b21d8, lbl_805b21d9, lbl_805b21da, lbl_805b21db});
            switch (*(s8 *)(mp + 0x38)) {
                case 0:
                case 3:
                    spsndSFXOn(lbl_80332f10 + 0x78);
                    break;
                case 1:
                    spsndSFXOn(lbl_80332f10 + 0x8d);
                    break;
                case 2:
                    spsndSFXOn(lbl_80332f10 + 0xa8);
                    break;
            }
            *(f32 *)(mp + 0x44) = 0.0f;
            (*(s32 *)(mp + 0x3c))++;
            break;
        }
        case 3: {
            f32 dist, yOff, halfSpan, negHalfSpan;
            u8 *c1, *c2, *cam;
            Vec3Ms dir, tgt, eye, minV, maxV;
            *(f32 *)(mp + 0x44) += 1.0f;
            if (*(f32 *)(mp + 0x44) > 30.0f) {
            dist = ((const f32 *)(tbl + 32))[*(s8 *)(mp + 0x38)];
            yOff = ((const f32 *)(tbl + 36))[*(s8 *)(mp + 0x38)];
            c1 = camGetPtr(*(s32 *)(mp + 0x120));
            c2 = camGetPtr(*(s32 *)(mp + 0x120));
            PSVECSubtract(c2 + 0x15c, c1 + 0x168, &dir);
            PSVECNormalize(&dir, &dir);
            tgt = *(Vec3Ms *)(mp + 0x5c);
            tgt.y += yOff;
            eye.x = dist * dir.x + tgt.x;
            eye.y = dist * dir.y + tgt.y;
            eye.z = dist * dir.z + tgt.z;
            cam = camGetPtr(*(s32 *)(mp + 0x120));
            halfSpan = (dist * (f32)tan(0.0174532924f * (*(f32 *)(cam + 0x188) * 0.5f))) * *(f32 *)(cam + 0x18c);
            negHalfSpan = -halfSpan;
            hitGetMapEntryBbox(0, &minV, &maxV);
            if (tgt.x + negHalfSpan < minV.x) {
                f32 nx = minV.x - negHalfSpan;
                eye.x = nx;
                tgt.x = nx;
            }
            if (tgt.x + halfSpan > maxV.x) {
                f32 nx = maxV.x - halfSpan;
                eye.x = nx;
                tgt.x = nx;
            }
            ((void (*)(s32, Vec3Ms, Vec3Ms, s32, s32))func_80057da0)(*(s32 *)(mp + 0x120), eye, tgt, 2000, 11);
            *(void **)(camGetPtr(*(s32 *)(mp + 0x120)) + 0x25c) = (void *)func_80117e88;
            effSoftDelete(*(void **)(mp + 0x368));
            *(f32 *)(mp + 0x44) = 0.0f;
            (*(s32 *)(mp + 0x3c))++;
            }
            break;
        }
        case 4: {
            s32 id;
            *(f32 *)(mp + 0x44) += 1.0f;
            if (*(f32 *)(mp + 0x44) == 180.0f) {
                fadeEntry(0x17, 500, (GXColorMin){lbl_805b21dc, lbl_805b21dd, lbl_805b21de, lbl_805b21df});
            }
            if (func_8006972c(frm) == 0) {
                break;
            }
            id = animPoseEntry(lbl_80426418[*(s8 *)(mp + 0x38)][0], 0);
            *(s32 *)(mp + 0x368) = id;
            animPoseSetAnim(id, lbl_80426418[*(s8 *)(mp + 0x38)][1], 1);
            (*(s32 *)(mp + 0x3c))++;
            *(f32 *)(mp + 0x44) = 0.0f;
            break;
        }
        case 5: {
            GXColorMin col = {0, 0, 0, 0};
            *(f32 *)(mp + 0x44) += 2.0f;
            if (*(f32 *)(mp + 0x44) > 255.0f) {
                *(f32 *)(mp + 0x44) = 255.0f;
                *(s32 *)(mp + 0x36c) = 0;
                (*(s32 *)(mp + 0x3c))++;
            }
            col.a = (u8)(s32)(255.0f - *(f32 *)(mp + 0x44));
            *(GXColorMin *)(func_80068254(frm) + 0xe4) = col;
            dispEntry(7, (*(f32 *)(mp + 0x44) == 255.0f) ? 4 : 11, dispCalcZ(mp + 0x5c), (void *)func_80117d20, mp);
            break;
        }
        case 6: {
            if (*(s32 *)(mp + 0x36c) < 30 && camCheck3d(*(s32 *)(mp + 0x120)) != 0) {
                f32 v;
                (*(s32 *)(mp + 0x36c))++;
                v = (f32)intplGetValue(11, *(s32 *)(mp + 0x36c), 30, reviseAngle(*(f32 *)(mp + 0x184)), reviseAngle(270.0f));
                *(f32 *)(mp + 0x370) = v;
                *(f32 *)(func_80068254(frm) + 0xf0) = v;
            } else {
                *(f32 *)(mp + 0x3e8) = 600.0f;
                func_8012244c(1);
                *(u32 *)(mp + 8) &= ~1U;
                (*(s32 *)(mp + 0x3c))++;
            }
            dispEntry(7, (*(f32 *)(mp + 0x44) == 255.0f) ? 4 : 11, dispCalcZ(mp + 0x5c), (void *)func_80117d20, mp);
            break;
        }
        case 7: {
            if (fadeIsFinish() == 0) {
                dispEntry(7, (*(f32 *)(mp + 0x44) == 255.0f) ? 4 : 11, dispCalcZ(mp + 0x5c), (void *)func_80117d20, mp);
                break;
            }
            animPoseRelease(*(s32 *)(mp + 0x368));
            func_800698ac(frm);
            (*(s32 *)(mp + 0x3c))++;
            break;
        }
        case 8: {
            *(f32 *)(mp + 0x3e8) = 780.0f;
            *(u32 *)mp &= ~0x80U;
            func_8012b018(1, 780.0f);
            *(u32 *)mp &= ~0x10000000U;
            marioChgMot(0);
            spmarioSystemLevel(0);
            func_80057e4c(*(s32 *)(mp + 0x120), 200, 11);
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
