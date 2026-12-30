#include <common.h>

typedef struct MEMLink {
    void *prevObject;
    void *nextObject;
} MEMLink;

typedef struct MEMList {
    void *headObject;
    void *tailObject;
    u16 numObjects;
    u16 offset;
} MEMList;

typedef struct OSMutex {
    u8 raw[0x18];
} OSMutex;

typedef struct MEMiHeapHead {
    u32 signature;
    MEMLink link;
    MEMList childList;
    void *heapStart;
    void *heapEnd;
    OSMutex mutex;
    union {
        u32 val;
        struct {
            u32 _reserved : 24;
            u32 optFlag : 8;
        } fields;
    } attribute;
} MEMiHeapHead;

typedef struct MEMiFrmHeapState {
    u32 tagName;
    void *headAllocator;
    void *tailAllocator;
    struct MEMiFrmHeapState *pPrevState;
} MEMiFrmHeapState;

typedef struct MEMiFrmHeapHead {
    void *headAllocator;
    void *tailAllocator;
    MEMiFrmHeapState *pState;
} MEMiFrmHeapHead;

void MEMiInitHeapHead(MEMiHeapHead *pHeapHd, u32 signature, void *heapStart, void *heapEnd, u16 optFlag);
void MEMiFinalizeHeap(MEMiHeapHead *pHeapHd);
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 level);
void *memset(void *dst, int val, u32 size);

void *MEMCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag);
void *MEMDestroyFrmHeap(MEMiHeapHead *heap);
void *MEMAllocFromFrmHeapEx(MEMiHeapHead *heap, u32 size, s32 alignment);
void MEMFreeToFrmHeap(MEMiHeapHead *heap, s32 mode);
u32 MEMGetAllocatableSizeForFrmHeapEx(MEMiHeapHead *heap, s32 alignment);

#define ROUND_UP(x, align) (((u32)(x) + ((align) - 1)) & ~((align) - 1))
#define ROUND_DOWN(x, align) ((u32)(x) & ~((align) - 1))
#define ADD_PTR(p, ofs) ((void *)((u32)(ofs) + (u32)(p)))
#define SUB_PTR(p, ofs) ((void *)((u32)(p) - (u32)(ofs)))
#define PTR_DIFF(a, b) ((u32)(a) - (u32)(b))
#define PTR_CMP_GT(a, b) ((u32)(a) > (u32)(b))
#define PTR_CMP_LT(a, b) ((u32)(a) < (u32)(b))

static inline void LockHeap(MEMiHeapHead *heap) {
    if (heap->attribute.fields.optFlag & 4) {
        OSLockMutex(&heap->mutex);
    }
}

static inline void UnlockHeap(MEMiHeapHead *heap) {
    if (heap->attribute.fields.optFlag & 4) {
        OSUnlockMutex(&heap->mutex);
    }
}

static inline void FillAllocMemory(MEMiHeapHead *heap, void *address, u32 size) {
    if (heap->attribute.fields.optFlag & 1) {
        memset(address, 0, size);
    }
}

static inline MEMiFrmHeapHead *GetFrmHeapHeadPtrFromHeapHead(MEMiHeapHead *pHeapHd) {
    return (MEMiFrmHeapHead *)(pHeapHd + 1);
}

static MEMiHeapHead *InitFrmHeap_(void *startAddress, void *endAddress, u16 optFlag) {
    MEMiHeapHead *pHeapHd = (MEMiHeapHead *)startAddress;
    MEMiFrmHeapHead *pFrmHeapHd = GetFrmHeapHeadPtrFromHeapHead(pHeapHd);

    MEMiInitHeapHead(pHeapHd, 'FRMH', ADD_PTR(pFrmHeapHd, sizeof(MEMiFrmHeapHead)), endAddress, optFlag);

    pFrmHeapHd->headAllocator = pHeapHd->heapStart;
    pFrmHeapHd->tailAllocator = pHeapHd->heapEnd;
    pFrmHeapHd->pState = NULL;

    return pHeapHd;
}

void *MEMCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag) {
    void *endAddress = ADD_PTR(startAddress, size);

    endAddress = (void *)ROUND_DOWN(endAddress, 4);
    startAddress = (void *)ROUND_UP(startAddress, 4);

    if (PTR_CMP_GT(startAddress, endAddress) ||
        PTR_DIFF(endAddress, startAddress) < sizeof(MEMiHeapHead) + sizeof(MEMiFrmHeapHead)) {
        return NULL;
    }

    return InitFrmHeap_(startAddress, endAddress, optFlag);
}

