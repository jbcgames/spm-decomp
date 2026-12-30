#include <common.h>

typedef void *(*AXFXAllocHook)(u32 size);
typedef void (*AXFXFreeHook)(void *block);

extern s32 __OSCurrHeap;
extern void *OSAllocFromHeap(s32 heap, u32 size);
extern void OSFreeToHeap(s32 heap, void *ptr);

static void *__AXFXAllocFunction(u32 size);
static void __AXFXFreeFunction(void *block);
void AXFXSetHooks(AXFXAllocHook alloc, AXFXFreeHook free);
void AXFXGetHooks(AXFXAllocHook *alloc, AXFXFreeHook *free);

AXFXAllocHook __AXFXAlloc = __AXFXAllocFunction;
AXFXFreeHook __AXFXFree = __AXFXFreeFunction;

static void *__AXFXAllocFunction(u32 size) {
    return OSAllocFromHeap(__OSCurrHeap, size);
}

static void __AXFXFreeFunction(void *block) {
    OSFreeToHeap(__OSCurrHeap, block);
}

void AXFXSetHooks(AXFXAllocHook alloc, AXFXFreeHook free) {
    __AXFXAlloc = alloc;
    __AXFXFree = free;
}

void AXFXGetHooks(AXFXAllocHook *alloc, AXFXFreeHook *free) {
    *alloc = __AXFXAlloc;
    *free = __AXFXFree;
}
