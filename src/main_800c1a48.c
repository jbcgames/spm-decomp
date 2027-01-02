#include <common.h>

extern "C" {

typedef struct GXColorLocal {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColorLocal;

extern const char lbl_8032b518[];

extern u8 * camGetPtr(s32 id);
extern void PSMTXRotRad(f32 mtx[3][4], s8 axis, f32 rad);
extern s32 func_800630b8(void * name, s32 a, const char * b, f32 mtx[3][4]);
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 ab[3][4]);
extern void func_8005fab0(GXColorLocal col);
extern void func_8005f82c(void * obj, f32 mtx[3][4], f32 frame);

void func_800c1a48(s32 camId, u8 * eff);

void func_800c1a48(s32 camId, u8 * eff)
{
    f32 mtx[3][4];
    f32 tmp[3][4];
    f32 m2[3][4];
    f32 rotY[3][4];
    u8 * w = *(u8 **)(eff + 0x0c);
    GXColorLocal col = { 0xff, 0xff, 0xff, (u8)(255.0f * *(f32 *)(w + 0x38)) };
    u8 * cam = camGetPtr(camId);

    PSMTXRotRad(rotY, 'y', 0.017453292f * -*(f32 *)(cam + 0x180));

    if (func_800630b8(w + 0x18, -1, lbl_8032b518 + 0x11, mtx) == 0)
    {
        PSMTXTrans(mtx, *(f32 *)(w + 0x00), *(f32 *)(w + 0x04), *(f32 *)(w + 0x08));
        PSMTXConcat(mtx, rotY, mtx);
        func_8005fab0(col);
        func_8005f82c(*(void **)(w + 0x0c), mtx, (f32)(*(s32 *)(w + 0x10) - 1));
        func_8005fab0((GXColorLocal){ 0xff, 0xff, 0xff, 0xff });
    }
    else
    {
        PSMTXTrans(tmp, -12.0f, 24.0f, 0.0f);
        PSMTXConcat(mtx, tmp, m2);
        m2[0][0] = 1.0f;
        m2[0][1] = 0.0f;
        m2[0][2] = 0.0f;
        m2[1][0] = 0.0f;
        m2[1][1] = 1.0f;
        m2[1][2] = 0.0f;
        m2[2][0] = 0.0f;
        m2[2][1] = 0.0f;
        m2[2][2] = 1.0f;
        PSMTXConcat(m2, rotY, m2);
        func_8005fab0(col);
        func_8005f82c(*(void **)(w + 0x0c), m2, (f32)(*(s32 *)(w + 0x10) - 1));
        func_8005fab0((GXColorLocal){ 0xff, 0xff, 0xff, 0xff });
    }
}

} // extern "C"
