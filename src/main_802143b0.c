#include <common.h>

extern "C" {

typedef struct Vec3Local {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern const char lbl_80341c84[];
extern void func_802142b4(void);

extern u8 * evtNpcNameToPtr(u8 * evt, const char * name);
extern u8 * __memAlloc(s32 heap, u32 size);
extern void * memset(void * dst, s32 val, u32 size);
extern s32 animPoseGetGroupIdx(s32 id, const char * name);
extern void animPoseSetDispCallback(s32 id, void (*cb)(void), void * param);
extern void animPoseWorldPositionEvalOn(s32 id);
extern u8 * npcGetPartById(u8 * npc, s32 id);
extern u8 * animPoseGetAnimPosePtr(s32 id);
extern void PSVECSubtract(const void * a, const void * b, void * ab);

s32 func_802143b0(u8 * evt, s32 isFirstCall);

s32 func_802143b0(u8 * evt, s32 isFirstCall)
{
    u8 * npc = evtNpcNameToPtr(evt, lbl_80341c84);
    u8 * work;
    s32 i;
    Vec3Local * arr;
    u8 * p1;

    if (isFirstCall != 0)
    {
        work = __memAlloc(1, 0x20);
        *(u8 **)(evt + 0x74) = work;
        memset(work, 0, 0x20);
        *(s32 *)(work + 0x04) = animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_80341c84 + 0x03);
        *(s32 *)(work + 0x08) = animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_80341c84 + 0x0d);
        *(s32 *)(work + 0x0c) = animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_80341c84 + 0x17);
        *(s32 *)(work + 0x10) = animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_80341c84 + 0x21);
        *(s32 *)(work + 0x14) = animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_80341c84 + 0x2b);
        *(s32 *)(work + 0x18) = animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_80341c84 + 0x35);
        animPoseSetDispCallback(*(s32 *)(npc + 0x44), func_802142b4, work);
        animPoseWorldPositionEvalOn(*(s32 *)(npc + 0x44));
        *(s32 *)(work + 0x1c) = animPoseGetGroupIdx(*(s32 *)(npc + 0x44), lbl_80341c84 + 0x42);
    }

    work = *(u8 **)(evt + 0x74);
    for (i = 0; i < 5; i++)
    {
        u8 * part = npcGetPartById(npc, i + 2);
        if (part != NULL)
        {
            if ((*(u32 *)(part + 0x98) & 0x80) != 0)
            {
                *(u16 *)(work + 0x00) &= ~(1 << i);
            }
            else
            {
                *(u16 *)(work + 0x00) |= (1 << i);
            }
        }
    }

    arr = **(Vec3Local ***)(animPoseGetAnimPosePtr(*(s32 *)(npc + 0x44)) + 0x174);
    p1 = npcGetPartById(npc, 1);
    if (p1 != NULL)
    {
        PSVECSubtract(&arr[*(s32 *)(work + 0x1c)], npc + 0x2a0, p1 + 0x20);
        *(f32 *)(p1 + 0x20) *= (f32)*(s32 *)(*(u8 **)(p1 + 0x388) + 0x508);
        *(f32 *)(p1 + 0x28) *= 0.25f;
        *(f32 *)(p1 + 0x28) -= 12.0f * (f32)*(s32 *)(*(u8 **)(p1 + 0x388) + 0x508);
    }

    return 0;
}

} // extern "C"
