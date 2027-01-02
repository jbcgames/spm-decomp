#include <common.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

typedef struct Rel5837cTbl {
    f64 v[5];
} Rel5837cTbl;

extern s32 lbl_80f65bd8;
extern u8 * lbl_80f65bd0;
extern const f32 lbl_80cf30a8[];
extern const f64 lbl_80cf3120[];
extern const Rel5837cTbl lbl_80cf2db8;

void func_8024ea48(void * param1, f32 a, f32 b, f32 c);
u8 * evtNpcNameToPtr(EvtEntry * entry, s32 name);
void func_801c8d54(void * npc);
f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
f32 reviseAngle(f32 angle);
void func_80ca3d98(void * param1, s32 pts);
void getScreenPoint(const Vec3 * world, Vec3 * screen);
void func_80ca6ca0(void * param1, Vec3 screen, s32 pts);
void func_80ca3af0(void * param1);
s32 func_80ca3b4c(void * param1);

s32 func_80c9dc78(EvtEntry * entry, s32 firstCall);
s32 func_80c9dcac(EvtEntry * entry, s32 firstCall);
s32 func_80c9dce4(EvtEntry * entry, s32 firstCall);
s32 func_80c9dd1c(EvtEntry * entry, s32 firstCall);
s32 func_80c9dd60(EvtEntry * entry, s32 firstCall);
s32 func_80c9de04(EvtEntry * entry, s32 firstCall);
s32 func_80c9de3c(EvtEntry * entry, s32 firstCall);
s32 func_80c9e014(EvtEntry * entry, s32 firstCall);
s32 func_80c9e044(EvtEntry * entry, s32 firstCall);

s32 func_80c9dc78(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    evtSetValue(entry, entry->pCurData[0], lbl_80f65bd8);
    return 2;
}

s32 func_80c9dcac(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    evtSetValue(entry, entry->pCurData[0], *(s32 *)(lbl_80f65bd0 + 0xc88));
    return 2;
}

s32 func_80c9dce4(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    *(s32 *)(lbl_80f65bd0 + 0xc88) = evtGetValue(entry, entry->pCurData[0]);
    return 2;
}

s32 func_80c9dd1c(EvtEntry * entry, s32 firstCall) {
    (void)entry;
    (void)firstCall;
    func_8024ea48(*(void **)(lbl_80f65bd0 + 0x30), lbl_80cf30a8[1], lbl_80cf30a8[1], lbl_80cf30a8[1]);
    return 2;
}

s32 func_80c9dd60(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    u8 * npc = evtNpcNameToPtr(entry, evtGetValue(entry, entry->pCurData[0]));
    *(s32 *)(npc + 0x298) = 5;
    func_801c8d54(npc);
    *(u32 *)(npc + 0x08) &= ~0x08000008u;
    *(f32 *)(npc + 0x4b8) = lbl_80cf30a8[1];
    *(f32 *)(npc + 0x3b4) = reviseAngle(angleABf(lbl_80cf30a8[0], lbl_80cf30a8[1], lbl_80cf30a8[1], lbl_80cf30a8[1]));
    *(f32 *)(npc + 0x3b8) = lbl_80cf30a8[1];
    *(f32 *)(npc + 0x3bc) = lbl_80cf30a8[1];
    return 2;
}

s32 func_80c9de04(EvtEntry * entry, s32 firstCall) {
    (void)firstCall;
    evtSetValue(entry, entry->pCurData[0], *(s32 *)(lbl_80f65bd0 + 0x08));
    return 2;
}

s32 func_80c9de3c(EvtEntry * entry, s32 firstCall) {
    EvtScriptCode * args = entry->pCurData;
    f32 x = evtGetFloat(entry, args[0]);
    f32 y = evtGetFloat(entry, args[1]);
    f32 z = evtGetFloat(entry, args[2]);
    s32 idx = evtGetValue(entry, args[3]);
    (void)firstCall;
    Vec3 world;
    Vec3 screen;
    Rel5837cTbl tbl = lbl_80cf2db8;
    s32 rank = *(s32 *)(lbl_80f65bd0 + idx * 4 + 0x64);
    s32 pts = (s32)(lbl_80cf3120[0] * tbl.v[rank - 1]);

    func_80ca3d98(lbl_80f65bd0 + 0x2f0, pts);
    world.x = x;
    world.y = y;
    world.z = z;
    getScreenPoint(&world, &screen);
    screen.y += lbl_80cf30a8[0x14 / 4] * (f32)(idx % 3);
    func_80ca6ca0(lbl_80f65bd0 + 0x46c, screen, pts);
    return 2;
}

s32 func_80c9e014(EvtEntry * entry, s32 firstCall) {
    (void)entry;
    (void)firstCall;
    func_80ca3af0(lbl_80f65bd0 + 0xcc);
    return 2;
}

s32 func_80c9e044(EvtEntry * entry, s32 firstCall) {
    EvtScriptCode arg = entry->pCurData[0];
    (void)firstCall;
    evtSetValue(entry, arg, func_80ca3b4c(lbl_80f65bd0 + 0xcc));
    return 2;
}

}
