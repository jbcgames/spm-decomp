#include <common.h>

extern "C" {

extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(s32 attr, s32 type);
extern void GXSetVtxAttrFmt(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern void GXSetArray(s32 attr, const void *base, u8 stride);

void func_800c1c48(u8 *vtx);

void func_800c1c48(u8 *vtx)
{
    GXClearVtxDesc();
    GXSetVtxDesc(9, 3);
    GXSetVtxDesc(11, 3);
    GXSetVtxDesc(13, 3);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxAttrFmt(0, 13, 1, 3, 5);
    GXSetArray(9, vtx, 0xe);
    GXSetArray(11, vtx + 0xa, 0xe);
    GXSetArray(13, vtx + 6, 0xe);
}

} // extern "C"
