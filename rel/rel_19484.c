#define PSVECAdd _unused_PSVECAdd

#include <common.h>
#include <wii/mtx.h>
#include <spm/mario.h>

#undef PSVECAdd

typedef struct {
    Vec3 tangent;
    Vec3 start;
    Vec3 end;
    f32 minDot;
    f32 maxDot;
} TrackSeg;

typedef struct {
    u16 flags;
    s16 dir;
    Vec3 forward;
    Vec3 up;
    Vec3 right;
    Vec3 pos;
    u8 pad_34[0x14];
    Vec3 vel;
    f32 dot;
} TrackWork;

typedef struct {
    u8 pad_00[0x74];
    s32 segIdx;
} TrackEntry;

extern "C" {
void PSVECAdd(const Vec3 * src1, const Vec3 * src2, Vec3 * dest);
extern TrackWork * lbl_80f65008;
extern TrackSeg lbl_80db8248[];
extern f32 lbl_80ccfae8[];
s32 func_80c5ed80(TrackEntry * entry, f32 dt);
}

s32 func_80c5ed80(TrackEntry * entry, f32 dt) {
    Vec3 tangent;
    s32 ret;
    f32 dot;
    TrackSeg * seg;

    marioGetPtr();
    ret = 0;

    if (lbl_80f65008->dir == 0) {
        if (!(lbl_80f65008->flags & 2)) {
            if (!marioCheck3d()) {
                return 0;
            }
            if (lbl_80f65008->pos.x >= lbl_80db8248[0].end.x) {
                return 0;
            }
        }
    } else if (lbl_80f65008->dir == 1) {
        return 0;
    }

    seg = &lbl_80db8248[entry->segIdx];
    tangent = seg->tangent;
    dot = PSVECDotProduct(&tangent, &lbl_80f65008->pos);

    if (lbl_80f65008->dir == 0) {
        if ((u32)entry->segIdx >= 11) {
            Vec3 defVel = { 1.0f, 0.0f, 0.0f };
            lbl_80f65008->vel = defVel;
        } else {
            f32 maxDot = seg->maxDot;
            if (dot > maxDot) {
                Vec3 pos;
                Vec3 delta;
                pos = lbl_80f65008->pos;
                PSVECScale(&tangent, &delta, maxDot - lbl_80f65008->dot);
                PSVECAdd(&pos, &delta, &pos);
                entry->segIdx++;
                tangent = lbl_80db8248[entry->segIdx].tangent;
                PSVECScale(&tangent, &delta, dot - maxDot);
                PSVECAdd(&pos, &delta, &pos);
                dot = PSVECDotProduct(&tangent, &pos);
                PSVECSubtract(&pos, &lbl_80f65008->pos, &lbl_80f65008->vel);
                PSVECScale(&lbl_80f65008->vel, &lbl_80f65008->vel, lbl_80ccfae8[2] / dt);
                ret = 1;
            } else if (entry->segIdx > 0) {
                Vec3 target = seg->end;
                target.y = lbl_80f65008->pos.y;
                PSVECSubtract(&target, &lbl_80f65008->pos, &lbl_80f65008->vel);
                PSVECNormalize(&lbl_80f65008->vel, &lbl_80f65008->vel);
                ret = 1;
            } else if (lbl_80f65008->pos.x > lbl_80db8248[0].start.x) {
                lbl_80f65008->flags |= 2;
            }
        }
    } else {
        if (entry->segIdx >= 0) {
            f32 minDot = seg->minDot;
            if (dot < minDot) {
                Vec3 pos;
                Vec3 delta;
                pos = lbl_80f65008->pos;
                PSVECScale(&tangent, &delta, minDot - lbl_80f65008->dot);
                PSVECAdd(&pos, &delta, &pos);
                entry->segIdx--;
                if (entry->segIdx < 0) {
                    Vec3 defTan = { 1.0f, 0.0f, 0.0f };
                    tangent = defTan;
                } else {
                    tangent = lbl_80db8248[entry->segIdx].tangent;
                }
                PSVECScale(&tangent, &delta, dot - minDot);
                PSVECAdd(&pos, &delta, &pos);
                dot = PSVECDotProduct(&tangent, &pos);
                PSVECSubtract(&pos, &lbl_80f65008->pos, &lbl_80f65008->vel);
                PSVECScale(&lbl_80f65008->vel, &lbl_80f65008->vel, lbl_80ccfae8[2] / dt);
                ret = 1;
            } else if ((u32)entry->segIdx < 11) {
                Vec3 target = seg->start;
                target.y = lbl_80f65008->pos.y;
                PSVECSubtract(&target, &lbl_80f65008->pos, &lbl_80f65008->vel);
                PSVECNormalize(&lbl_80f65008->vel, &lbl_80f65008->vel);
                ret = 1;
            }
        }
    }

    lbl_80f65008->dot = dot;
    if (lbl_80f65008->dir == 0) {
        lbl_80f65008->forward = lbl_80f65008->vel;
    } else {
        PSVECScale(&lbl_80f65008->vel, &lbl_80f65008->forward, lbl_80ccfae8[3]);
    }
    PSVECCrossProduct(&lbl_80f65008->forward, &lbl_80f65008->up, &lbl_80f65008->right);
    PSVECNormalize(&lbl_80f65008->right, &lbl_80f65008->right);
    return ret;
}
