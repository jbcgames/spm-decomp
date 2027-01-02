#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern void func_801b4fcc(u8 *part, Vec *out);
extern s32 func_801cc150(u8 *npc, u8 *part, Vec *pos, u32 flags, s32 a4, s32 a5);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern s32 func_8016bba4(void);
extern s32 func_80158930(void);
extern s32 func_801a96a4(void);

void func_80233294(u8 *npc, u8 *part);

void func_80233294(u8 *npc, u8 *part) {
    u8 *mario = marioGetPtr();
    u16 id = *(u16 *)(part + 0);
    if (id != 0x12 && id != 0x13 && id != 0x14 && id != 0x15) {
        Vec pos;
        func_801b4fcc(part, &pos);
        func_801cc150(npc, part, &pos, 0, *(s32 *)(part + 0x378), 0);
        return;
    }
    u8 *p12 = npcGetPartById(npc, 0x12);
    if (p12 != 0) {
        *(s32 *)(p12 + 0x2a8) = (s32)((f32)*(s32 *)(p12 + 0x2a8) + 1000.0f * *(f32 *)(npc + 0x444));
        if (*(s32 *)(p12 + 0x2a8) >= 700 &&
            func_8016bba4() == 0 &&
            func_80158930() == 0 &&
            *(f32 *)(mario + 0x48) == 0.0f &&
            func_801a96a4() == 0) {
            Vec pos;
            func_801b4fcc(part, &pos);
            func_801cc150(npc, part, &pos, 0x2000, 4, 0);
            *(s32 *)(p12 + 0x2a8) = 0;
        }
    }
}

} // extern "C"
