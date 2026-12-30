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

typedef struct MEMiExpHeapMBlockHead {
    u16 signature;
    union {
        u16 val;
        struct {
            u16 allocDir : 1;
            u16 alignment : 7;
            u16 groupID : 8;
        } fields;
    } attribute;
    u32 blockSize;
    struct MEMiExpHeapMBlockHead *pMBHeadPrev;
    struct MEMiExpHeapMBlockHead *pMBHeadNext;
} MEMiExpHeapMBlockHead;

typedef struct MEMiExpHeapMBlockList {
    MEMiExpHeapMBlockHead *head;
    MEMiExpHeapMBlockHead *tail;
} MEMiExpHeapMBlockList;

typedef struct MEMiExpHeapHead {
    MEMiExpHeapMBlockList mbFreeList;
    MEMiExpHeapMBlockList mbUsedList;
    u16 groupID;
    union {
        u16 val;
        struct {
            u16 _reserved : 14;
            u16 useMarginOfAlign : 1;
            u16 allocMode : 1;
        } fields;
    } feature;
} MEMiExpHeapHead;

typedef struct MEMiMemRegion {
    void *start;
    void *end;
} MEMiMemRegion;

void MEMiInitHeapHead(MEMiHeapHead *pHeapHd, u32 signature, void *heapStart, void *heapEnd, u16 optFlag);
void MEMiFinalizeHeap(MEMiHeapHead *pHeapHd);
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
void *memset(void *dst, int val, u32 size);

void *AllocUsedBlockFromFreeBlock_(MEMiExpHeapHead *pEHHead, MEMiExpHeapMBlockHead *pMBHeadFree, void *mblock, u32 size, u16 direction);
void *AllocFromHead_(MEMiHeapHead *pHeapHd, u32 size, s32 alignment);
void *AllocFromTail_(MEMiHeapHead *pHeapHd, u32 size, s32 alignment);
s32 RecycleRegion_(MEMiExpHeapHead *pEHHead, const MEMiMemRegion *pRegion);
void *MEMCreateExpHeapEx(void *startAddress, u32 size, u16 optFlag);
void *MEMDestroyExpHeap(MEMiHeapHead *heap);
void *MEMAllocFromExpHeapEx(MEMiHeapHead *heap, u32 size, s32 alignment);
void MEMFreeToExpHeap(MEMiHeapHead *heap, void *memBlock);
u32 MEMGetAllocatableSizeForExpHeapEx(MEMiHeapHead *heap, s32 alignment);
u32 MEMGetSizeForMBlockExpHeap(const void *memBlock);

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

static inline MEMiExpHeapHead *GetExpHeapHeadPtrFromHeapHead(MEMiHeapHead *pHeapHd) {
    return (MEMiExpHeapHead *)(pHeapHd + 1);
}

static inline MEMiHeapHead *GetHeapHeadPtrFromExpHeapHead(MEMiExpHeapHead *pExpHeapHd) {
    return ((MEMiHeapHead *)pExpHeapHd) - 1;
}

static inline void *GetMemPtrForMBlock(MEMiExpHeapMBlockHead *pMBlkHd) {
    return ADD_PTR(pMBlkHd, sizeof(MEMiExpHeapMBlockHead));
}

static inline MEMiExpHeapMBlockHead *GetMBlockHeadPtr(void *memBlock) {
    return (MEMiExpHeapMBlockHead *)SUB_PTR(memBlock, sizeof(MEMiExpHeapMBlockHead));
}

static inline void *GetMBlockEndAddr(MEMiExpHeapMBlockHead *pMBlkHd) {
    return ADD_PTR(GetMemPtrForMBlock(pMBlkHd), pMBlkHd->blockSize);
}

static inline u16 GetAlignmentForMBlock(const MEMiExpHeapMBlockHead *pMBlkHd) {
    return pMBlkHd->attribute.fields.alignment;
}

static inline void SetAllocDirForMBlock(MEMiExpHeapMBlockHead *pMBlkHd, u16 mode) {
    pMBlkHd->attribute.fields.allocDir = mode;
}

static inline void SetAlignmentForMBlock(MEMiExpHeapMBlockHead *pMBlkHd, u16 alignment) {
    pMBlkHd->attribute.fields.alignment = alignment;
}

static inline void SetGroupIDForMBlock(MEMiExpHeapMBlockHead *pMBlkHd, u16 id) {
    pMBlkHd->attribute.fields.groupID = id;
}

static inline void GetRegionOfMBlock(MEMiMemRegion *region, MEMiExpHeapMBlockHead *block) {
    region->start = SUB_PTR(block, GetAlignmentForMBlock(block));
    region->end = GetMBlockEndAddr(block);
}

