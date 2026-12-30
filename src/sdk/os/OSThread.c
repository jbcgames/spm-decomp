#include <common.h>

typedef struct OSContext {
    u32 gpr[32];
    u32 cr;
    u32 lr;
    u32 ctr;
    u32 xer;
    f64 fpr[32];
    u32 fpscr_pad;
    u32 fpscr;
    u32 srr0;
    u32 srr1;
    u16 mode;
    u16 state;
    u32 gqr[8];
    u32 psf_pad;
    f64 psf[32];
} OSContext;

typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;

typedef struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
} OSThreadQueue;

typedef struct OSThreadLink {
    OSThread *next;
    OSThread *prev;
} OSThreadLink;

typedef struct OSMutexLink {
    OSMutex *next;
    OSMutex *prev;
} OSMutexLink;

typedef struct OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
} OSMutexQueue;

struct OSMutex {
    OSThreadQueue queue;
    OSThread *thread;
    s32 count;
    OSMutexLink link;
};

struct OSThread {
    OSContext context;
    u16 state;
    u16 attr;
    s32 suspend;
    s32 priority;
    s32 base;
    void *val;
    OSThreadQueue *queue;
    OSThreadLink link;
    OSThreadQueue queueJoin;
    OSMutex *mutex;
    OSMutexQueue queueMutex;
    OSThreadLink linkActive;
    u8 *stackBase;
    u32 *stackEnd;
    s32 error;
    void *specific[2];
};

typedef void (*OSSwitchThreadCallback)(OSThread *from, OSThread *to);

extern s32 OSDisableInterrupts(void);
extern s32 OSEnableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void OSClearContext(OSContext *context);
extern void OSInitContext(OSContext *context, u32 srr0, u32 sp);
extern void OSSetCurrentContext(OSContext *context);
extern OSContext *OSGetCurrentContext(void);
extern s32 OSSaveContext(OSContext *context);
extern void OSLoadContext(OSContext *context);
extern u32 OSGetStackPointer(void);
extern void __OSUnlockAllMutex(OSThread *thread);
extern u8 _stack_addr[];
extern u8 _stack_end[];

#define OS_THREAD_STATE_READY 1
#define OS_THREAD_STATE_RUNNING 2
#define OS_THREAD_STATE_WAITING 4
#define OS_THREAD_STATE_MORIBUND 8

#define OS_THREAD_ATTR_DETACH 0x0001u

#define OS_PRIORITY_MIN 0
#define OS_PRIORITY_MAX 31

#define __OSActiveThreadQueue (*(OSThreadQueue *)0x800000DC)
#define __OSCurrentThread (*(OSThread **)0x800000E4)
#define __OSFPUContext (*(OSContext **)0x800000D8)

static OSThreadQueue RunQueue[32];
static u32 RunQueueBits;
static volatile s32 RunQueueHint;
static volatile s32 Reschedule;

static OSThread DefaultThread;
static OSContext IdleContext;
static OSThread IdleThread;

static void DefaultSwitchThreadCallback(OSThread *from, OSThread *to);
static OSSwitchThreadCallback SwitchThreadCallback = DefaultSwitchThreadCallback;

void __OSThreadInit(void);
void OSInitThreadQueue(OSThreadQueue *queue);
OSThread *OSGetCurrentThread(void);
s32 OSDisableScheduler(void);
s32 OSEnableScheduler(void);
void UnsetRun(OSThread *thread);
s32 __OSGetEffectivePriority(OSThread *thread);
OSThread *SetEffectivePriority(OSThread *thread, s32 priority);
void __OSPromoteThread(OSThread *thread, s32 priority);
OSThread *SelectThread(s32 yield);
void __OSReschedule(void);
void OSYieldThread(void);
s32 OSCreateThread(OSThread *thread, void *(*func)(void *), void *param, void *stack, u32 stackSize, s32 priority, u16 attr);
void OSExitThread(void *val);
void OSCancelThread(OSThread *thread);
s32 OSJoinThread(OSThread *thread, void *val);
s32 OSResumeThread(OSThread *thread);
s32 OSSuspendThread(OSThread *thread);
void OSSleepThread(OSThreadQueue *queue);
void OSWakeupThread(OSThreadQueue *queue);

#define AddTail(queue, thread, link) \
    do { \
        OSThread *prev = (queue)->tail; \
        if (prev == NULL) { \
            (queue)->head = (thread); \
        } else { \
            prev->link.next = (thread); \
        } \
        (thread)->link.prev = prev; \
        (thread)->link.next = NULL; \
        (queue)->tail = (thread); \
    } while (0)

