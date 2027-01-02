#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern s32 marioCheck3d(void);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, Vec *pos);
extern s32 func_80131054(s32 a0);
extern s32 func_801310c4(s32 id);
extern u8 *func_80131124(s32 id);
extern void PSVECSubtract(const Vec *a, const Vec *b, Vec *ab);
extern void func_80163f44(u8 *obj);
extern f64 fabs(f64 x);

s32 func_8020ef28(u8 *evt);

s32 func_8020ef28(u8 *evt) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    marioGetPtr();
    s32 outVar = args[0];
    evtSetValue(evt, outVar, 0);
    if (*(s32 *)(npc + 0x520) != 0) {
        return 2;
    }
    s32 is3d = 1;
    if (marioCheck3d() == 0) {
        is3d = 0;
    }
    u8 *part = npcGetPartById(npc, 4);
    Vec partPos;
    func_801b4fcc(part, &partPos);
    for (s32 id = func_80131054(0); id >= 0; id = func_801310c4(id)) {
        u8 *obj = func_80131124(id);
        if (obj == 0) {
            break;
        }
        if ((*(u16 *)(obj + 0) & 0x30) != 0) {
            break;
        }
        Vec objPos = *(Vec *)(obj + 0x34);
        objPos.y += 10.0f;
        Vec diff;
        PSVECSubtract(&objPos, &partPos, &diff);
        if (is3d == 0) {
            diff.z = 0.0f;
        }
        if ((f32)fabs(diff.x) >= 0.5f * *(f32 *)(part + 0x3c) + 10.0f) {
            break;
        }
        if ((f32)fabs(diff.y) >= 0.5f * *(f32 *)(part + 0x40) + 10.0f) {
            break;
        }
        if (is3d != 0 && (f32)fabs(diff.z) >= 0.5f * *(f32 *)(part + 0x44) + 10.0f) {
            break;
        }
        func_80163f44(obj);
        evtSetValue(evt, outVar, (s32)obj);
        return 2;
    }
    return 2;
}

} // extern "C"
