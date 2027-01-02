#include <common.h>
#include <wii/mtx.h>

extern "C" {
void * marioGetPtr(void);
void * npcGetPartById(void * npc, s32 id);
void __memFree(s32 heap, void * ptr);
void * __memAlloc(s32 heap, s32 size);
void spline_maketable(s32 count, void * pts, void * t1, void * t2);
void spsndSFXOn_3D(const char * name, Vec3 * pos);
void spsndSFXOn(const char * name);
void * evtEntry(void * script, s32 a, s32 b);
void func_801e0678(s32 mode);

extern void * lbl_804367f0[];
extern s32 lbl_80436838[];
extern u8 lbl_80438648[];
extern const char lbl_8033aedc[];
}

typedef struct {
    u8 pad0[0x18];
    Vec3 pos;         // 0x18
    Vec3 prevPos;     // 0x24
    Vec3 rot30;       // 0x30
    Vec3 scale;       // 0x3c
    Vec3 rot;         // 0x48
    u8 pad54[0x20];
    Mtx34 mtx;        // 0x74
    u8 padA4[0x74];
    Vec3 v118;        // 0x118
    Vec3 v124;        // 0x124
} ZunbabaSeg; // 0x130

typedef struct {
    u8 pad0[0x4];
    s32 segCount;     // 0x04
    ZunbabaSeg * segs;// 0x08
    s32 mode;         // 0x0c
    s32 prevMode;     // 0x10
    u8 pad14[0x8];
    void * field_1c;  // 0x1c
    s32 field_20;     // 0x20
    void * field_24;  // 0x24
    void * field_28;  // 0x28
    f32 f2c;          // 0x2c
    u8 pad30[0x4];
    f32 f34;          // 0x34
    f32 f38;          // 0x38
    Vec3 offset;      // 0x3c
    s32 field_48;     // 0x48
    f32 f4c;          // 0x4c
    f32 f50;          // 0x50
    s32 f54;          // 0x54
    f32 f58;          // 0x58
    f32 f5c;          // 0x5c
    s32 f60;          // 0x60
    f32 f64;          // 0x64
    s32 f68;          // 0x68
    f32 f6c;          // 0x6c
    u8 pad70[0xc];
    u8 * npc;         // 0x7c
} ZunbabaWork;

extern "C" {
extern ZunbabaWork * lbl_805ae9f0;
}

