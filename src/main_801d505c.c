#include <common.h>

extern "C" {

extern void animPoseSetDispCallback(s32 id, void *cb, void *param);
extern void func_801d5018(void *param);
extern void *__memAlloc(s32 heap, u32 size);
extern void *memset(void *dst, s32 val, u32 size);

s32 func_801d505c(u8 *evt);

s32 func_801d505c(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    *(u32 *)(npc + 0x3e4) |= 3;
    animPoseSetDispCallback(*(s32 *)(npc + 0x44), (void *)func_801d5018, npc);
    *(s32 *)(npc + 0x528) = (s32)(*(f32 *)(npc + 0x2a0) - 200.0f);
    *(s32 *)(npc + 0x52c) = (s32)(*(f32 *)(npc + 0x2a0) + 200.0f);
    *(s32 *)(npc + 0x530) = (s32)(*(f32 *)(npc + 0x2a4) + 100.0f);
    *(s32 *)(npc + 0x534) = (s32)(*(f32 *)(npc + 0x2a4) - 100.0f);
    *(s32 *)(npc + 0x538) = (s32)(*(f32 *)(npc + 0x2a8) - 200.0f);
    *(s32 *)(npc + 0x53c) = (s32)(*(f32 *)(npc + 0x2a8) + 200.0f);
    if (*(s32 *)(npc + 0x510) == 0) {
        *(void **)(npc + 0x51c) = __memAlloc(1, 0x54);
        memset(*(void **)(npc + 0x51c), 0, 0x54);
        *(void **)(npc + 0x520) = __memAlloc(1, 0x54);
        memset(*(void **)(npc + 0x520), 0, 0x54);
    }
    return 2;
}

} // extern "C"
