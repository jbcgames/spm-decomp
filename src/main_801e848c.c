#include <common.h>

extern "C" {

extern u8 * lbl_805ae190;
extern void * lbl_8045b588[];
extern const char lbl_8033d980[];
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 out[3][4]);
extern void * memcpy(void * dst, const void * src, u32 n);
extern s32 sprintf(char * dst, const char * fmt, ...);
extern u8 * hitEntryMOBJ(u8 * data, f32 mtx[3][4]);
extern u8 * func_800c0a04(s32 a, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz);

u8 * func_801e848c(f32 x, f32 y, f32 z, f32 s);

u8 * func_801e848c(f32 x, f32 y, f32 z, f32 s)
{
    f32 transMtx[3][4];
    f32 scaleMtx[3][4];
    volatile f32 pos[3];
    volatile f32 sc[3];
    u8 * entry = *(u8 **)(lbl_805ae190 + 4);
    s32 i;

    for (i = 0; i < *(s32 *)(lbl_805ae190 + 0); i++, entry += 0x220)
    {
        if ((*(u16 *)(entry + 2) & 1) == 0)
        {
            break;
        }
    }

    if (i >= *(s32 *)(lbl_805ae190 + 0))
    {
        return 0;
    }

    *(u8 *)(entry + 0) = (u8)i;
    *(u16 *)(entry + 2) = 1;
    *(f32 *)(entry + 0x04) = x;
    *(f32 *)(entry + 0x08) = y;
    *(f32 *)(entry + 0x0c) = z;
    *(f32 *)(entry + 0x10) = s;
    *(f32 *)(entry + 0x14) = s;
    *(f32 *)(entry + 0x18) = s;
    *(u8 *)(entry + 1) = 0;
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    sc[0] = s;
    sc[1] = s;
    sc[2] = s;

    PSMTXTrans(transMtx, *(f32 *)(entry + 0x04), *(f32 *)(entry + 0x08), *(f32 *)(entry + 0x0c));
    PSMTXScale(scaleMtx, *(f32 *)(entry + 0x10), *(f32 *)(entry + 0x14), *(f32 *)(entry + 0x18));
    PSMTXConcat(transMtx, scaleMtx, transMtx);

    for (s32 j = 0; j < 4; j++)
    {
        u8 * dst = entry + 0x6c + j * 0x6c;
        char * name = (char *)(entry + 0x2c + j * 0x10);
        memcpy(dst, lbl_8045b588[j], 0x68);
        sprintf(name, lbl_8033d980 + 0x20, i, j);
        *(char **)(entry + 0x6c + j * 0x6c) = name;
        ((u8 **)(entry + 0x1c))[j] = hitEntryMOBJ(dst, transMtx);
    }

    *(u8 **)(entry + 0x21c) = func_800c0a04(0, *(f32 *)(entry + 0x04), *(f32 *)(entry + 0x08), *(f32 *)(entry + 0x0c), *(f32 *)(entry + 0x10), *(f32 *)(entry + 0x14), *(f32 *)(entry + 0x18));
    return entry;
}

} // extern "C"
