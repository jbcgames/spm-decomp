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

#define OBJ_TO_LINK(list, obj) ((MEMLink *)((u8 *)(obj) + (list)->offset))

void MEMInitList(MEMList *list, u16 offset);
void MEMAppendListObject(MEMList *list, void *object);
void MEMRemoveListObject(MEMList *list, void *object);
void *MEMGetNextListObject(MEMList *list, void *object);

void MEMInitList(MEMList *list, u16 offset) {
    list->headObject = NULL;
    list->tailObject = NULL;
    list->numObjects = 0;
    list->offset = offset;
}

static void SetFirstObject_(MEMList *list, void *object) {
    MEMLink *link = OBJ_TO_LINK(list, object);
    link->nextObject = NULL;
    link->prevObject = NULL;
    list->headObject = object;
    list->tailObject = object;
    list->numObjects++;
}

void MEMAppendListObject(MEMList *list, void *object) {
    if (list->headObject == NULL) {
        SetFirstObject_(list, object);
    } else {
        MEMLink *link = OBJ_TO_LINK(list, object);
        link->prevObject = list->tailObject;
        link->nextObject = NULL;
        OBJ_TO_LINK(list, list->tailObject)->nextObject = object;
        list->tailObject = object;
        list->numObjects++;
    }
}

void MEMRemoveListObject(MEMList *list, void *object) {
    MEMLink *link = OBJ_TO_LINK(list, object);

    if (link->prevObject == NULL) {
        list->headObject = link->nextObject;
    } else {
        OBJ_TO_LINK(list, link->prevObject)->nextObject = link->nextObject;
    }

    if (link->nextObject == NULL) {
        list->tailObject = link->prevObject;
    } else {
        OBJ_TO_LINK(list, link->nextObject)->prevObject = link->prevObject;
    }

    link->prevObject = NULL;
    link->nextObject = NULL;
    list->numObjects--;
}

void *MEMGetNextListObject(MEMList *list, void *object) {
    if (object == NULL) {
        return list->headObject;
    }
    return OBJ_TO_LINK(list, object)->nextObject;
}
