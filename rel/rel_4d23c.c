#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXConcat _unused_PSMTXConcat
#define spsndSFXOn _unused_spsndSFXOn
#define spsndSFXOff _unused_spsndSFXOff
#define spsndSFXOn_3D _unused_spsndSFXOn_3D

#include <common.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

#undef PSMTXConcat
#undef PSMTXRotRad
#undef spsndSFXOn
#undef spsndSFXOff
#undef spsndSFXOn_3D

extern "C" {

extern u8 * lbl_80f65bbc;
extern const char * lbl_80e585f0[7];
extern const char * lbl_80e58610[12];
extern const char * lbl_80e58640[7];
extern u8 lbl_80e58370[];

extern f32 reviseAngle(f32 a);
extern void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
extern void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
extern void animPoseDrawMtx(s32 id, Mtx34 mtx, s32 mode, f32 x, f32 y);
extern s32 animPoseGetGroupIdx(s32 id, const char * name);
extern void animPoseSetAnim(s32 id, const char * anim, s32 force);
extern const char * func_801bfc14(void * a, s32 b);
extern void func_800afaec(void * a, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz);
extern void func_80ca3dc4(void * a, s32 b);
extern void getScreenPoint(const Vec3 * in, Vec3 * out);
extern void func_80ca6ca0(void * a, Vec3 pos, s32 val);
extern s32 spsndSFXOn(const char * name);
extern void spsndSFXOff(s32 id);
extern void spsndSFXOn_3D(const char * name, Vec3 * pos);
extern void func_802500b0(s32 a, Vec3 pos);
extern void func_80c9408c(void);
extern void func_80ca7048(s32 val);
extern void func_80ca3af0(void * a);
extern void func_8024e7f4(s32 a, s32 b, Vec3 pos);
extern void effSoftDelete(void * eff);
extern void * func_802547d8(s32 a, s32 b, f32 x, f32 y, f32 z, f32 sx, f32 sy);

void func_80c92b38(void);
s32 func_80c92ccc(void * a, s32 groupIdx);
void func_80c92de8(u8 * obj);
void func_80c92e78(u8 * obj);
void func_80c92f08(u8 * obj);
void func_80c92f98(u8 * obj);
void func_80c93028(u8 * obj);
void func_80c93090(void);
void func_80c93094(u8 * obj);
void func_80c930fc(void);
void func_80c93100(u8 * obj);
void func_80c93168(void);
void func_80c9316c(u8 * obj);
void func_80c931d4(void);
void func_80c931d8(u8 * obj);
void func_80c93240(void);
void func_80c93244(u8 * obj);
void func_80c932ac(void);
void func_80c932b0(u8 * obj);
void func_80c933fc(u8 * obj);
void func_80c935f4(u8 * obj);
void func_80c93730(u8 * obj);
void func_80c93854(u8 * obj);

static inline void setAnim(s32 animId)
{
    u8 * w = lbl_80f65bbc;
    if (*(s32 *)(w + 0x40) >= 0)
    {
        animPoseSetAnim(*(s32 *)(w + 0x40), func_801bfc14(*(void **)(w + 0xb0), animId), 1);
        *(s32 *)(w + 0x33c) = animId;
        *(f32 *)(w + 0x340) = 0.0f;
        *(f32 *)(w + 0x344) = 0.0f;
    }
}

void func_80c92b38(void)
{
    u8 * w = lbl_80f65bbc;
    if (w == NULL)
    {
        return;
    }
    if (*(s32 *)(w + 0x8c) == 6)
    {
        return;
    }
    f32 ang = reviseAngle(*(f32 *)(w + 0x314) + (*(f32 *)(w + 0x64) + *(f32 *)(w + 0x328)));
    Mtx34 trans;
    Mtx34 rotZ;
    Mtx34 rotY;
    Mtx34 mtx;
    PSMTXIdentity(mtx);
    PSMTXTrans(trans, *(f32 *)(w + 0x4c), *(f32 *)(w + 0x50), *(f32 *)(w + 0x54));
    PSMTXRotRad(rotZ, 'z', 0.017453292f * *(f32 *)(lbl_80f65bbc + 0x34));
    PSMTXRotRad(rotY, 'y', 0.017453292f * ang);
    if (*(s32 *)(w + 0x8c) == 4)
    {
        PSMTXConcat(rotZ, mtx, mtx);
    }
    else
    {
        if (ang > 90.0f && ang < 270.0f)
        {
            Mtx34 scale;
            PSMTXScale(scale, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(scale, mtx, mtx);
        }
        PSMTXConcat(rotY, mtx, mtx);
    }
    PSMTXConcat(trans, mtx, mtx);
    animPoseDrawMtx(*(s32 *)(w + 0x40), mtx, 1, 0.0f, 2.0f);
    animPoseDrawMtx(*(s32 *)(w + 0x40), mtx, 2, 0.0f, 2.0f);
    animPoseDrawMtx(*(s32 *)(w + 0x40), mtx, 3, 0.0f, 2.0f);
}

s32 func_80c92ccc(void * a, s32 groupIdx)
{
    (void)a;
    u8 * w = lbl_80f65bbc;
    switch (*(s32 *)(w + 0x3c))
    {
        case 1:
            for (u32 i = 0; i < 12; i++)
            {
                if (groupIdx == animPoseGetGroupIdx(*(s32 *)(w + 0x40), lbl_80e58610[i]))
                {
                    return 1;
                }
            }
            break;
        case 2:
            for (u32 i = 0; i < 7; i++)
            {
                if (groupIdx == animPoseGetGroupIdx(*(s32 *)(w + 0x40), lbl_80e58640[i]))
                {
                    return 1;
                }
            }
            break;
        default:
            for (u32 i = 0; i < 7; i++)
            {
                if (groupIdx == animPoseGetGroupIdx(*(s32 *)(w + 0x40), lbl_80e585f0[i]))
                {
                    return 1;
                }
            }
            break;
    }
    return 0;
}

static inline void fallSpinUpdate(u8 * obj)
{
    *(f32 *)(obj + 0x28) = reviseAngle(*(f32 *)(obj + 0x28) + 360.0f * *(f32 *)(lbl_80f65bbc + 0x30));
    *(f32 *)(obj + 0x10) -= *(f32 *)(obj + 0x1c) * *(f32 *)(lbl_80f65bbc + 0x30);
    if (*(f32 *)(obj + 0x10) < -100.0f)
    {
        *(u32 *)(obj + 4) |= 0x80000000;
    }
}

void func_80c92de8(u8 * obj) { fallSpinUpdate(obj); }
void func_80c92e78(u8 * obj) { fallSpinUpdate(obj); }
void func_80c92f08(u8 * obj) { fallSpinUpdate(obj); }
void func_80c92f98(u8 * obj) { fallSpinUpdate(obj); }

static inline void fallItemUpdate(u8 * obj)
{
    *(f32 *)(obj + 0x10) -= *(f32 *)(obj + 0x1c) * *(f32 *)(lbl_80f65bbc + 0x30);
    if (*(f32 *)(obj + 0x10) < -100.0f)
    {
        *(u32 *)(obj + 4) |= 0x80000000;
        return;
    }
    if (*(void **)(obj + 0x48) != NULL)
    {
        func_800afaec(*(void **)(obj + 0x48), *(f32 *)(obj + 0xc), *(f32 *)(obj + 0x10), *(f32 *)(obj + 0x14), 25.0f, 25.0f, 25.0f);
    }
}

void func_80c93028(u8 * obj) { fallItemUpdate(obj); }
void func_80c93090(void) {}
void func_80c93094(u8 * obj) { fallItemUpdate(obj); }
void func_80c930fc(void) {}
void func_80c93100(u8 * obj) { fallItemUpdate(obj); }
void func_80c93168(void) {}
void func_80c9316c(u8 * obj) { fallItemUpdate(obj); }
void func_80c931d4(void) {}
void func_80c931d8(u8 * obj) { fallItemUpdate(obj); }
void func_80c93240(void) {}
void func_80c93244(u8 * obj) { fallItemUpdate(obj); }
void func_80c932ac(void) {}

void func_80c932b0(u8 * obj)
{
    if (*(f32 *)(obj + 0x40) >= 0.0f)
    {
        *(f32 *)(obj + 0x28) = reviseAngle(*(f32 *)(obj + 0x28) - 3.0f * (360.0f * *(f32 *)(lbl_80f65bbc + 0x30)));
    }
    else
    {
        *(f32 *)(obj + 0x28) = reviseAngle(*(f32 *)(obj + 0x28) + 3.0f * (360.0f * *(f32 *)(lbl_80f65bbc + 0x30)));
    }
    *(f32 *)(obj + 0xc) += *(f32 *)(obj + 0x40) * *(f32 *)(lbl_80f65bbc + 0x30);
    if (*(f32 *)(lbl_80f65bbc + 0x30) > 0.0f)
    {
        f32 t0 = *(f32 *)(obj + 0x44);
        f32 t1 = t0 + *(f32 *)(lbl_80f65bbc + 0x30);
        *(f32 *)(obj + 0x44) = t1;
        *(f32 *)(obj + 0x10) += 300.0f * *(f32 *)(lbl_80f65bbc + 0x30) + -686.0f * (t1 * t1 - t0 * t0);
    }
    if (__fabsf(*(f32 *)(obj + 0xc)) > 500.0f || *(f32 *)(obj + 0x10) < -100.0f || *(f32 *)(obj + 0x10) > 400.0f)
    {
        *(u32 *)(obj + 4) |= 0x80000000;
    }
}

void func_80c933fc(u8 * obj)
{
    u8 * w = lbl_80f65bbc;
    u8 * info = lbl_80e58370 + (*(s32 *)(obj + 0x18) << 6);
    if (*(f32 *)(w + 0x32c) > 0.0f)
    {
        *(void **)(obj + 0x38) = (void *)func_80c932b0;
        *(void **)(obj + 0x3c) = NULL;
        *(f32 *)(obj + 0x40) = 400.0f;
        if (*(f32 *)(obj + 0xc) < *(f32 *)(w + 0x4c))
        {
            *(f32 *)(obj + 0x40) = 400.0f * -1.0f;
        }
        *(f32 *)(obj + 0x44) = 0.0f;
        *(f32 *)(w + 0x330) = 1.0f;
        setAnim(0x20);
        *(s32 *)(w + 0x90) += *(s32 *)(info + 0xc);
        func_80ca3dc4(lbl_80f65bbc + 0x6864, *(s32 *)(w + 0x90));
        Vec3 pos = *(Vec3 *)(obj + 0xc);
        getScreenPoint(&pos, &pos);
        pos.y += 35.0f;
        func_80ca6ca0(lbl_80f65bbc + 0x6958, pos, *(s32 *)(info + 0xc));
        spsndSFXOn_3D("SFX_E_CRUSH1", (Vec3 *)(obj + 0xc));
        Vec3 effPos;
        effPos.x = 0.5f * (*(f32 *)(w + 0x4c) + *(f32 *)(obj + 0xc));
        effPos.y = 0.5f * (*(f32 *)(info + 0x2c) + (0.5f * *(f32 *)(info + 0x14) + (*(f32 *)(obj + 0x10) + (0.5f * *(f32 *)(w + 0xbc) + *(f32 *)(w + 0x50)))));
        effPos.z = *(f32 *)(w + 0x54) + 4.0f;
        func_802500b0(0, effPos);
    }
    else
    {
        func_80c9408c();
    }
}

void func_80c935f4(u8 * obj)
{
    u8 * w = lbl_80f65bbc;
    if (*(s32 *)(w + 0x7184) < *(s32 *)(w + 0x7188))
    {
        *(s32 *)(w + 0x718c + (*(s32 *)(w + 0x7184) << 2)) = *(s32 *)(obj + 0x18);
        *(f32 *)(lbl_80f65bbc + 0x71dc + (*(s32 *)(lbl_80f65bbc + 0x7184) << 2)) = 1.0f;
        (*(s32 *)(lbl_80f65bbc + 0x7184))++;
    }
    u8 * info = lbl_80e58370 + (*(s32 *)(obj + 0x18) << 6);
    *(s32 *)(lbl_80f65bbc + 0x90) += *(s32 *)(info + 0xc);
    func_80ca3dc4(lbl_80f65bbc + 0x6864, *(s32 *)(lbl_80f65bbc + 0x90));
    Vec3 screen;
    getScreenPoint((Vec3 *)(obj + 0xc), &screen);
    screen.y += 30.0f;
    func_80ca6ca0(lbl_80f65bbc + 0x6958, screen, *(s32 *)(info + 0xc));
    spsndSFXOn("SFX_MINI_GURA_ITEM_GET1");
    func_80ca7048(50);
    *(u32 *)(obj + 4) |= 0x80000000;
}

void func_80c93730(u8 * obj)
{
    u8 * info = lbl_80e58370 + (*(s32 *)(obj + 0x18) << 6);
    u8 * w = lbl_80f65bbc;
    *(s32 *)(w + 0x90) += *(s32 *)(info + 0xc);
    func_80ca3dc4(lbl_80f65bbc + 0x6864, *(s32 *)(w + 0x90));
    Vec3 screen;
    getScreenPoint((Vec3 *)(obj + 0xc), &screen);
    screen.y += 30.0f;
    func_80ca6ca0(lbl_80f65bbc + 0x6958, screen, *(s32 *)(info + 0xc));
    func_80ca3af0(w + 0xc4);
    spsndSFXOn("SFX_MINI_GURA_LIFE_UP1");
    func_8024e7f4(0, 11, *(Vec3 *)(w + 0x4c));
    spsndSFXOn("SFX_MINI_GURA_ITEM_GET1");
    *(u32 *)(obj + 4) |= 0x80000000;
}

void func_80c93854(u8 * obj)
{
    u8 * w = lbl_80f65bbc;
    u8 * info = lbl_80e58370 + (*(s32 *)(obj + 0x18) << 6);
    *(s32 *)(w + 0x90) += *(s32 *)(info + 0xc);
    func_80ca3dc4(lbl_80f65bbc + 0x6864, *(s32 *)(w + 0x90));
    Vec3 screen;
    getScreenPoint((Vec3 *)(obj + 0xc), &screen);
    screen.y += 30.0f;
    func_80ca6ca0(lbl_80f65bbc + 0x6958, screen, *(s32 *)(info + 0xc));
    *(f32 *)(w + 0x32c) = 8.0f;
    *(f32 *)(w + 0x328) = 0.0f;
    setAnim(0x20);
    spsndSFXOn("SFX_MINI_GURA_ITEM_GET1");
    *(u32 *)(obj + 4) |= 0x80000000;
    if (*(s32 *)(w + 0x334) != -1)
    {
        spsndSFXOff(*(s32 *)(w + 0x334));
    }
    if (*(void **)(w + 0x338) != NULL)
    {
        effSoftDelete(*(void **)(w + 0x338));
    }
    *(void **)(w + 0x338) = func_802547d8(0, 5, *(f32 *)(w + 0x4c), *(f32 *)(w + 0x50), *(f32 *)(w + 0x54), 1.0f, 1.0f);
    *(s32 *)(w + 0x334) = spsndSFXOn("SFX_MINI_GURA_FLOWERGET1");
}

}
