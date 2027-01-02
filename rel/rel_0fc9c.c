#define marioGetPtr _unused_marioGetPtr
#define camGetPtr _unused_camGetPtr
#define mapObjGetPos _unused_mapObjGetPos
#define spsndSFXOn_3D _unused_spsndSFXOn_3D
#define marioKeyOffChk _unused_marioKeyOffChk
#define marioCtrlOffChk _unused_marioCtrlOffChk
#define camCheck3d _unused_camCheck3d
#define marioCtrlOff _unused_marioCtrlOff
#define evtEntry _unused_evtEntry
#define evtCheckID _unused_evtCheckID
#define intplGetValue _unused_intplGetValue
#define marioCtrlOn _unused_marioCtrlOn
#define marioKeyOff _unused_marioKeyOff
#define PSVECAdd _unused_PSVECAdd
#define PSVECScale _unused_PSVECScale
#define marioTakeDamage _unused_marioTakeDamage
#define marioChgPose _unused_marioChgPose
#define marioKeyOn _unused_marioKeyOn

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

#undef marioGetPtr
#undef camGetPtr
#undef mapObjGetPos
#undef spsndSFXOn_3D
#undef marioKeyOffChk
#undef marioCtrlOffChk
#undef camCheck3d
#undef marioCtrlOff
#undef evtEntry
#undef evtCheckID
#undef intplGetValue
#undef marioCtrlOn
#undef marioKeyOff
#undef PSVECAdd
#undef PSVECScale
#undef marioTakeDamage
#undef marioChgPose
#undef marioKeyOn

