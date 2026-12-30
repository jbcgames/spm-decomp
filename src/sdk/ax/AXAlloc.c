#include <common.h>

typedef struct _AXVPB {
    void *next;
    void *prev;
    void *next1;
    u32 priority;
    void (*callback)(void *p);
    u32 userContext;
    u32 index;
    u32 sync;
    u32 depop;
    u32 updateMS;
    u32 updateCounter;
    u32 updateTotal;
    u16 *updateWrite;
    u16 updateData[128];
    void *itdBuffer;
    u8 pad[0x38 - 0x20];
} AXVPB_Dummy;

typedef struct AXVPB {
    struct AXVPB *next;
    struct AXVPB *prev;
    struct AXVPB *next1;
    u32 priority;
    void (*callback)(void *p);
    u32 userContext;
    u32 index;
    u32 sync;
    u32 depop;
    u8 pad24[0x14];
    u16 state;
} AXVPB;

extern s32 OSDisableInterrupts(void);
extern s32 OSRestoreInterrupts(s32 level);
extern void __AXSetPBDefault(AXVPB *p);

static AXVPB *__AXStackHead[32];
static AXVPB *__AXStackTail[32];
static AXVPB *__AXCallbackStack;

AXVPB *__AXGetStackHead(u32 priority);
void __AXServiceCallbackStack(void);
void __AXAllocInit(void);
void __AXAllocQuit(void);
void __AXPushFreeStack(AXVPB *p);
void __AXPushCallbackStack(AXVPB *p);
void __AXRemoveFromStack(AXVPB *p);
void AXFreeVoice(AXVPB *p);
AXVPB *AXAcquireVoice(u32 priority, void (*callback)(void *p), u32 userContext);
void AXSetVoicePriority(AXVPB *p, u32 priority);

static inline AXVPB *__AXPopCallbackStack(void) {
    AXVPB *p = __AXCallbackStack;
    if (p != NULL) {
        __AXCallbackStack = p->next1;
    }
    return p;
}

static inline AXVPB *__AXPopFreeStack(void) {
    AXVPB *p = __AXStackHead[0];
    if (p != NULL) {
        __AXStackHead[0] = p->next;
    }
    return p;
}

static inline void __AXPushStackHead(AXVPB *p, u32 priority) {
    p->next = __AXStackHead[priority];
    p->prev = NULL;
    if (p->next != NULL) {
        __AXStackHead[priority]->prev = p;
        __AXStackHead[priority] = p;
    } else {
        __AXStackTail[priority] = p;
        __AXStackHead[priority] = p;
    }
    p->priority = priority;
}

static inline AXVPB *__AXPopStackFromBottom(u32 priority) {
    AXVPB *p = NULL;
    if (__AXStackHead[priority] != NULL) {
        if (__AXStackHead[priority] == __AXStackTail[priority]) {
            p = __AXStackHead[priority];
            __AXStackHead[priority] = __AXStackTail[priority] = NULL;
        } else if (__AXStackTail[priority] != NULL) {
            p = __AXStackTail[priority];
            __AXStackTail[priority] = p->prev;
            __AXStackTail[priority]->next = NULL;
        }
    }
    return p;
}

AXVPB *__AXGetStackHead(u32 priority) {
    return __AXStackHead[priority];
}

void __AXServiceCallbackStack(void) {
    AXVPB *p;
    for (p = __AXPopCallbackStack(); p != NULL; p = __AXPopCallbackStack()) {
        if (p->priority != 0) {
            if (p->callback != NULL) {
                p->callback(p);
            }
            __AXRemoveFromStack(p);
            __AXPushFreeStack(p);
        }
    }
}

void __AXAllocInit(void) {
    u32 i;
    __AXCallbackStack = NULL;
    for (i = 0; i < 32; i++) {
        __AXStackHead[i] = __AXStackTail[i] = NULL;
    }
}

void __AXAllocQuit(void) {
    u32 i;
    __AXCallbackStack = NULL;
    for (i = 0; i < 32; i++) {
        __AXStackHead[i] = __AXStackTail[i] = NULL;
    }
}

void __AXPushFreeStack(AXVPB *p) {
    p->next = __AXStackHead[0];
    __AXStackHead[0] = p;
    p->priority = 0;
}

void __AXPushCallbackStack(AXVPB *p) {
    p->next1 = __AXCallbackStack;
    __AXCallbackStack = p;
}

void __AXRemoveFromStack(AXVPB *p) {
    u32 i = p->priority;
    if (__AXStackHead[i] == __AXStackTail[i]) {
        __AXStackHead[i] = __AXStackTail[i] = NULL;
        return;
    }
    if (p == __AXStackHead[i]) {
        __AXStackHead[i] = p->next;
        __AXStackHead[i]->prev = NULL;
        return;
    }
    if (p == __AXStackTail[i]) {
        __AXStackTail[i] = p->prev;
        __AXStackTail[i]->next = NULL;
        return;
    }
    p->prev->next = p->next;
    p->next->prev = p->prev;
}

void AXFreeVoice(AXVPB *p) {
    s32 old = OSDisableInterrupts();
    __AXRemoveFromStack(p);
    if (p->state == 1) {
        p->depop = 1;
    }
    __AXSetPBDefault(p);
    __AXPushFreeStack(p);
    OSRestoreInterrupts(old);
}

AXVPB *AXAcquireVoice(u32 priority, void (*callback)(void *p), u32 userContext) {
    s32 old;
    AXVPB *p;

    old = OSDisableInterrupts();
    p = __AXPopFreeStack();
    if (p == NULL) {
        u32 i;
        for (i = 1; i < priority; i++) {
            p = __AXPopStackFromBottom(i);
            if (p != NULL) {
                if (p->state == 1) {
                    p->depop = 1;
                }
                if (p->callback != NULL) {
                    p->callback(p);
                }
                break;
            }
        }
    }
    if (p != NULL) {
        __AXPushStackHead(p, priority);
        p->callback = callback;
        p->userContext = userContext;
        __AXSetPBDefault(p);
    }
    OSRestoreInterrupts(old);
    return p;
}

void AXSetVoicePriority(AXVPB *p, u32 priority) {
    s32 old = OSDisableInterrupts();
    __AXRemoveFromStack(p);
    __AXPushStackHead(p, priority);
    OSRestoreInterrupts(old);
}
