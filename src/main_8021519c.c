#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);

void func_8021519c(u8 *npc, struct Vec3 *minPos, struct Vec3 *maxPos);

void func_8021519c(u8 *npc, struct Vec3 *minPos, struct Vec3 *maxPos)
{
    u8 *part = npcGetPartById(npc, 1);
    if (part != NULL) {
        struct Vec3 pos;
        func_801b4fcc(part, &pos);
        minPos->x = pos.x - 15.0f;
        maxPos->x = 15.0f + pos.x;
        minPos->y = pos.y - 15.0f;
        maxPos->y = 15.0f + pos.y;
        minPos->z = pos.z - 15.0f;
        maxPos->z = 15.0f + pos.z;
    }
}

} // extern "C"
