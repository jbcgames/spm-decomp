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


extern u8 *lbl_805aea00;
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern u8 *func_800a6880(s32 a, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1);
extern void func_8020c3f4(u8 *npc, u8 *eff, Vec *out, s32 idx, f32 ang);
extern f32 func_801317a0(void);
extern f32 func_801318bc(void);
extern u8 *marioGetPtr(void);
extern s32 marioCheck3d(void);
extern s32 func_8020ce88(s32 is3d, Vec *beam, Vec *pos, Vec *hitPos);
extern s32 func_8012b090(void);
extern s32 func_80176a10(void);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern void func_801cc150(s32 a, s32 b, Vec *pos, s32 c, s32 dmg, s32 e);
extern s32 func_80131054(s32 a);
extern s32 func_801310c4(void);
extern u8 *func_80131124(s32 id);
extern void func_801644d8(u8 *obj);

s32 func_8020c868(u8 *evt, s32 isFirst);
s32 func_8020c868(u8 *evt, s32 isFirst) {
    f32 period = 10.0f;
    f32 tStart = 0.75f * period;
    f32 tEnd = 0.8f * (0.5f * period) + tStart;
    u8 *npc = PTR(evt, 0x168);
    u8 *p6 = npcGetPartById(npc, 6);
    u8 *p7 = npcGetPartById(npc, 7);
    s32 i;
    s32 flag = 0;

    if (isFirst != 0) {
        S32(evt, 0x74) = 0;
        F32(evt, 0x78) = 90.0f;
        F32(evt, 0x7c) = 150.0f;
        F32(evt, 0x80) = 0.0f;
        F32(evt, 0x84) = tStart;

        if ((U16(lbl_805aea00, 0x0) & 8) == 0) {
            PTR(npc, 0x53c) = func_800a6880(0,
                F32(npc, 0x2a0), F32(npc, 0x2a4), F32(npc, 0x2a8),
                F32(npc, 0x2a0) + 1.0f, F32(npc, 0x2a4) + 1.0f, F32(npc, 0x2a8) + 1.0f);
        }
        if ((U16(lbl_805aea00, 0x0) & 0x10) == 0) {
            PTR(npc, 0x540) = func_800a6880(0,
                F32(npc, 0x2a0), F32(npc, 0x2a4), F32(npc, 0x2a8),
                F32(npc, 0x2a0) + 1.0f, F32(npc, 0x2a4) + 1.0f, F32(npc, 0x2a8) + 1.0f);
        }

        F32(p6, 0x2a8) = (f32)S32(npc, 0x508);
        F32(p6, 0x2ac) = 0.0f;
        F32(p6, 0x2b0) = 0.0f;

        F32(p7, 0x2a8) = (f32)S32(npc, 0x508);
        F32(p7, 0x2ac) = 0.0f;
        F32(p7, 0x2b0) = 0.0f;
    }

    F32(evt, 0x84) += F32(npc, 0x444);
    {
        f32 s = (f32)sin(0.017453292f * (360.0f * F32(evt, 0x84) / period));
        f32 diff = F32(evt, 0x7c) - F32(evt, 0x78);
        f32 half = 0.5f * diff;
        F32(evt, 0x80) = half * s + (half + F32(evt, 0x78));
    }

    for (i = 0; i < 2; i++) {
        u8 *eff;
        u16 mask;
        Vec beam[2];
        Vec targetPos;
        Vec targetSize;
        Vec hitPos;
        s32 is3d;
        s32 objId;
        u8 *obj;

        if (i == 0) {
            eff = PTR(npc, 0x53c);
            mask = 8;
        } else {
            eff = PTR(npc, 0x540);
            mask = 0x10;
        }

        if ((U16(lbl_805aea00, 0x0) & mask) != 0) {
            continue;
        }

        if (isFirst == 0) {
            func_8020c3f4(npc, eff, beam, i, F32(evt, 0x80));
        }

        targetSize.x = func_801317a0();
        targetSize.y = func_801318bc();
        targetSize.z = func_801317a0();
        {
            u8 *mario = marioGetPtr();
            targetPos.x = F32(mario, 0x5c);
            targetPos.y = F32(mario, 0x60);
            targetPos.z = F32(mario, 0x64);
        }

        is3d = 1;
        if (marioCheck3d() == 0) {
            is3d = 0;
        }

        if (func_8020ce88(is3d, beam, &targetPos, &hitPos) != 0 &&
            func_8012b090() != 0 &&
            func_80176a10() == 0 &&
            marioKeyOffChk() == 0 &&
            marioCtrlOffChk() == 0) {
            if (S32(npc, 0x49c) == 0x128) {
                func_801cc150(0, 0, &hitPos, 1, 3, 4);
            } else {
                func_801cc150(0, 0, &hitPos, 1, 4, 4);
            }
        }

        if (flag == 0) {
            objId = func_80131054(0);
        } else {
            objId = func_801310c4();
        }
        if (objId >= 0) {
            obj = func_80131124(objId);
            if (obj != NULL && (U16(obj, 0x0) & 0x30) == 0) {
                targetSize.x = 20.0f;
                targetSize.y = 32.0f;
                targetSize.z = 20.0f;
                targetPos.x = F32(obj, 0x34);
                targetPos.y = F32(obj, 0x38);
                targetPos.z = F32(obj, 0x3c);
                if (func_8020ce88(is3d, beam, &targetPos, &hitPos) != 0) {
                    func_801644d8(obj);
                }
            }
        }
    }

    if (F32(evt, 0x84) >= tEnd) {
        F32(evt, 0x84) = tEnd;
        return 2;
    }
    return 0;
}