#define AddPrio(queue, thread, link) \
    do { \
        OSThread *prev; \
        OSThread *next; \
        for (next = (queue)->head; next != NULL && next->priority <= (thread)->priority; next = next->link.next) { \
        } \
        if (next == NULL) { \
            AddTail(queue, thread, link); \
        } else { \
            (thread)->link.next = next; \
            prev = next->link.prev; \
            next->link.prev = (thread); \
            (thread)->link.prev = prev; \
            if (prev == NULL) { \
                (queue)->head = (thread); \
            } else { \
                prev->link.next = (thread); \
            } \
        } \
    } while (0)

#define RemoveItem(queue, thread, link) \
    do { \
        OSThread *next = (thread)->link.next; \
        OSThread *prev = (thread)->link.prev; \
        if (next == NULL) { \
            (queue)->tail = prev; \
        } else { \
            next->link.prev = prev; \
        } \
        if (prev == NULL) { \
            (queue)->head = next; \
        } else { \
            prev->link.next = next; \
        } \
    } while (0)

#define RemoveHead(queue, thread, link) \
    do { \
        OSThread *__next; \
        (thread) = (queue)->head; \
        __next = (thread)->link.next; \
        if (__next == NULL) { \
            (queue)->tail = NULL; \
        } else { \
            __next->link.prev = NULL; \
        } \
        (queue)->head = __next; \
    } while (0)

static inline void SetRun(OSThread *thread) {
    thread->queue = &RunQueue[thread->priority];
    AddTail(thread->queue, thread, link);
    RunQueueBits |= 1u << (31 - thread->priority);
    RunQueueHint = 1;
}

static void DefaultSwitchThreadCallback(OSThread *from, OSThread *to) {
    (void)from;
    (void)to;
}

void __OSThreadInit(void) {
    OSThread *thread = &DefaultThread;
    s32 prio;

    thread->state = OS_THREAD_STATE_RUNNING;
    thread->attr = OS_THREAD_ATTR_DETACH;
    thread->priority = thread->base = 16;
    thread->suspend = 0;
    thread->val = (void *)-1;
    thread->mutex = NULL;
    OSInitThreadQueue(&thread->queueJoin);
    thread->queueMutex.head = thread->queueMutex.tail = NULL;

    __OSFPUContext = &thread->context;
    OSClearContext(&thread->context);
    OSSetCurrentContext(&thread->context);
    thread->stackBase = (u8 *)_stack_addr;
    thread->stackEnd = (u32 *)_stack_end;
    *thread->stackEnd = 0xDEADBABE;
    thread->error = 0;
    thread->specific[0] = NULL;
    thread->specific[1] = NULL;

    __OSCurrentThread = thread;
    RunQueueBits = 0;
    RunQueueHint = 0;
    for (prio = OS_PRIORITY_MIN; prio <= OS_PRIORITY_MAX; prio++) {
        OSInitThreadQueue(&RunQueue[prio]);
    }

    OSInitThreadQueue(&__OSActiveThreadQueue);
    AddTail(&__OSActiveThreadQueue, thread, linkActive);
    OSClearContext(&IdleContext);
    Reschedule = 0;
}

void OSInitThreadQueue(OSThreadQueue *queue) {
    queue->head = queue->tail = NULL;
}

OSThread *OSGetCurrentThread(void) {
    return __OSCurrentThread;
}

s32 OSDisableScheduler(void) {
    s32 enabled = OSDisableInterrupts();
    s32 count = Reschedule++;
    OSRestoreInterrupts(enabled);
    return count;
}

s32 OSEnableScheduler(void) {
    s32 enabled = OSDisableInterrupts();
    s32 count = Reschedule--;
    OSRestoreInterrupts(enabled);
    return count;
}

void UnsetRun(OSThread *thread) {
    OSThreadQueue *queue = thread->queue;
    RemoveItem(queue, thread, link);
    if (queue->head == NULL) {
        RunQueueBits &= ~(1u << (31 - thread->priority));
    }
    thread->queue = NULL;
}

s32 __OSGetEffectivePriority(OSThread *thread) {
    s32 priority = thread->base;
    OSMutex *mutex;
    for (mutex = thread->queueMutex.head; mutex != NULL; mutex = mutex->link.next) {
        OSThread *blocked = mutex->queue.head;
        if (blocked != NULL && blocked->priority < priority) {
            priority = blocked->priority;
        }
    }
    return priority;
}

OSThread *SetEffectivePriority(OSThread *thread, s32 priority) {
    switch (thread->state) {
    case OS_THREAD_STATE_READY:
        UnsetRun(thread);
        thread->priority = priority;
        SetRun(thread);
        break;
    case OS_THREAD_STATE_WAITING:
        RemoveItem(thread->queue, thread, link);
        thread->priority = priority;
        AddPrio(thread->queue, thread, link);
        if (thread->mutex != NULL) {
            return thread->mutex->thread;
        }
        break;
    case OS_THREAD_STATE_RUNNING:
        RunQueueHint = 1;
        thread->priority = priority;
        break;
    }
    return NULL;
}

