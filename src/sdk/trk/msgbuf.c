#include "MetroTRK/trk.h"

static TRKBuffer gTRKMsgBufs[kMessageBufferNum];

static void TRKSetBufferUsed(TRKBuffer* msg, BOOL state) {
    msg->isInUse = state;
}

static DSError TRKAppendBuffer1_ui8(TRKBuffer* buffer, const ui8 data) {
    if (buffer->position >= kMessageBufferSize) {
        return kMessageBufferOverflow;
    }

    buffer->data[buffer->position++] = data;
    buffer->length++;
    return kNoError;
}

static DSError TRKAppendBuffer1_ui32(TRKBuffer* buffer, const ui32 data) {
    ui8* bigEndianData;
    ui8* byteData;
    ui8 swapBuffer[sizeof(data)];

    if (gTRKBigEndian) {
        bigEndianData = (ui8*)&data;
    } else {
        byteData = (ui8*)&data;
        bigEndianData = swapBuffer;

        swapBuffer[0] = byteData[3];
        swapBuffer[1] = byteData[2];
        swapBuffer[2] = byteData[1];
        swapBuffer[3] = byteData[0];
    }

    return TRKAppendBuffer(buffer, (const void*)bigEndianData, sizeof(data));
}

static DSError TRKReadBuffer1_ui8(TRKBuffer* buffer, ui8* data) {
    return TRKReadBuffer(buffer, (void*)data, 1);
}

static DSError TRKReadBuffer1_ui32(TRKBuffer* buffer, ui32* data) {
    DSError err;
    ui8* bigEndianData;
    ui8* byteData;
    ui8 swapBuffer[sizeof(*data)];

    if (gTRKBigEndian) {
        bigEndianData = (ui8*)data;
    } else {
        bigEndianData = swapBuffer;
    }

    err = TRKReadBuffer(buffer, (void*)bigEndianData, sizeof(*data));

    if (!gTRKBigEndian && err == kNoError) {
        byteData = (ui8*)data;
        byteData[0] = bigEndianData[3];
        byteData[1] = bigEndianData[2];
        byteData[2] = bigEndianData[1];
        byteData[3] = bigEndianData[0];
    }

    return err;
}

DSError TRKReadBuffer_ui32(TRKBuffer* buffer, ui32* data, int count) {
    DSError err;
    int i;

    for (i = 0, err = kNoError; err == kNoError && i < count; i++) {
        err = TRKReadBuffer1_ui32(buffer, &(data[i]));
    }

    return err;
}

DSError TRKReadBuffer_ui8(TRKBuffer* buffer, ui8* data, int count) {
    DSError err;
    int i;

    for (i = 0, err = kNoError; err == kNoError && i < count; i++) {
        err = TRKReadBuffer1_ui8(buffer, &(data[i]));
    }

    return err;
}

DSError TRKReadBuffer1_ui64(TRKBuffer* buffer, ui64* data) {
    DSError err;
    ui8* bigEndianData;
    ui8* byteData;
    ui8 swapBuffer[sizeof(*data)];

    if (gTRKBigEndian) {
        bigEndianData = (ui8*)data;
    } else {
        bigEndianData = swapBuffer;
    }

    err = TRKReadBuffer(buffer, (void*)bigEndianData, sizeof(*data));

    if (!gTRKBigEndian && err == kNoError) {
        byteData = (ui8*)data;
        byteData[0] = bigEndianData[7];
        byteData[1] = bigEndianData[6];
        byteData[2] = bigEndianData[5];
        byteData[3] = bigEndianData[4];
        byteData[4] = bigEndianData[3];
        byteData[5] = bigEndianData[2];
        byteData[6] = bigEndianData[1];
        byteData[7] = bigEndianData[0];
    }

    return err;
}

DSError TRKAppendBuffer_ui32(TRKBuffer* buffer, const ui32* data, int count) {
    DSError err;
    int i;

    for (i = 0, err = kNoError; err == kNoError && i < count; i++) {
        err = TRKAppendBuffer1_ui32(buffer, data[i]);
    }

    return err;
}

DSError TRKAppendBuffer_ui8(TRKBuffer* buffer, const ui8* data, int count) {
    DSError err;
    int i;

    for (i = 0, err = kNoError; err == kNoError && i < count; i++) {
        err = TRKAppendBuffer1_ui8(buffer, data[i]);
    }

    return err;
}

