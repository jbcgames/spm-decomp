#include <common.h>

extern "C" {

extern s32 animGroupBaseAsync(const char *name, s32 a1, s32 a2);
extern void __assert2(const char *file, s32 line, const char *cond, const char *fmt, ...);
extern s32 sprintf(char *buf, const char *fmt, ...);
extern u8 *mobjNameToPtrNoAssert(const char *name);
extern void mobjEntry(const char *name, const char *anim);
extern void mobjSetPosition(const char *name, f32 x, f32 y, f32 z);
extern u8 *mobjNameToPtr(const char *name);
extern void mobjHitEntry(u8 *mobj, s32 type);
extern void mobjCalcMtx(u8 *mobj);
extern void animPoseSetAnim(s32 id, const char *name, s32 flag);
extern char lbl_8033de80[];
extern u8 *lbl_805ae9fc;
extern u8 lbl_8045ed78[];

s32 func_801ef600(void);

s32 func_801ef600(void) {
    if (animGroupBaseAsync(lbl_8033de80 + 0x99, 0, 0) == 0) {
        return 0;
    }
    u8 *wp = lbl_805ae9fc;
    *(s32 *)(wp + 0) = 1;
    *(s32 *)(wp + 4) = 21;
    if (*(s32 *)(wp + 4) > 24) {
        __assert2(lbl_8033de80 + 0xaa, 0x1067, lbl_8033de80 + 0xb9, lbl_8033de80 + 0xd1, 21);
    }
    s32 i;
    u8 *dst = wp + 8;
    u8 *src = lbl_8045ed78;
    for (i = 0; i < *(s32 *)(wp + 4); i++, dst += 0x20, src += 0x34) {
        char name[16];
        sprintf(name, lbl_8033de80 + 0xfd, i);
        if (mobjNameToPtrNoAssert(name) == 0) {
            mobjEntry(name, lbl_8033de80 + 0x99);
        }
        f32 x = *(f32 *)(src + 4);
        f32 y = *(f32 *)(src + 8);
        f32 z = *(f32 *)(src + 0xc);
        *(f32 *)(dst + 0) = x;
        *(f32 *)(dst + 4) = y;
        *(f32 *)(dst + 8) = z;
        mobjSetPosition(name, x, y, z);
        u8 *mobj = mobjNameToPtr(name);
        mobjHitEntry(mobj, 4);
        mobjCalcMtx(mobj);
        *(u8 **)(dst + 0x18) = mobj;
        animPoseSetAnim(*(s32 *)(mobj + 0x48), lbl_8033de80 + 0x104, 1);
    }
    return 1;
}

} // extern "C"
