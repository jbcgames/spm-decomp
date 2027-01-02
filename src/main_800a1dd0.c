#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern s32 func_800633fc(void);
extern void sysWaitDrawSync(void);
extern void GXClearBoundingBox(void);
extern void mapGetBlend(u8 *rgba);
extern s32 func_800631a4(void *p);
extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(Mtx m, char axis, f32 rad);
extern void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void func_8005f82c(s32 id, const Mtx m, f32 frame);
extern void GXReadBoundingBox(u16 *left, u16 *top, u16 *right, u16 *bottom);
extern void offscreenAddBoundingBox(s32 id, u16 left, u16 top, u16 right, u16 bottom);

void func_800a1dd0(s32 camId, u8 *eff);

void func_800a1dd0(s32 camId, u8 *eff) {
    (void)camId;
    if (func_800633fc() == -1) {
        return;
    }
    sysWaitDrawSync();
    GXClearBoundingBox();
    u8 *data = *(u8 **)(eff + 0xc);
    u8 blend[4];
    mapGetBlend(blend);
    if (func_800631a4(data + 0x34) == 1 || blend[3] != 0) {
        Mtx m2, m1;
        PSMTXTrans(m1, *(f32 *)(data + 0), *(f32 *)(data + 4), *(f32 *)(data + 8));
        PSMTXRotRad(m2, 'z', 0.01745329238474369f * *(f32 *)(data + 0x1c));
        PSMTXConcat(m1, m2, m1);
        PSMTXRotRad(m2, 'y', 0.01745329238474369f * *(f32 *)(data + 0x18));
        PSMTXConcat(m1, m2, m1);
        PSMTXScale(m2, *(f32 *)(data + 0xc), *(f32 *)(data + 0x10), *(f32 *)(data + 0x14));
        PSMTXConcat(m1, m2, m1);
        func_8005f82c(*(s32 *)(data + 0x20), m1, (f32)(*(s16 *)(data + 0x28) - 1));
    }
    sysWaitDrawSync();
    u16 left, top, right, bottom;
    GXReadBoundingBox(&left, &top, &right, &bottom);
    offscreenAddBoundingBox(func_800633fc(), left, top, right, bottom);
}

} // extern "C"
