#include <common.h>
#include <wii/mtx.h>

extern "C" {

typedef struct Rel4e4dcEntry {
    u8 pad_00[0x0c];
    s32 score;
    u8 pad_10[0x30];
} Rel4e4dcEntry;

typedef struct Rel4e4dcObj {
    u8 pad_00[0x04];
    u32 flags;
    u8 pad_08[0x04];
    Vec3 pos;
    s32 type;
} Rel4e4dcObj;

extern u8 * lbl_80f65bbc;
extern const Rel4e4dcEntry lbl_80e58370[];
extern const f32 lbl_80cf2248[];
extern const char lbl_80cf1e34[];

void func_80ca3dc4(void * param1, s32 score);
void getScreenPoint(const Vec3 * pos, Vec3 * out);
void func_80ca6ca0(void * param1, Vec3 pos, s32 score);
s32 spsndSFXOn(const char * name);
void spsndSFXOff(s32 id);
void func_80c939dc(s32 p1, s32 p2, s32 p3);
s32 irand(s32 max);
void func_80ca3aa0(void * param1);
void func_80ca7048(s32 param1);
const char * func_801bfc14(s32 param1, s32 param2);
void animPoseSetAnim(s32 id, const char * anim, s32 param3);
void effSoftDelete(void * eff);
s32 func_80ca3b4c(void * param1);

void func_80c93dd8(Rel4e4dcObj * obj);
void func_80c93edc(s32 * p);
void func_80c9408c(Rel4e4dcObj * obj);

void func_80c93dd8(Rel4e4dcObj * obj) {
    const Rel4e4dcEntry * entry = &lbl_80e58370[obj->type];
    u8 * w = lbl_80f65bbc;

    *(s32 *)(w + 0x90) += entry->score;
    func_80ca3dc4(lbl_80f65bbc + 0x6864, *(s32 *)(w + 0x90));

    Vec3 scr;
    getScreenPoint(&obj->pos, &scr);
    scr.y += lbl_80cf2248[0x98 / 4];
    func_80ca6ca0(lbl_80f65bbc + 0x6958, scr, entry->score);

    spsndSFXOn(lbl_80cf1e34 + 0x14b);
    spsndSFXOn(lbl_80cf1e34 + 0x1aa);

    if (*(s32 *)(w + 0x8c) == 1) {
        func_80c939dc(0, 0, 1);
        *(f32 *)(lbl_80f65bbc + 0x713c) = lbl_80cf2248[0x100 / 4];
        obj->flags |= 0x80000000u;
    }
}

void func_80c93edc(s32 * p) {
    s32 r = irand(2);
    spsndSFXOn(lbl_80cf1e34 + 0x1b9);

    switch (*p) {
        case 1:
            switch (r) {
                case 0:
                    spsndSFXOn(lbl_80cf1e34 + 0x1cd);
                    break;
                case 1:
                    spsndSFXOn(lbl_80cf1e34 + 0x1e3);
                    break;
                case 2:
                    spsndSFXOn(lbl_80cf1e34 + 0x1f9);
                    break;
            }
            break;
        case 2:
            switch (r) {
                case 0:
                    spsndSFXOn(lbl_80cf1e34 + 0x20f);
                    break;
                case 1:
                    spsndSFXOn(lbl_80cf1e34 + 0x225);
                    break;
                case 2:
                    spsndSFXOn(lbl_80cf1e34 + 0x23b);
                    break;
            }
            break;
        case 3:
            switch (r) {
                case 0:
                    spsndSFXOn(lbl_80cf1e34 + 0x251);
                    break;
                case 1:
                    spsndSFXOn(lbl_80cf1e34 + 0x267);
                    break;
                case 2:
                    spsndSFXOn(lbl_80cf1e34 + 0x27d);
                    break;
            }
            break;
        default:
            switch (r) {
                case 0:
                    spsndSFXOn(lbl_80cf1e34 + 0x293);
                    break;
                case 1:
                    spsndSFXOn(lbl_80cf1e34 + 0x2a9);
                    break;
                case 2:
                    spsndSFXOn(lbl_80cf1e34 + 0x2bf);
                    break;
            }
            break;
    }
}

void func_80c9408c(Rel4e4dcObj * obj) {
    u8 * w0 = lbl_80f65bbc;
    u8 * p = w0 + 0x3c;

    if (*(f32 *)(w0 + 0xa0) <= lbl_80cf2248[0x0c / 4]) {
        func_80ca3aa0(p + 0x88);
        func_80c93edc((s32 *)p);
        func_80ca7048(200);
        *(s32 *)(p + 0x50) = 5;
        *(s32 *)(p + 0x310) = 0;
        *(f32 *)(p + 0x34) = *(f32 *)(p + 0x10);
        *(f32 *)(p + 0x38) = *(f32 *)(p + 0x14);
        *(f32 *)(p + 0x3c) = *(f32 *)(p + 0x18);

        {
            u8 * w = lbl_80f65bbc;
            if (*(s32 *)(w + 0x40) >= 0) {
                animPoseSetAnim(*(s32 *)(w + 0x40), func_801bfc14(*(s32 *)(w + 0xb0), 0x21), 1);
                *(s32 *)(w + 0x33c) = 0x21;
                *(f32 *)(w + 0x340) = lbl_80cf2248[0x0c / 4];
                *(f32 *)(w + 0x344) = lbl_80cf2248[0x0c / 4];
            }
        }

        *(f32 *)(p + 0x44) = lbl_80cf2248[0x0c / 4];
        *(f32 *)(p + 0x2f0) = lbl_80cf2248[0x0c / 4];
        *(f32 *)(p + 0x2f4) = lbl_80cf2248[0x0c / 4];
        *(f32 *)(p + 0x2ec) = lbl_80cf2248[0x0c / 4];

        if (*(u32 *)(p + 0x2f8) != 0xffffffffu) {
            spsndSFXOff(*(s32 *)(p + 0x2f8));
            *(u32 *)(p + 0x2f8) = 0xffffffffu;
        }

        if (*(void **)(p + 0x2fc) != NULL) {
            effSoftDelete(*(void **)(p + 0x2fc));
            *(void **)(p + 0x2fc) = NULL;
        }

        if (*(f32 *)(lbl_80f65bbc + 0x68) > lbl_80cf2248[0x0c / 4]) {
            *(f32 *)(lbl_80f65bbc + 0x64) = lbl_80cf2248[0x40 / 4];
        } else {
            *(f32 *)(lbl_80f65bbc + 0x64) = lbl_80cf2248[0x0c / 4];
        }

        if (func_80ca3b4c(p + 0x88) <= 0) {
            *(f32 *)(lbl_80f65bbc + 0x14) = *(f32 *)(lbl_80f65bbc + 0x0c);
            *(f32 *)(p + 0x4c) = lbl_80cf2248[0x0c / 4];
            spsndSFXOn(lbl_80cf1e34 + 0x2d5);
        }

        if (*(f32 *)(p + 0x10) < obj->pos.x) {
            *(f32 *)(p + 0x30c) = lbl_80cf2248[0x104 / 4];
        } else {
            *(f32 *)(p + 0x30c) = lbl_80cf2248[0x74 / 4];
        }
    }
}

}