void *MEMDestroyFrmHeap(MEMiHeapHead *heap) {
    MEMiFinalizeHeap(heap);
    return heap;
}

static void *AllocFromHead_(MEMiFrmHeapHead *pFrmHeapHd, u32 size, s32 alignment) {
    u32 byteSize = size;
    void *newBlock = (void *)ROUND_UP(pFrmHeapHd->headAllocator, alignment);
    void *endAddress = ADD_PTR(newBlock, byteSize);

    if (PTR_CMP_GT(endAddress, pFrmHeapHd->tailAllocator)) {
        return NULL;
    }

    FillAllocMemory((MEMiHeapHead *)SUB_PTR(pFrmHeapHd, sizeof(MEMiHeapHead)),
                    pFrmHeapHd->headAllocator,
                    PTR_DIFF(endAddress, pFrmHeapHd->headAllocator));

    pFrmHeapHd->headAllocator = endAddress;
    return newBlock;
}

static void *AllocFromTail_(MEMiFrmHeapHead *pFrmHeapHd, u32 size, s32 alignment) {
    u32 byteSize = size;
    void *newBlock = (void *)ROUND_DOWN(SUB_PTR(pFrmHeapHd->tailAllocator, byteSize), alignment);

    if (PTR_CMP_LT(newBlock, pFrmHeapHd->headAllocator)) {
        return NULL;
    }

    FillAllocMemory((MEMiHeapHead *)SUB_PTR(pFrmHeapHd, sizeof(MEMiHeapHead)),
                    newBlock,
                    PTR_DIFF(pFrmHeapHd->tailAllocator, newBlock));

    pFrmHeapHd->tailAllocator = newBlock;
    return newBlock;
}

void *MEMAllocFromFrmHeapEx(MEMiHeapHead *heap, u32 size, s32 alignment) {
    void *memory = NULL;
    MEMiFrmHeapHead *pFrmHeapHd = GetFrmHeapHeadPtrFromHeapHead(heap);

    if (size == 0) {
        size = 1;
    }

    size = ROUND_UP(size, 4);

    LockHeap(heap);

    if (alignment >= 0) {
        memory = AllocFromHead_(pFrmHeapHd, size, alignment);
    } else {
        memory = AllocFromTail_(pFrmHeapHd, size, -alignment);
    }

    UnlockHeap(heap);

    return memory;
}

static void FreeHead_(MEMiHeapHead *heap) {
    MEMiFrmHeapHead *pFrmHeapHd = GetFrmHeapHeadPtrFromHeapHead(heap);
    pFrmHeapHd->headAllocator = heap->heapStart;
    pFrmHeapHd->pState = NULL;
}

static void FreeTail_(MEMiHeapHead *heap) {
    MEMiFrmHeapHead *pFrmHeapHd = GetFrmHeapHeadPtrFromHeapHead(heap);
    MEMiFrmHeapState *pState;

    for (pState = pFrmHeapHd->pState; pState != NULL; pState = pState->pPrevState) {
        pState->tailAllocator = heap->heapEnd;
    }

    pFrmHeapHd->tailAllocator = heap->heapEnd;
}

void MEMFreeToFrmHeap(MEMiHeapHead *heap, s32 mode) {
    LockHeap(heap);

    if (mode & 1) {
        FreeHead_(heap);
    }
    if (mode & 2) {
        FreeTail_(heap);
    }

    UnlockHeap(heap);
}

u32 MEMGetAllocatableSizeForFrmHeapEx(MEMiHeapHead *heap, s32 alignment) {
    s32 enabled;
    const MEMiFrmHeapHead *pFrmHeapHd;
    const void *block;
    u32 offset;

    alignment = __abs(alignment);

    enabled = OSDisableInterrupts();

    pFrmHeapHd = GetFrmHeapHeadPtrFromHeapHead(heap);
    block = (const void *)ROUND_UP(pFrmHeapHd->headAllocator, alignment);

    if (PTR_CMP_GT(block, pFrmHeapHd->tailAllocator)) {
        offset = 0;
    } else {
        offset = PTR_DIFF(pFrmHeapHd->tailAllocator, block);
    }

    OSRestoreInterrupts(enabled);
    return offset;
}
