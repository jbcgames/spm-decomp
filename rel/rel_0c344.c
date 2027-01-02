#define GXGetTexBufferSize _unused_GXGetTexBufferSize
#define smartAlloc _unused_smartAlloc
#define rand _unused_rand
#define DCFlushRange _unused_DCFlushRange
#define GXInitTexObj _unused_GXInitTexObj
#define GXInitTexObjLOD _unused_GXInitTexObjLOD
#define GXLoadTexObj _unused_GXLoadTexObj
#define C_MTXLightOrtho _unused_C_MTXLightOrtho
#define camGetCurPtr _unused_camGetCurPtr
#define PSMTXConcat _unused_PSMTXConcat
#define GXSetTexCoordGen2 _unused_GXSetTexCoordGen2
#define GXLoadTexMtxImm _unused_GXLoadTexMtxImm
#define GXSetTevOrder _unused_GXSetTevOrder
#define GXSetTevColorOp _unused_GXSetTevColorOp
#define GXSetTevAlphaOp _unused_GXSetTevAlphaOp
#define GXSetTevColorIn _unused_GXSetTevColorIn
#define GXSetTevAlphaIn _unused_GXSetTevAlphaIn
#define GXSetTevSwapMode _unused_GXSetTevSwapMode
#define GXSetTevColor _unused_GXSetTevColor

#include <common.h>
#include <spm/evtmgr.h>

#undef GXGetTexBufferSize
#undef smartAlloc
#undef rand
#undef DCFlushRange
#undef GXInitTexObj
#undef GXInitTexObjLOD
#undef GXLoadTexObj
#undef C_MTXLightOrtho
#undef camGetCurPtr
#undef PSMTXConcat
#undef GXSetTexCoordGen2
#undef GXLoadTexMtxImm
#undef GXSetTevOrder
#undef GXSetTevColorOp
#undef GXSetTevAlphaOp
#undef GXSetTevColorIn
#undef GXSetTevAlphaIn
#undef GXSetTevSwapMode
#undef GXSetTevColor

extern "C" {

typedef struct MyGXTexObj {
    u32 dummy[8];
} MyGXTexObj;

extern u8 * gp;
extern u32 lbl_80d5b5e0;
extern void * lbl_80f64ef0;
extern const u32 lbl_80cbd708[];

extern u32 GXGetTexBufferSize(u16 w, u16 h, u32 fmt, u8 mipmap, u8 maxLod);
extern void * smartAlloc(u32 size, s32 type);
extern s32 rand(void);
extern void DCFlushRange(void * addr, u32 nBytes);
extern void GXInitTexObj(MyGXTexObj * obj, void * img, u16 w, u16 h, s32 fmt, s32 wrapS, s32 wrapT, u8 mipmap);
extern void GXInitTexObjLOD(MyGXTexObj * obj, s32 minFilt, s32 magFilt, f32 minLod, f32 maxLod, f32 lodBias, u8 biasClamp, u8 doEdgeLod, s32 maxAniso);
extern void GXLoadTexObj(MyGXTexObj * obj, s32 id);
extern void C_MTXLightOrtho(Mtx34 m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
extern u8 * camGetCurPtr(void);
extern void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
extern void GXSetTexCoordGen2(s32 dst, s32 func, s32 src, u32 mtx, u8 norm, u32 post);
extern void GXLoadTexMtxImm(Mtx34 mtx, u32 id, s32 type);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 outReg);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevSwapMode(s32 stage, s32 ras, s32 tex);
extern void GXSetTevColor(s32 id, GXColor * color);

void func_80c51c40(u8 * a, u8 * b);

void func_80c51c40(u8 * a, u8 * b)
{
    s32 tevStage = *(s32 *)(a + 0x10);
    s32 texMapId = *(s32 *)(a + 0x14);
    s32 texCoordId = *(s32 *)(a + 0x18);
    u8 * buf;

    if (lbl_80d5b5e0 != *(u32 *)(gp + 0x14))
    {
        lbl_80d5b5e0 = *(u32 *)(gp + 0x14);
        lbl_80f64ef0 = smartAlloc(GXGetTexBufferSize(32, 32, 3, 0, 0), 3);
        buf = *(u8 **)lbl_80f64ef0;

        for (s32 y = 0; y < 32; y++)
        {
            for (s32 x = 0; x < 32; x++)
            {
                buf[((y / 4) * 256) + ((y % 4) * 8) + ((x / 8) * 32) + (x % 8)] = (u8)((y & 1) ? 0xff : 0x00);
            }

            s32 count = rand() % 100 + 100;
            for (s32 i = 0; i < count; i++)
            {
                s32 len = rand() % 4 + 2;
                s32 start = rand() % (65 - len);
                u8 val = (u8)(rand() % 256);
                s32 end = start + len;
                if (start < end)
                for (s32 x = start; x < end; x++)
                {
                    buf[((y / 4) * 256) + ((y % 4) * 8) + ((x / 8) * 32) + (x % 8)] = val;
                }
            }
        }
    }
    else
    {
        buf = *(u8 **)lbl_80f64ef0;
    }

    DCFlushRange(buf, 0x400);

    MyGXTexObj texObj;
    GXInitTexObj(&texObj, buf, 32, 32, 1, 1, 1, 0);
    GXInitTexObjLOD(&texObj, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&texObj, texMapId);

    Mtx34 mtx;
    C_MTXLightOrtho(mtx, 16.0f, -16.0f, -16.0f, 16.0f, 0.5f, 0.5f, 0.5f, 0.5f);
    PSMTXConcat(mtx, *(Mtx34 *)(camGetCurPtr() + 0x54), mtx);
    PSMTXConcat(mtx, **(Mtx34 **)(a + 8), mtx);

    u32 texMtx = lbl_80cbd708[texMapId];
    GXSetTexCoordGen2(texCoordId, 0, 0, texMtx, 0, 0x7d);
    GXLoadTexMtxImm(mtx, texMtx, 0);

    GXSetTevOrder(tevStage, texCoordId, texMapId, 0xff);
    GXSetTevColorOp(tevStage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(tevStage, 0, 0, 0, 1, 0);
    GXSetTevColorIn(tevStage, 0, 8, 4, 0xf);
    GXSetTevAlphaIn(tevStage, 7, 7, 7, 0);
    GXSetTevSwapMode(tevStage, 0, 0);

    u8 c = (u8)*(s32 *)(b + 0x98);
    GXColor arg;
    GXColor col = { c, c, c, c };
    *(u32 *)&arg = *(u32 *)&col;
    GXSetTevColor(2, &arg);

    *(s32 *)(a + 0x10) = tevStage + 1;
    *(s32 *)(a + 0x18) = texCoordId + 1;
    *(s32 *)(a + 0x14) = texMapId + 1;
}

}
