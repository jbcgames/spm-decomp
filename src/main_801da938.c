#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef f32 Mtx[3][4];

extern u8 *lbl_805ae9f0;
extern u8 lbl_80435c28[];

extern void *__memAlloc(s32, u32);
extern void *memset(void *, s32, u32);
extern void *memcpy(void *, const void *, u32);
extern s32 animPoseEntry(const char *, s32);
extern void animPoseSetAnim(s32, const char *, s32);
extern s32 animPoseGetGroupIdx(s32, const char *);
extern void animPoseSetDispCallback(s32, void *, void *);
extern void func_801da5a8(void *, s32, s32);
extern void func_801da3f0(void *, s32, s32);
extern void PSMTXTrans(Mtx, f32, f32, f32);
extern void PSMTXScale(Mtx, f32, f32, f32);
extern void PSMTXConcat(Mtx, Mtx, Mtx);
extern s32 sprintf(char *, const char *, ...);
extern void *hitEntryMOBJ(void *, Mtx);
extern void func_802497e8(void *);
extern void func_801e0678(s32);

void func_801da938(void *r3, u8 *npc);

void func_801da938(void *r3, u8 *npc) {
    u8 *w;
    s32 i;

    (void)r3;
    lbl_805ae9f0 = (u8 *)__memAlloc(1, 0x84);
    w = lbl_805ae9f0;
    memset(w, 0, 0x84);
    *(s32 *)(w + 4) = 0x20;
    *(u8 **)(w + 8) = (u8 *)__memAlloc(1, (u32)(*(s32 *)(w + 4) * 0x130));
    memset(*(u8 **)(w + 8), 0, (u32)(*(s32 *)(w + 4) * 0x130));

    for (i = 0; i < *(s32 *)(w + 4); i++) {
        u8 *seg = *(u8 **)(w + 8) + i * 0x130;
        u8 *tbl = lbl_80435c28 + 0x240 + i * 8;
        s32 type = *(s32 *)(tbl + 0);
        f32 sc = *(f32 *)(tbl + 4);
        const char **t;
        Mtx m, mS;
        u8 info[0x1c];

        *(s32 *)(seg + 8) = type;
        *(s32 *)(seg + 4) = i;

        t = (const char **)(lbl_80435c28 + (*(s32 *)(npc + 0x510) == 0 ? 0 : 0x120) + type * 0x24);
        *(s32 *)(seg + 0xc) = animPoseEntry(t[0], 0);
        animPoseSetAnim(*(s32 *)(seg + 0xc), t[1], 1);

        if (i == 0) {
            *(s32 *)(seg + 0x14) = animPoseGetGroupIdx(*(s32 *)(seg + 0xc), "antena_light");
            animPoseSetDispCallback(*(s32 *)(seg + 0xc), (void *)func_801da5a8, seg);
        } else {
            animPoseSetDispCallback(*(s32 *)(seg + 0xc), (void *)func_801da3f0, (void *)0);
        }

        if (i == 0) {
            *(f32 *)(seg + 0x18) = 149.0f;
            *(f32 *)(seg + 0x1c) = 100.0f;
            *(f32 *)(seg + 0x20) = 0.0f;
        } else {
            *(f32 *)(seg + 0x18) = (f32)(i * 150);
            *(f32 *)(seg + 0x1c) = 100.0f;
            *(f32 *)(seg + 0x20) = 0.0f;
        }
        *(Vec *)(seg + 0x24) = *(Vec *)(seg + 0x18);
        *(f32 *)(seg + 0x3c) = 1.0f;
        *(f32 *)(seg + 0x40) = sc;
        *(f32 *)(seg + 0x44) = sc;
        *(f32 *)(seg + 0x48) = 0.0f;
        *(f32 *)(seg + 0x4c) = 1.5707963705062866f;
        *(f32 *)(seg + 0x50) = 0.0f;
        *(f32 *)(seg + 0x54) = 0.0f;
        *(f32 *)(seg + 0x58) = 0.0f;
        *(f32 *)(seg + 0x5c) = 0.0f;

        PSMTXTrans(m, *(f32 *)(seg + 0x18), *(f32 *)(seg + 0x1c), *(f32 *)(seg + 0x20));
        PSMTXScale(mS, *(f32 *)(seg + 0x3c), *(f32 *)(seg + 0x40), *(f32 *)(seg + 0x44));
        PSMTXConcat(m, mS, m);

        memcpy(seg + 0xa4, lbl_80435c28 + 0x6b8, 0x68);
        sprintf((char *)(seg + 0x64), "\x83Y\x83\x93_%d", i);
        *(char **)(seg + 0xa4) = (char *)(seg + 0x64);
        *(void **)(seg + 0x60) = hitEntryMOBJ(seg + 0xa4, m);

        memset(info, 0, sizeof(info));
        *(u16 *)(info + 0) = 8;
        func_802497e8(info);
    }

    *(s32 *)(w + 0xc) = 1;
    func_801e0678(0);
    *(u8 **)(w + 0x7c) = npc;
}

}
