#include <common.h>
#define C_MTXLightOrtho _hdr_C_MTXLightOrtho
#define PSVECAdd _hdr_PSVECAdd
#define PSMTXRotAxisRad _hdr_PSMTXRotAxisRad
#define PSMTXMultVec _hdr_PSMTXMultVec
#define C_MTXLookAt _hdr_C_MTXLookAt
#define PSMTXConcat _hdr_PSMTXConcat
#include <wii/mtx.h>
#undef C_MTXLightOrtho
#undef PSVECAdd
#undef PSMTXRotAxisRad
#undef PSMTXMultVec
#undef C_MTXLookAt
#undef PSMTXConcat
#define GXSetTevOrder _hdr_GXSetTevOrder
#define GXSetTevSwapMode _hdr_GXSetTevSwapMode
#define GXLoadTexObj _hdr_GXLoadTexObj
#define GXSetTexCoordGen2 _hdr_GXSetTexCoordGen2
#define GXLoadTexMtxImm _hdr_GXLoadTexMtxImm
#define GXSetTevColorOp _hdr_GXSetTevColorOp
#define GXSetTevAlphaOp _hdr_GXSetTevAlphaOp
#define GXSetTevColorIn _hdr_GXSetTevColorIn
#define GXSetTevAlphaIn _hdr_GXSetTevAlphaIn
#define GXSetTevKColorSel _hdr_GXSetTevKColorSel
#define GXSetTevKAlphaSel _hdr_GXSetTevKAlphaSel
#include <wii/gx.h>
#undef GXSetTevOrder
#undef GXSetTevSwapMode
#undef GXLoadTexObj
#undef GXSetTexCoordGen2
#undef GXLoadTexMtxImm
#undef GXSetTevColorOp
#undef GXSetTevAlphaOp
#undef GXSetTevColorIn
#undef GXSetTevAlphaIn
#undef GXSetTevKColorSel
#undef GXSetTevKAlphaSel
#define func_800646b8 _hdr_func_800646b8
#define func_80064a5c _hdr_func_80064a5c
#define func_80064a68 _hdr_func_80064a68
#define func_80064af8 _hdr_func_80064af8
#include <spm/envdrv.h>
#undef func_800646b8
#undef func_80064a5c
#undef func_80064a68
#undef func_80064af8
#define animPoseSetDispCallback2 _hdr_animPoseSetDispCallback2
#include <spm/animdrv.h>
#undef animPoseSetDispCallback2
#include <spm/camdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>
#include <spm/system.h>
#include <wii/cx.h>
#include <wii/tpl.h>
#include <msl/string.h>