static inline MEMiExpHeapMBlockHead *RemoveMBlock(MEMiExpHeapMBlockList *list, MEMiExpHeapMBlockHead *block) {
    MEMiExpHeapMBlockHead *const prev = block->pMBHeadPrev;
    MEMiExpHeapMBlockHead *const next = block->pMBHeadNext;

    if (prev != NULL) {
        prev->pMBHeadNext = next;
    } else {
        list->head = next;
    }

    if (next != NULL) {
        next->pMBHeadPrev = prev;
    } else {
        list->tail = prev;
    }

    return prev;
}

static inline MEMiExpHeapMBlockHead *InsertMBlock(MEMiExpHeapMBlockList *list,
                                                  MEMiExpHeapMBlockHead *target,
                                                  MEMiExpHeapMBlockHead *prev) {
    MEMiExpHeapMBlockHead *next;

    target->pMBHeadPrev = prev;
    if (prev != NULL) {
        next = prev->pMBHeadNext;
        prev->pMBHeadNext = target;
    } else {
        next = list->head;
        list->head = target;
    }

    target->pMBHeadNext = next;
    if (next != NULL) {
        next->pMBHeadPrev = target;
    } else {
        list->tail = target;
    }

    return target;
}

static inline void AppendMBlock(MEMiExpHeapMBlockList *list, MEMiExpHeapMBlockHead *block) {
    InsertMBlock(list, block, list->tail);
}

static inline MEMiExpHeapMBlockHead *InitMBlock(const MEMiMemRegion *pRegion, u16 signature) {
    MEMiExpHeapMBlockHead *block = (MEMiExpHeapMBlockHead *)pRegion->start;

    block->signature = signature;
    block->attribute.val = 0;
    block->blockSize = PTR_DIFF(pRegion->end, GetMemPtrForMBlock(block));
    block->pMBHeadPrev = NULL;
    block->pMBHeadNext = NULL;

    return block;
}

static inline MEMiExpHeapMBlockHead *InitFreeMBlock(const MEMiMemRegion *pRegion) {
    return InitMBlock(pRegion, 'FR');
}

void *AllocUsedBlockFromFreeBlock_(MEMiExpHeapHead *pEHHead,
                                   MEMiExpHeapMBlockHead *pMBHeadFree,
                                   void *mblock,
                                   u32 size,
                                   u16 direction) {
    MEMiMemRegion freeRgnTotal;
    MEMiMemRegion freeRgnT;
    MEMiMemRegion freeRgnB;
    MEMiExpHeapMBlockHead *pMBHeadFreePrev;

    GetRegionOfMBlock(&freeRgnTotal, pMBHeadFree);
    freeRgnT.start = freeRgnTotal.start;
    freeRgnT.end = SUB_PTR(mblock, sizeof(MEMiExpHeapMBlockHead));
    freeRgnB.start = ADD_PTR(mblock, size);
    freeRgnB.end = freeRgnTotal.end;

    pMBHeadFreePrev = RemoveMBlock(&pEHHead->mbFreeList, pMBHeadFree);

    if (PTR_DIFF(freeRgnT.end, freeRgnT.start) < sizeof(MEMiExpHeapMBlockHead) + 4) {
        freeRgnT.end = freeRgnT.start;
    } else {
        pMBHeadFreePrev = InsertMBlock(&pEHHead->mbFreeList, InitFreeMBlock(&freeRgnT), pMBHeadFreePrev);
    }

    if (PTR_DIFF(freeRgnB.end, freeRgnB.start) < sizeof(MEMiExpHeapMBlockHead) + 4) {
        freeRgnB.start = freeRgnB.end;
    } else {
        InsertMBlock(&pEHHead->mbFreeList, InitFreeMBlock(&freeRgnB), pMBHeadFreePrev);
    }

    FillAllocMemory(GetHeapHeadPtrFromExpHeapHead(pEHHead),
                    freeRgnT.end,
                    PTR_DIFF(freeRgnB.start, freeRgnT.end));

    {
        MEMiExpHeapMBlockHead *pMBHeadNewUsed;
        MEMiMemRegion region;

        region.start = SUB_PTR(mblock, sizeof(MEMiExpHeapMBlockHead));
        region.end = freeRgnB.start;

        pMBHeadNewUsed = InitMBlock(&region, 'UD');
        SetAllocDirForMBlock(pMBHeadNewUsed, direction);
        SetAlignmentForMBlock(pMBHeadNewUsed, (u16)PTR_DIFF(region.start, freeRgnT.end));
        SetGroupIDForMBlock(pMBHeadNewUsed, pEHHead->groupID);

        AppendMBlock(&pEHHead->mbUsedList, pMBHeadNewUsed);
    }

    return mblock;
}

