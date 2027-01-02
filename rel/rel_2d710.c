#define marioGetPtr _unused_marioGetPtr
#define seqGetSeq _unused_seqGetSeq
#define camCheck3d _unused_camCheck3d
#define PSVECDistance _unused_PSVECDistance
#define spsndSFXOn_3D _unused_spsndSFXOn_3D
#define pouchAddCoin _unused_pouchAddCoin
#define distABf _unused_distABf
#define PSMTXTrans _unused_PSMTXTrans
#define camGetPtr _unused_camGetPtr
#define PSMTXRotRad _unused_PSMTXRotRad
#define PSMTXConcat _unused_PSMTXConcat
#define iconDispGxCol _unused_iconDispGxCol
#define dispEntry _unused_dispEntry

#include <common.h>
#include <spm/evtmgr.h>

#undef marioGetPtr
#undef seqGetSeq
#undef camCheck3d
#undef PSVECDistance
#undef spsndSFXOn_3D
#undef pouchAddCoin
#undef distABf
#undef PSMTXTrans
#undef camGetPtr
#undef PSMTXRotRad
#undef PSMTXConcat
#undef iconDispGxCol
#undef dispEntry

extern "C" {

typedef struct CoinGridWork {
    u32 bits[0x1001];
    u32 alpha;
} CoinGridWork;

extern CoinGridWork * lbl_80f65668;

extern u8 * marioGetPtr(void);
extern f32 func_801318f8(void);
extern s32 seqGetSeq(void);
extern s32 camCheck3d(s32 id);
extern f32 PSVECDistance(Vec3 * a, Vec3 * b);
extern void func_800a08a8(s32 unk, f32 x, f32 y, f32 z, f32 scale);
extern void spsndSFXOn_3D(const char * name, Vec3 * pos);
extern void pouchAddCoin(s32 amount);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern void PSMTXTrans(Mtx34 m, f32 x, f32 y, f32 z);
extern u8 * camGetPtr(s32 id);
extern void PSMTXRotRad(Mtx34 m, char axis, f32 rad);
extern void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
extern void iconDispGxCol(Mtx34 mtx, s32 flags, s32 iconId, GXColor color);
extern void dispEntry(s32 camId, s32 renderMode, f32 order, void (*cb)(s32, void *), void * param);

void func_80c7300c(s32 camId, void * param);
s32 func_80c73390(EvtEntry * entry, bool isFirstCall);

void func_80c7300c(s32 camId, void * param)
{
    (void)camId;
    (void)param;
    if (lbl_80f65668 == NULL)
    {
        return;
    }

    GXColor col = { 0xff, 0xff, 0xff, 0 };
    col.a = (u8)lbl_80f65668->alpha;

    Vec3 marioPos = *(Vec3 *)(marioGetPtr() + 0x5c);
    marioPos.y += func_801318f8() / 2.0f;

    for (s32 x = 54; x > 0; x--)
    {
        for (s32 y = 0; y < 9; y++)
        {
            for (s32 z = 0; z < 2; z++)
            {
                s32 idx = x * 18 + y * 2 + z;
                if (!(lbl_80f65668->bits[idx / 32] & (1 << (idx % 32))))
                {

                Vec3 coinPos;
                coinPos.x = 25.0f * (f32)(x - 7);
                coinPos.y = 25.0f * (f32)y;
                coinPos.z = 225.0f * (f32)z + (-137.5f);

                if (seqGetSeq() == 2)
                {
                    if (camCheck3d(5) != 0)
                    {
                        if (PSVECDistance(&marioPos, &coinPos) < 25.0f)
                        {
                            lbl_80f65668->bits[idx / 32] |= (1 << (idx % 32));
                            func_800a08a8(0, coinPos.x, 17.5f + coinPos.y, coinPos.z, 1.0f);
                            spsndSFXOn_3D("SFX_ITEM_GET_COIN1", &coinPos);
                            pouchAddCoin(1);
                        }
                    }
                    else
                    {
                        if (distABf(marioPos.x, marioPos.y, coinPos.x, coinPos.y) < 25.0f)
                        {
                            s32 idx0 = x * 18 + y * 2;
                            lbl_80f65668->bits[idx0 / 32] |= (1 << (idx0 % 32));
                            s32 idx1 = idx0 + 1;
                            lbl_80f65668->bits[idx1 / 32] |= (1 << (idx1 % 32));
                            func_800a08a8(0, coinPos.x, 17.5f + coinPos.y, coinPos.z, 1.0f);
                            spsndSFXOn_3D("SFX_ITEM_GET_COIN1", &coinPos);
                            pouchAddCoin(1);
                        }
                    }
                }

                Mtx34 trans;
                Mtx34 rot;
                PSMTXTrans(trans, coinPos.x, coinPos.y, coinPos.z);
                f32 rotY = *(f32 *)(camGetPtr(5) + 0x180);
                PSMTXRotRad(rot, 'y', 0.017453292f * -rotY);
                PSMTXConcat(trans, rot, trans);
                iconDispGxCol(trans, 0, 0x97, col);
                }
            }
        }
    }
}

s32 func_80c73390(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    dispEntry(5, 10, 0.0f, func_80c7300c, NULL);
    return 0;
}

}