extern "C" {

void animPoseSetDispCallBack2(s32 id, void * func, void * evt);
void func_80063f20(s32 param_1, s32 param_2);
s32 func_80064004(void);
void func_800646b8(void);
void func_80064a58(void);
void func_80064a5c(s32 param_1);
void func_80064a68(void);
void func_80064af8(void);
void func_800ee290(MapObj * mapObj, s32 param_2);

void GXLoadTexObj(GXTexObj * obj, s32 id);
void GXSetTexCoordGen2(s32 dst_coord, s32 func, s32 src_param, u32 mtx, s32 normalize, u32 postmtx);
void GXLoadTexMtxImm(Mtx34 mtx, u32 id, s32 type);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color);
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 out_reg);
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 out_reg);
void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevSwapMode(s32 stage, s32 ras_sel, s32 tex_sel);
void GXSetTevKColorSel(s32 stage, s32 sel);
void GXSetTevKAlphaSel(s32 stage, s32 sel);
void C_MTXLightOrtho(Mtx34 m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void PSVECAdd(const Vec3 * a, const Vec3 * b, Vec3 * ab);
void PSMTXRotAxisRad(Mtx34 m, const Vec3 * axis, f32 rad);
void PSMTXMultVec(Mtx34 m, const Vec3 * src, Vec3 * dst);
void C_MTXLookAt(Mtx34 m, const Vec3 * camPos, const Vec3 * camUp, const Vec3 * target);
void PSMTXConcat(Mtx34 a, Mtx34 b, Mtx34 ab);

s32 func_800e658c(EvtEntry * entry, bool isFirstCall);
s32 func_800e6624(EvtEntry * entry, bool isFirstCall);
s32 func_800e6650(EvtEntry * entry, bool isFirstCall);
s32 func_800e6748(EvtEntry * entry, bool isFirstCall);
s32 func_800e6778(EvtEntry * entry, bool isFirstCall);
void func_800e679c(void * param_1);
s32 func_800e6a94(EvtEntry * entry, bool isFirstCall);

typedef struct
{
    /* 0x00 */ u8 active;
    /* 0x04 */ const char * name;
    /* 0x08 */ Vec3 pos;
    /* 0x14 */ Vec3 dir;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ u8 pad[4];
} EvtEnvEntry; // size 0x28

typedef struct
{
    /* 0x00 */ TPLHeader * tpl;
    /* 0x04 */ s32 num;
    /* 0x08 */ EvtEnvEntry * entries;
    /* 0x0C */ s32 ent;
} EvtEnvWork; // size 0x10

typedef struct
{
    /* 0x00 */ MapObj * mapObj;
    /* 0x04 */ u32 unk04;
    /* 0x08 */ Mtx34 * mtx;
    /* 0x0C */ u32 unk0c;
    /* 0x10 */ s32 tevStage;
    /* 0x14 */ s32 texMapId;
    /* 0x18 */ s32 texCoordId;
} EvtEnvDispParam;

static EvtEnvWork work;
EvtEnvWork * wp = &work;

static const u8 lbl_8032fc20[] = {
    0x10, 0x40, 0x04, 0x00, 0x00, 0x00, 0x20, 0xaf, 0x30, 0x00, 0x00, 0x00, 0x01, 0xa8, 0x00, 0x03,
    0x0c, 0x00, 0x07, 0x14, 0x00, 0x0b, 0x00, 0x00, 0x80, 0x2f, 0x00, 0x08, 0x40, 0x13, 0x40, 0x20,
    0x0f, 0x30, 0x04, 0x10, 0x23, 0x10, 0x27, 0xff, 0xf0, 0x02, 0xf0, 0x14, 0xf0, 0x26, 0xf0, 0x38,
    0xf0, 0x4a, 0xf0, 0x5c, 0xf0, 0x6e, 0xf0, 0x80, 0xff, 0xf0, 0x92, 0xf0, 0xa4, 0xf0, 0xb6, 0xf0,
    0xc8, 0xf0, 0xda, 0xf0, 0xec, 0xf0, 0xfe, 0xf1, 0x10, 0xf2, 0xf1, 0x22, 0xf1, 0x34, 0xf1, 0x46,
    0xc1, 0x58, 0x02, 0x02, 0x30, 0x01, 0x05, 0x09, 0x05, 0x04, 0x04, 0x04, 0x00, 0x03, 0x07, 0x07,
    0x30, 0x01, 0x22, 0x0a, 0x0a, 0x30, 0x01, 0x0d, 0x0d, 0x0e, 0x20, 0x01, 0x11, 0x48, 0x11, 0x30,
    0x01, 0x14, 0x14, 0x30, 0x01, 0x19, 0x18, 0x18, 0x81, 0x00, 0x01, 0x19, 0x18, 0x1d, 0x1d, 0x1d,
    0x1c, 0x00, 0x03, 0x12, 0x1d, 0x20, 0x20, 0x30, 0x01, 0x25, 0x25, 0x30, 0x01, 0x29, 0x49, 0x29,
    0x30, 0x01, 0x2e, 0x2e, 0x30, 0x01, 0x32, 0x32, 0x30, 0x01, 0x08, 0x37, 0x37, 0x37, 0x36, 0x00,
    0x03, 0x37, 0x3b, 0x3b, 0x92, 0x30, 0x01, 0x3f, 0x3f, 0x30, 0x01, 0x44, 0x44, 0x30, 0x01, 0x48,
    0x44, 0x48, 0x30, 0x01, 0x4b, 0x4c, 0x4b, 0x20, 0x02, 0x4f, 0x4f, 0x24, 0x4f, 0x50, 0x10, 0x01,
    0x53, 0x53, 0x30, 0x01, 0x56, 0x57, 0x00, 0x56, 0x56, 0x57, 0x57, 0x56, 0x57, 0x59, 0x59, 0x89,
    0x20, 0x01, 0x5a, 0x5c, 0x5c, 0x30, 0x01, 0x5e, 0x5e, 0x30, 0x01, 0x3f, 0x60, 0x60, 0xf0, 0x01,
    0xf0, 0x13, 0xf0, 0x25, 0xf0, 0x37, 0xf0, 0x49, 0xf0, 0x5b, 0xff, 0xf0, 0x6d, 0xf0, 0x7f, 0xf0,
    0x91, 0xf0, 0xa3, 0xf0, 0xb5, 0xf0, 0xc7, 0xf0, 0xd9, 0xf0, 0xeb, 0xff, 0xf0, 0xfd, 0x51, 0x17,
    0x51, 0x27, 0x51, 0x37, 0x51, 0x47, 0x51, 0x57, 0x51, 0x67, 0x51, 0x77, 0xff, 0x51, 0x87, 0x51,
    0x97, 0x51, 0xa7, 0x51, 0xb7, 0x51, 0xc7, 0x51, 0xd7, 0x51, 0xe7, 0x51, 0xf7, 0xff, 0x52, 0x07,
    0x52, 0x17, 0x52, 0x27, 0x52, 0x37, 0x52, 0x47, 0x52, 0x57, 0x52, 0x67, 0x52, 0x77, 0xc0, 0x52,
    0x87, 0x52, 0x97, 0x00
};

s32 func_800e658c(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    s32 a = evtGetValue(entry, args[0]);
    s32 b = evtGetValue(entry, args[1]);
    if (isFirstCall)
    {
        func_80063f20(a, b);
    }
    if (b == 0)
    {
        return EVT_RET_CONTINUE;
    }
    return func_80064004() != 0 ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 func_800e6624(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    func_80063f20(0, 500);
    return EVT_RET_CONTINUE;
}

s32 func_800e6650(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    s32 enable = evtGetValue(entry, args[0]);
    const char * name = (const char *) evtGetValue(entry, args[1]);

    if (enable != 0)
    {
        if (strcmp(name, "mario") == 0)
        {
            animPoseSetDispCallBack2(marioGetPtr()->animPoseIds[0], (void *) func_80064a58, NULL);
        }
        else
        {
            animPoseSetDispCallBack2(npcNameToPtr(name)->m_Anim.m_nPoseId, (void *) func_80064a58, NULL);
        }
        func_80064a68();
    }
    else
    {
        if (strcmp(name, "mario") == 0)
        {
            animPoseSetDispCallBack2(marioGetPtr()->animPoseIds[0], NULL, NULL);
        }
        else
        {
            animPoseSetDispCallBack2(npcNameToPtr(name)->m_Anim.m_nPoseId, NULL, NULL);
        }
        func_80064af8();
    }

    return EVT_RET_CONTINUE;
}

s32 func_800e6748(EvtEntry * entry, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar * args = entry->pCurData;
    func_80064a5c(evtGetValue(entry, args[0]));
    return EVT_RET_CONTINUE;
}

s32 func_800e6778(EvtEntry * entry, bool isFirstCall)
{
    (void) entry;
    (void) isFirstCall;
    func_800646b8();
    return EVT_RET_CONTINUE;
}

void func_800e679c(void * param_1)
{
    EvtEnvDispParam * p = (EvtEnvDispParam *) param_1;
    s32 tevStage = p->tevStage;
    s32 texCoordId = p->texCoordId;
    s32 texMapId = p->texMapId;
    s32 i;
    for (i = 0; i < wp->ent; i++)
    {
        if (strcmp(p->mapObj->joint->name, wp->entries[i].name) == 0 && wp->entries[i].active != 0)
        {
            break;
        }
    }

    if (i >= wp->ent)
    {
        return;
    }

    GXTexObj texObj;
    TPLGetGXTexObjFromPalette(wp->tpl, &texObj, 0);
    GXLoadTexObj(&texObj, texMapId);

    Mtx34 lightMtx;
    C_MTXLightOrtho(lightMtx, -64.0f, 64.0f, -64.0f, 64.0f, 0.5f, 0.5f, 0.5f,
                    0.5f * (1.0f + wp->entries[i].unk20));

    Vec3 pos;
    PSVECAdd(&wp->entries[i].pos, &wp->entries[i].dir, &pos);

    Mtx34 rotMtx;
    PSMTXRotAxisRad(rotMtx, &wp->entries[i].dir, 0.7853981852531433f);

    Vec3 up;
    up = (Vec3) { 0.0f, 1.0f, 0.0f };
    PSMTXMultVec(rotMtx, &up, &up);

    Mtx34 lookMtx;
    C_MTXLookAt(lookMtx, &pos, &up, &wp->entries[i].pos);
    PSMTXConcat(lightMtx, lookMtx, lightMtx);
    PSMTXConcat(lightMtx, *p->mtx, lightMtx);

    GXSetTexCoordGen2(texCoordId, 0, 0, (u32) (texMapId * 3 + 0x1e), 0, 0x7d);
    GXLoadTexMtxImm(lightMtx, (u32) (texMapId * 3 + 0x1e), 0);
    GXSetTevOrder(tevStage, texCoordId, texMapId, 0xff);
    GXSetTevColorOp(tevStage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(tevStage, 0, 0, 0, 1, 0);
    GXSetTevColorIn(tevStage, 0xf, 0x8, 0xe, 0);
    GXSetTevAlphaIn(tevStage, 0x7, 0x7, 0x7, 0);
    GXSetTevSwapMode(tevStage, 0, 0);
    GXSetTevKColorSel(tevStage, 0xc);
    GXSetTevKAlphaSel(tevStage, 0x1c);

    CamEntry * cam = camGetPtr(marioGetPtr()->camId);
    EvtEnvEntry * ent = &wp->entries[i];
    ent->unk20 = ((cam->target.x - ent->pos.x) * ent->dir.z +
                  (cam->target.z - ent->pos.z) * ent->dir.x) /
                 256.0f;
    p->tevStage = tevStage + 1;
    p->texCoordId = texCoordId + 1;
    p->texMapId = texMapId + 1;
}

#ifdef TARGET_PC
static f32 s_gqr5_scale = 1.0f;

static inline void set_gqr5(u32 scale)
{
    s_gqr5_scale = 1.0f / (f32)(1u << (scale & 0x1Fu));
}

static inline f32 load_s16_q5(const s16 * ptr)
{
    return (f32)(*namestr) * s_gqr5_scale;
}
#else
static inline void set_gqr5(u32 scale)
{
    u32 gqr1 = (u32) __rlwimi(7, (int) scale, 8, 0, 23);
    u32 gqr2 = (u32) __rlwimi(7, (int) scale, 8, 0, 23);
    register u32 val = (gqr2 << 16) | gqr1;
    asm {
        mtspr 0x395, val
    }
}

static inline f32 load_s16_q5(register const s16 * ptr)
{
    register f32 ret;
    asm {
        psq_l ret, 0(ptr), 1, 5
    }
    return ret;
}
#endif

s32 func_800e6a94(EvtEntry * entry, bool isFirstCall)
{
    EvtVar * args = entry->pCurData;
    const char ** names = (const char **) evtGetValue(entry, args[0]);

    if (isFirstCall)
    {
        memset(wp, 0, sizeof(EvtEnvWork));
        u32 size = CXGetUncompressedSize(lbl_8032fc20);
        wp->tpl = (TPLHeader *) __memAlloc(1, size);
        CXUncompressLZ(lbl_8032fc20, wp->tpl);
        TPLBind(wp->tpl);
        wp->num = 0x40;
        wp->entries = (EvtEnvEntry *) __memAlloc(1, wp->num * sizeof(EvtEnvEntry));
        wp->ent = 0;

        while (*names != NULL)
        {
            SPM_ASSERT_(0x111, wp->ent < wp->num, "登録しすぎ");
            wp->entries[wp->ent].active = 0;
            wp->entries[wp->ent].name = *names;
            wp->entries[wp->ent].unk20 = -5.0f;
            mapObjGetPos(wp->entries[wp->ent].name, &wp->entries[wp->ent].pos);
            wp->entries[wp->ent].dir = (Vec3) { 0.0f, 0.0f, 1.0f };

            MapObj * mapObj = mapGetMapObj(wp->entries[wp->ent].name);
            if (mapObj == NULL)
            {
                names++;
                continue;
            }
            *(s32 *) mapObj->unknown_0x140 = (s32) func_800e679c;
            if (mapObj->firstChild != NULL)
            {
                func_800ee290(mapObj->firstChild, (s32) func_800e679c);
            }
            mapGrpFlagOff(0, *names, 0x80);
            MapFileJoint * joint = mapObj->joint;
            if (joint != NULL)
            {
                u8 * mesh = (u8 *) joint->partTable[0].mesh;
                if (mesh != NULL)
                {
                    Vec3 v0, v1, v2;
                    Vec3 * pv0 = &v0;
                    Vec3 * pv1 = &v1;
                    Vec3 * pv2 = &v2;
                    s32 sum = 0;
                    s32 shift = 0;
                    for (s32 k = 0; k < 2; k++)
                    {
                        u32 mask = *(volatile u32 *) (mesh + 8);
                        for (s32 b = 0; b < 6; b++)
                        {
                            sum += (mask >> shift++) & 1;
                            if (b == 5) break;
                        }
                    }
                    u8 * dl = *(u8 **) (mesh + 0x10) + 3;
                    s16 * posBase = *(s16 **) (*(u8 **) (mesh + 0x0c) + 0) + 2;
                    sum *= 2;
                    s32 i0 = *(u16 *) dl;
                    s32 i1 = *(u16 *) (dl + sum * 2);
                    s32 i2 = *(u16 *) (dl + sum);
                    s32 idx0 = i0 * 3;
                    s32 idx1 = i1 * 3;
                    s32 idx2 = i2 * 3;
                    u32 scale = ((u32 *) mapGetWork()->entries[0].vcdTable)[0x44 / 4];
                    set_gqr5(scale);

                    pv0->x = load_s16_q5(&posBase[idx0 + 0]);
                    pv0->y = load_s16_q5(&posBase[idx0 + 1]);
                    pv0->z = load_s16_q5(&posBase[idx0 + 2]);
                    pv1->x = load_s16_q5(&posBase[idx1 + 0]);
                    pv1->y = load_s16_q5(&posBase[idx1 + 1]);
                    pv1->z = load_s16_q5(&posBase[idx1 + 2]);
                    pv2->x = load_s16_q5(&posBase[idx2 + 0]);
                    pv2->y = load_s16_q5(&posBase[idx2 + 1]);
                    pv2->z = load_s16_q5(&posBase[idx2 + 2]);

                    PSMTXMultVec(mapObj->modelWorldMtx, pv0, pv0);
                    PSMTXMultVec(mapObj->modelWorldMtx, pv1, pv1);
                    PSMTXMultVec(mapObj->modelWorldMtx, pv2, pv2);

                    Vec3 e0, e1, e2;
                    PSVECSubtract(pv2, pv0, &e0);
                    PSVECSubtract(pv0, pv1, &e1);
                    PSVECSubtract(pv1, pv2, &e2);

                    PSVECCrossProduct(&e0, &e1, &wp->entries[wp->ent].dir);
                    PSVECNormalize(&wp->entries[wp->ent].dir, &wp->entries[wp->ent].dir);

                    if (wp->entries[wp->ent].dir.x != wp->entries[wp->ent].dir.x)
                    {
                        wp->entries[wp->ent].dir = (Vec3) { 0.0f, 0.0f, 1.0f };
                    }
                }
            }
            wp->ent++;
            names++;
        }
    }

    marioGetPtr();
    for (s32 i = 0; i < wp->ent; i++)
    {
        wp->entries[i].active = 1;
    }

    return EVT_RET_BLOCK_WEAK;
}

}
