#include <common.h>

extern "C" {

extern void mapGetBlend(u8 *col);
extern void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void PSMTXScale(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 (*a)[4], f32 (*b)[4], f32 (*ab)[4]);
extern void func_8005fa9c(void *cb, void *param);
extern void func_8005f82c(s32 id, f32 (*m)[4], f32 frame);
extern void func_800b1560(void);

void func_800b156c(s32 camId, u8 *eff);

void func_800b156c(s32 camId, u8 *eff)
{
    u8 *wp = *(u8 **)(eff + 0xc);
    u8 col[4];
    (void)camId;
    mapGetBlend(col);
    if (col[3] != 0) {
        f32 trans[3][4];
        f32 mtx[3][4];
        f32 scale[3][4];
        u8 *cur = wp;
        s32 i;
        PSMTXTrans(trans, *(f32 *)(wp + 0), *(f32 *)(wp + 4), *(f32 *)(wp + 8));
        for (i = 0; i < 16; i++, cur += 0xc) {
            if (*(s32 *)(cur + 0x44) != 0) {
                func_8005fa9c((void *)func_800b1560, mtx);
                func_8005f82c(*(s32 *)(wp + 0x108), trans, *(f32 *)(cur + 0x4c));
                func_8005fa9c(NULL, NULL);
                PSMTXScale(scale, 0.5f, 0.5f, 0.5f);
                PSMTXConcat(mtx, scale, mtx);
                func_8005f82c(*(s32 *)(wp + 0x40), mtx, *(f32 *)(cur + 0x48) - 1.0f);
            }
        }
    }
}

} // extern "C"
