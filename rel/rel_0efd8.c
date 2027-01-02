#define dispCalcZ _unused_dispCalcZ
#define PSMTXConcat _unused_PSMTXConcat
#define PSVECAdd _unused_PSVECAdd
#include <common.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/fadedrv.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/string.h>

#undef PSMTXConcat
#undef PSVECAdd
#undef dispCalcZ

extern "C" {

extern void * camGetPtr(s32 id);
extern f32 dispCalcZ(Vec3 * pos);
extern void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);
extern void PSVECAdd(const Vec3 * a, const Vec3 * b, Vec3 * ab);
extern s32 animPoseEntry(const char * name, s32 group);
extern void animPoseSetAnim(s32 id, const char * anim, s32 force);
extern void animPoseMain(s32 id);
extern void animPoseSetFlagF0On(s32 id, u32 flag);
extern void animPoseSetMaterialEvtColor(s32 id, GXColor col);
extern void animPoseDrawMtx(s32 id, Mtx34 mtx, s32 mode, f32 x, f32 y);
extern void animPoseRelease(s32 id);
extern void * npcNameToPtr(const char * name);
extern void * npcNameToPtr_NoAssert(const char * name);
extern void * itemNameToPtr(const char * name);
extern void * marioGetPtr(void);
extern void marioGetScreenPos(Vec3 pos, f32 * x, f32 * y, f32 * z);
extern void effSoftDelete(void * eff);

extern u8 lbl_805339f0[];
extern void * func_8002d890(void);
extern s32 func_8002d89c(void);
extern void * func_800cde84(s32 unk, f32 x, f32 y, f32 z);
extern s32 func_800cead0(void * eff);
extern void func_80068708(const char * name, const char * anim, const char * pose, Vec3 pos, f32 scale);
extern u8 * func_80068254(const char * name);
extern void func_8006ad9c(const char * name, const char * joint, Vec3 * outPos);
extern void func_80057da0(s32 camId, Vec3 target, Vec3 pos, s32 frames, s32 mode);
extern s32 func_8006972c(const char * name);
extern void func_800698ac(const char * name);

typedef struct {
    s32 state;
    s32 timer;
    void * eff;
    s32 poseId;
} Rel0efd8Work;

s32 func_80c548d4(EvtEntry * entry, bool isFirstCall);
void func_80c549d4(s32 camId, void * param);
s32 func_80c54af8(EvtEntry * entry, bool isFirstCall);
s32 func_80c55208(EvtEntry * entry, bool isFirstCall);
s32 func_80c552a8(EvtEntry * entry, bool isFirstCall);
s32 func_80c552e4(EvtEntry * entry, bool isFirstCall);

s32 func_80c548d4(EvtEntry * entry, bool isFirstCall)
{
    (void)isFirstCall;
    u8 * npc = (u8 *)npcNameToPtr_NoAssert((const char *)evtGetValue(entry, entry->pCurData[0]));
    u8 * p = (u8 *)func_8002d890();
    s32 n = func_8002d89c();
    if (npc == NULL)
    {
        return EVT_RET_CONTINUE;
    }
    for (s32 i = 0; i < n; i++, p += 0x2a8)
    {
        if ((*(u32 *)p & 1) && (*(u32 *)p & 0x04000000))
        {
            if (__fabsf(*(f32 *)(p + 0x18) - *(f32 *)(npc + 0x2a0)) < *(f32 *)(npc + 0x3a0) / 2.0f)
            {
                *(u32 *)p |= 8;
                *(u32 *)(p + 4) |= 8;
                if (strcmp((const char *)(p + 8), "c_55") == 0)
                {
                    *(u32 *)(p + 4) |= 0x8000;
                }
            }
        }
    }
    return 0;
}

