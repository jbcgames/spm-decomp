#include <common.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

typedef struct Rel48b5cObj {
    s32 id;
    u8 pad_04[0x98];
    s32 subIdx;
    u8 pad_a0[0x44];
} Rel48b5cObj;

typedef struct Rel48b5cSub {
    u8 pad_00[0x44];
    s32 score;
    u8 pad_48[0x200];
} Rel48b5cSub;

extern u8 * lbl_80f65bac;
extern const f32 lbl_80cf17b8[];

void func_80ca3dc4(void * param1, s32 score);
void getScreenPoint(const Vec3 * world, Vec3 * screen);
void func_80ca6ca0(void * param1, Vec3 screen, s32 pts);

s32 func_80c8e458(EvtEntry * entry, s32 firstCall);

static inline Rel48b5cObj * findObj(s32 id) {
    Rel48b5cObj * p = (Rel48b5cObj *)(lbl_80f65bac + 0x3b78);
    s32 i;
    for (i = 0; i < 500; i++, p++) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

s32 func_80c8e458(EvtEntry * entry, s32 firstCall) {
    EvtScriptCode * args = entry->pCurData;
    s32 pts = evtGetValue(entry, args[0]);
    f32 x = evtGetFloat(entry, args[1]);
    f32 y = evtGetFloat(entry, args[2]);
    f32 z = evtGetFloat(entry, args[3]);
    (void)firstCall;

    if (lbl_80f65bac == NULL) {
        return 2;
    }

    Rel48b5cObj * obj = findObj(*(s32 *)((u8 *)entry + 0x74));
    Rel48b5cSub * sub = (Rel48b5cSub *)lbl_80f65bac + obj->subIdx;
    sub->score += pts;
    if (sub->score < 0) {
        sub->score = 0;
    }
    func_80ca3dc4(lbl_80f65bac + 0x1f8ec, sub->score);
    *(s32 *)(lbl_80f65bac + 0x1f8d0) += pts;

    Vec3 world;
    Vec3 screen;
    Vec3 b;
    Vec3 a;
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    a.x = pos.x;
    a.y = pos.y;
    a.z = pos.z;
    b.x = pos.x;
    b.y = pos.y;
    b.z = pos.z;
    world.z = a.z;
    world.x = lbl_80cf17b8[0x24 / 4] * (a.x + b.x);
    world.y = a.y + lbl_80cf17b8[0xe4 / 4];
    getScreenPoint(&world, &screen);
    func_80ca6ca0(lbl_80f65bac + 0x1fa8c, screen, pts);

    return 2;
}

}
