#include <common.h>

typedef struct GXTexObj {
    u32 dummy[8];
} GXTexObj;

typedef struct TPLHeader {
    u16 height;
    u16 width;
    u32 format;
    void *data;
    s32 wrapS;
    s32 wrapT;
    s32 minFilter;
    s32 magFilter;
    f32 LODBias;
    u8 edgeLODEnable;
    u8 minLOD;
    u8 maxLOD;
    u8 unpacked;
} TPLHeader;

typedef struct TPLClutHeader {
    u16 numEntries;
    u8 unpacked;
    u8 pad8;
    s32 format;
    void *data;
} TPLClutHeader;

typedef struct TPLDescriptor {
    TPLHeader *textureHeader;
    TPLClutHeader *CLUTHeader;
} TPLDescriptor;

typedef struct TPLPalette {
    u32 versionNumber;
    u32 numDescriptors;
    TPLDescriptor *descriptorArray;
} TPLPalette;

extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void GXInitTexObj(GXTexObj *obj, void *image_ptr, u16 width, u16 height,
                         u32 format, s32 wrap_s, s32 wrap_t, u8 mipmap);
extern void GXInitTexObjLOD(GXTexObj *obj, s32 min_filt, s32 mag_filt,
                            f32 min_lod, f32 max_lod, f32 lod_bias,
                            u8 bias_clamp, u8 do_edge_lod, s32 max_aniso);

void TPLBind(TPLPalette *pal);
TPLDescriptor *TPLGet(TPLPalette *pal, u32 id);
void TPLGetGXTexObjFromPalette(TPLPalette *pal, GXTexObj *to, u32 id);

void TPLBind(TPLPalette *pal) {
    u16 i;

    if (pal->versionNumber != 0x0020AF30) {
        OSPanic("TPL.c", 25, "invalid version number for texture palette");
    }

    pal->descriptorArray = (TPLDescriptor *)((u32)pal->descriptorArray + (u32)pal);

    for (i = 0; i < pal->numDescriptors; i++) {
        if (pal->descriptorArray[i].textureHeader != NULL) {
            pal->descriptorArray[i].textureHeader =
                (TPLHeader *)((u32)pal + (u32)pal->descriptorArray[i].textureHeader);
            if (!pal->descriptorArray[i].textureHeader->unpacked) {
                pal->descriptorArray[i].textureHeader->data =
                    (void *)((u32)pal + (u32)pal->descriptorArray[i].textureHeader->data);
                pal->descriptorArray[i].textureHeader->unpacked = 1;
            }
        }
        if (pal->descriptorArray[i].CLUTHeader != NULL) {
            pal->descriptorArray[i].CLUTHeader =
                (TPLClutHeader *)((u32)pal + (u32)pal->descriptorArray[i].CLUTHeader);
            if (!pal->descriptorArray[i].CLUTHeader->unpacked) {
                pal->descriptorArray[i].CLUTHeader->data =
                    (void *)((u32)pal + (u32)pal->descriptorArray[i].CLUTHeader->data);
                pal->descriptorArray[i].CLUTHeader->unpacked = 1;
            }
        }
    }
}

TPLDescriptor *TPLGet(TPLPalette *pal, u32 id) {
    id %= pal->numDescriptors;
    return &pal->descriptorArray[id];
}

void TPLGetGXTexObjFromPalette(TPLPalette *pal, GXTexObj *to, u32 id) {
    TPLDescriptor *tdp = TPLGet(pal, id);
    u8 mipMap = (u8)(tdp->textureHeader->minLOD != tdp->textureHeader->maxLOD);

    GXInitTexObj(to, tdp->textureHeader->data, tdp->textureHeader->width,
                 tdp->textureHeader->height, tdp->textureHeader->format,
                 tdp->textureHeader->wrapS, tdp->textureHeader->wrapT, mipMap);
    GXInitTexObjLOD(to, tdp->textureHeader->minFilter, tdp->textureHeader->magFilter,
                    (f32)tdp->textureHeader->minLOD, (f32)tdp->textureHeader->maxLOD,
                    tdp->textureHeader->LODBias, 0, tdp->textureHeader->edgeLODEnable, 0);
}