DSError TRKAppendBuffer1_ui64(TRKBuffer* buffer, const ui64 data) {
    ui8* bigEndianData;
    ui8* byteData;
    ui8 swapBuffer[sizeof(data)];

    if (gTRKBigEndian) {
        bigEndianData = (ui8*)&data;
    } else {
        byteData = (ui8*)&data;
        bigEndianData = swapBuffer;

        swapBuffer[0] = byteData[7];
        swapBuffer[1] = byteData[6];
        swapBuffer[2] = byteData[5];
        swapBuffer[3] = byteData[4];
        swapBuffer[4] = byteData[3];
        swapBuffer[5] = byteData[2];
        swapBuffer[6] = byteData[1];
        swapBuffer[7] = byteData[0];
    }

    return TRKAppendBuffer(buffer, (const void*)bigEndianData, sizeof(data));
}

DSError TRKReadBuffer(TRKBuffer* msg, void* data, ui32 length) {
    DSError err = kNoError;
    ui32 bytesLeft;

    if (length == 0) {
        return kNoError;
    }

    bytesLeft = msg->length - msg->position;
    if (length > bytesLeft) {
        err = kMessageBufferReadError;
        length = bytesLeft;
    }

    TRK_memcpy(data, msg->data + msg->position, length);
    msg->position += length;
    return err;
}

DSError TRKAppendBuffer(TRKBuffer* msg, const void* data, ui32 length) {
    DSError err = kNoError;
    ui32 bytesLeft;

    if (length == 0) {
        return kNoError;
    }

    bytesLeft = kMessageBufferSize - msg->position;
    if (bytesLeft < length) {
        err = kMessageBufferOverflow;
        length = bytesLeft;
    }

    if (length == 1) {
        msg->data[msg->position] = ((ui8*)data)[0];
    } else {
        TRK_memcpy(msg->data + msg->position, data, length);
    }

    msg->position += length;
    msg->length = msg->position;
    return err;
}

DSError TRKSetBufferPosition(TRKBuffer* msg, ui32 pos) {
    DSError err = kNoError;

    if (pos > kMessageBufferSize) {
        err = kMessageBufferOverflow;
    } else {
        msg->position = pos;
        if (pos > msg->length) {
            msg->length = pos;
        }
    }

    return err;
}

void TRKResetBuffer(TRKBuffer* msg, BOOL keepData) {
    msg->length = 0;
    msg->position = 0;

    if (!keepData) {
        TRK_memset(msg->data, 0, kMessageBufferSize);
    }
}

void TRKReleaseBuffer(int msgID) {
    TRKBuffer* msg;

    if (msgID != kInvalidMessageBufferId && msgID >= 0 && msgID < kMessageBufferNum) {
        msg = &gTRKMsgBufs[msgID];
        TRKAcquireMutex(msg);
        TRKSetBufferUsed(msg, 0);
        TRKReleaseMutex(msg);
    }
}

TRKBuffer* TRKGetBuffer(int msgID) {
    TRKBuffer* buf = 0;

    if (msgID >= 0 && msgID < kMessageBufferNum) {
        buf = &gTRKMsgBufs[msgID];
    }

    return buf;
}

DSError TRKGetFreeBuffer(int* msgID, TRKBuffer** outBuffer) {
    DSError err = kNoMessageBufferAvailable;
    int i;

    *outBuffer = 0;

    for (i = 0; i < kMessageBufferNum; i++) {
        TRKBuffer* buf = TRKGetBuffer(i);

        TRKAcquireMutex(buf);
        if (!buf->isInUse) {
            TRKResetBuffer(buf, 1);
            TRKSetBufferUsed(buf, 1);
            err = kNoError;
            *outBuffer = buf;
            *msgID = i;
            i = kMessageBufferNum;
        }
        TRKReleaseMutex(buf);
    }

    if (err == kNoMessageBufferAvailable) {
        usr_puts_serial("ERROR : No buffer available\n");
    }

    return err;
}

DSError TRKInitializeMessageBuffers(void) {
    int i;

    for (i = 0; i < kMessageBufferNum; i++) {
        TRKInitializeMutex(&gTRKMsgBufs[i]);
        TRKAcquireMutex(&gTRKMsgBufs[i]);
        TRKSetBufferUsed(&gTRKMsgBufs[i], 0);
        TRKReleaseMutex(&gTRKMsgBufs[i]);
    }

    return kNoError;
}
