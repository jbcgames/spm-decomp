#include <common.h>

extern "C" {

typedef f32 Mtx34_8BC8[3][4];

typedef struct Vec3_8BC8 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_8BC8;

typedef struct HitObj80218BC8 {
    u8 pad_00[0xf0];
    Vec3_8BC8 pos;   // 0xf0
} HitObj80218BC8;

typedef struct Work80218BC8 {
    s32 state;               // 0x00
    s32 unk_04;              // 0x04
    u8 pad_08[0x8];
    f32 unk_10;              // 0x10
    u8 pad_14[0xc];
    Vec3_8BC8 pos;           // 0x20
    u8 pad_2c[0x24];
    Vec3_8BC8 move;          // 0x50
    u8 pad_5c[0x4];
    f32 speed;               // 0x60
    u8 pad_64[0x4];
    f32 angle;               // 0x68
    f32 unk_6c;              // 0x6c
    f32 unk_70;              // 0x70
    f32 unk_74;              // 0x74
    u8 pad_78[0x4];
    s32 unk_7c;              // 0x7c
    u8 pad_80[0xc];
    HitObj80218BC8 * hitObj;     // 0x8c
    HitObj80218BC8 * prevHitObj; // 0x90
    Vec3_8BC8 prevPos;           // 0x94
} Work80218BC8;

typedef struct Npc80218BC8 {
    u8 pad_00[0x8];
    u32 flags08;         // 0x08
    u8 pad_0c[0x294];
    Vec3_8BC8 pos;       // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;            // 0x2ec
    u8 pad_2f0[0x118];
    s32 hitWall;         // 0x408
    s32 hitFloor;        // 0x40c
    s32 hitCeil;         // 0x410
    u8 pad_414[0x30];
    f32 dt;              // 0x444
    u8 pad_448[0x24];
    u32 flags46c;        // 0x46c
    u8 pad_470[0xa0];
    Work80218BC8 * work; // 0x510
    u8 pad_514[0x8];
    s32 unk_51c;         // 0x51c
    s32 unk_520;         // 0x520
} Npc80218BC8;

typedef struct Part80218BC8 {
    u8 pad_00[0x388];
    Npc80218BC8 * owner; // 0x388
} Part80218BC8;

extern void PSVECSubtract(const Vec3_8BC8 * a, const Vec3_8BC8 * b, Vec3_8BC8 * ab);
extern void PSMTXRotRad(Mtx34_8BC8 m, char axis, f32 rad);
extern void PSMTXMultVecSR(const Mtx34_8BC8 m, const Vec3_8BC8 * src, Vec3_8BC8 * dst);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern s32 func_802183dc(Npc80218BC8 * npc, Vec3_8BC8 * v);
extern s32 func_8021c8a8(Npc80218BC8 * npc);
extern void func_801c2558(Part80218BC8 * part, s32 arg1);

void func_80218bc8(Part80218BC8 * part, s32 arg1);

void func_80218bc8(Part80218BC8 * part, s32 arg1) {
    Work80218BC8 * work;
    Npc80218BC8 * npc = part->owner;
    work = npc->work;
    if (work == NULL) {
        return;
    }

    switch (work->state) {
        case 0: {
            Vec3_8BC8 delta;
            if (npc->unk_51c != 0) {
                work->hitObj = NULL;
                work->prevHitObj = NULL;
            }
            work->move = (Vec3_8BC8){ 0.0f, 0.0f, 0.0f };
            if (work->prevHitObj != NULL && work->prevHitObj == work->hitObj && work->hitObj != NULL) {
                PSVECSubtract(&work->hitObj->pos, &work->prevPos, &work->move);
            }
            work->prevHitObj = work->hitObj;
            if (work->hitObj != NULL) {
                work->prevPos = work->hitObj->pos;
            }
            func_802183dc(npc, &work->move);
            work->unk_6c = 0.0f;
            work->unk_70 = 0.0f;
            work->unk_74 = 0.0f;
            if (npc->unk_520 != 0 && func_8021c8a8(npc) != 1) {
                if (npc->is3D == 0) {
                    delta.x = npc->dt * (work->speed * (f32)sin(0.017453292f * work->angle));
                    delta.y = npc->dt * (work->speed * -(f32)cos(0.017453292f * work->angle));
                    delta.z = 0.0f;
                } else {
                    delta.x = 0.0f;
                    delta.y = npc->dt * (work->speed * -(f32)cos(0.017453292f * work->angle));
                    delta.z = npc->dt * (work->speed * (f32)sin(0.017453292f * work->angle));
                    if (90.0f == work->unk_10 || 270.0f == work->unk_10) {
                        Mtx34_8BC8 rot;
                        PSMTXRotRad(rot, 'z', 0.017453292f * work->unk_10);
                        PSMTXMultVecSR(rot, &delta, &delta);
                    }
                }
                if (delta.x > 4.0f) {
                    delta.x = 4.0f;
                }
                if (delta.x < -4.0f) {
                    delta.x = -4.0f;
                }
                if (delta.y > 4.0f) {
                    delta.y = 4.0f;
                }
                if (delta.y < -4.0f) {
                    delta.y = -4.0f;
                }
                if (delta.z > 4.0f) {
                    delta.z = 4.0f;
                }
                if (delta.z < -4.0f) {
                    delta.z = -4.0f;
                }
                work->unk_7c = func_802183dc(npc, &delta);
                work->pos = npc->pos;
            }
            break;
        }
        case 1:
            if (npc->unk_520 != 0) {
                npc->flags08 |= 8;
                if ((npc->flags46c & 1) == 0 && (npc->hitWall != 0 || npc->hitCeil != 0 || npc->hitFloor != 0)) {
                    npc->flags08 &= ~8;
                    work->state = 0;
                    work->unk_04 = 0;
                }
            }
            break;
    }

    func_801c2558(part, arg1);
}

}
