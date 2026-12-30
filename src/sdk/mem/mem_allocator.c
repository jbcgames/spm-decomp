#include <common.h>

typedef struct MEMAllocator MEMAllocator;
typedef void *(*MEMFuncAllocatorAlloc)(MEMAllocator *pAllocator, u32 size);
typedef void (*MEMFuncAllocatorFree)(MEMAllocator *pAllocator, void *memBlock);

typedef struct MEMAllocatorFunc {
    MEMFuncAllocatorAlloc pfAlloc;
    MEMFuncAllocatorFree pfFree;
} MEMAllocatorFunc;

struct MEMAllocator {
    const MEMAllocatorFunc *pFunc;
    void *pHeap;
    u32 heapParam1;
    u32 heapParam2;
};

void *MEMAllocFromExpHeapEx(void *heap, u32 size, s32 align);
void MEMFreeToExpHeap(void *heap, void *memBlock);
void *MEMAllocFromFrmHeapEx(void *heap, u32 size, s32 align);

void *AllocatorAllocForExpHeap_(MEMAllocator *pAllocator, u32 size);
void AllocatorFreeForExpHeap_(MEMAllocator *pAllocator, void *memBlock);
void *AllocatorAllocForFrmHeap_(MEMAllocator *pAllocator, u32 size);
void AllocatorFreeForFrmHeap_(MEMAllocator *pAllocator, void *memBlock);
void *MEMAllocFromAllocator(MEMAllocator *pAllocator, u32 size);
void MEMFreeToAllocator(MEMAllocator *pAllocator, void *memBlock);
void MEMInitAllocatorForExpHeap(MEMAllocator *pAllocator, void *heap, s32 alignment);
void MEMInitAllocatorForFrmHeap(MEMAllocator *pAllocator, void *heap, s32 alignment);

void *AllocatorAllocForExpHeap_(MEMAllocator *pAllocator, u32 size) {
    return MEMAllocFromExpHeapEx(pAllocator->pHeap, size, (s32)pAllocator->heapParam1);
}

void AllocatorFreeForExpHeap_(MEMAllocator *pAllocator, void *memBlock) {
    MEMFreeToExpHeap(pAllocator->pHeap, memBlock);
}

void *AllocatorAllocForFrmHeap_(MEMAllocator *pAllocator, u32 size) {
    return MEMAllocFromFrmHeapEx(pAllocator->pHeap, size, (s32)pAllocator->heapParam1);
}

void AllocatorFreeForFrmHeap_(MEMAllocator *pAllocator, void *memBlock) {
    (void)pAllocator;
    (void)memBlock;
}

void *MEMAllocFromAllocator(MEMAllocator *pAllocator, u32 size) {
    return pAllocator->pFunc->pfAlloc(pAllocator, size);
}

void MEMFreeToAllocator(MEMAllocator *pAllocator, void *memBlock) {
    pAllocator->pFunc->pfFree(pAllocator, memBlock);
}

void MEMInitAllocatorForExpHeap(MEMAllocator *pAllocator, void *heap, s32 alignment) {
    static const MEMAllocatorFunc sAllocatorFunc = {
        AllocatorAllocForExpHeap_,
        AllocatorFreeForExpHeap_,
    };

    pAllocator->pFunc = &sAllocatorFunc;
    pAllocator->pHeap = heap;
    pAllocator->heapParam1 = (u32)alignment;
    pAllocator->heapParam2 = 0;
}

void MEMInitAllocatorForFrmHeap(MEMAllocator *pAllocator, void *heap, s32 alignment) {
    static const MEMAllocatorFunc sAllocatorFunc = {
        AllocatorAllocForFrmHeap_,
        AllocatorFreeForFrmHeap_,
    };

    pAllocator->pFunc = &sAllocatorFunc;
    pAllocator->pHeap = heap;
    pAllocator->heapParam1 = (u32)alignment;
    pAllocator->heapParam2 = 0;
}
