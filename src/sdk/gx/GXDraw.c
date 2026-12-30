#include <common.h>
#include <gx_internal.h>

extern double sin(double x);
extern double cos(double x);
extern void GXGetVtxDesc(u32 attr, u32 *type);
extern void GXGetVtxDescv(GXVtxDescList *attrPtr);
extern void GXGetVtxAttrFmtv(u32 vtxfmt, GXVtxAttrFmtList *list);
extern void GXClearVtxDesc(void);
extern void GXSetVtxDesc(u32 attr, u32 type);
extern void GXSetVtxAttrFmt(u32 vtxfmt, u32 attr, u32 cnt, u32 type, u8 frac);
extern void GXSetVtxDescv(const GXVtxDescList *attrPtr);
extern void GXSetVtxAttrFmtv(u32 vtxfmt, const GXVtxAttrFmtList *list);
extern void GXBegin(u8 type, u32 vtxfmt, u16 nverts);

static GXVtxDescList vtxDesc[27];
static GXVtxAttrFmtList vtxAttrFmt[27];

void GXDrawSphere(u8 numMajor, u8 numMinor);
void GXDrawCubeFace(f32 nx, f32 ny, f32 nz, f32 sx, f32 sy, f32 sz, f32 tx, f32 ty, f32 tz, u32 nbt, u32 tex);
void GXDrawCube(void);

#define GXPosition3f32(x, y, z) do { GXWGFifo.f32 = (x); GXWGFifo.f32 = (y); GXWGFifo.f32 = (z); } while (0)
#define GXNormal3f32(x, y, z)   do { GXWGFifo.f32 = (x); GXWGFifo.f32 = (y); GXWGFifo.f32 = (z); } while (0)
#define GXTexCoord2f32(s, t)    do { GXWGFifo.f32 = (s); GXWGFifo.f32 = (t); } while (0)
#define GXTexCoord2u8(s, t)     do { GXWGFifo.u8 = (s); GXWGFifo.u8 = (t); } while (0)

void GXDrawSphere(u8 numMajor, u8 numMinor) {
    u32 tex;
    f32 majorStep;
    f32 minorStep;
    f32 radius;
    s32 i;
    s32 j;
    f32 a0;
    f32 a1;
    f32 r0;
    f32 r1;
    f32 z0;
    f32 z1;
    f32 b;
    f32 c;
    f32 s;
    f32 x;
    f32 y;

    radius = 1.0f;
    majorStep = 3.1415927f / (f32)numMajor;
    minorStep = 6.2831855f / (f32)numMinor;

    GXGetVtxDesc(13, &tex);
    GXGetVtxDescv(vtxDesc);
    GXGetVtxAttrFmtv(3, vtxAttrFmt);

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(10, 1);
    GXSetVtxAttrFmt(3, 9, 1, 4, 0);
    GXSetVtxAttrFmt(3, 10, 0, 4, 0);

    if (tex != 0) {
        GXSetVtxDesc(13, 1);
        GXSetVtxAttrFmt(3, 13, 1, 4, 0);
    }

    for (i = 0; i < (s32)numMajor; i++) {
        a0 = (f32)i * majorStep;
        a1 = a0 + majorStep;
        r0 = radius * (f32)sin(a0);
        r1 = radius * (f32)sin(a1);
        z0 = radius * (f32)cos(a0);
        z1 = radius * (f32)cos(a1);

        GXBegin(0x98, 3, (u16)((numMinor + 1) * 2));
        for (j = 0; j <= (s32)numMinor; j++) {
            b = (f32)j * minorStep;
            c = (f32)cos(b);
            s = (f32)sin(b);

            x = c * r1;
            y = s * r1;
            GXPosition3f32(x, y, z1);
            GXNormal3f32(x / radius, y / radius, z1 / radius);
            if (tex != 0) {
                GXTexCoord2f32((f32)j / (f32)numMinor, (f32)(i + 1) / (f32)numMajor);
            }

            x = c * r0;
            y = s * r0;
            GXPosition3f32(x, y, z0);
            GXNormal3f32(x / radius, y / radius, z0 / radius);
            if (tex != 0) {
                GXTexCoord2f32((f32)j / (f32)numMinor, (f32)i / (f32)numMajor);
            }
        }
    }

    GXSetVtxDescv(vtxDesc);
    GXSetVtxAttrFmtv(3, vtxAttrFmt);
}

void GXDrawCubeFace(f32 nx, f32 ny, f32 nz, f32 sx, f32 sy, f32 sz, f32 tx, f32 ty, f32 tz, u32 nbt, u32 tex) {
    GXPosition3f32(0.5f * (nx + sx + tx), 0.5f * (ny + sy + ty), 0.5f * (nz + sz + tz));
    GXNormal3f32(nx, ny, nz);
    if (nbt != 0) {
        GXNormal3f32(sx, sy, sz);
        GXNormal3f32(tx, ty, tz);
    }
    if (tex != 0) {
        GXTexCoord2u8(1, 1);
    }

    GXPosition3f32(0.5f * (nx - sx + tx), 0.5f * (ny - sy + ty), 0.5f * (nz - sz + tz));
    GXNormal3f32(nx, ny, nz);
    if (nbt != 0) {
        GXNormal3f32(sx, sy, sz);
        GXNormal3f32(tx, ty, tz);
    }
    if (tex != 0) {
        GXTexCoord2u8(0, 1);
    }

    GXPosition3f32(0.5f * (nx - sx - tx), 0.5f * (ny - sy - ty), 0.5f * (nz - sz - tz));
    GXNormal3f32(nx, ny, nz);
    if (nbt != 0) {
        GXNormal3f32(sx, sy, sz);
        GXNormal3f32(tx, ty, tz);
    }
    if (tex != 0) {
        GXTexCoord2u8(0, 0);
    }

    GXPosition3f32(0.5f * (nx + sx - tx), 0.5f * (ny + sy - ty), 0.5f * (nz + sz - tz));
    GXNormal3f32(nx, ny, nz);
    if (nbt != 0) {
        GXNormal3f32(sx, sy, sz);
        GXNormal3f32(tx, ty, tz);
    }
    if (tex != 0) {
        GXTexCoord2u8(1, 0);
    }
}

void GXDrawCube(void) {
    u32 nbt;
    u32 tex;

    GXGetVtxDesc(25, &nbt);
    GXGetVtxDesc(13, &tex);
    GXGetVtxDescv(vtxDesc);
    GXGetVtxAttrFmtv(3, vtxAttrFmt);

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(10, 1);
    GXSetVtxAttrFmt(3, 9, 1, 4, 0);
    GXSetVtxAttrFmt(3, 10, 0, 4, 0);

    if (nbt != 0) {
        GXSetVtxDesc(25, 1);
        GXSetVtxAttrFmt(3, 25, 1, 4, 0);
    }
    if (tex != 0) {
        GXSetVtxDesc(13, 1);
        GXSetVtxAttrFmt(3, 13, 1, 1, 0);
    }

    GXBegin(0x80, 3, 24);
    GXDrawCubeFace(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, nbt, tex);
    GXDrawCubeFace(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f, nbt, tex);
    GXDrawCubeFace(0.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, nbt, tex);
    GXDrawCubeFace(0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f, nbt, tex);
    GXDrawCubeFace(0.0f, 0.0f, -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, nbt, tex);
    GXDrawCubeFace(0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, nbt, tex);

    GXSetVtxDescv(vtxDesc);
    GXSetVtxAttrFmtv(3, vtxAttrFmt);
}