void func_801e0678(s32 mode) {
    ZunbabaSeg * seg;
    s32 i;
    u8 * npc = lbl_805ae9f0->npc;
    u8 * part1 = NULL;
    u8 * part2 = NULL;
    u8 * part3 = NULL;
    u8 * mario = (u8 *)marioGetPtr();

    lbl_805ae9f0->field_48 = 0;
    if (npc != NULL) {
        part1 = (u8 *)npcGetPartById(npc, 1);
        part2 = (u8 *)npcGetPartById(npc, 2);
        part3 = (u8 *)npcGetPartById(npc, 3);
    }

    if (lbl_805ae9f0->field_24 != NULL) {
        __memFree(1, lbl_805ae9f0->field_24);
    }
    if (lbl_805ae9f0->field_28 != NULL) {
        __memFree(1, lbl_805ae9f0->field_28);
    }

    if (part2 != NULL) {
        *(u32 *)(part2 + 0x2c) |= 6;
    }
    if (part3 != NULL) {
        *(u32 *)(part3 + 0x2c) |= 6;
    }

    lbl_805ae9f0->field_24 = NULL;
    lbl_805ae9f0->field_28 = NULL;
    lbl_805ae9f0->field_1c = NULL;
    lbl_805ae9f0->field_1c = lbl_804367f0[mode];
    lbl_805ae9f0->field_20 = lbl_80436838[mode];
    if (lbl_805ae9f0->field_1c != NULL) {
        lbl_805ae9f0->field_24 = __memAlloc(1, lbl_805ae9f0->field_20 * 4);
        lbl_805ae9f0->field_28 = __memAlloc(1, lbl_805ae9f0->field_20 * 12);
        spline_maketable(lbl_805ae9f0->field_20, lbl_805ae9f0->field_1c, lbl_805ae9f0->field_24, lbl_805ae9f0->field_28);
    }

    lbl_805ae9f0->prevMode = lbl_805ae9f0->mode;

    switch (mode) {
        case 0:
            if (lbl_805ae9f0->npc != NULL) {
                *(s32 *)(lbl_805ae9f0->npc + 0x53c) = 0;
            }
            break;

        case 1:
            if (lbl_805ae9f0->npc != NULL) {
                *(s32 *)(lbl_805ae9f0->npc + 0x53c) = 0;
            }
            *(u32 *)(mario + 0x0) &= ~0x01000000;
            if (lbl_805ae9f0->prevMode == 17) {
                lbl_805ae9f0->f2c = 0.0f;
                lbl_805ae9f0->f38 = 1.0f;
            }
            lbl_805ae9f0->offset = (Vec3){ 0.0f, 0.0f, 0.0f };
            break;

        case 15:
            spsndSFXOn_3D(lbl_8033aedc + 0x134, &lbl_805ae9f0->segs[0].pos);
            break;

        case 3:
            lbl_805ae9f0->f50 = 0.7f;
            *(u8 **)((u8 *)evtEntry(lbl_80438648, 0, 0x20) + 0x168) = lbl_805ae9f0->npc;
            lbl_805ae9f0->f2c = 0.1f;
            lbl_805ae9f0->f38 = 1.0f;
            lbl_805ae9f0->f34 = 0.036000002f;
            lbl_805ae9f0->offset = (Vec3){ *(f32 *)(mario + 0x5c), 0.0f, 0.0f };
            lbl_805ae9f0->f58 = 0.0f;
            lbl_805ae9f0->f5c = 0.0f;
            seg = lbl_805ae9f0->segs;
            for (i = 0; i < lbl_805ae9f0->segCount; i++, seg++) {
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)lbl_805ae9f0->field_1c, &lbl_805ae9f0->offset, &seg->pos);
                seg->prevPos = seg->pos;
                seg->rot.z = 0.0f;
                seg->rot.y = 0.0f;
                seg->rot.x = 0.0f;
            }
            break;

        case 4:
            if (lbl_805ae9f0->npc != NULL) {
                *(s32 *)(lbl_805ae9f0->npc + 0x53c) = 0;
            }
            lbl_805ae9f0->f2c = 0.0f;
            lbl_805ae9f0->f38 = 1.0f;
            break;

        case 5:
            lbl_805ae9f0->f54 = 0;
            lbl_805ae9f0->f50 = 0.0001f;
            *(u8 **)((u8 *)evtEntry(lbl_80438648, 0, 0x20) + 0x168) = lbl_805ae9f0->npc;
            lbl_805ae9f0->f2c = 0.0f;
            lbl_805ae9f0->f38 = 1.0f;
            lbl_805ae9f0->f34 = 0.09f;
            lbl_805ae9f0->offset = (Vec3){ *(f32 *)(mario + 0x5c), 0.0f, 0.0f };
            seg = lbl_805ae9f0->segs;
            for (i = 0; i < lbl_805ae9f0->segCount; i++, seg++) {
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)lbl_805ae9f0->field_1c, &lbl_805ae9f0->offset, &seg->pos);
                seg->rot.z = 0.0f;
                seg->rot.x = 0.0f;
                seg->rot.y = -1.57079637f;
                if (i != 0) {
                    seg->pos.x -= 150.0f * (f32)i + -149.0f;
                }
                seg->prevPos = seg->pos;
                seg->prevPos.x -= 1.0f;
            }
            break;

        case 9:
            lbl_805ae9f0->f54 = 0;
            lbl_805ae9f0->f50 = 0.0001f;
            lbl_805ae9f0->f4c = 1.0f / 15.0f;
            *(u8 **)((u8 *)evtEntry(lbl_80438648, 0, 0x20) + 0x168) = lbl_805ae9f0->npc;
            lbl_805ae9f0->f4c = 0.0f;
            lbl_805ae9f0->f2c = 0.0f;
            lbl_805ae9f0->f38 = 1.0f;
            lbl_805ae9f0->f34 = 0.048f;
            lbl_805ae9f0->offset = (Vec3){ *(f32 *)(mario + 0x5c), 0.0f, 0.0f };
            lbl_805ae9f0->f58 = 0.0f;
            lbl_805ae9f0->f5c = 0.0f;
            lbl_805ae9f0->f60 = 0;
            lbl_805ae9f0->f64 = 1.0f;
            *(f32 *)(npc + 0x45c) = 0.0f;
            seg = lbl_805ae9f0->segs;
            for (i = 0; i < lbl_805ae9f0->segCount; i++, seg++) {
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)lbl_805ae9f0->field_1c, &lbl_805ae9f0->offset, &seg->pos);
                seg->prevPos = seg->pos;
                seg->rot.z = 0.0f;
                seg->rot.x = 0.0f;
                seg->rot.y = 1.57079637f;
            }
            if (part2 != NULL) {
                *(u32 *)(part2 + 0x2c) &= ~6;
            }
            if (part3 != NULL) {
                *(u32 *)(part3 + 0x2c) &= ~6;
            }
            break;

        case 16: {
            Vec3 oldPos;
            if (*(s32 *)(npc + 0x548) > 0) {
                if (*(s32 *)(npc + 0x49c) == 0x139) {
                    *(s32 *)(npc + 0x548) -= 3;
                } else {
                    *(s32 *)(npc + 0x548) -= 10;
                }
                if (*(s32 *)(npc + 0x548) < 0) {
                    *(s32 *)(npc + 0x548) = 0;
                }
            }
            lbl_805ae9f0->f2c = 0.0f;
            lbl_805ae9f0->f38 = 0.0f;
            lbl_805ae9f0->f34 = 0.096f;
            lbl_805ae9f0->offset = (Vec3){ 0.0f, 0.0f, 0.0f };
            seg = lbl_805ae9f0->segs;
            for (i = 0; i < lbl_805ae9f0->segCount; i++, seg++) {
                Mtx34 m2, m3, m1;
                oldPos = seg->pos;
                if (i == 0) {
                    seg->pos = (Vec3){ -351.0f, 1100.0f, 0.0f };
                } else {
                    seg->pos = (Vec3){ 150.0f * (f32)i + -500.0f, 1100.0f, 0.0f };
                }
                seg->rot30 = (Vec3){ 0.0f, 1.57079637f, 0.0f };
                seg->rot = (Vec3){ 0.0f, 1.57079637f, 0.0f };
                seg->pos.y = oldPos.y;
                seg->pos.z = 0.0f;
                seg->prevPos = seg->pos;
                seg->prevPos.x += 0.1f;
                PSMTXTrans(m1, seg->pos.x, seg->pos.y, 0.0f);
                ((void (*)(Mtx34, char, f32))PSMTXRotRad)(m2, 'z', seg->rot.z);
                ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(m1, m2, m1);
                ((void (*)(Mtx34, char, f32))PSMTXRotRad)(m2, 'y', seg->rot.y);
                ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(m1, m2, m1);
                ((void (*)(Mtx34, char, f32))PSMTXRotRad)(m2, 'x', seg->rot.x);
                ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(m1, m2, m1);
                ((void (*)(Mtx34, char, f32))PSMTXRotRad)(m2, 'y', -1.57079637f);
                ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(m1, m2, m1);
                PSMTXScale(m3, seg->scale.x, seg->scale.y, seg->scale.z);
                ((void (*)(const Mtx34, const Mtx34, Mtx34))PSMTXConcat)(m1, m3, seg->mtx);
            }
            spsndSFXOn(lbl_8033aedc + 0x147);
            *(u32 *)(mario + 0x0) |= 0x01000000;
            break;
        }

        case 17:
            seg = lbl_805ae9f0->segs;
            lbl_805ae9f0->f2c = 0.0f;
            lbl_805ae9f0->f38 = 1.0f;
            lbl_805ae9f0->offset = (Vec3){ 0.0f, 0.0f, 0.0f };
            lbl_805ae9f0->f68 = 0;
            lbl_805ae9f0->f6c = 0.0f;
            for (i = 0; i < lbl_805ae9f0->segCount; i++, seg++) {
                if (i == 0) {
                    seg->v118 = seg->pos;
                    seg->v124 = seg->pos;
                } else {
                    f32 dy;
                    seg->v118 = seg->pos;
                    seg->v124 = (Vec3){ 150.0f * (f32)i + -500.0f, 100.0f, 0.0f };
                    if (i < 8) {
                        dy = 3.0f * (f32)(-i);
                    } else {
                        dy = -(2.0f * (f32)(i - 8) - -24.0f);
                    }
                    seg->v124.y += 1000.0f + dy;
                }
                seg->v118.x += 5.0f;
                seg->rot30 = (Vec3){ 0.0f, 1.57079637f, 0.0f };
                seg->rot = (Vec3){ 0.0f, 1.57079637f, 0.0f };
            }
            break;

        case 10:
            lbl_805ae9f0->f2c = 0.0f;
            lbl_805ae9f0->f38 = 1.0f;
            lbl_805ae9f0->f34 = 0.030000001f;
            lbl_805ae9f0->offset = (Vec3){ *(f32 *)(mario + 0x5c), 0.0f, 0.0f };
            seg = lbl_805ae9f0->segs;
            for (i = 0; i < lbl_805ae9f0->segCount; i++, seg++) {
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)lbl_805ae9f0->field_1c, &lbl_805ae9f0->offset, &seg->pos);
                seg->prevPos = seg->pos;
            }
            break;

        case 12:
            lbl_805ae9f0->f50 = 0.0001f;
            *(u8 **)((u8 *)evtEntry(lbl_80438648, 0, 0x20) + 0x168) = lbl_805ae9f0->npc;
            lbl_805ae9f0->f2c = 0.0f;
            lbl_805ae9f0->f38 = 1.0f;
            lbl_805ae9f0->f34 = 0.120000005f;
            lbl_805ae9f0->offset = (Vec3){ 0.0f, 0.0f, 0.0f };
            lbl_805ae9f0->f58 = 0.0f;
            lbl_805ae9f0->f5c = 0.0f;
            seg = lbl_805ae9f0->segs;
            for (i = 0; i < lbl_805ae9f0->segCount; i++, seg++) {
                ((void (*)(const Vec3 *, const Vec3 *, Vec3 *))PSVECAdd)((Vec3 *)lbl_805ae9f0->field_1c, &lbl_805ae9f0->offset, &seg->pos);
                seg->prevPos = seg->pos;
                seg->rot.y = 1.57079637f;
                seg->rot.x = 1.57079637f;
            }
            *(s32 *)(part1 + 0x2b0) = -1;
            break;
    }

    lbl_805ae9f0->mode = mode;
}
