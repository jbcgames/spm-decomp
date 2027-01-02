#define gp _unused_gp
#define camGetPtr _unused_camGetPtr
#define npcNameToPtr _unused_npcNameToPtr
#define marioGetScreenPos _unused_marioGetScreenPos
#define spsndSFXOn_3D _unused_spsndSFXOn_3D
#define fmod _unused_fmod

#include <common.h>
#include <spm/evtmgr.h>

#undef gp
#undef camGetPtr
#undef npcNameToPtr
#undef marioGetScreenPos
#undef spsndSFXOn_3D
#undef fmod

extern "C" {

extern u8 * gp;

extern void * func_80068254(const char * name);
extern f64 fmod(f64 x, f64 y);
extern u8 * npcNameToPtr(const char * name);
extern void func_801c4afc(u8 * npc, Vec3 * v1, Vec3 * v2);
extern void marioGetScreenPos(Vec3 pos, f32 * sx, f32 * sy, f32 * sz);
extern u8 * camGetPtr(s32 id);
extern void func_80068b84(const char * name, f32 x, f32 y, f32 w, f32 h);
extern void spsndSFXOn_3D(const char * name, void * pos);
extern s32 func_800697ec(const char * name);
extern void func_800698ac(const char * name);

void func_80c6644c(const char * name, s32 x, s32 y, s32 w, s32 h);
s32 func_80c66640(EvtEntry * entry, bool isFirstCall);

void func_80c6644c(const char * name, s32 x, s32 y, s32 w, s32 h)
{
    u8 * obj = (u8 *)func_80068254(name);
    x = (s32)((f32)x - (f32)fmod((f32)x, 4.0));
    y = (s32)((f32)y - (f32)fmod((f32)y, 4.0));
    w = (s32)((f32)w - (f32)fmod((f32)w, 4.0));
    h = (s32)((f32)h - (f32)fmod((f32)h, 4.0));
    if (x < 0)
    {
        x = 0;
    }
    if (y < 0)
    {
        y = 0;
    }
    if (x + w > 608)
    {
        w = 608 - x;
    }
    if (y + h > 480)
    {
        h = 480 - y;
    }
    *(f32 *)(obj + 0x58) = (f32)(x - 304);
    y = 240 - y;
    *(f32 *)(obj + 0x5c) = (f32)y;
    *(f32 *)(obj + 0x60) = (f32)w;
    *(f32 *)(obj + 0x64) = (f32)h;
}

s32 func_80c66640(EvtEntry * entry, bool isFirstCall)
{
    u8 * npc = npcNameToPtr("dassou");
    const char * frmName = "escapeefrm";
    f32 ratio;
    if (isFirstCall)
    {
        *(s32 *)((u8 *)entry + 0x74) = 0;
        *(s32 *)((u8 *)entry + 0x78) = 0;
    }

    switch (*(s32 *)((u8 *)entry + 0x74))
    {
        case 0:
        {
            Vec3 v1;
            Vec3 v2;
            func_801c4afc(npc, &v1, &v2);
            f32 sx1, sy2, sz1, sx2, sy1, sz2;
            marioGetScreenPos(v1, &sx1, &sy1, &sz1);
            marioGetScreenPos(v2, &sx2, &sy2, &sz2);
            sx1 -= 4.0f;
            sx2 += 4.0f;
            sy2 -= 4.0f;
            sy1 += 4.0f;
            f32 x = sx1;
            f32 y = sy2;
            f32 w = sx2 - sx1;
            f32 h = sy1 - sy2;
            u8 * cam = camGetPtr(11);
            if (*(u32 *)cam & 0x10000000)
            {
                f32 cx = x + 0.5f * w;
                w *= 4.0f / 3.0f;
                x = cx - 0.5f * w;
            }
            if (x < 0.0f)
            {
                x = 0.0f;
            }
            if (y < 0.0f)
            {
                y = 0.0f;
            }
            if (x + w > 608.0f)
            {
                w = 608.0f - x;
            }
            if (y + h > 480.0f)
            {
                h = 480.0f - y;
            }
            *(f32 *)((u8 *)entry + 0x80) = 0.5f * (sx2 + sx1);
            *(f32 *)((u8 *)entry + 0x84) = sy1;
            *(f32 *)((u8 *)entry + 0x88) = w;
            *(f32 *)((u8 *)entry + 0x8c) = h;
            func_80068b84(frmName, x, y, w, h);
            spsndSFXOn_3D("SFX_F_MINI_CURSOR1", npc + 0x2a0);
            *(s32 *)((u8 *)entry + 0x74) += 1;
            break;
        }
        case 1:
            if (func_800697ec(frmName))
            {
                *(s32 *)((u8 *)entry + 0x74) += 1;
            }
            break;
        case 2:
            spsndSFXOn_3D("SFX_F_MINI_SYUKUSYO1", npc + 0x2a0);
            *(f32 *)((u8 *)entry + 0x7c) = 5.0f;
            *(s32 *)((u8 *)entry + 0x78) = 0;
            *(s32 *)((u8 *)entry + 0x74) += 1;
        case 3:
            *(f32 *)((u8 *)entry + 0x7c) -= 60.0f / (f32)*(s32 *)(gp + 4);
            if (*(f32 *)((u8 *)entry + 0x7c) > 0.0f)
            {
                break;
            }
            {
                s32 cnt = *(s32 *)((u8 *)entry + 0x78);
                f32 t = (1.0f - 0.25f * (f32)(cnt / 2 + 1)) + 0.1f * (f32)(cnt / 2 + (cnt & 1));
                ratio = (f32)(s32)(1000.0f * t + 0.5f) / 1000.0f;
                if (ratio < 0.0f)
                {
                    ratio = 0.0f;
                }
                f32 scale = 0.9f * ratio + 0.1f;
                *(f32 *)(npc + 0xe4) = scale;
                *(f32 *)(npc + 0xe8) = scale;
                *(f32 *)(npc + 0xec) = scale;
                func_80c6644c(
                    frmName,
                    (s32)(*(f32 *)((u8 *)entry + 0x80) - 0.5f * (*(f32 *)((u8 *)entry + 0x88) * scale)),
                    (s32)(*(f32 *)((u8 *)entry + 0x84) - *(f32 *)((u8 *)entry + 0x8c) * *(f32 *)(npc + 0xe8)),
                    (s32)(*(f32 *)((u8 *)entry + 0x88) * *(f32 *)(npc + 0xe4)),
                    (s32)(*(f32 *)((u8 *)entry + 0x8c) * *(f32 *)(npc + 0xe8))
                );
                *(s32 *)((u8 *)entry + 0x78) += 1;
                *(f32 *)((u8 *)entry + 0x7c) = 6.0f;
                if (ratio <= 0.0f)
                {
                    *(f32 *)((u8 *)entry + 0x7c) = 30.0f;
                    *(s32 *)((u8 *)entry + 0x74) += 1;
                }
            }
            break;
        case 4:
            *(f32 *)((u8 *)entry + 0x7c) -= 60.0f / (f32)*(s32 *)(gp + 4);
            if (*(f32 *)((u8 *)entry + 0x7c) > 0.0f)
            {
                break;
            }
            func_800698ac(frmName);
            return 2;
    }
    return 0;
}

}
