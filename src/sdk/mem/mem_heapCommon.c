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

void MEMInitList(MEMList *list, u16 offset);
void MEMAppendListObject(MEMList *list, void *object);
void MEMRemoveListObject(MEMList *list, void *object);
void *MEMGetNextListObject(MEMList *list, void *object);
void OSInitMutex(OSMutex *mutex);
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);

static MEMList sRootList;
static OSMutex sRootMutex;
static s32 sRootListInitialized = 0;

void MEMiInitHeapHead(MEMiHeapHead *pHeapHd, u32 signature, void *heapStart, void *heapEnd, u16 optFlag);
void MEMiFinalizeHeap(MEMiHeapHead *pHeapHd);
MEMiHeapHead *MEMFindContainHeap(const void *memBlock);

static MEMiHeapHead *FindContainHeap_(MEMList *pList, const void *memBlock) {
    MEMiHeapHead *pHeapHd = NULL;

    while ((pHeapHd = (MEMiHeapHead *)MEMGetNextListObject(pList, pHeapHd)) != NULL) {
        if ((u32)pHeapHd->heapStart <= (u32)memBlock && (u32)memBlock < (u32)pHeapHd->heapEnd) {
            MEMiHeapHead *pChildHeapHd = FindContainHeap_(&pHeapHd->childList, memBlock);
            if (pChildHeapHd != NULL) {
                return pChildHeapHd;
            }
            return pHeapHd;
        }
    }

    return NULL;
}

static MEMList *FindListContainHeap_(MEMiHeapHead *pHeapHd) {
    MEMList *pList = &sRootList;
    MEMiHeapHead *pContainHeap = FindContainHeap_(&sRootList, pHeapHd);

    if (pContainHeap != NULL) {
        pList = &pContainHeap->childList;
    }

    return pList;
}

void MEMiInitHeapHead(MEMiHeapHead *pHeapHd, u32 signature, void *heapStart, void *heapEnd, u16 optFlag) {
    pHeapHd->signature = signature;
    pHeapHd->heapStart = heapStart;
    pHeapHd->heapEnd = heapEnd;
    pHeapHd->attribute.val = 0;
    pHeapHd->attribute.fields.optFlag = optFlag;

    MEMInitList(&pHeapHd->childList, offsetof(MEMiHeapHead, link));

    if (!sRootListInitialized) {
        MEMInitList(&sRootList, offsetof(MEMiHeapHead, link));
        OSInitMutex(&sRootMutex);
        sRootListInitialized = 1;
    }

    OSInitMutex(&pHeapHd->mutex);

    OSLockMutex(&sRootMutex);
    MEMAppendListObject(FindListContainHeap_(pHeapHd), pHeapHd);
    OSUnlockMutex(&sRootMutex);
}

void MEMiFinalizeHeap(MEMiHeapHead *pHeapHd) {
    OSLockMutex(&sRootMutex);
    MEMRemoveListObject(FindListContainHeap_(pHeapHd), pHeapHd);
    OSUnlockMutex(&sRootMutex);

    pHeapHd->signature = 0;
}

MEMiHeapHead *MEMFindContainHeap(const void *memBlock) {
    return FindContainHeap_(&sRootList, memBlock);
}
