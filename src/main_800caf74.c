#include <common.h>
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

#define U8(p, o)  (*(u8 *)((u8 *)(p) + (o)))
#define S8(p, o)  (*(s8 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern u8 *gp;
extern u8 *effEntry(void);
extern u8 *__memAlloc(s32, s32);
extern void func_800cb4a8(u8 *);
extern s32 animPoseEntry(const char *, s32);
extern void animPoseSetAnim(s32, const char *, s32);
extern void animPoseMain(s32);
extern s32 sprintf(char *, const char *, ...);
extern s32 irand(s32);
extern f32 angleABf(f32, f32, f32, f32);
extern void func_800c7944(s32, f32, f32, f32, f32);

u8 *func_800caf74(s32 type, f32 x, f32 y, f32 z);

u8 *func_800caf74(s32 type, f32 x, f32 y, f32 z) {
    u8 *eff = effEntry();
    s32 in3d = (S32(gp, 0xc4) != 0) ? 1 : 0;
    s32 count = 1;
    u8 *w;
    u8 *p;
    s32 i;

    switch (type) {
        case 1:
        case 7:
        case 8:
        case 9:
        case 14:
            count = 9;
            break;
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 10:
        case 11:
        case 12:
        case 13:
            count = 17;
            break;
    }

    PTR(eff, 0x14) = (u8 *)"MObjBroken";
    S32(eff, 8) = count;
    w = __memAlloc(4, count * 0x30);
    PTR(eff, 0xc) = w;
    PTR(eff, 0x10) = (u8 *)func_800cb4a8;
    U16(eff, 0) |= 2;

    S32(w, 0) = type;
    F32(w, 4) = x;
    F32(w, 8) = y;
    F32(w, 0xc) = z;
    F32(w, 0x10) = (type == 1) ? 1.2f : 1.0f;
    S32(w, 0x2c) = -1;

    if (type == 7) {
        s32 id = animPoseEntry("EFF_sango", in3d);
        S32(w, 0x2c) = id;
        animPoseSetAnim(id, "Z_1", 1);
        animPoseMain(S32(w, 0x2c));
    } else if (type > 7 && type < 15) {
        char buf[16];
        s32 id;
        sprintf(buf, "S_%d", type - 7);
        id = animPoseEntry("EFF_block", in3d);
        S32(w, 0x2c) = id;
        animPoseSetAnim(id, buf, 1);
        animPoseMain(S32(w, 0x2c));
    }

    p = w + 0x30;
    for (i = 1; i < S32(eff, 8); i++, p += 0x30) {
        s32 idx = (i > 9) ? (i - 8) : i;
        s32 k = idx - 1;
        f32 sz = 0.0f;
        s32 c = 0, r = 0, d = 0;
        f32 half;

        switch (type) {
            case 0:
            case 1:
            case 2:
                sz = 6.25f;
                c = k / 4;
                r = (k % 4) / 2;
                d = (k % 4) % 2;
                break;
            case 3:
            case 4:
            case 5:
            case 8:
            case 9:
            case 14:
                sz = 12.5f;
                c = k / 4;
                r = (k % 4) / 2;
                d = (k % 4) % 2;
                break;
            case 6:
            case 7:
                sz = 12.5f;
                c = k / 2;
                r = k % 2;
                d = 0;
                break;
            case 10:
            case 11:
            case 12:
            case 13:
                sz = 25.0f;
                c = k / 2;
                r = k % 2;
                d = 0;
                break;
        }

        half = sz * 0.5f;
        F32(p, 4) = (f32)r * sz - half;
        F32(p, 8) = (f32)c * sz + half;
        F32(p, 0xc) = (f32)d * sz - half;
        F32(p, 0x10) = sz;
        S32(p, 0x14) = 0xff;
        F32(p, 0x18) = 0.0f;
        S32(p, 0x2c) = -1;
        F32(p, 0x20) = (f32)(irand(10) + 10) * 0.0625f;
        F32(p, 0x1c) = angleABf(0.0f, 0.0f, F32(p, 4), F32(p, 0xc));
        F32(p, 0x24) = (f32)(irand(3) + 3);
        F32(p, 0x28) = (f32)(irand(5) + 2) / 5.0f;
    }

    if (type == 7) {
        func_800c7944(0x10, x, y + F32(p, 8), z, 1.0f);
    } else {
        f32 s;
        if (type == 1) {
            s = 0.7f;
        } else if (type < 3 || type == 8 || type == 9) {
            s = 0.5f;
        } else {
            s = 1.0f;
        }
        func_800c7944(2, x, y + F32(p - 0x30, 8), z, s);
    }

    return eff;
}
