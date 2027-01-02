#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXConcat _unused_PSMTXConcat
#include <common.h>
#include <wii/mtx.h>
#undef PSMTXRotRad
#undef PSMTXConcat

extern "C" {

typedef struct Rel4f5b4Entry {
    u8 pad_00[0x34];
    f32 scale;
    u8 pad_38[0x08];
} Rel4f5b4Entry;

typedef struct Rel4f5b4Obj {
    u8 pad_00[0x08];
    s32 poseId;
    f32 x;
    f32 y;
    f32 z;
    s32 type;
    u8 pad_1c[0x0c];
    f32 rotZ;
    f32 px;
    f32 py;
    f32 pz;
} Rel4f5b4Obj;

extern u8 * lbl_80f65bbc;
extern const Rel4f5b4Entry lbl_80e58370[];
extern const f32 lbl_80cf2248[];

void PSMTXRotRad(Mtx34 mtx, char axis, f32 rad);
void PSMTXConcat(const Mtx34 a, const Mtx34 b, Mtx34 ab);
void animPoseDrawMtx(s32 id, Mtx34 mtx, s32 param3, f32 p4, f32 p5);

void func_80c94eb0(s32 camId, Rel4f5b4Obj * obj);

void func_80c94eb0(s32 camId, Rel4f5b4Obj * obj) {
    (void)camId;
    if (lbl_80f65bbc != NULL) {
        Mtx34 mPos;
        Mtx34 mOut;
        Mtx34 mRot;
        Mtx34 mNegPivot;
        Mtx34 mPivot;
        const Rel4f5b4Entry * entry = &lbl_80e58370[obj->type];

        PSMTXTrans(mPos, obj->x, obj->y, obj->z);
        PSMTXTrans(mNegPivot, -obj->px, -obj->py, -obj->pz);
        PSMTXTrans(mPivot, obj->px, obj->py, obj->pz);
        PSMTXRotRad(mRot, 'z', lbl_80cf2248[0xb8 / 4] * obj->rotZ);
        PSMTXIdentity(mOut);
        PSMTXConcat(mNegPivot, mOut, mOut);
        PSMTXConcat(mRot, mOut, mOut);
        PSMTXConcat(mPivot, mOut, mOut);
        PSMTXConcat(mPos, mOut, mOut);

        animPoseDrawMtx(obj->poseId, mOut, 1, lbl_80cf2248[0x0c / 4], lbl_80cf2248[0xa4 / 4] * entry->scale);
        animPoseDrawMtx(obj->poseId, mOut, 2, lbl_80cf2248[0x0c / 4], lbl_80cf2248[0xa4 / 4] * entry->scale);
        animPoseDrawMtx(obj->poseId, mOut, 3, lbl_80cf2248[0x0c / 4], lbl_80cf2248[0xa4 / 4] * entry->scale);
    }
}

}