void __OSPromoteThread(OSThread *thread, s32 priority) {
    do {
        if (thread->suspend > 0) {
            break;
        }
        if (thread->priority <= priority) {
            break;
        }
        thread = SetEffectivePriority(thread, priority);
    } while (thread != NULL);
}

OSThread *SelectThread(s32 yield) {
    OSContext *currentContext;
    OSThread *currentThread;
    OSThread *nextThread;
    s32 priority;
    OSThreadQueue *queue;

    if (Reschedule > 0) {
        return NULL;
    }

    currentContext = OSGetCurrentContext();
    currentThread = OSGetCurrentThread();
    if (currentContext != &currentThread->context) {
        return NULL;
    }

    if (currentThread != NULL) {
        if (currentThread->state == OS_THREAD_STATE_RUNNING) {
            if (!yield) {
                priority = __cntlzw(RunQueueBits);
                if (currentThread->priority < priority) {
                    return NULL;
                }
            }
            currentThread->state = OS_THREAD_STATE_READY;
            SetRun(currentThread);
        }

        if (!(currentThread->context.state & 2) && OSSaveContext(&currentThread->context)) {
            return NULL;
        }
    }

    if (RunQueueBits == 0) {
        __OSCurrentThread = NULL;
        RunQueueHint = 0;
        OSClearContext(&IdleContext);
        OSSetCurrentContext(&IdleContext);
        do {
            OSEnableInterrupts();
            while (RunQueueBits == 0) {
            }
            OSDisableInterrupts();
        } while (RunQueueBits == 0);
        OSClearContext(&IdleContext);
    }

    RunQueueHint = 0;
    priority = __cntlzw(RunQueueBits);
    queue = &RunQueue[priority];
    RemoveHead(queue, nextThread, link);
    if (queue->head == NULL) {
        RunQueueBits &= ~(1u << (31 - priority));
    }
    nextThread->queue = NULL;
    nextThread->state = OS_THREAD_STATE_RUNNING;
    SwitchThreadCallback(currentThread, nextThread);
    __OSCurrentThread = nextThread;
    OSSetCurrentContext(&nextThread->context);
    OSLoadContext(&nextThread->context);
    return nextThread;
}

void __OSReschedule(void) {
    if (RunQueueHint) {
        SelectThread(0);
    }
}

void OSYieldThread(void) {
    s32 enabled = OSDisableInterrupts();
    SelectThread(1);
    OSRestoreInterrupts(enabled);
}

s32 OSCreateThread(OSThread *thread, void *(*func)(void *), void *param, void *stack, u32 stackSize, s32 priority, u16 attr) {
    s32 enabled;
    u32 sp;
    s32 i;

    if (priority < OS_PRIORITY_MIN || priority > OS_PRIORITY_MAX) {
        return 0;
    }

    thread->state = OS_THREAD_STATE_READY;
    thread->attr = (u16)(attr & OS_THREAD_ATTR_DETACH);
    thread->base = priority;
    thread->priority = priority;
    thread->suspend = 1;
    thread->val = (void *)-1;
    thread->mutex = NULL;
    OSInitThreadQueue(&thread->queueJoin);
    thread->queueMutex.head = thread->queueMutex.tail = NULL;

    sp = (u32)stack & ~7u;
    *(u32 *)(sp - 8) = 0;
    *(u32 *)(sp - 4) = 0;
    OSInitContext(&thread->context, (u32)func, sp - 8);
    thread->context.lr = (u32)OSExitThread;
    thread->context.gpr[3] = (u32)param;
    thread->stackBase = (u8 *)stack;
    thread->stackEnd = (u32 *)((u32)stack - stackSize);
    *thread->stackEnd = 0xDEADBABE;
    thread->error = 0;
    for (i = 0; i < 2; i++) {
        thread->specific[i] = NULL;
    }

    enabled = OSDisableInterrupts();
    AddTail(&__OSActiveThreadQueue, thread, linkActive);
    OSRestoreInterrupts(enabled);
    return 1;
}

void OSExitThread(void *val) {
    s32 enabled = OSDisableInterrupts();
    OSThread *currentThread = OSGetCurrentThread();

    OSClearContext(&currentThread->context);
    if (currentThread->attr & OS_THREAD_ATTR_DETACH) {
        RemoveItem(&__OSActiveThreadQueue, currentThread, linkActive);
        currentThread->state = 0;
    } else {
        currentThread->state = OS_THREAD_STATE_MORIBUND;
        currentThread->val = val;
    }
    __OSUnlockAllMutex(currentThread);
    OSWakeupThread(&currentThread->queueJoin);
    RunQueueHint = 1;
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}

