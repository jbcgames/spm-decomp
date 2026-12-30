#include <common.h>

typedef struct Cell {
    struct Cell *prev;
    struct Cell *next;
    s32 size;
} Cell;

typedef struct HeapDesc {
    s32 size;
    Cell *free;
    Cell *allocated;
} HeapDesc;

static HeapDesc *HeapArray;

Cell *DLInsert(Cell *list, Cell *cell);
void *OSAllocFromHeap(s32 heap, u32 size);
void OSFreeToHeap(s32 heap, void *ptr);

static inline Cell *DLAddFront(Cell *list, Cell *cell) {
    cell->next = list;
    cell->prev = NULL;
    if (list != NULL) {
        list->prev = cell;
    }
    return cell;
}

static inline Cell *DLExtract(Cell *list, Cell *cell) {
    if (cell->next != NULL) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev == NULL) {
        return cell->next;
    }
    cell->prev->next = cell->next;
    return list;
}

Cell *DLInsert(Cell *list, Cell *cell) {
    Cell *prev = NULL;
    Cell *next = list;

    while (next != NULL) {
        if (cell <= next) {
            break;
        }
        prev = next;
        next = next->next;
    }

    cell->next = next;
    cell->prev = prev;
    if (next != NULL) {
        next->prev = cell;
        if ((u8 *)cell + cell->size == (u8 *)next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next != NULL) {
                next->prev = cell;
            }
        }
    }

    if (prev != NULL) {
        prev->next = cell;
        if ((u8 *)prev + prev->size == (u8 *)cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next != NULL) {
                next->prev = prev;
            }
        }
        return list;
    }
    return cell;
}

void *OSAllocFromHeap(s32 heap, u32 size) {
    HeapDesc *hd = &HeapArray[heap];
    s32 sizeAligned = (s32)((size + 32 + 31) & ~31);
    Cell *cell;
    Cell *newCell;
    u32 leftoverSize;

    for (cell = hd->free; cell != NULL; cell = cell->next) {
        if (sizeAligned <= cell->size) {
            break;
        }
    }

    if (cell == NULL) {
        return NULL;
    }

    leftoverSize = (u32)(cell->size - sizeAligned);
    if (leftoverSize < 64) {
        hd->free = DLExtract(hd->free, cell);
    } else {
        cell->size = sizeAligned;
        newCell = (Cell *)((u8 *)cell + sizeAligned);
        newCell->size = (s32)leftoverSize;
        newCell->prev = cell->prev;
        newCell->next = cell->next;
        if (newCell->next != NULL) {
            newCell->next->prev = newCell;
        }
        if (newCell->prev != NULL) {
            newCell->prev->next = newCell;
        } else {
            hd->free = newCell;
        }
    }

    hd->allocated = DLAddFront(hd->allocated, cell);
    return (u8 *)cell + 32;
}

void OSFreeToHeap(s32 heap, void *ptr) {
    Cell *cell = (Cell *)((u8 *)ptr - 32);
    HeapDesc *hd = &HeapArray[heap];

    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = DLInsert(hd->free, cell);
}