void func_80c549d4(s32 camId, void * param)
{
    (void)camId;
    Rel0efd8Work * work = (Rel0efd8Work *)param;
    u8 alpha = (u8)work->timer;
    u8 * npc = (u8 *)npcNameToPtr("noko");
    animPoseMain(work->poseId);
    animPoseSetFlagF0On(work->poseId, 0x2000);
    animPoseSetMaterialEvtColor(work->poseId, (GXColor){ 0xFF, 0xFF, 0xFF, alpha });
    Mtx34 trans;
    Mtx34 scale;
    PSMTXTrans(trans, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
    PSMTXScale(scale, *(f32 *)(npc + 0xe4), *(f32 *)(npc + 0xe8), *(f32 *)(npc + 0xec));
    PSMTXConcat(trans, scale, trans);
    animPoseDrawMtx(work->poseId, trans, 1, 0.0f, 2.0f);
    animPoseDrawMtx(work->poseId, trans, 2, 0.0f, 2.0f);
    animPoseDrawMtx(work->poseId, trans, 3, 0.0f, 2.0f);
}

s32 func_80c54af8(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char * name1 = (const char *)evtGetValue(entry, args[0]);
    const char * name2 = (const char *)evtGetValue(entry, args[1]);
    u8 * npc1 = (u8 *)npcNameToPtr(name1);
    u8 * npc2 = (u8 *)npcNameToPtr(name2);
    const char * frmName = "noko_frm";

    if (isFirstCall)
    {
        Rel0efd8Work * w = (Rel0efd8Work *)__memAlloc(1, sizeof(Rel0efd8Work));
        memset(w, 0, sizeof(Rel0efd8Work));
        w->state = 0;
        *(Rel0efd8Work **)((u8 *)entry + 0x74) = w;
    }

    Rel0efd8Work * work = *(Rel0efd8Work **)((u8 *)entry + 0x74);
    switch (work->state)
    {
        case 0:
        {
            Vec3 pos;
            pos.x = *(f32 *)(npc1 + 0x2a0);
            pos.y = *(f32 *)(npc1 + 0x2a4) + 20.0f;
            pos.z = *(f32 *)(npc1 + 0x2a8);
            f32 sx, sy, sz;
            marioGetScreenPos(pos, &sx, &sy, &sz);
            work->eff = func_800cde84(1, sx - 304.0f, 240.0f - sy, 0.0f);
            work->state++;
            break;
        }
        case 1:
        {
            if (func_800cead0(work->eff))
            {
                *(u32 *)(npc1 + 8) |= 0x40000000;
                Vec3 pos;
                pos.x = *(f32 *)(npc1 + 0x2a0);
                pos.y = *(f32 *)(npc1 + 0x2a4);
                pos.z = *(f32 *)(npc1 + 0x2a8);
                func_80068708(frmName, "e_big_nok", "big_nok_Z_2", pos, 1.0f);
                *(f32 *)(func_80068254(frmName) + 0xe8) = 0.0f;
                *(s32 *)(func_80068254(frmName) + 0xe0) = 0xc;
                *(s32 *)(func_80068254(frmName) + 0xf8) = 7;
                *(u16 *)(func_80068254(frmName) + 0x00) |= 0x400;
                *(f32 *)(func_80068254(frmName) + 0xf0) = 0.0f;
                *(f32 *)(func_80068254(frmName) + 0xdc) = 1.375f;
                Vec3 sc = { 1.375f, 1.375f, 1.0f };
                *(f32 *)(npc1 + 0xe4) = sc.x;
                *(f32 *)(npc1 + 0xe8) = sc.y;
                *(f32 *)(npc1 + 0xec) = sc.z;
                work->state++;
            }
            break;
        }
        case 2:
        {
            u8 * cam = (u8 *)camGetPtr(5);
            Vec3 dir;
            PSVECSubtract((Vec3 *)(cam + 0x15c), (Vec3 *)(cam + 0x168), &dir);
            PSVECNormalize(&dir, &dir);
            Vec3 p1, p2, mid;
            func_8006ad9c(frmName, "A1", &p1);
            func_8006ad9c(frmName, "A2", &p2);
            PSVECAdd(&p1, &p2, &mid);
            PSVECScale(&mid, &mid, 0.5f);
            Vec3 camPos;
            camPos.x = mid.x + dir.x * 3.0f;
            camPos.y = mid.y + dir.y * 3.0f;
            camPos.z = mid.z + dir.z * 3.0f;
            func_80057da0(5, camPos, mid, 0, 11);
            *(f32 *)(func_80068254(frmName) + 0xe8) = 2.5f;
            GXColor col = { 0xE6, 0xE6, 0xE6, 0xFF };
            fadeEntry(0x18, 0, col);
            spsndSFXOn("SFX_EVT_MUTEKI_DRAW_KOURA1");
            *(u32 *)camGetPtr(11) |= 0x4000;
            work->state++;
            work->timer = 0;
            break;
        }
        case 3:
        {
            work->timer++;
            if (work->timer > 30)
            {
                u8 * cam = (u8 *)camGetPtr(5);
                Vec3 dir;
                PSVECSubtract((Vec3 *)(cam + 0x15c), (Vec3 *)(cam + 0x168), &dir);
                PSVECNormalize(&dir, &dir);
                Vec3 target;
                target.x = *(f32 *)(npc1 + 0x2a0);
                target.y = *(f32 *)(npc1 + 0x2a4) + 120.0f;
                target.z = *(f32 *)(npc1 + 0x2a8);
                Vec3 camPos;
                camPos.x = target.x + dir.x * 700.0f;
                camPos.y = target.y + dir.y * 700.0f;
                camPos.z = target.z + dir.z * 700.0f;
                func_80057da0(5, camPos, target, 2000, 11);
                effSoftDelete(work->eff);
                work->timer = 0;
                work->state++;
            }
            break;
        }
        case 4:
        {
            work->timer++;
            if (work->timer == 180)
            {
                GXColor col = { 0xE6, 0xE6, 0xE6, 0xFF };
                fadeEntry(0x17, 500, col);
            }
            if (func_8006972c(frmName))
            {
                work->poseId = animPoseEntry("e_big_nok", 0);
                animPoseSetAnim(work->poseId, "big_nok_Z_2", 1);
                work->state++;
                work->timer = 0;
            }
            break;
        }
        case 5:
        {
            work->timer += 2;
            if (work->timer > 255)
            {
                work->timer = 255;
                work->state++;
            }
            GXColor col = { 0, 0, 0, 0 };
            col.a = (u8)(255 - work->timer);
            u8 * p = func_80068254(frmName);
            *(GXColor *)(p + 0xe4) = col;
            s32 mode = 11;
            if (work->timer == 255)
            {
                mode = 4;
            }
            dispEntry(7, (s8)mode, dispCalcZ((Vec3 *)(npc1 + 0x2a0)), func_80c549d4, work);
            break;
        }
        case 6:
        {
            *(f32 *)(npc2 + 0x2a0) = *(f32 *)(npc1 + 0x2a0);
            *(f32 *)(npc2 + 0x2a4) = *(f32 *)(npc1 + 0x2a4);
            *(f32 *)(npc2 + 0x2a8) = *(f32 *)(npc1 + 0x2a8);
            Vec3 sc = { 1.375f, 1.375f, 1.0f };
            *(f32 *)(npc2 + 0xe4) = sc.x;
            *(f32 *)(npc2 + 0xe8) = sc.y;
            *(f32 *)(npc2 + 0xec) = sc.z;
            work->state++;
            s32 mode = 11;
            if (work->timer == 255)
            {
                mode = 4;
            }
            dispEntry(7, (s8)mode, dispCalcZ((Vec3 *)(npc1 + 0x2a0)), func_80c549d4, work);
            break;
        }
        case 7:
        {
            if (!fadeIsFinish())
            {
                s32 mode = 11;
                if (work->timer == 255)
                {
                    mode = 4;
                }
                dispEntry(7, (s8)mode, dispCalcZ((Vec3 *)(npc1 + 0x2a0)), func_80c549d4, work);
            }
            else
            {
                animPoseRelease(work->poseId);
                func_800698ac(frmName);
                work->state++;
            }
            break;
        }
        case 8:
            __memFree(1, work);
            return EVT_RET_CONTINUE;
    }
    return 0;
}

s32 func_80c55208(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    u8 * item = (u8 *)itemNameToPtr("i_c_55");
    u8 * npc = (u8 *)npcNameToPtr("noko");
    if (distABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(item + 0x14), *(f32 *)(item + 0x18)) < 20.0f)
    {
        return EVT_RET_CONTINUE;
    }
    if (*(f32 *)(item + 0x14) - *(f32 *)(npc + 0x2a0) > 30.0f)
    {
        return EVT_RET_CONTINUE;
    }
    return 0;
}

s32 func_80c552a8(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    marioGetPtr();
    *(const char **)(lbl_805339f0 + 0x34) = "BGM_EVT_NOKOSTAR1";
    return EVT_RET_CONTINUE;
}

s32 func_80c552e4(EvtEntry * entry, bool isFirstCall)
{
    (void)entry;
    (void)isFirstCall;
    if (!(*(u32 *)marioGetPtr() & 0x40000000))
    {
        spsndBGMOn(0, "BGM_MAP_STG3");
    }
    *(const char **)(lbl_805339f0 + 0x34) = "BGM_MAP_STG3";
    return EVT_RET_CONTINUE;
}

}