void *AllocFromHead_(MEMiHeapHead *pHeapHd, u32 size, s32 alignment) {
    MEMiExpHeapHead *pExpHeapHd = GetExpHeapHeadPtrFromHeapHead(pHeapHd);
    const s32 bAllocFirst = (pExpHeapHd->feature.fields.allocMode == 0);
    MEMiExpHeapMBlockHead *pMBlkHd = NULL;
    MEMiExpHeapMBlockHead *pMBlkHdFound = NULL;
    u32 foundSize = 0xFFFFFFFF;
    void *foundMBlock = NULL;

    for (pMBlkHd = pExpHeapHd->mbFreeList.head; pMBlkHd != NULL; pMBlkHd = pMBlkHd->pMBHeadNext) {
        void *const mblock = GetMemPtrForMBlock(pMBlkHd);
        void *const reqMBlock = (void *)ROUND_UP(mblock, alignment);
        const u32 offset = PTR_DIFF(reqMBlock, mblock);

        if (pMBlkHd->blockSize >= size + offset && foundSize > pMBlkHd->blockSize) {
            pMBlkHdFound = pMBlkHd;
            foundSize = pMBlkHd->blockSize;
            foundMBlock = reqMBlock;

            if (bAllocFirst || foundSize == size) {
                break;
            }
        }
    }

    if (pMBlkHdFound != NULL) {
        return AllocUsedBlockFromFreeBlock_(pExpHeapHd, pMBlkHdFound, foundMBlock, size, 0);
    }

    return NULL;
}

void *AllocFromTail_(MEMiHeapHead *pHeapHd, u32 size, s32 alignment) {
    MEMiExpHeapHead *pExpHeapHd = GetExpHeapHeadPtrFromHeapHead(pHeapHd);
    const s32 bAllocFirst = (pExpHeapHd->feature.fields.allocMode == 0);
    MEMiExpHeapMBlockHead *pMBlkHd = NULL;
    MEMiExpHeapMBlockHead *pMBlkHdFound = NULL;
    u32 foundSize = 0xFFFFFFFF;
    void *foundMBlock = NULL;

    for (pMBlkHd = pExpHeapHd->mbFreeList.tail; pMBlkHd != NULL; pMBlkHd = pMBlkHd->pMBHeadPrev) {
        void *const mblock = GetMemPtrForMBlock(pMBlkHd);
        void *const mblockEnd = ADD_PTR(mblock, pMBlkHd->blockSize);
        void *const reqMBlock = (void *)ROUND_DOWN(SUB_PTR(mblockEnd, size), alignment);

        if ((s32)PTR_DIFF(reqMBlock, mblock) >= 0 && foundSize > pMBlkHd->blockSize) {
            pMBlkHdFound = pMBlkHd;
            foundSize = pMBlkHd->blockSize;
            foundMBlock = reqMBlock;

            if (bAllocFirst || foundSize == size) {
                break;
            }
        }
    }

    if (pMBlkHdFound != NULL) {
        return AllocUsedBlockFromFreeBlock_(pExpHeapHd, pMBlkHdFound, foundMBlock, size, 1);
    }

    return NULL;
}

s32 RecycleRegion_(MEMiExpHeapHead *pEHHead, const MEMiMemRegion *pRegion) {
    MEMiExpHeapMBlockHead *pBlkPrFree = NULL;
    MEMiMemRegion freeRgn = *pRegion;

    {
        MEMiExpHeapMBlockHead *pBlk;

        for (pBlk = pEHHead->mbFreeList.head; pBlk != NULL; pBlk = pBlk->pMBHeadNext) {
            if (PTR_CMP_LT(pBlk, pRegion->start)) {
                pBlkPrFree = pBlk;
                continue;
            }

            if (pBlk == pRegion->end) {
                freeRgn.end = GetMBlockEndAddr(pBlk);
                RemoveMBlock(&pEHHead->mbFreeList, pBlk);
            }
            break;
        }
    }

    if (pBlkPrFree != NULL && GetMBlockEndAddr(pBlkPrFree) == pRegion->start) {
        freeRgn.start = pBlkPrFree;
        pBlkPrFree = RemoveMBlock(&pEHHead->mbFreeList, pBlkPrFree);
    }

    if (PTR_DIFF(freeRgn.end, freeRgn.start) < sizeof(MEMiExpHeapMBlockHead)) {
        return 0;
    }

    InsertMBlock(&pEHHead->mbFreeList, InitFreeMBlock(&freeRgn), pBlkPrFree);
    return 1;
}

