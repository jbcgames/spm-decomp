#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);
extern void func_801cc150(u8 *npc, u8 *part, struct Vec3 *pos, s32 a, s32 b, s32 c);
extern void func_800a98bc(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void *func_800a1260(s32 a, s32 b, s32 c, s32 d, f32 x, f32 y, f32 z, f32 s);
extern void func_800a13f0(void *e, s32 a, u8 *pos);
extern void func_801aaca4(u8 *npc);

void func_80230cf8(u8 *npc, u8 *part);

void func_80230cf8(u8 *npc, u8 *part)
{
    struct Vec3 pos;
    void *e;
    func_801b4fcc(part, &pos);
    func_801cc150(npc, part, &pos, 0, 4, 0);
    func_800a98bc(2, pos.x, pos.y, pos.z, 1.0f);
    e = func_800a1260(3, 1, 0, 0, 0.0f, 0.0f, 0.0f, 1.0f);
    func_800a13f0(e, -1, npc + 0x24);
    func_801aaca4(npc);
}

} // extern "C"
