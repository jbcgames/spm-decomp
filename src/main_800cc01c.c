#include <common.h>

extern "C" {

extern u8 *effEntry(void);
extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 n);
extern s32 animPoseEntry(const char *name, s32 group);
extern void animPoseSetAnim(s32 id, const char *name, s32 force);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetGXFunc(s32 id, void *cb, s32 a2);
extern void func_800cc1a0(u8 *eff);
extern void func_800cbf9c(void);
extern char lbl_8032bb20[];
extern const char **lbl_8040a540[];
extern u8 *gp;

u8 *func_800cc01c(s32 type, f32 x, f32 y, f32 z, f32 scale);

u8 *func_800cc01c(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    u8 *eff = effEntry();
    if (type >= 5) {
        type = 0;
    }
    *(char **)(eff + 0x14) = lbl_8032bb20;
    *(s32 *)(eff + 8) = 1;
    u8 *data = (u8 *)__memAlloc(4, 0x64);
    *(u8 **)(eff + 0xc) = data;
    memset(data, 0, 0x64);
    *(void **)(eff + 0x10) = (void *)func_800cc1a0;
    *(u16 *)(eff + 0) |= 2;
    *(s32 *)(data + 0) = type;
    *(f32 *)(data + 4) = x;
    *(f32 *)(data + 8) = y;
    *(f32 *)(data + 0xc) = z;
    *(f32 *)(data + 0x10) = 1.0f;
    *(f32 *)(data + 0x14) = 1.0f;
    *(f32 *)(data + 0x18) = 1.0f;
    *(f32 *)(data + 0x1c) = scale;
    *(s32 *)(data + 0x30) = -1;
    *(s32 *)(data + 0x30) = animPoseEntry(lbl_8040a540[*(s32 *)(gp + 8)][type], *(s32 *)(gp + 0xc4) != 0);
    animPoseSetAnim(*(s32 *)(data + 0x30), lbl_8032bb20 + 5, 1);
    animPoseSetFlagF0On(*(s32 *)(data + 0x30), 0x60000000);
    animPoseSetGXFunc(*(s32 *)(data + 0x30), (void *)func_800cbf9c, 0);
    return eff;
}

} // extern "C"