static MEMiHeapHead *InitExpHeap_(void *startAddress, void *endAddress, u16 optFlag) {
    MEMiHeapHead *pHeapHd = (MEMiHeapHead *)startAddress;
    MEMiExpHeapHead *pExpHeapHd = GetExpHeapHeadPtrFromHeapHead(pHeapHd);

    MEMiInitHeapHead(pHeapHd, 'EXPH', ADD_PTR(pExpHeapHd, sizeof(MEMiExpHeapHead)), endAddress, optFlag);

    pExpHeapHd->groupID = 0;
    pExpHeapHd->feature.val = 0;
    pExpHeapHd->feature.fields.allocMode = 0;

    {
        MEMiExpHeapMBlockHead *pMBlkHd;
        MEMiMemRegion region;
        region.start = pHeapHd->heapStart;
        region.end = pHeapHd->heapEnd;
        pMBlkHd = InitFreeMBlock(&region);

        pExpHeapHd->mbFreeList.head = pMBlkHd;
        pExpHeapHd->mbFreeList.tail = pMBlkHd;
        pExpHeapHd->mbUsedList.head = NULL;
        pExpHeapHd->mbUsedList.tail = NULL;
    }

    return pHeapHd;
}

void *MEMCreateExpHeapEx(void *startAddress, u32 size, u16 optFlag) {
    void *endAddress = ADD_PTR(startAddress, size);

    endAddress = (void *)ROUND_DOWN(endAddress, 4);
    startAddress = (void *)ROUND_UP(startAddress, 4);

    if (PTR_CMP_GT(startAddress, endAddress) ||
        PTR_DIFF(endAddress, startAddress) < sizeof(MEMiHeapHead) + sizeof(MEMiExpHeapHead) + sizeof(MEMiExpHeapMBlockHead) + 4) {
        return NULL;
    }

    return InitExpHeap_(startAddress, endAddress, optFlag);
}

void *MEMDestroyExpHeap(MEMiHeapHead *heap) {
    MEMiFinalizeHeap(heap);
    return heap;
}

void *MEMAllocFromExpHeapEx(MEMiHeapHead *heap, u32 size, s32 alignment) {
    void *memory = NULL;

    if (size == 0) {
        size = 1;
    }

    size = ROUND_UP(size, 4);

    LockHeap(heap);

    if (alignment >= 0) {
        memory = AllocFromHead_(heap, size, alignment);
    } else {
        memory = AllocFromTail_(heap, size, -alignment);
    }

    UnlockHeap(heap);

    return memory;
}

void MEMFreeToExpHeap(MEMiHeapHead *heap, void *memBlock) {
    if (memBlock == NULL) {
        return;
    }

    {
        MEMiExpHeapHead *pEHHead = GetExpHeapHeadPtrFromHeapHead(heap);
        MEMiExpHeapMBlockHead *pMBHead = GetMBlockHeadPtr(memBlock);
        MEMiMemRegion region;

        LockHeap(heap);

        GetRegionOfMBlock(&region, pMBHead);
        RemoveMBlock(&pEHHead->mbUsedList, pMBHead);
        RecycleRegion_(pEHHead, &region);
    }

    UnlockHeap(heap);
}

u32 MEMGetAllocatableSizeForExpHeapEx(MEMiHeapHead *heap, s32 alignment) {
    u32 maxSize;
    MEMiExpHeapMBlockHead *pMBlkHd;
    u32 xSize;

    alignment = __abs(alignment);

    LockHeap(heap);

    maxSize = 0;
    pMBlkHd = GetExpHeapHeadPtrFromHeapHead(heap)->mbFreeList.head;
    xSize = 0xFFFFFFFF;

    for (; pMBlkHd != NULL; pMBlkHd = pMBlkHd->pMBHeadNext) {
        void *baseAddress = (void *)ROUND_UP(GetMemPtrForMBlock(pMBlkHd), alignment);
        void *endAddress = GetMBlockEndAddr(pMBlkHd);

        if (PTR_CMP_LT(baseAddress, endAddress)) {
            const u32 blockSize = PTR_DIFF(endAddress, baseAddress);
            const u32 offset = PTR_DIFF(baseAddress, GetMemPtrForMBlock(pMBlkHd));

            if (maxSize < blockSize || (maxSize == blockSize && xSize > offset)) {
                maxSize = blockSize;
                xSize = offset;
            }
        }
    }

    UnlockHeap(heap);

    return maxSize;
}

u32 MEMGetSizeForMBlockExpHeap(const void *memBlock) {
    return GetMBlockHeadPtr((void *)memBlock)->blockSize;
}
