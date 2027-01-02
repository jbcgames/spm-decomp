#include <common.h>

extern "C" {

extern u8 *camGetPtr(s32 camId);
extern u8 *camGetCurPtr(void);
extern void GXGetProjectionv(f32 *proj);
extern void GXSetProjection(void *mtx, s32 type);
extern void GXSetProjectionv(f32 *proj);
extern void PSMTXCopy(void *src, void *dst);
extern void func_800bcd20(s32 camId, void *arg);

void func_800bcf24(s32 camId, void *arg);

void func_800bcf24(s32 camId, void *arg)
{
    f32 mtx[3][4];
    f32 proj[7];
    u8 *cam = camGetPtr(5);

    (void)camId;
    GXGetProjectionv(proj);
    GXSetProjection(cam + 0x94, *(s32 *)(cam + 0x158));
    PSMTXCopy(camGetCurPtr() + 0x54, mtx);
    PSMTXCopy(cam + 0x54, camGetCurPtr() + 0x54);
    func_800bcd20(5, arg);
    GXSetProjectionv(proj);
    PSMTXCopy(mtx, camGetCurPtr() + 0x54);
}

} // extern "C"
