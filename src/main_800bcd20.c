#include <common.h>

extern "C" {

extern f32 lbl_8032b2b8[];
extern void func_800bcc28(void);

extern u8 * camGetPtr(s32 id);
extern void PSMTXRotRad(f32 mtx[3][4], s8 axis, f32 rad);
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern u8 * marioGetPtr(void);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(const f32 a[3][4], const f32 b[3][4], f32 ab[3][4]);
extern void func_8005fb68(s32 mode);
extern void func_8005f82c(void * obj, f32 mtx[3][4], f32 frame);
extern void func_8005fa9c(void (*cb)(void), void * param);

void func_800bcd20(s32 camId, u8 * eff);

void func_800bcd20(s32 camId, u8 * eff)
{
    f32 mtx[3][4];
    f32 tmp[3][4];
    f32 rotMtx[3][4];
    u8 * w = *(u8 **)(eff + 0x0c);
    u8 * cam = camGetPtr(camId);

    PSMTXRotRad(rotMtx, 'y', 0.017453292f * -*(f32 *)(cam + 0x180));
    PSMTXTrans(mtx, *(f32 *)(w + 0x08), *(f32 *)(w + 0x0c), *(f32 *)(w + 0x10));

    if (*(s16 *)(w + 0x14) == 0 && (*(u32 *)marioGetPtr() & 0x02000000) != 0)
    {
        PSMTXScale(tmp, 0.6f, 0.6f, 1.0f);
        PSMTXConcat(mtx, tmp, mtx);
    }

    PSMTXRotRad(tmp, 'z', 0.017453292f * lbl_8032b2b8[*(u8 *)(w + 0x20)]);
    PSMTXConcat(mtx, tmp, mtx);
    PSMTXConcat(mtx, rotMtx, mtx);

    if (*(u8 *)(w + 0x21) != 0)
    {
        PSMTXScale(tmp, -1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, tmp, mtx);
    }

    func_8005fb68(0);
    func_8005f82c(*(void **)(w + 0x00), mtx, (f32)(*(s16 *)(w + 0x16) - 1));

    if (*(s32 *)(w + 0x1c) >= 0)
    {
        func_8005fa9c(func_800bcc28, eff);
        func_8005f82c(*(void **)(w + 0x00), mtx, (f32)(*(s16 *)(w + 0x16) - 1));
        func_8005fa9c(NULL, NULL);
    }

    if (*(void **)(w + 0x04) != NULL)
    {
        func_8005f82c(*(void **)(w + 0x04), mtx, (f32)(*(s16 *)(w + 0x16) - 1));
    }

    func_8005fb68(-1);
}

} // extern "C"
