#include "MetroTRK/trk.h"

volatile ui8* gTRKInputPendingPtr;

typedef struct FramingState {
    int msgBufID;
    TRKBuffer* buffer;
    ui32 receiveState;
    BOOL escape;
    ui32 fcsType;
    ui32 fcs;
} FramingState;

static FramingState gTRKFramingState;

DSError TRKTerminateSerialHandler(void) {
    return kNoError;
}

DSError TRKInitializeSerialHandler(void) {
    gTRKFramingState.msgBufID = kInvalidMessageBufferId;
    gTRKFramingState.receiveState = 0;
    gTRKFramingState.escape = 0;
    return kNoError;
}

void TRKProcessInput(int bufferIdx) {
    TRKEvent event;

    TRKConstructEvent(&event, kRequestEvent);
    event.msgBufID = bufferIdx;
    gTRKFramingState.msgBufID = kInvalidMessageBufferId;
    TRKPostEvent(&event);
}

void TRKGetInput(void) {
    TRKBuffer* msgBuffer;
    int bufID;

    bufID = TRKTestForPacket();
    if (bufID != kInvalidMessageBufferId) {
        msgBuffer = TRKGetBuffer(bufID);
        TRKProcessInput(bufID);
    }
}

int TRKTestForPacket(void) {
    int bytes;
    int batch;
    DSError err;
    TRKBuffer* b;
    int id;
    ui8 header[0x40];
    ui8 payloadBuf[0x880];

    bytes = TRKPollUART();
    if (bytes <= 0) {
        return kInvalidMessageBufferId;
    }

    id = TRKGetFreeBuffer(&batch, &b);
    TRKSetBufferPosition(b, 0);

    if (TRKReadUARTN(header, 0x40) == 0) {
        TRKAppendBuffer_ui8(b, header, 0x40);
        id = batch;
        bytes = *(int*)header - 0x40;
        if (bytes > 0) {
            if (TRKReadUARTN(payloadBuf, bytes) == 0) {
                TRKAppendBuffer_ui8(b, payloadBuf, *(int*)header);
            } else {
                TRKReleaseBuffer(id);
                id = kInvalidMessageBufferId;
            }
        }
    } else {
        TRKReleaseBuffer(id);
        id = kInvalidMessageBufferId;
    }

    return id;
}
