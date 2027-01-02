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

extern u8 *lbl_805aea10;
extern u8 lbl_804c7698[];
extern s32 evtGetValue(u8 *, s32);
extern void animPoseSetAnim(s32, const char *, s32);
extern f32 animPoseGetLoopTimes(s32);
extern s32 sprintf(char *, const char *, ...);
extern s32 func_8006972c(const char *);
extern void func_8022c0c4(u8 *, u8 *, Vec *, s32, u8 *);
extern u8 *func_80068254(const char *);
extern void func_80068708(const char *, const char *, const char *, Vec *, f32);
extern void func_800698ac(const char *);

s32 func_8022c250(u8 *evt, s32 isFirst);

s32 func_8022c250(u8 *evt, s32 isFirst) {
    s32 val = evtGetValue(evt, *(s32 *)PTR(evt, 0x14));
    u8 *npc = PTR(evt, 0x168);
    u8 *arr = lbl_805aea10 + 0x644;
    s32 i, cnt, st;
    char buf[32];

    if (isFirst) {
        animPoseSetAnim(S32(lbl_805aea10 + val * 4, 4), "Z_1", 1);
        for (i = 0; i < 18; i++) {
            if (S32(arr + i * 0x30, 0x24) == val) {
                U32(arr + i * 0x30, 0) &= ~1U;
            }
        }
        S32(evt, 0x74) = 0;
        F32(evt, 0x78) = 0.0f;
    }

    if (S32(evt, 0x74) == 1) {
        s32 any = 0;
        F32(evt, 0x78) += F32(npc, 0x444);
        cnt = 0;
        for (i = 0; i < 18; i++) {
            if (S32(arr + i * 0x30, 0x24) == val) {
                sprintf(buf, "n%08x_w_%d_%d", U32(npc, 0), val, cnt);
                if (func_8006972c(buf) == 0) {
                    Vec v;
                    u8 dummy[16];
                    u8 *m;
                    func_8022c0c4(npc, arr + i * 0x30, &v, i, dummy);
                    m = func_80068254(buf);
                    *(Vec *)(m + 0xd0) = v;
                    any = 1;
                }
                cnt++;
            }
        }
        if (any) {
            return 0;
        }
    } else {
        for (i = 0; i < 18; i++) {
            if (S32(arr + i * 0x30, 0x24) == val) {
                if (animPoseGetLoopTimes(S32(lbl_805aea10 + val * 4, 4)) < 1.0f) {
                    return 0;
                }
            }
        }
    }

    st = ++S32(evt, 0x74);
    if (st == 1) {
        cnt = 0;
        for (i = 0; i < 18; i++) {
            if (S32(arr + i * 0x30, 0x24) == val) {
                const char *model = "e_bara_ha2";
                Vec v;
                u8 dummy[16];
                u8 *m;
                U32(arr + i * 0x30, 0) |= 1U;
                sprintf(buf, "n%08x_w_%d_%d", U32(npc, 0), val, cnt);
                if (S32(arr + i * 0x30, 0x24) == 2) {
                    model = "e_bara_ha2";
                } else if (S32(arr + i * 0x30, 0x24) == 3) {
                    model = "e_bara_hb2";
                } else if (S32(arr + i * 0x30, 0x24) == 4) {
                    model = "e_bara_hc2";
                }
                func_8022c0c4(npc, arr + i * 0x30, &v, i, dummy);
                func_80068708(buf, model, "C_1", &v, 1.0f);
                F32(func_80068254(buf), 0xe8) = 1.0f;
                m = func_80068254(buf);
                U8(m, 0xe4) = 0;
                U8(m, 0xe5) = 0;
                U8(m, 0xe6) = 0;
                U8(m, 0xe7) = 255;
                S32(func_80068254(buf), 0xe0) = 0x10;
                F32(func_80068254(buf), 0xf4) = F32(lbl_804c7698 + i * 0x20, 0x18);
                cnt++;
            }
        }
        F32(evt, 0x78) = 0.0f;
        return 0;
    } else if (st == 2) {
        cnt = 0;
        for (i = 0; i < 18; i++) {
            if (S32(arr + i * 0x30, 0x24) == val) {
                sprintf(buf, "n%08x_w_%d_%d", U32(npc, 0), val, cnt);
                func_800698ac(buf);
                cnt++;
            }
        }
        animPoseSetAnim(S32(lbl_805aea10 + val * 4, 4), "C_3", 1);
        for (i = 0; i < 18; i++) {
            if (S32(arr + i * 0x30, 0x24) == val) {
                U32(arr + i * 0x30, 0) &= ~1U;
            }
        }
        return 0;
    }

    animPoseSetAnim(S32(lbl_805aea10 + val * 4, 4), "Z_1", 1);
    return 2;
}
