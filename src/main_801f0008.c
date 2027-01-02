#include <common.h>

extern "C" {

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern u8 lbl_8033de80[];
extern s32 evtGetValue(void * evt, s32 expr);
extern void * evtNpcNameToPtr(void * evt, const char * name);
extern void * memset(void * dst, s32 val, u32 size);
extern s32 func_801d2304(void);
extern u8 * npcEntryFromSetupEnemy(s32 id, Vec3Local * pos, s32 tribeId, void * setup);
extern s32 marioCheck3d(void);
extern void npcFinishFlipInstant(u8 * npc);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 unk1, s32 unk2);
extern u8 * marioGetPtr(void);
extern void func_80099de8(s32 arg0, f32 * out0, f32 * x, f32 * y, f32 * z);
extern void func_80099dbc(s32 arg0, f32 x, f32 y, f32 z);

s32 func_801f0008(u8 * evt, s32 isFirstCall);

s32 func_801f0008(u8 * evt, s32 isFirstCall)
{
    u8 setup[0x60];
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * pSetup = setup;
    s32 arg0 = evtGetValue(evt, **(s32 **)(evt + 0x14));

    if (isFirstCall != 0)
    {
        Vec3Local pos;
        evtNpcNameToPtr(evt, (const char *)(lbl_8033de80 + 0x10c));
        pos.x = *(f32 *)(npc + 0x2a0);
        pos.y = *(f32 *)(npc + 0x2a4);
        pos.z = *(f32 *)(npc + 0x2a8);
        pos.y -= 40.0f;
        memset(pSetup, 0, 0x60);
        *(s32 *)(pSetup + 0x04) = 4000;
        *(s32 *)(pSetup + 0x08) = 4000;
        *(s32 *)(pSetup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(pSetup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(pSetup + 0x58) = 0x00ffffff;
        *(f32 *)(pSetup + 0x5c) = *(f32 *)(npc + 0x618);

        if (func_801d2304() <= 3)
        {
            return 2;
        }

        npc = npcEntryFromSetupEnemy(0, &pos, 0x67, pSetup);
        *(u8 **)(evt + 0x74) = npc;
        if (marioCheck3d() == 0)
        {
            *(s32 *)(npc + 0x2ec) = 0;
        }
        else
        {
            *(s32 *)(npc + 0x2ec) = 1;
        }
        npcFinishFlipInstant(npc);
        *(s32 *)(evt + 0x78) = *(s32 *)(npc + 0x390);
    }

    {
        s32 id = *(s32 *)(evt + 0x78);
        npc = *(u8 **)(evt + 0x74);
        if (id != 0)
        {
            if (evtCheckID(id) != 0)
            {
                return 0;
            }
            *(s32 *)(evt + 0x78) = 0;
        }
        if (*(s32 *)(evt + 0x78) == 0)
        {
            u8 * childEvt = evtEntry(npcGetScript(npc, 1), 0, 0x20);
            *(u8 **)(childEvt + 0x168) = npc;
            *(s32 *)(npc + 0x394) = *(s32 *)(childEvt + 0x158);
            *(s32 *)(npc + 0x42c) = 0;
            *(s32 *)(npc + 0x428) = 0;

            u8 * mario = marioGetPtr();
            Vec3Local mPos;
            f32 dummy;
            mPos.x = *(f32 *)(mario + 0x5c);
            mPos.y = *(f32 *)(mario + 0x60);
            mPos.z = *(f32 *)(mario + 0x64);
            func_80099de8(arg0, &dummy, &mPos.x, &mPos.y, &mPos.z);
            func_80099dbc(arg0, mPos.x, mPos.y, mPos.z);
            *(s32 *)(npc + 0x528) = arg0;
            return 2;
        }
    }

    return 0;
}

} // extern "C"