extern "C" {

extern const f32 lbl_80cc23f0[];
extern const f32 lbl_80cc2400[];
extern EvtScriptCode lbl_80d73300[];

extern u8 * marioGetPtr(void);
extern u8 * camGetPtr(s32 id);
extern void func_80090270(const char * name, Vec3 * minPos, Vec3 * maxPos);
extern f32 func_801318f8(void);
extern void mapObjGetPos(const char * name, Vec3 * pos);
extern void spsndSFXOn_3D(const char * name, Vec3 * pos);
extern s32 marioKeyOffChk(void);
extern s32 marioCtrlOffChk(void);
extern s32 func_80146f0c(void);
extern s32 func_8012b090(void);
extern s32 func_80176a10(void);
extern s32 camCheck3d(s32 id);
extern void marioCtrlOff(void);
extern void func_80058404(void * unk, s32 val);
extern u8 * evtEntry(EvtScriptCode * script, s32 priority, u32 flags);
extern s32 func_8005869c(void * unk);
extern s32 evtCheckID(s32 id);
extern f32 intplGetValue(s32 mode, f32 start, f32 end, s32 frame, s32 duration);
extern f32 func_801318bc(void);
extern void marioCtrlOn(void);
extern void marioKeyOff(void);
extern void PSVECAdd(Vec3 * a, Vec3 * b, Vec3 * ab);
extern void PSVECScale(Vec3 * src, Vec3 * dst, f32 scale);
extern void marioTakeDamage(Vec3 * pos, s32 dmg, s32 flags);
extern void marioChgPose(const char * pose);
extern void marioKeyOn(void);
extern void func_801502bc(void);

s32 func_80c55598(EvtEntry * entry, bool isFirstCall);

s32 func_80c55598(EvtEntry * entry, bool isFirstCall)
{
    const char * mapObjName = (const char *)evtGetValue(entry, entry->pCurData[0]);
    u8 * mario = marioGetPtr();
    u8 * cam = camGetPtr(5);
    Vec3 marioPos;
    Vec3 objPos;
    Vec3 minPos;
    Vec3 maxPos;

    func_80090270(mapObjName, &minPos, &maxPos);
    marioPos.x = *(f32 *)(mario + 0x5c);
    marioPos.y = *(f32 *)(mario + 0x60);
    marioPos.z = *(f32 *)(mario + 0x64);
    marioPos.y += func_801318f8() / 2.0f;

    if (isFirstCall)
    {
        *(s32 *)((u8 *)entry + 0x74) = 0;
        *(s32 *)((u8 *)entry + 0x78) = 0;
        mapObjGetPos(mapObjName, &objPos);
        spsndSFXOn_3D("SFX_MAP_UZUMAKI1", &objPos);
    }

    switch (*(s32 *)((u8 *)entry + 0x74))
    {
        case 0:
            if (marioKeyOffChk() != 0)
            {
                break;
            }
            if (marioCtrlOffChk() != 0)
            {
                break;
            }
            if (*(f32 *)(mario + 0x48) > 0.0f)
            {
                break;
            }
            if (func_80146f0c() == 0)
            {
                break;
            }
            if (func_8012b090() == 0)
            {
                break;
            }
            if (func_80176a10() != 0)
            {
                break;
            }
            if (camCheck3d(5) == 0)
            {
                if (minPos.x > marioPos.x || maxPos.x < marioPos.x || minPos.y > marioPos.y || maxPos.y < marioPos.y)
                {
                    break;
                }
            }
            else
            {
                if (minPos.x > marioPos.x || maxPos.x < marioPos.x || minPos.y > marioPos.y || maxPos.y < marioPos.y ||
                    minPos.z > marioPos.z || maxPos.z < marioPos.z)
                {
                    break;
                }
            }
            marioCtrlOff();
            *(s32 *)((u8 *)entry + 0x78) = 0;
            *(s32 *)((u8 *)entry + 0x74) += 1;
            spsndSFXOn_3D("SFX_MAP_UZUMAKI_ROLL2", (Vec3 *)(mario + 0x5c));
            func_80058404(*(void **)(mario + 0x120), 1);
            *(u32 *)(mario + 0x8) |= 0x200;
            *(s32 *)((u8 *)entry + 0x7c) = *(s32 *)(evtEntry(lbl_80d73300, 0, 0x20) + 0x158);
            break;

        case 1:
            if (func_8005869c(*(void **)(mario + 0x120)) == 0)
            {
                break;
            }
            if (evtCheckID(*(s32 *)((u8 *)entry + 0x7c)) != 0)
            {
                break;
            }
            *(u32 *)(mario + 0x8) &= ~0x200;
            *(f32 *)(cam + 0x84) = intplGetValue(0, 0.0f, 720.0f, *(s32 *)((u8 *)entry + 0x78), 120);
            *(f32 *)(mario + 0xb8) = intplGetValue(0, 0.0f, 1800.0f, *(s32 *)((u8 *)entry + 0x78), 120);
            *(f32 *)(mario + 0xa8) = func_801318bc() / 2.0f;
            *(s32 *)((u8 *)entry + 0x78) += 1;
            if (*(s32 *)((u8 *)entry + 0x78) > 120)
            {
                *(s32 *)((u8 *)entry + 0x78) = 0;
                *(s32 *)((u8 *)entry + 0x74) += 1;
                marioCtrlOn();
                marioKeyOff();
                if (func_8012b090() != 0)
                {
                    PSVECAdd(&minPos, &maxPos, &marioPos);
                    PSVECScale(&marioPos, &marioPos, 0.5f);
                    marioTakeDamage(&marioPos, 5, 0);
                }
                marioChgPose("D_2");
                *(u32 *)(mario + 0x8) |= 2;
            }
            break;

        case 2:
            *(f32 *)(mario + 0xb8) = intplGetValue(4, 0.0f, 1800.0f, *(s32 *)((u8 *)entry + 0x78), 120);
            *(f32 *)(mario + 0xa4) = lbl_80cc23f0[*(s8 *)(mario + 0x38)];
            *(f32 *)(mario + 0xa8) = func_801318bc() / 2.0f + lbl_80cc2400[*(s8 *)(mario + 0x38)];
            *(s32 *)((u8 *)entry + 0x78) += 1;
            if (*(s32 *)((u8 *)entry + 0x78) > 120)
            {
                *(s32 *)((u8 *)entry + 0x78) = 0;
                *(s32 *)((u8 *)entry + 0x74) += 1;
            }
            break;

        case 3:
            marioKeyOn();
            *(s32 *)((u8 *)entry + 0x74) = 0;
            *(f32 *)(mario + 0xa4) = 0.0f;
            *(f32 *)(mario + 0xa8) = 0.0f;
            *(u32 *)(mario + 0x8) &= ~0x100;
            func_801502bc();
            *(u32 *)(mario + 0x8) &= ~0x2;
            marioChgPose("O_2B");
            break;
    }

    return 0;
}

}
