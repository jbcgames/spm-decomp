#include <common.h>

extern "C" {

extern s32 strcmp(const char *a, const char *b);
extern u8 *gp;
extern char lbl_80342600[];

void func_802189ac(u8 *npc);

void func_802189ac(u8 *npc) {
    *(f32 *)(npc + 0x618) = 0.0f;
    u8 *work = *(u8 **)(npc + 0x510);
    const char *mapName = (const char *)(gp + 0x44);
    if (strcmp(mapName, lbl_80342600) == 0 ||
        strcmp(mapName, lbl_80342600 + 7) == 0 ||
        strcmp(mapName, lbl_80342600 + 0xe) == 0 ||
        strcmp(mapName, lbl_80342600 + 0x15) == 0) {
        *(f32 *)(npc + 0x618) = *(f32 *)(work + 0x10);
    }
    *(u32 *)(npc + 8) |= 8;
    *(s32 *)(work + 0) = 1;
    *(s32 *)(work + 4) = 0;
    *(s32 *)(work + 8) = 0;
    *(s32 *)(work + 0xc) = 1000;
    *(s32 *)(work + 0x8c) = 0;
    *(s32 *)(work + 0xa0) = 0;
    *(s32 *)(work + 0xb4) = 0;
    *(s32 *)(work + 0xc8) = 0;
    *(s32 *)(work + 0xdc) = 0;
    if (*(f32 *)(work + 0x68) == 0.0f) {
        *(f32 *)(work + 0x68) = 90.0f;
        *(s32 *)(npc + 0x508) = 1;
    } else if (*(f32 *)(work + 0x68) == 180.0f) {
        *(f32 *)(work + 0x68) = 270.0f;
        *(s32 *)(npc + 0x508) = -1;
    }
}

} // extern "C"
