#include <common.h>

extern "C" {

typedef struct { u8 r, g, b, a; } GXColor;
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx34[3][4];
typedef Mtx34 Mtx;

void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);


u8* marioGetPtr(void);
void func_801cc150(u8* npc, u8* part, void* pos, s32 a, s32 b, s32 c);
s32 func_8016bba4(void);
void spsndSFXOn(const char* name);
s32 func_801a96a4(void);
void npcSfxOn(u8* npc, const char* name, void* pos);
void func_801b4fcc(u8* part, Vec* out);
s32 func_80158930(void);
u8* npcGetPartById(u8* npc, s32 id);
void marioDropCatch(void);
void marioKeyOff(void);
void func_80143330(void);
void marioCtrlOff(void);
u8* camGetPtr(s32 id);
void marioChgPose(const char* pose);

void func_80202648(u8* npc, u8* part);
void func_80202648(u8* npc, u8* part) {
    u8* mario = marioGetPtr();
    if (*(u16*)(part + 0) != 2) {
        s32 st = *(s32*)(npc + 0x520);
        if (st != 1 && st != 2) {
            func_801cc150(npc, part, part + 8, 0, *(s32*)(part + 0x378), 0);
        }
        return;
    }
    if (func_8016bba4() != 0) {
        if (npc != 0 && *(f32*)(npc + 0x680) <= 0.0f) {
            void (*cb)(u8*, u8*, void*) = *(void (**)(u8*, u8*, void*))(npc + 0x684);
            if (cb != 0) {
                cb(npc, part, part + 0x18c);
                spsndSFXOn("SFX_F_COUNTER_REBOUND1");
            }
        }
        return;
    }
    if (func_801a96a4() != 0) {
        if (npc != 0 && *(f32*)(npc + 0x668) <= 0.0f) {
            void (*cb)(u8*, u8*, void*) = *(void (**)(u8*, u8*, void*))(npc + 0x66c);
            if (cb != 0) {
                cb(npc, part, part + 0x18c);
                npcSfxOn(npc, "SFX_P_PEACH_GUARD_HANEKAESU1", part + 0x18c);
            }
        }
        return;
    }
    if (*(s32*)(npc + 0x520) != 0) {
        return;
    }
    Vec pos;
    if (func_8016bba4() != 0) {
        func_801b4fcc(part, &pos);
        func_801cc150(npc, part, &pos, 0, *(s32*)(part + 0x378), 0);
        return;
    }
    if (func_80158930() != 0) {
        func_801b4fcc(part, &pos);
        func_801cc150(npc, part, &pos, 0, *(s32*)(part + 0x378), 0);
        return;
    }
    if (func_801a96a4() != 0) {
        func_801b4fcc(part, &pos);
        func_801cc150(npc, part, &pos, 0, *(s32*)(part + 0x378), 0);
        return;
    }
    if (*(u32*)(mario + 0x10) & 0x80) {
        func_801b4fcc(part, &pos);
        func_801cc150(npc, npcGetPartById(npc, 1), &pos, 0, *(s32*)(part + 0x378), 0);
        return;
    }
    if (*(u8*)(mario + 0x38) == 1) {
        *(s32*)(npc + 0x520) = 2;
        marioDropCatch();
        marioKeyOff();
        func_80143330();
        marioCtrlOff();
        *(u32*)(camGetPtr(11) + 0) |= 0x4000;
        *(s32*)(npc + 0x6e4) = 1;
        marioChgPose("E_3");
    } else {
        *(s32*)(npc + 0x520) = 1;
        marioDropCatch();
        marioKeyOff();
        func_80143330();
        marioCtrlOff();
        *(u32*)(camGetPtr(11) + 0) |= 0x4000;
        *(s32*)(npc + 0x6e4) = 1;
        marioChgPose("E_3");
    }
}

}
