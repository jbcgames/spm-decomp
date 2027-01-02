#define memset _unused_memset
#define __memAlloc _unused___memAlloc
#define extGetPosePtr _unused_extGetPosePtr
#define frand _unused_frand
#define PSMTXTrans _unused_PSMTXTrans

#include <common.h>
#include <spm/evtmgr.h>

#undef memset
#undef __memAlloc
#undef extGetPosePtr
#undef frand
#undef PSMTXTrans

extern "C" {

typedef struct UnkEntry33458 {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 pad_02;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1c */ s16 cellIdx;
    /* 0x1e */ u16 pad_1e;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
} UnkEntry33458;

typedef struct UnkWork33458 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 count;
    /* 0x08 */ UnkEntry33458 * entries;
    /* 0x0c */ u8 * gridBits;
} UnkWork33458;

typedef struct ExtPose {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0c */ Mtx34 * mtx;
    /* 0x10 */ u8 unk_10[0x10];
} ExtPose;

extern UnkWork33458 * lbl_80e2a880;

extern void * memset(void * dst, s32 val, u32 size);
extern s32 func_80065848(void);
extern void * __memAlloc(s32 heap, u32 size);
extern ExtPose * extGetPosePtr(void);
extern f32 frand(f32 max);
extern void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);

void func_80c78d54(void);

void func_80c78d54(void)
{
    memset(lbl_80e2a880, 0, sizeof(UnkWork33458));
    lbl_80e2a880->count = func_80065848();
    lbl_80e2a880->entries = (UnkEntry33458 *)__memAlloc(1, lbl_80e2a880->count * sizeof(UnkEntry33458));
    memset(lbl_80e2a880->entries, 0, lbl_80e2a880->count * sizeof(UnkEntry33458));
    lbl_80e2a880->gridBits = (u8 *)__memAlloc(1, 0x400);
    memset(lbl_80e2a880->gridBits, 0, 0x400);

    ExtPose * pose = extGetPosePtr();
    s32 i;
    UnkEntry33458 * ep = lbl_80e2a880->entries;
    for (i = 0; i < lbl_80e2a880->count; i++, ep++, pose++)
    {
        do
        {
            ep->pos.x = -1250.0f + frand(2500.0f);
            ep->pos.y = frand(170.0f);
            ep->pos.z = -185.0f + frand(5.0f);
        } while (__fabsf(ep->pos.x) > -80.0f && __fabsf(ep->pos.x) < 150.0f);

        ep->unk_24 = 0.0f;
        ep->unk_00 = 2;

        s32 cell;
        f32 x = ep->pos.x;
        f32 z = ep->pos.z;
        if (x < -1250.0f || x > 1250.0f || z < -420.0f || z > -180.0f)
        {
            cell = 0;
        }
        else
        {
            cell = (s32)((z - -420.0f) / 20.0f) + (s32)((x - -1250.0f) / 20.0f) * 12;
        }
        ep->cellIdx = (s16)cell;
        lbl_80e2a880->gridBits[ep->cellIdx >> 3] |= 1 << (ep->cellIdx & 7);

        pose->flags |= 5;
        PSMTXTrans(*pose->mtx, ep->pos.x, ep->pos.y, ep->pos.z);
    }
}

}
