#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
typedef void (*Callback)(u8 *, u8 *);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);
extern void func_801cc150(u8 *npc, u8 *part, struct Vec3 *pos, s32 a, s32 b, s32 c);
extern Callback func_801c360c(u8 *npc, s32 id);
extern void func_801bcc00(u8 *npc, s32 a);

void func_80206c70(u8 *npc);

void func_80206c70(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 1);
    struct Vec3 pos;
    Callback cb;
    func_801b4fcc(part, &pos);
    func_801cc150(npc, part, &pos, 0, *(s32 *)(part + 0x378), 4);
    cb = func_801c360c(npc, 0xc);
    if (cb != NULL) {
        cb(npc, part);
    }
    *(f32 *)(npc + 0x3b8) = 0.0f;
    func_801bcc00(npc, 0);
}

} // extern "C"
