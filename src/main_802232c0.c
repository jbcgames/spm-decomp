#include <common.h>

extern "C" {

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern const char lbl_80342c00[];
extern void * marioGetPtr(void);
extern s32 evtGetValue(u8 * evt, s32 expr);
extern void * memset(void * dst, s32 val, u32 size);
extern f32 func_801c38b4(u8 * npc);
extern u8 * npcEntryFromSetupEnemy(s32 id, Vec3Local * pos, s32 tribeId, void * setup);
extern s32 func_800af52c(s32 a, f32 x, f32 y, f32 z);
extern u8 * npcGetPartById(u8 * npc, s32 id);
extern s32 spsndSFXOn_3D(const char * name, void * pos);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(u8 * npc, s32 idx);
extern u8 * evtEntry(void * script, s32 a, s32 b);

s32 func_802232c0(u8 * evt, s32 isFirstCall);

s32 func_802232c0(u8 * evt, s32 isFirstCall)
{
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * child;
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 setup[0x60];
    u8 * pSetup = setup;

    marioGetPtr();
    s32 arg0 = evtGetValue(evt, args[0]);

    if (isFirstCall != 0)
    {
        Vec3Local pos;
        pos.x = *(f32 *)(npc + 0x2a0);
        pos.y = *(f32 *)(npc + 0x2a4);
        pos.z = *(f32 *)(npc + 0x2a8);

        memset(pSetup, 0, sizeof(setup));
        *(s32 *)(pSetup + 0x04) = 4000;
        *(s32 *)(pSetup + 0x08) = 4000;
        *(s32 *)(pSetup + 0x50) = *(s32 *)(npc + 0x508);
        *(s32 *)(pSetup + 0x54) = *(s32 *)(npc + 0x2ec);
        *(s32 *)(pSetup + 0x58) = 4;

        s32 tribeId;
        if (*(s32 *)(npc + 0x49c) == 0x73)
        {
            tribeId = 0xda;
        }
        else if (*(s32 *)(npc + 0x49c) == 0x75)
        {
            tribeId = 0x12f;
        }
        else
        {
            tribeId = 0x160;
        }

        pos.y += 0.4f * func_801c38b4(npc);
        child = npcEntryFromSetupEnemy(0, &pos, tribeId, pSetup);
        *(u8 **)(evt + 0x74) = child;
        *(s32 *)(evt + 0x78) = *(s32 *)(child + 0x390);

        switch (arg0)
        {
            case 0:
            case 1:
                *(f32 *)(child + 0x2a8) += 2.0f;
                break;
            case 2:
            case 3:
                *(f32 *)(child + 0x2a0) -= 2.0f;
                break;
        }

        *(f32 *)(child + 0x2a4) += 10.0f;
        *(s32 *)(child + 0x510) = func_800af52c(0, *(f32 *)(child + 0x2a0), *(f32 *)(child + 0x2a4), *(f32 *)(child + 0x2a8));
        u8 * part = npcGetPartById(child, 1);
        *(f32 *)(child + 0x518) = *(f32 *)(part + 0x3c);
        *(f32 *)(child + 0x51c) = *(f32 *)(part + 0x40);
        *(s32 *)(child + 0x520) = 1;
        *(s32 *)(child + 0x524) = spsndSFXOn_3D(lbl_80342c00, child + 0x2a0);
    }

    {
        s32 id = *(s32 *)(evt + 0x78);
        child = *(u8 **)(evt + 0x74);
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
            u8 * e = evtEntry(npcGetScript(child, 1), 0, 0x20);
            *(u8 **)(e + 0x168) = child;
            *(s32 *)(child + 0x394) = *(s32 *)(e + 0x158);
            *(s32 *)(child + 0x42c) = 0;
            *(s32 *)(child + 0x428) = 0;
            return 2;
        }
    }

    return 0;
}

} // extern "C"
