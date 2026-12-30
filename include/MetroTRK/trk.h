#ifndef METROTRK_TRK_H
#define METROTRK_TRK_H

typedef unsigned char ui8;
typedef unsigned short ui16;
typedef unsigned int ui32;
typedef unsigned long long ui64;
typedef signed int si32;
typedef int DSError;
typedef int BOOL;

#define kNoError 0
#define kDefaultError 1
#define kEventQueueFull 0x100
#define kNoMessageBufferAvailable 0x300
#define kMessageBufferOverflow 0x301
#define kMessageBufferReadError 0x302
#define kDispatchError 0x500

#define kInvalidMessageBufferId (-1)
#define kMessageBufferNum 3
#define kMessageBufferSize 0x880

typedef enum NubEventType {
    kNullEvent = 0,
    kShutdownEvent = 1,
    kRequestEvent = 2,
    kBreakpointEvent = 3,
    kExceptionEvent = 4,
    kSupportEvent = 5
} NubEventType;

typedef struct TRKEvent {
    NubEventType eventType;
    ui32 eventID;
    int msgBufID;
} TRKEvent;

typedef struct TRKBuffer {
    ui32 mutex;
    BOOL isInUse;
    ui32 length;
    ui32 position;
    ui8 data[kMessageBufferSize];
} TRKBuffer;

typedef struct TRKEventQueue {
    ui32 mutex;
    int count;
    int next;
    TRKEvent events[2];
    ui32 nextID;
} TRKEventQueue;

extern BOOL gTRKBigEndian;
extern volatile ui8* gTRKInputPendingPtr;

void* TRK_memcpy(void* dst, const void* src, ui32 n);
void* TRK_memset(void* dst, int val, ui32 n);

DSError TRKInitializeMutex(void* mutex);
DSError TRKAcquireMutex(void* mutex);
DSError TRKReleaseMutex(void* mutex);

void TRKConstructEvent(TRKEvent* event, NubEventType eventType);
void TRKDestructEvent(TRKEvent* event);
DSError TRKPostEvent(TRKEvent* event);
BOOL TRKGetNextEvent(TRKEvent* event);
DSError TRKInitializeEventQueue(void);

DSError TRKInitializeMessageBuffers(void);
DSError TRKGetFreeBuffer(int* msgID, TRKBuffer** outBuffer);
TRKBuffer* TRKGetBuffer(int msgID);
void TRKReleaseBuffer(int msgID);
void TRKResetBuffer(TRKBuffer* msg, BOOL keepData);
DSError TRKSetBufferPosition(TRKBuffer* msg, ui32 pos);
DSError TRKAppendBuffer(TRKBuffer* msg, const void* data, ui32 length);
DSError TRKReadBuffer(TRKBuffer* msg, void* data, ui32 length);
DSError TRKAppendBuffer1_ui64(TRKBuffer* msg, const ui64 data);
DSError TRKAppendBuffer_ui8(TRKBuffer* msg, const ui8* data, int count);
DSError TRKAppendBuffer_ui32(TRKBuffer* msg, const ui32* data, int count);
DSError TRKReadBuffer1_ui64(TRKBuffer* msg, ui64* data);
DSError TRKReadBuffer_ui8(TRKBuffer* msg, ui8* data, int count);
DSError TRKReadBuffer_ui32(TRKBuffer* msg, ui32* data, int count);

DSError TRKMessageSend(TRKBuffer* msg);
DSError TRKInitializeSerialHandler(void);
DSError TRKTerminateSerialHandler(void);
void TRKProcessInput(int bufferIdx);
void TRKGetInput(void);
int TRKTestForPacket(void);

void usr_put_initialize(void);
BOOL usr_puts_serial(const char* msg);

DSError TRKInitializeDispatcher(void);
DSError TRKDispatchMessage(TRKBuffer* msg);

void TRK_board_display(char* str);
void InitializeProgramEndTrap(void);
DSError TRKInitializeTarget(void);
DSError TRKInitializeIntDrivenUART(ui32 baud, ui8 r4, ui8 r5, volatile ui8** ptr);
void TRKTargetSetInputPendingPtr(volatile ui8* ptr);
DSError TRKTargetInterrupt(TRKEvent* event);
DSError TRKTargetSupportRequest(void);
BOOL TRKTargetStopped(void);
DSError TRKTargetContinue(void);

int TRKPollUART(void);
int TRKReadUARTN(void* bytes, ui32 length);
int TRKWriteUARTN(const void* bytes, ui32 length);

BOOL GetTRKConnected(void);
void SetTRKConnected(BOOL connected);

DSError TRKDoConnect(TRKBuffer* msg);
DSError TRKDoDisconnect(TRKBuffer* msg);
DSError TRKDoReset(TRKBuffer* msg);
DSError TRKDoOverride(TRKBuffer* msg);
DSError TRKDoVersions(TRKBuffer* msg);
DSError TRKDoSupportMask(TRKBuffer* msg);
DSError TRKDoReadMemory(TRKBuffer* msg);
DSError TRKDoWriteMemory(TRKBuffer* msg);
DSError TRKDoReadRegisters(TRKBuffer* msg);
DSError TRKDoWriteRegisters(TRKBuffer* msg);
DSError TRKDoContinue(TRKBuffer* msg);
DSError TRKDoStep(TRKBuffer* msg);
DSError TRKDoStop(TRKBuffer* msg);
DSError TRKDoSetOption(TRKBuffer* msg);

#endif
