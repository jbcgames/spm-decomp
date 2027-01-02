#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern char lbl_80341428[];
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);
extern void spsndSFXOn_3D(const char *name, u8 *pos);
extern void func_800987a4(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void func_801aaca4(u8 *npc);

void func_8020c38c(u8 *npc, u8 *part);

void func_8020c38c(u8 *npc, u8 *part)
{
    struct Vec3 pos;
    func_801b4fcc(part, &pos);
    spsndSFXOn_3D(lbl_80341428 + 0x81, npc + 0x2a0);
    func_800987a4(2, pos.x, pos.y, pos.z, 1.0f);
    func_801aaca4(npc);
}

} // extern "C"
