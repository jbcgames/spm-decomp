#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef struct DVDCommandBlock {
    struct DVDCommandBlock *next;
    struct DVDCommandBlock *prev;
} DVDCommandBlock;

typedef struct DVDWaitingQueue {
    DVDCommandBlock *next;
    DVDCommandBlock *prev;
} DVDWaitingQueue;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);

static DVDWaitingQueue WaitingQueue[4];

void __DVDClearWaitingQueue(void);
BOOL __DVDPushWaitingQueue(s32 prio, DVDCommandBlock *block);
static DVDCommandBlock *PopWaitingQueuePrio(s32 prio);
DVDCommandBlock *__DVDPopWaitingQueue(void);
BOOL __DVDCheckWaitingQueue(void);
DVDCommandBlock *__DVDGetNextWaitingQueue(void);
BOOL __DVDDequeueWaitingQueue(DVDCommandBlock *block);

void __DVDClearWaitingQueue(void) {
    u32 i;
    for (i = 0; i < 4; i++) {
        DVDCommandBlock *q = (DVDCommandBlock *)&WaitingQueue[i];
        q->next = q;
        q->prev = q;
    }
}

BOOL __DVDPushWaitingQueue(s32 prio, DVDCommandBlock *block) {
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();
    q = (DVDCommandBlock *)&WaitingQueue[prio];
    q->prev->next = block;
    block->prev = q->prev;
    block->next = q;
    q->prev = block;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

static DVDCommandBlock *PopWaitingQueuePrio(s32 prio) {
    DVDCommandBlock *tmp;
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();
    q = (DVDCommandBlock *)&WaitingQueue[prio];
    tmp = q->next;
    q->next = tmp->next;
    tmp->next->prev = q;
    OSRestoreInterrupts(enabled);
    tmp->next = NULL;
    tmp->prev = NULL;
    return tmp;
}

DVDCommandBlock *__DVDPopWaitingQueue(void) {
    u32 i;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        DVDCommandBlock *q = (DVDCommandBlock *)&WaitingQueue[i];
        if (q->next != q) {
            OSRestoreInterrupts(enabled);
            return PopWaitingQueuePrio((s32)i);
        }
    }
    OSRestoreInterrupts(enabled);
    return NULL;
}

BOOL __DVDCheckWaitingQueue(void) {
    u32 i;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        DVDCommandBlock *q = (DVDCommandBlock *)&WaitingQueue[i];
        if (q->next != q) {
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }
    OSRestoreInterrupts(enabled);
    return FALSE;
}

DVDCommandBlock *__DVDGetNextWaitingQueue(void) {
    u32 i;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        DVDCommandBlock *q = (DVDCommandBlock *)&WaitingQueue[i];
        DVDCommandBlock *next = q->next;
        if (next != q) {
            OSRestoreInterrupts(enabled);
            return next;
        }
    }
    OSRestoreInterrupts(enabled);
    return NULL;
}

BOOL __DVDDequeueWaitingQueue(DVDCommandBlock *block) {
    BOOL enabled;
    DVDCommandBlock *prev;
    DVDCommandBlock *next;

    enabled = OSDisableInterrupts();
    prev = block->prev;
    next = block->next;
    if (prev == NULL || next == NULL) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    prev->next = next;
    next->prev = prev;
    OSRestoreInterrupts(enabled);
    return TRUE;
}