void OSCancelThread(OSThread *thread) {
    s32 enabled = OSDisableInterrupts();

    switch (thread->state) {
    case OS_THREAD_STATE_READY:
        if (thread->suspend <= 0) {
            UnsetRun(thread);
        }
        break;
    case OS_THREAD_STATE_RUNNING:
        RunQueueHint = 1;
        break;
    case OS_THREAD_STATE_WAITING:
        RemoveItem(thread->queue, thread, link);
        thread->queue = NULL;
        if (thread->suspend <= 0 && thread->mutex != NULL) {
            OSThread *owner = thread->mutex->thread;
            while (owner != NULL) {
                s32 prio = __OSGetEffectivePriority(owner);
                owner = SetEffectivePriority(owner, prio);
            }
        }
        break;
    default:
        OSRestoreInterrupts(enabled);
        return;
    }

    OSClearContext(&thread->context);
    if (thread->attr & OS_THREAD_ATTR_DETACH) {
        RemoveItem(&__OSActiveThreadQueue, thread, linkActive);
        thread->state = 0;
    } else {
        thread->state = OS_THREAD_STATE_MORIBUND;
    }
    __OSUnlockAllMutex(thread);
    OSWakeupThread(&thread->queueJoin);
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}

s32 OSJoinThread(OSThread *thread, void *val) {
    s32 enabled = OSDisableInterrupts();

    if (!(thread->attr & OS_THREAD_ATTR_DETACH) && thread->state != OS_THREAD_STATE_MORIBUND && thread->queueJoin.head == NULL) {
        OSSleepThread(&thread->queueJoin);
        {
            OSThread *t;
            for (t = __OSActiveThreadQueue.head; t != NULL; t = t->linkActive.next) {
                if (t == thread) {
                    break;
                }
            }
            if (t == NULL) {
                OSRestoreInterrupts(enabled);
                return 0;
            }
        }
    }

    if (thread->state == OS_THREAD_STATE_MORIBUND) {
        if (val != NULL) {
            *(void **)val = thread->val;
        }
        RemoveItem(&__OSActiveThreadQueue, thread, linkActive);
        thread->state = 0;
        OSRestoreInterrupts(enabled);
        return 1;
    }

    OSRestoreInterrupts(enabled);
    return 0;
}

s32 OSResumeThread(OSThread *thread) {
    s32 enabled = OSDisableInterrupts();
    s32 suspendCount;

    suspendCount = thread->suspend--;
    if (thread->suspend < 0) {
        thread->suspend = 0;
    } else if (thread->suspend == 0) {
        switch (thread->state) {
        case OS_THREAD_STATE_READY:
            thread->priority = __OSGetEffectivePriority(thread);
            SetRun(thread);
            break;
        case OS_THREAD_STATE_WAITING:
            RemoveItem(thread->queue, thread, link);
            thread->priority = __OSGetEffectivePriority(thread);
            AddPrio(thread->queue, thread, link);
            if (thread->mutex != NULL) {
                __OSPromoteThread(thread->mutex->thread, thread->priority);
            }
            break;
        }
        __OSReschedule();
    }

    OSRestoreInterrupts(enabled);
    return suspendCount;
}

s32 OSSuspendThread(OSThread *thread) {
    s32 enabled = OSDisableInterrupts();
    s32 suspendCount;

    suspendCount = thread->suspend++;
    if (suspendCount == 0) {
        switch (thread->state) {
        case OS_THREAD_STATE_RUNNING:
            RunQueueHint = 1;
            thread->state = OS_THREAD_STATE_READY;
            break;
        case OS_THREAD_STATE_READY:
            UnsetRun(thread);
            break;
        case OS_THREAD_STATE_WAITING:
            RemoveItem(thread->queue, thread, link);
            thread->priority = 32;
            AddTail(thread->queue, thread, link);
            if (thread->mutex != NULL) {
                OSThread *owner = thread->mutex->thread;
                while (owner != NULL) {
                    s32 prio = __OSGetEffectivePriority(owner);
                    owner = SetEffectivePriority(owner, prio);
                }
            }
            break;
        }
        __OSReschedule();
    }

    OSRestoreInterrupts(enabled);
    return suspendCount;
}

void OSSleepThread(OSThreadQueue *queue) {
    s32 enabled = OSDisableInterrupts();
    OSThread *currentThread = OSGetCurrentThread();

    currentThread->state = OS_THREAD_STATE_WAITING;
    currentThread->queue = queue;
    AddPrio(queue, currentThread, link);
    RunQueueHint = 1;
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}

void OSWakeupThread(OSThreadQueue *queue) {
    s32 enabled = OSDisableInterrupts();
    while (queue->head != NULL) {
        OSThread *thread;
        RemoveHead(queue, thread, link);
        thread->state = OS_THREAD_STATE_READY;
        if (thread->suspend <= 0) {
            SetRun(thread);
        }
    }
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}
