#include <common.h>

extern "C" {
typedef struct { u8 r, g, b, a; } GXColor;
typedef struct { f32 x, y, z; } Vec;
typedef float Mtx34[3][4];
void PSMTXTrans(Mtx34, f32, f32, f32);
void PSMTXScale(Mtx34, f32, f32, f32);
void PSMTXRotRad(Mtx34, char, f32);
void PSMTXConcat(const Mtx34, const Mtx34, Mtx34);
void PSMTXMultVecSR(const Mtx34, const Vec*, Vec*);
f32 PSVECDotProduct(const Vec*, const Vec*);
void PSVECCrossProduct(const Vec*, const Vec*, Vec*);
void PSVECSubtract(const Vec*, const Vec*, Vec*);

f64 sqrt(f64);

void func_8020cc30(u8* tri);

void func_8020cc30(u8* tri) {
    f32 minX = *(f32*)(tri + 0x0);
    f32 minY = *(f32*)(tri + 0x4);
    f32 minZ = *(f32*)(tri + 0x8);
    f32 maxX = minX;
    f32 maxY = minY;
    f32 maxZ = minZ;

    if (*(f32*)(tri + 0xc) < minX) minX = *(f32*)(tri + 0xc);
    if (*(f32*)(tri + 0x18) < minX) minX = *(f32*)(tri + 0x18);
    if (*(f32*)(tri + 0x10) < minY) minY = *(f32*)(tri + 0x10);
    if (*(f32*)(tri + 0x1c) < minY) minY = *(f32*)(tri + 0x1c);
    if (*(f32*)(tri + 0x14) < minZ) minZ = *(f32*)(tri + 0x14);
    if (*(f32*)(tri + 0x20) < minZ) minZ = *(f32*)(tri + 0x20);

    if (*(f32*)(tri + 0xc) > maxX) maxX = *(f32*)(tri + 0xc);
    if (*(f32*)(tri + 0x18) > maxX) maxX = *(f32*)(tri + 0x18);
    if (*(f32*)(tri + 0x10) > maxY) maxY = *(f32*)(tri + 0x10);
    if (*(f32*)(tri + 0x1c) > maxY) maxY = *(f32*)(tri + 0x1c);
    if (*(f32*)(tri + 0x14) > maxZ) maxZ = *(f32*)(tri + 0x14);
    if (*(f32*)(tri + 0x20) > maxZ) maxZ = *(f32*)(tri + 0x20);

    f32 cx = (minX + maxX) * 0.5f;
    f32 cy = (minY + maxY) * 0.5f;
    f32 cz = (minZ + maxZ) * 0.5f;
    *(f32*)(tri + 0x38) = cx;
    *(f32*)(tri + 0x3c) = cy;
    *(f32*)(tri + 0x40) = cz;

    f32 dx = cx - *(f32*)(tri + 0x0);
    f32 dy = cy - *(f32*)(tri + 0x4);
    f32 dz = cz - *(f32*)(tri + 0x8);
    f32 r = (f32)sqrt(dx * dx + dy * dy + dz * dz);

    dx = *(f32*)(tri + 0x38) - *(f32*)(tri + 0xc);
    dy = *(f32*)(tri + 0x3c) - *(f32*)(tri + 0x10);
    dz = *(f32*)(tri + 0x40) - *(f32*)(tri + 0x14);
    if ((f32)sqrt(dx * dx + dy * dy + dz * dz) > r) {
        dx = *(f32*)(tri + 0x38) - *(f32*)(tri + 0xc);
        dy = *(f32*)(tri + 0x3c) - *(f32*)(tri + 0x10);
        dz = *(f32*)(tri + 0x40) - *(f32*)(tri + 0x14);
        r = (f32)sqrt(dx * dx + dy * dy + dz * dz);
    }

    dx = *(f32*)(tri + 0x38) - *(f32*)(tri + 0x18);
    dy = *(f32*)(tri + 0x3c) - *(f32*)(tri + 0x1c);
    dz = *(f32*)(tri + 0x40) - *(f32*)(tri + 0x20);
    if ((f32)sqrt(dx * dx + dy * dy + dz * dz) > r) {
        dx = *(f32*)(tri + 0x38) - *(f32*)(tri + 0x18);
        dy = *(f32*)(tri + 0x3c) - *(f32*)(tri + 0x1c);
        dz = *(f32*)(tri + 0x40) - *(f32*)(tri + 0x20);
        r = (f32)sqrt(dx * dx + dy * dy + dz * dz);
    }

    *(f32*)(tri + 0x34) = r;
}
}
