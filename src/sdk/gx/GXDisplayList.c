#include <gx_internal.h>

void *memcpy(void *dst, const void *src, u32 size);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 level);
void GXGetCPUFifo(GXFifoObj *fifo);
void GXSetCPUFifo(GXFifoObj *fifo);
void GXResetWriteGatherPipe(void);
u8 GXGetFifoWrap(const GXFifoObj *fifo);
u32 GXGetFifoCount(const GXFifoObj *fifo);

void GXBeginDisplayList(void *list, u32 size);
u32 GXEndDisplayList(void);
void GXCallDisplayList(const void *list, u32 nbytes);

static GXFifoObj DisplayListFifo;
static GXData __savedGXdata;
static GXFifoObj OldCPUFifo;

void GXBeginDisplayList(void *list, u32 size) {
    __GXFifoObj *CPUFifo = (__GXFifoObj *)&DisplayListFifo;

    if (gx->dirtyState) {
        __GXSetDirtyState();
    }

    if (gx->dlSaveContext) {
        memcpy(&__savedGXdata, gx, sizeof(GXData));
    }

    CPUFifo->base = (u8 *)list;
    CPUFifo->top = (u8 *)list + size - 4;
    CPUFifo->size = size;
    CPUFifo->count = 0;
    CPUFifo->rdPtr = list;
    CPUFifo->wrPtr = list;

    gx->inDispList = 1;

    GXGetCPUFifo(&OldCPUFifo);
    GXSetCPUFifo(&DisplayListFifo);
    GXResetWriteGatherPipe();
}

u32 GXEndDisplayList(void) {
    u8 ov;
    s32 enabled;
    u32 cpenable;

    GXGetCPUFifo(&DisplayListFifo);
    ov = GXGetFifoWrap(&DisplayListFifo);
    GXSetCPUFifo(&OldCPUFifo);

    if (gx->dlSaveContext) {
        enabled = OSDisableInterrupts();
        cpenable = gx->cpEnable;
        memcpy(gx, &__savedGXdata, sizeof(GXData));
        gx->cpEnable = cpenable;
        OSRestoreInterrupts(enabled);
    }

    gx->inDispList = 0;

    if (!ov) {
        return GXGetFifoCount(&DisplayListFifo);
    }

    return 0;
}

void GXCallDisplayList(const void *list, u32 nbytes) {
    if (gx->dirtyState) {
        __GXSetDirtyState();
    }

    if (*(u32 *)&gx->vNumNot == 0) {
        __GXSendFlushPrim();
    }

    GX_WRITE_U8(0x40);
    GX_WRITE_U32((u32)list);
    GX_WRITE_U32(nbytes);
}
