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
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern s32 marioCheck3d(void);
extern s32 func_8014abf8(void);
extern s32 camCheck3d(s32 camId);
extern u8 *camGetPtr(s32 camId);
extern f32 compAngle(f32 a, f32 b);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 reviseAngle(f32 a);
extern f32 func_80150350(void);
extern f32 func_80126e6c(void);
extern f32 func_801c38a4(u8 *npc);
extern f32 func_801c38b4(u8 *npc);
extern f32 func_801c38c4(u8 *npc);

s32 func_801f0fb8(u8 *evt);
s32 func_801f0fb8(u8 *evt) {
    s32 outVar = S32(PTR(evt, 0x14), 0x0);
    u8 *npc = PTR(evt, 0x168);
    u8 *mario = marioGetPtr();
    f32 ang, faceAng;
    Vec pos;
    s32 dir;

    evtSetValue(evt, outVar, 0);

    if (S32(npc, 0x2ec) == 0 && marioCheck3d() != 0) {
        return 2;
    }
    if (S32(npc, 0x2ec) == 1 && marioCheck3d() == 0) {
        return 2;
    }
    if (func_8014abf8() == 0) {
        return 2;
    }

    if (camCheck3d(S32(mario, 0x120)) == 0) {
        if (fabs(compAngle(90.0f, F32(camGetPtr(S32(mario, 0x120)), 0x180))) < 40.0 ||
            fabs(compAngle(270.0f, F32(camGetPtr(S32(mario, 0x120)), 0x180))) < 40.0) {
            ang = reviseAngle(angleABf(0.0f, F32(mario, 0x64), 0.0f, F32(npc, 0x2a8)));
        } else {
            ang = reviseAngle(angleABf(F32(mario, 0x5c), 0.0f, F32(npc, 0x2a0), 0.0f));
        }
        faceAng = reviseAngle(func_80150350());
    } else {
        ang = reviseAngle(angleABf(F32(mario, 0x5c), F32(mario, 0x64), F32(npc, 0x2a0), F32(npc, 0x2a8)));
        faceAng = reviseAngle(func_80150350());
    }

    if (fabs(compAngle(ang, faceAng)) >= 45.0f) {
        return 2;
    }

    pos.x = F32(mario, 0x5c);
    pos.y = F32(mario, 0x60);
    pos.z = F32(mario, 0x64);

    if (compAngle(func_80126e6c(), 0.0f) < 90.0f) {
        dir = -1;
    } else {
        dir = 1;
    }

    if (marioCheck3d() == 0) {
        pos.x += 70.0f * (f32)dir;
    } else {
        pos.z += 70.0f * (f32)dir;
    }

    evtSetValue(evt, outVar, 2);

    if (F32(npc, 0x2a4) - 10.0f <= pos.y + 50.0f &&
        F32(npc, 0x2a4) + func_801c38b4(npc) >= pos.y - 10.0f) {
        if (S32(npc, 0x2ec) == 0) {
            if (F32(npc, 0x2a0) - 0.6f * func_801c38a4(npc) <= pos.x + 80.0f &&
                F32(npc, 0x2a0) + 0.6f * func_801c38a4(npc) >= pos.x - 80.0f) {
                evtSetValue(evt, outVar, 1);
            }
        } else {
            if (F32(npc, 0x2a8) - 0.6f * func_801c38a4(npc) <= pos.z + 80.0f &&
                F32(npc, 0x2a8) + 0.6f * func_801c38a4(npc) >= pos.z - 80.0f &&
                F32(npc, 0x2a0) - 0.6f * func_801c38c4(npc) <= pos.z + 40.0f &&
                F32(npc, 0x2a0) + 0.6f * func_801c38c4(npc) >= pos.z - 40.0f) {
                evtSetValue(evt, outVar, 1);
            }
        }
    }

    return 2;
}
