#include <common.h>
#include <wii/mtx.h>

extern "C" {

typedef struct Npc8022D2FC {
    u8 pad_00[0x2a0];
    Vec3 pos;        // 0x2a0
    u8 pad_2ac[0x3b4 - 0x2ac];
    f32 angle;       // 0x3b4
    u8 pad_3b8[0x3f0 - 0x3b8];
    Vec3 vel;        // 0x3f0
    u8 pad_3fc[0x444 - 0x3fc];
    f32 dt;          // 0x444
    u8 pad_448[0x510 - 0x448];
    s32 type;        // 0x510
    u8 pad_514[0x524 - 0x514];
    f32 spinAngle;   // 0x524
} Npc8022D2FC;

typedef struct Evt8022D2FC {
    u8 pad_00[0x74];
    Vec3 speed;      // 0x74
    u8 pad_80[0x168 - 0x80];
    Npc8022D2FC * npc; // 0x168
} Evt8022D2FC;

extern f32 func_801c38a4(Npc8022D2FC * npc);
extern f32 func_801c38b4(Npc8022D2FC * npc);
extern void spsndSFXOn_3D(const char * name, Vec3 * pos);
extern f32 reviseAngle(f32 angle);
extern f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);

#define SFX_PAD_285 \
    "01234567890123456789012345678901234567890123456789" \
    "01234567890123456789012345678901234567890123456789" \
    "01234567890123456789012345678901234567890123456789" \
    "01234567890123456789012345678901234567890123456789" \
    "01234567890123456789012345678901234567890123456789" \
    "01234567890123456789012345678901234"
#define SFX_HANEKAERI ((SFX_PAD_285 "\0SFX_BS_HANA_CUTTER_HANEKAERI1") + 0x11e)

s32 func_8022d2fc(Evt8022D2FC * evt, s32 isFirstCall);

s32 func_8022d2fc(Evt8022D2FC * evt, s32 isFirstCall) {
    Npc8022D2FC * npc = evt->npc;

    if (isFirstCall != 0) {
        switch (npc->type) {
            case 2:
                evt->speed.x = 60.0f;
                evt->speed.y = 90.0f;
                evt->speed.z = 60.0f;
                break;
            case 3:
                evt->speed.x = -60.0f;
                evt->speed.y = -90.0f;
                evt->speed.z = 60.0f;
                break;
            case 4:
                evt->speed.x = -90.0f;
                evt->speed.y = 135.0f;
                evt->speed.z = -90.0f;
                break;
        }
    }

    if (npc->pos.x < -300.0f + 0.5f * func_801c38a4(npc) && evt->speed.x < 0.0f) {
        evt->speed.x = -1.0f * evt->speed.x;
        spsndSFXOn_3D(SFX_HANEKAERI, &npc->pos);
    }
    if (npc->pos.x > 300.0f - 0.5f * func_801c38a4(npc) && evt->speed.x > 0.0f) {
        evt->speed.x = -1.0f * evt->speed.x;
        spsndSFXOn_3D(SFX_HANEKAERI, &npc->pos);
    }
    if (npc->pos.y > 200.0f - 0.5f * func_801c38b4(npc) && evt->speed.y > 0.0f) {
        evt->speed.y = -1.0f * evt->speed.y;
        spsndSFXOn_3D(SFX_HANEKAERI, &npc->pos);
    }
    if (npc->pos.y <= 1.0f && evt->speed.y < 0.0f) {
        evt->speed.y = -1.0f * evt->speed.y;
        spsndSFXOn_3D(SFX_HANEKAERI, &npc->pos);
    }
    if (npc->pos.z < -75.0f && evt->speed.z < 0.0f) {
        evt->speed.z = -1.0f * evt->speed.z;
        spsndSFXOn_3D(SFX_HANEKAERI, &npc->pos);
    }
    if (npc->pos.z > 75.0f && evt->speed.z > 0.0f) {
        evt->speed.z = -1.0f * evt->speed.z;
        spsndSFXOn_3D(SFX_HANEKAERI, &npc->pos);
    }

    npc->spinAngle = reviseAngle(npc->spinAngle - 1080.0f * npc->dt);

    npc->vel.x += evt->speed.x * npc->dt;
    npc->vel.y += evt->speed.y * npc->dt;
    npc->vel.z += evt->speed.z * npc->dt;

    npc->angle = angleABf(0.0f, 0.0f, evt->speed.x, evt->speed.z);

    return 0;
}

}
