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

extern u8 *lbl_805ae9f8;
extern u8 *npcGetPartById(u8 *, s32);
extern u8 *marioGetPtr(void);
extern void func_801e9314(u8 *);
extern void func_801e96a8(u8 *);
extern void func_801ea63c(u8 *);
extern void func_801e9d84(u8 *);
extern void func_801ea988(u8 *);
extern void func_801eb514(u8 *);
extern void func_801eb950(u8 *);
extern void func_801ebc90(u8 *);
extern void func_801ec360(u8 *);
extern void func_801ec55c(u8 *);
extern void func_801ec770(u8 *);
extern void func_801ecb6c(u8 *);
extern void func_801ed204(u8 *);
extern void func_801ed648(u8 *);
extern void func_801ed894(u8 *);
extern void func_801eda84(u8 *);
extern void func_801c018c(u8 *, s32, s32);
extern void func_801e8f30(s32);
extern void func_801b4fcc(u8 *, Vec *);
extern f32 compAngle(f32, f32);
extern f32 reviseAngle(f32);
extern f32 intplGetValue(s32, s32, s32, f32, f32);
extern void func_801e90c4(u8 *);
extern f64 fabs(f64);

s32 func_801e896c(void);

s32 func_801e896c(void) {
    u8 *npc = PTR(lbl_805ae9f8, 0);
    u8 *p6 = npcGetPartById(npc, 6);
    u8 *mario;
    u8 *w;
    u8 *n2;
    u8 *p1;
    f32 dt;

    npcGetPartById(npc, 1);
    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);

    mario = marioGetPtr();
    dt = (S32(npc, 0x53c) != 0) ? 0.0f : F32(npc, 0x444);
    F32(lbl_805ae9f8, 0xc) += dt;

    w = lbl_805ae9f8;
    switch (S32(w, 8)) {
        case 0: func_801e9314(w); break;
        case 1: func_801e96a8(w); break;
        case 2: func_801ea63c(w); break;
        case 3: func_801e9d84(w); break;
        case 4: func_801ea988(w); break;
        case 5: func_801eb514(w); break;
        case 6: func_801eb950(w); break;
        case 7: func_801ebc90(w); break;
        case 8: func_801ec360(w); break;
        case 9: func_801ec55c(w); break;
        case 10: func_801ec770(w); break;
        case 11: func_801ecb6c(w); break;
        case 12: {
            u8 *p2, *p3, *p4, *p5;
            n2 = PTR(w, 0);
            npcGetPartById(n2, 6);
            p1 = npcGetPartById(n2, 1);
            npcGetPartById(n2, 9);
            npcGetPartById(n2, 10);
            npcGetPartById(n2, 11);
            npcGetPartById(n2, 12);
            if (S32(w, 0x10) <= 0) {
                S32(w, 0x10) = 1;
                func_801c018c(p1, 0x2d, 0);
                func_801e8f30(0x2d);
            }
            S32(w, 0x18) = 1;
            p1 = npcGetPartById(n2, 1);
            p2 = npcGetPartById(n2, 2);
            F32(p2, 0x20) = F32(p1, 0x20);
            F32(p2, 0x24) = F32(p1, 0x24) + 40.0f;
            F32(p2, 0x28) = F32(p1, 0x28);
            p3 = npcGetPartById(n2, 3);
            F32(p3, 0x20) = F32(p1, 0x20);
            F32(p3, 0x24) = F32(p1, 0x24) + 20.0f;
            F32(p3, 0x28) = F32(p1, 0x28);
            p4 = npcGetPartById(n2, 4);
            F32(p4, 0x20) = F32(p1, 0x20);
            F32(p4, 0x24) = F32(p1, 0x24);
            F32(p4, 0x28) = F32(p1, 0x28);
            p5 = npcGetPartById(n2, 5);
            F32(p5, 0x20) = F32(p1, 0x20);
            F32(p5, 0x24) = F32(p1, 0x24) - 20.0f;
            F32(p5, 0x28) = F32(p1, 0x28);
            break;
        }
        case 13: func_801ed204(w); break;
        case 14: func_801ed648(w); break;
        case 15: func_801ed894(w); break;
        case 16: func_801eda84(w); break;
    }

    if (S32(npc, 0x2f8) == 1 && S32(p6, 0x2a8) != 0) {
        Vec pos;
        f32 dx;
        s32 side = S32(p6, 0x2ac);
        f32 step;
        func_801b4fcc(p6, &pos);
        dx = pos.x - F32(mario, 0x5c);
        if (fabs((f64)dx) > 25.0) {
            side = (dx > 0.0f) ? S32(npc, 0x508) : -S32(npc, 0x508);
        }
        step = (180.0f / F32(npc, 0x614)) * dt;
        if (side != S32(p6, 0x2ac)) {
            S32(p6, 0x2ac) = side;
        }
        if (S32(p6, 0x2ac) > 0) {
            if (F32(p6, 0x2b0) != 180.0f) {
                if (fabs((f64)compAngle(F32(p6, 0x2b0), 180.0f)) <= (f64)step) {
                    F32(p6, 0x2b0) = 180.0f;
                } else {
                    F32(p6, 0x2b0) = reviseAngle(F32(p6, 0x2b0) + step);
                }
            }
        } else {
            if (F32(p6, 0x2b0) != 0.0f) {
                if (fabs((f64)compAngle(F32(p6, 0x2b0), 0.0f)) <= (f64)step) {
                    F32(p6, 0x2b0) = 0.0f;
                } else {
                    F32(p6, 0x2b0) = reviseAngle(F32(p6, 0x2b0) - step);
                }
            }
        }
        F32(p6, 0xe0) = F32(p6, 0x2b0);
    }

    w = lbl_805ae9f8;
    n2 = PTR(w, 0);
    p1 = npcGetPartById(n2, 1);
    if (F32(w, 0x404) != F32(w, 0x3fc)) {
        F32(w, 0x400) += F32(n2, 0x444);
        if (F32(w, 0x400) >= F32(w, 0x3f4)) {
            F32(w, 0x404) = F32(w, 0x3fc);
        } else {
            F32(w, 0x404) = intplGetValue(0, (s32)(1024.0f * F32(w, 0x400)), (s32)(1024.0f * F32(w, 0x3f4)), F32(w, 0x3f8), F32(w, 0x3fc));
        }
    }
    F32(p1, 0xc8) = reviseAngle(F32(w, 0x404) * F32(n2, 0x444) + F32(p1, 0xc8));
    func_801e90c4(lbl_805ae9f8);

    if (PTR(mario, 0x1c4) != NULL && F32(mario, 0x60) >= 140.0f && (U32(PTR(mario, 0x1c4), 4) & 0x80000000U)) {
        S32(npc, 0x528) = 0;
    } else if (S32(npc, 0x528) < 600000) {
        S32(npc, 0x528) += (s32)(1000.0f * dt);
    }

    return 2;
}
