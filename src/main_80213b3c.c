#include <common.h>
#include <spm/evtmgr.h>
#include <spm/system.h>
#include <wii/mtx.h>

typedef struct {
    u8 pad_00[0x48];
    f32 unk_48; // 0x48
    u8 pad_4c[0x10];
    Vec3 pos; // 0x5C
} Mario80213B3C;

typedef struct {
    u8 pad_00[0x158];
    s32 unk_158; // 0x158
} Cam80213B3C;

typedef struct {
    u8 pad_00[0x10];
    u32 flag10; // 0x10
    u8 pad_14[0xA0];
    f32 rotX; // 0xB4
    f32 rotY; // 0xB8
    f32 rotZ; // 0xBC
    u8 pad_c0[0x10];
    f32 unk_d0; // 0xD0
    u8 pad_d4[0x3C];
    u8 unk_110; // 0x110
    u8 pad_111[0x18F];
    Vec3 pos; // 0x2A0
    u8 pad_2ac[0x144];
    Vec3 vel; // 0x3F0
    u8 pad_3fc[0x0C];
    s32 unk_408; // 0x408
    s32 unk_40c; // 0x40C
    s32 unk_410; // 0x410
    u8 pad_414[0x30];
    f32 unk_444; // 0x444
    u8 pad_448[0xD8];
    Vec3 dir1; // 0x520
    Vec3 dir2; // 0x52C
    u8 pad_538[0x30];
    s32 unk_568; // 0x568
    u8 pad_56c[0x20];
    s32 unk_58c; // 0x58C
    s32 unk_590; // 0x590
} Npc80213B3C;

extern "C" {
Mario80213B3C * marioGetPtr(void);
Cam80213B3C * camGetPtr(s32 id);
s32 func_80176a10(void);
void func_80213f80(Vec3 * a, Vec3 * b, Vec3 * out, f32 maxAngle);
f32 PSVecMag(const Vec3 * v);
s32 func_80213b3c(EvtEntry * evt, bool isFirstCall);
}

s32 func_80213b3c(EvtEntry * evt, bool isFirstCall) {
    Npc80213B3C * npc = (Npc80213B3C *)evt->ownerNPC;
    Mario80213B3C * mario = marioGetPtr();

    if (isFirstCall) {
        Vec3 dir;
        *(s32 *)((u8 *)evt + 0x78) = 1;
        npc->unk_568 = 0;
        PSVECSubtract(&mario->pos, &npc->pos, &dir);
        if (PSVecMag(&dir) > 0.0f) {
            PSVECNormalize(&dir, &dir);
        } else {
            Vec3 fallback = { -1.0f, 0.0f, 0.0f };
            dir = fallback;
        }
        npc->dir1.x = npc->dir2.x = dir.x;
        npc->dir1.y = npc->dir2.y = dir.y;
        npc->dir1.z = npc->dir2.z = dir.z;
    }

    if (npc->unk_408 != 0) {
        npc->unk_568 = 1;
        return 2;
    }
    if (npc->unk_40c != 0) {
        npc->unk_568 = 2;
        return 2;
    }

    if (!(npc->flag10 & 0x10000000) && npc->unk_58c == 0 && npc->unk_590 == 0) {
        *(s32 *)((u8 *)evt + 0x78) = 0;
    }

    if (func_80176a10() == 0) {
        if ((0.0f == marioGetPtr()->unk_48 && (npc->flag10 & 0x10000000)) ||
            (npc->unk_58c != 0 && *(s32 *)((u8 *)evt + 0x78) == 0) ||
            (npc->unk_590 != 0 && *(s32 *)((u8 *)evt + 0x78) == 0)) {
            npc->unk_568 = 9;
            return 2;
        }
    }

    if (npc->unk_410 != 0) {
        npc->unk_568 = 10;
        return 2;
    }

    {
        Vec3 prevDir;
        Vec3 targetDir;
        prevDir.x = npc->dir1.x;
        prevDir.y = npc->dir1.y;
        prevDir.z = npc->dir1.z;
        PSVECSubtract(&mario->pos, &npc->pos, &targetDir);
        if (PSVecMag(&targetDir) > 0.0f) {
            PSVECNormalize(&targetDir, &targetDir);
            func_80213f80(&prevDir, &targetDir, &targetDir, 0.67f * (0.8f * (90.0f * npc->unk_444)));
        } else {
            Vec3 fallback = { npc->dir2.x, npc->dir2.y, npc->dir2.z };
            targetDir = fallback;
        }
        PSVECNormalize(&targetDir, &targetDir);

        npc->dir2.x = npc->dir1.x;
        npc->dir2.y = npc->dir1.y;
        npc->dir2.z = npc->dir1.z;
        f32 vx = 200.0f * (f32)(f64)(npc->dir1.x = targetDir.x);
        f32 vy = 200.0f * (f32)(f64)(npc->dir1.y = targetDir.y);
        f32 vz = 200.0f * (f32)(f64)(npc->dir1.z = targetDir.z);
        npc->vel.x += vx * npc->unk_444;
        npc->vel.y += vy * npc->unk_444;
        npc->vel.z += vz * npc->unk_444;
        npc->unk_d0 = reviseAngle(1800.0f * npc->unk_444 + npc->unk_d0);
    }

    npc->unk_110 = 1;
    npc->rotX = 0.0f;
    if (camGetPtr(5)->unk_158 == 1) {
        if (0.0f == npc->dir1.x && 0.0f == npc->dir1.y) {
            npc->rotZ = 0.0f;
        } else {
            npc->rotZ = angleABf(0.0f, 0.0f, npc->dir1.x, npc->dir1.y);
        }
        npc->rotY = 0.0f;
    } else {
        if (0.0f == npc->dir1.x && 0.0f == npc->dir1.y) {
            npc->rotZ = 0.0f;
        } else {
            npc->rotZ = angleABf(0.0f, 0.0f, npc->dir1.x, npc->dir1.y);
        }
        if (0.0f == npc->dir1.z && 0.0f == npc->dir1.y) {
            npc->rotY = 0.0f;
        } else if (0.0f == npc->dir1.x) {
            npc->rotY = 0.0f;
            npc->rotX = reviseAngle(-angleABf(0.0f, 0.0f, npc->dir1.z, npc->dir1.y));
        } else {
            npc->rotY = reviseAngle(-angleABf(0.0f, 0.0f, (f32)(npc->dir1.z * (npc->dir1.x / __fabs(npc->dir1.x))), npc->dir1.y));
        }
    }

    return 0;
}
