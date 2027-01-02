#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];
typedef struct Vec { f32 x, y, z; } Vec;
typedef struct GXColor { u8 r, g, b, a; } GXColor;

u8 *dispGetCurWork(void);
u8 *npcGetPartById(u8 *, s32);
void mapResetPaperAmbColor(void);
u8 *camGetPtr(s32);
void gxsubInit_Cam(u8 *);
void GXSetBlendMode(s32, s32, s32, s32);
void GXSetZCompLoc(u8);
void GXSetAlphaCompare(s32, u8, s32, s32, u8);
void GXSetZMode(u8, s32, u8);
void GXSetChanMatColor(s32, GXColor);
void GXSetLineWidth(u8, s32);
void GXLoadPosMtxImm(Mtx, u32);
void GXSetCurrentMtx(u32);
void GXBegin(u8, s32, u16);

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    *(volatile f32 *)0xcc008000 = x;
    *(volatile f32 *)0xcc008000 = y;
    *(volatile f32 *)0xcc008000 = z;
}

void func_801e7764(s32 camId, u8 *npc);

void func_801e7764(s32 camId, u8 *npc) {
    u8 *dispWork = dispGetCurWork();
    u8 *part = npcGetPartById(npc, 3);
    f32 ratio = *(f32 *)(part + 0x2b4) / *(f32 *)(part + 0x2b8);
    Vec center, p0, p1;

    if (*(u8 *)(dispWork + 1) != 10) {
        return;
    }

    mapResetPaperAmbColor();
    center.x = *(f32 *)(part + 8);
    center.y = *(f32 *)(part + 0xc) + 15.0f;
    center.z = *(f32 *)(part + 0x10);

    p0.x = center.x - 0.5f * 30.0f;
    p0.y = center.y + 0.5f * 30.0f;
    p0.z = center.z - 0.5f * 30.0f;

    p1.x = 30.0f * ratio + p0.x;
    p1.y = p0.y - 30.0f * ratio;
    p1.z = 30.0f * ratio + p0.z;

    gxsubInit_Cam(camGetPtr(camId));
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(1, 3, 0);
    GXSetChanMatColor(4, (GXColor){ 0, 0, 0, 255 });
    GXSetLineWidth(10, 0);
    GXLoadPosMtxImm(*(Mtx *)(camGetPtr(camId) + 0x54), 0);
    GXSetCurrentMtx(0);
    GXBegin(0xa8, 0, 32);

    GXPosition3f32(p0.x, p0.y, p0.z); GXPosition3f32(p1.x, p0.y, p0.z);
    GXPosition3f32(p1.x, p0.y, p0.z); GXPosition3f32(p1.x, p1.y, p0.z);
    GXPosition3f32(p1.x, p1.y, p0.z); GXPosition3f32(p0.x, p1.y, p0.z);
    GXPosition3f32(p0.x, p1.y, p0.z); GXPosition3f32(p0.x, p0.y, p0.z);

    GXPosition3f32(p0.x, p0.y, p1.z); GXPosition3f32(p1.x, p0.y, p1.z);
    GXPosition3f32(p1.x, p0.y, p1.z); GXPosition3f32(p1.x, p1.y, p1.z);
    GXPosition3f32(p1.x, p1.y, p1.z); GXPosition3f32(p0.x, p1.y, p1.z);
    GXPosition3f32(p0.x, p1.y, p1.z); GXPosition3f32(p0.x, p0.y, p1.z);

    GXPosition3f32(p0.x, p0.y, p0.z); GXPosition3f32(p0.x, p0.y, p1.z);
    GXPosition3f32(p0.x, p0.y, p1.z); GXPosition3f32(p0.x, p1.y, p1.z);
    GXPosition3f32(p0.x, p1.y, p1.z); GXPosition3f32(p0.x, p1.y, p0.z);
    GXPosition3f32(p0.x, p1.y, p0.z); GXPosition3f32(p0.x, p0.y, p0.z);

    GXPosition3f32(p1.x, p0.y, p0.z); GXPosition3f32(p1.x, p0.y, p1.z);
    GXPosition3f32(p1.x, p0.y, p1.z); GXPosition3f32(p1.x, p1.y, p1.z);
    GXPosition3f32(p1.x, p1.y, p1.z); GXPosition3f32(p1.x, p1.y, p0.z);
    GXPosition3f32(p1.x, p1.y, p0.z); GXPosition3f32(p1.x, p0.y, p0.z);
}

}
