#include <common.h>
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

#define F32(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define U32(p, off) (*(u32 *)((u8 *)(p) + (off)))
#define S16(p, off) (*(s16 *)((u8 *)(p) + (off)))
#define U16(p, off) (*(u16 *)((u8 *)(p) + (off)))
#define U8(p, off)  (*(u8  *)((u8 *)(p) + (off)))
#define S8(p, off)  (*(s8  *)((u8 *)(p) + (off)))
#define PTR(p, off) (*(u8 **)((u8 *)(p) + (off)))

extern f64 sin(f64);
extern f64 cos(f64);
extern f64 tan(f64);
extern f64 atan2(f64, f64);
extern f64 sqrt(f64);
extern f64 fabs(f64);
extern f64 floor(f64);
extern f64 fmod(f64, f64);
extern f32 sinf(f32);
extern f32 cosf(f32);


extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern u8 *camGetPtr(s32 camId);
extern f32 compAngle(f32 a, f32 b);
extern f32 reviseAngle(f32 a);
extern s32 npcSetAnim(u8 *npc, s32 anim, s32 a);
extern void func_801c24cc(u8 *npc, s32 a);
extern void spsndSFXOn_3D(const char *name, Vec *pos);

s32 func_80235a0c(u8 *evt);
s32 func_80235a0c(u8 *evt) {
    u8 *npc = PTR(evt, 0x168);
    u8 *mario = marioGetPtr();
    u8 *part = npcGetPartById(npc, 1);
    Vec mpos;
    f32 aXY, aXZ, aView, mAng, spd, horiz;

    if ((U32(npc, 0x430) | U32(npc, 0x434)) == 0) {
        return 2;
    }

    mpos.x = F32(mario, 0x5c);
    mpos.y = F32(mario, 0x60) + 10.0f;
    mpos.z = F32(mario, 0x64);

    aXY = angleABf(F32(npc, 0x2a0), F32(npc, 0x2a4), mpos.x, mpos.y);
    aXZ = angleABf(F32(npc, 0x2a0), F32(npc, 0x2a8), mpos.x, mpos.z);

    if (S32(npc, 0x2ec) == 1) {
        f32 a = F32(npc, 0x2a8);
        if (S32(npc, 0x508) == 1) {
            a -= F32(part, 0x3c);
        } else {
            a += F32(part, 0x3c);
        }
        aView = angleABf(a, F32(npc, 0x2a4), mpos.z, mpos.y);
    } else {
        f32 a = F32(npc, 0x2a0);
        if (S32(npc, 0x508) == 1) {
            a -= F32(part, 0x3c);
        } else {
            a += F32(part, 0x3c);
        }
        aView = angleABf(a, F32(npc, 0x2a4), mpos.x, mpos.y);
    }

    mAng = F32(mario, 0x180);
    if (fabs(compAngle(F32(camGetPtr(5), 0x180), 180.0f)) <= 45.0f ||
        fabs(compAngle(F32(camGetPtr(5), 0x180), 270.0f)) <= 45.0f) {
        mAng = reviseAngle(mAng + 180.0f);
    }

    if ((mAng < 90.0f || mAng >= 270.0f) && S32(npc, 0x508) >= 0 && aView < 180.0f) {
        if (npcSetAnim(npc, 0x19, 0) != 0) {
            func_801c24cc(npc, 1);
            spsndSFXOn_3D("SFX_E_TELESA_HIDE1", (Vec *)(npc + 0x2a0));
        }
        S32(npc, 0x514) = 0x40;
        return 2;
    }

    if (mAng >= 90.0f && mAng < 270.0f && S32(npc, 0x508) < 0 && aView >= 180.0f) {
        if (npcSetAnim(npc, 0x19, 0) != 0) {
            func_801c24cc(npc, 1);
            spsndSFXOn_3D("SFX_E_TELESA_HIDE1", (Vec *)(npc + 0x2a0));
        }
        S32(npc, 0x514) = 0x40;
        return 2;
    }

    if (npcSetAnim(npc, 1, 0) != 0) {
        func_801c24cc(npc, 1);
    }
    S32(npc, 0x514) = 0xff;

    aXY *= 0.017453292f;
    aXZ *= 0.017453292f;
    aView *= 0.017453292f;
    spd = F32(npc, 0x3b8) * F32(npc, 0x444);

    if (S32(npc, 0x2ec) == 1) {
        F32(npc, 0x3f4) += spd * -(f32)cos(aView);
        horiz = (f32)fabs(spd * (f32)sin(aView));
        F32(npc, 0x3f0) += horiz * (f32)sin(aXZ);
        F32(npc, 0x3f8) += horiz * -(f32)cos(aXZ);
        if (F32(mario, 0x64) < F32(npc, 0x2a8)) {
            S32(npc, 0x508) = -1;
        } else {
            S32(npc, 0x508) = 1;
        }
    } else {
        F32(npc, 0x3f4) += spd * -(f32)cos(aXY);
        F32(npc, 0x3f0) += spd * (f32)sin(aXY);
        if (F32(mario, 0x5c) < F32(npc, 0x2a0)) {
            S32(npc, 0x508) = -1;
        } else {
            S32(npc, 0x508) = 1;
        }
    }

    return 2;
}
