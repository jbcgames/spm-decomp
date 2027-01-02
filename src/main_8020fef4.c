#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern u8 *lbl_805aea00;

extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *, s32);
extern u8 *animPoseGetAnimPosePtr(s32);
extern void *memset(void *, s32, u32);
extern void func_80252b08(s32, f32, f32, f32);
extern u8 *npcEntryFromSetupEnemy(s32, Vec *, s32, void *);
extern void spsndSFXOn_3D(const char *, Vec *);
extern void func_801ca2d8(u8 *);
extern f32 angleABf(f32, f32, f32, f32);
extern u8 *camGetPtr(s32);
extern s32 evtCheckID(s32);
extern void *npcGetScript(u8 *, s32);
extern u8 *evtEntry(void *, s32, s32);

s32 func_8020fef4(u8 *evt, s32 isFirst);

s32 func_8020fef4(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 i;
    s32 done;

    marioGetPtr();

    if (isFirst) {
        for (i = 0; i < 2; i++) {
            u8 *part = npcGetPartById(npc, 1);
            u8 *ap = animPoseGetAnimPosePtr(*(s32 *)(part + 0x54));
            Vec *verts = *(Vec **)(*(u8 **)(ap + 0x174));
            Vec pos;
            u8 setup[0x60];
            Vec dir;
            u8 *b;

            if (i > 0) {
                pos = verts[*(s32 *)(lbl_805aea00 + 0x18)];
            } else {
                pos = verts[*(s32 *)(lbl_805aea00 + 0x1c)];
            }

            memset(setup, 0, 0x60);
            *(s32 *)(setup + 4) = 4000;
            *(s32 *)(setup + 8) = 4000;
            *(s32 *)(setup + 0x50) = *(s32 *)(npc + 0x508);
            *(s32 *)(setup + 0x54) = *(s32 *)(npc + 0x2ec);
            *(s32 *)(setup + 0x58) = 4;
            *(s32 *)(setup + 0x5c) = *(s32 *)(npc + 0x618);

            dir.x = (f32)*(s32 *)(npc + 0x508);
            dir.y = 0.0f;
            dir.z = 0.0f;
            if ((*(s32 *)(npc + 0x508) > 0 && dir.x < 0.0f) || (*(s32 *)(npc + 0x508) < 0 && dir.x > 0.0f)) {
                return 2;
            }

            func_80252b08(0, pos.x, pos.y, pos.z);
            b = npcEntryFromSetupEnemy(0, &pos, 0x198, setup);
            if (i > 0) {
                *(u8 **)(evt + 0x74) = b;
                *(s32 *)(evt + 0x78) = *(s32 *)(b + 0x390);
            } else {
                *(u8 **)(evt + 0x7c) = b;
                *(s32 *)(evt + 0x80) = *(s32 *)(b + 0x390);
                spsndSFXOn_3D("SFX_BS_LRB_EYE_BEAM_SHORT1", (Vec *)(b + 0x2a0));
            }

            *(s32 *)(b + 0x510) = *(s32 *)(npc + 0);
            *(f32 *)(b + 0x514) = 180.0f;
            *(Vec *)(b + 0x518) = dir;
            *(u32 *)(b + 0x88) |= 0x40;
            *(s32 *)(b + 0x508) = 1;
            func_801ca2d8(b);
            *(u32 *)(b + 8) |= 0x20000000;
            *(s32 *)(b + 0x110) = 1;
            *(f32 *)(b + 0xb4) = 0.0f;
            *(f32 *)(b + 0xbc) = 90.0f + angleABf(0.0f, 0.0f, dir.x, dir.y);
            if (*(s32 *)(camGetPtr(5) + 0x158) == 1) {
                *(f32 *)(b + 0xb8) = 0.0f;
            } else {
                *(f32 *)(b + 0xb8) = angleABf(0.0f, 0.0f, dir.z, dir.y);
            }
        }
    }

    done = 1;
    for (i = 0; i < 2; i++) {
        u8 *b;
        s32 id;
        if (i > 0) {
            b = *(u8 **)(evt + 0x74);
            id = *(s32 *)(evt + 0x78);
        } else {
            b = *(u8 **)(evt + 0x7c);
            id = *(s32 *)(evt + 0x80);
        }
        if (id != 0) {
            if (evtCheckID(id)) {
                done = 0;
                break;
            } else {
                u8 *e;
                if (i > 0) {
                    *(s32 *)(evt + 0x78) = 0;
                } else {
                    *(s32 *)(evt + 0x80) = 0;
                }
                e = evtEntry(npcGetScript(b, 1), 0, 0x20);
                *(u8 **)(e + 0x168) = b;
                *(s32 *)(b + 0x394) = *(s32 *)(e + 0x158);
                *(s32 *)(b + 0x42c) = 0;
                *(s32 *)(b + 0x428) = 0;
            }
        }
    }

    return done ? 2 : 0;
}

}
