#include "MetroTRK/trk.h"

static ui32 gTRKMsgSequence;
static BOOL gTRKConnected;

void SetUseSerialIO(ui8 use);
DSError TRKTargetStop(void);
ui32 TRKTargetGetPC(void);
DSError TRKTargetSingleStep(ui32 count, BOOL stepOver);
DSError TRKTargetStepOutOfRange(ui32 start, ui32 end, BOOL stepOver);
DSError TRKTargetAccessDefault(ui32 first, ui32 last, TRKBuffer* b, ui32* length, BOOL read);
DSError TRKTargetAccessFP(ui32 first, ui32 last, TRKBuffer* b, ui32* length, BOOL read);
DSError TRKTargetAccessExtended1(ui32 first, ui32 last, TRKBuffer* b, ui32* length, BOOL read);
DSError TRKTargetAccessExtended2(ui32 first, ui32 last, TRKBuffer* b, ui32* length, BOOL read);
DSError TRKTargetAccessMemory(void* data, ui32 start, ui32* length, ui32 accessType, BOOL read);
void __TRK_copy_vectors(void);
void __TRK_reset(void);

static DSError TRKStandardACK(TRKBuffer* b, ui8 command, ui8 replyError) {
    ui8 header[0x40];

    TRK_memset(header, 0, 0x40);
    header[4] = command;
    *(ui32*)(header + 0x0C) = gTRKMsgSequence++;
    *(ui32*)(header + 0x00) = 0x40;
    header[8] = replyError;
    *(ui32*)(header + 0x0C) = gTRKMsgSequence++;
    TRKWriteUARTN(header, 0x40);
    return kNoError;
}

static DSError TRKDoError(TRKBuffer* b, ui8 replyError) {
    return TRKStandardACK(b, 0x80, replyError);
}

DSError TRKDoSetOption(TRKBuffer* b) {
    ui8 options = b->data[12];

    if (b->data[8] == 1) {
        usr_puts_serial("\nMetroTRK Option : SerialIO - ");
        if (options != 0) {
            usr_puts_serial("Enable\n");
        } else {
            usr_puts_serial("Disable\n");
        }
        SetUseSerialIO(options);
    }

    TRKStandardACK(b, 0x80, 0);
    return kNoError;
}

DSError TRKDoStop(TRKBuffer* b) {
    ui8 replyError;

    switch (TRKTargetStop()) {
    case 0:
        replyError = 0x00;
        break;
    case 0x704:
        replyError = 0x21;
        break;
    case 0x705:
        replyError = 0x22;
        break;
    case 0x706:
        replyError = 0x20;
        break;
    default:
        replyError = 0x01;
        break;
    }

    TRKStandardACK(b, 0x80, replyError);
    return kNoError;
}

DSError TRKDoStep(TRKBuffer* b) {
    DSError err;
    ui8 options;
    ui8 count;
    ui32 rangeStart;
    ui32 rangeEnd;
    ui32 pc;

    TRKSetBufferPosition(b, 0);
    options = b->data[8];
    rangeStart = *(ui32*)(b->data + 0x10);
    rangeEnd = *(ui32*)(b->data + 0x14);

    switch (options) {
    case 0x00:
    case 0x10:
        count = b->data[12];
        if (count < 1) {
            return TRKStandardACK(b, 0x80, 0x11);
        }
        break;
    case 0x01:
    case 0x11:
        pc = TRKTargetGetPC();
        if (pc < rangeStart || pc > rangeEnd) {
            return TRKStandardACK(b, 0x80, 0x11);
        }
        break;
    default:
        return TRKStandardACK(b, 0x80, 0x12);
    }

    if (!TRKTargetStopped()) {
        return TRKStandardACK(b, 0x80, 0x16);
    }

    err = TRKStandardACK(b, 0x80, 0x00);

    switch (options) {
    case 0x00:
    case 0x10:
        err = TRKTargetSingleStep(count, options == 0x10);
        break;
    case 0x01:
    case 0x11:
        err = TRKTargetStepOutOfRange(rangeStart, rangeEnd, options == 0x11);
        break;
    }

    return err;
}

DSError TRKDoContinue(TRKBuffer* b) {
    if (!TRKTargetStopped()) {
        return TRKStandardACK(b, 0x80, 0x16);
    }

    TRKStandardACK(b, 0x80, 0x00);
    return TRKTargetContinue();
}

DSError TRKDoWriteRegisters(TRKBuffer* b) {
    ui8 replyError;
    DSError error;
    ui8 options;
    ui16 firstRegister;
    ui16 lastRegister;
    ui32 length;
    ui8 header[0x40];

    options = b->data[8];
    firstRegister = *(ui16*)(b->data + 12);
    lastRegister = *(ui16*)(b->data + 16);

    TRKSetBufferPosition(b, 0);

    if (firstRegister > lastRegister) {
        return TRKStandardACK(b, 0x80, 0x14);
    }

    TRKSetBufferPosition(b, 0x40);

    switch (options) {
    case 0:
        error = TRKTargetAccessDefault(firstRegister, lastRegister, b, &length, 0);
        break;
    case 1:
        error = TRKTargetAccessFP(firstRegister, lastRegister, b, &length, 0);
        break;
    case 2:
        error = TRKTargetAccessExtended1(firstRegister, lastRegister, b, &length, 0);
        break;
    case 3:
        error = TRKTargetAccessExtended2(firstRegister, lastRegister, b, &length, 0);
        break;
    default:
        error = 0x703;
        break;
    }

    TRKResetBuffer(b, 0);

    if (error == kNoError) {
        TRK_memset(header, 0, 0x40);
        *(ui32*)(header + 0x00) = 0x40;
        header[4] = 0x80;
        header[8] = (ui8)error;
        *(ui32*)(header + 0x0C) = gTRKMsgSequence++;
        error = TRKAppendBuffer(b, header, 0x40);
    }

    if (error != kNoError) {
        switch (error) {
        case 0x703:
            replyError = 0x12;
            break;
        case 0x701:
            replyError = 0x14;
            break;
        case 0x302:
            replyError = 0x02;
            break;
        case 0x702:
            replyError = 0x15;
            break;
        case 0x704:
            replyError = 0x21;
            break;
        case 0x705:
            replyError = 0x22;
            break;
        case 0x706:
            replyError = 0x20;
            break;
        default:
            replyError = 0x03;
            break;
        }
        return TRKStandardACK(b, 0x80, replyError);
    }

    return TRKMessageSend(b);
}

DSError TRKDoReadRegisters(TRKBuffer* b) {
    DSError error;
    ui16 firstRegister;
    ui16 lastRegister;
    ui32 length;
    ui8 replyError;
    ui8 header[0x40];

    firstRegister = *(ui16*)(b->data + 12);
    lastRegister = *(ui16*)(b->data + 16);

    if (firstRegister > lastRegister) {
        return TRKStandardACK(b, 0x80, 0x14);
    }

    header[4] = 0x80;
    *(ui32*)(header + 0x00) = 0x468;
    *(ui32*)(header + 0x0C) = gTRKMsgSequence++;

    TRKResetBuffer(b, 0);
    TRKAppendBuffer_ui8(b, header, 0x40);

    error = TRKTargetAccessDefault(0, 0x24, b, &length, 1);
    if (error == kNoError) {
        error = TRKTargetAccessFP(0, 0x21, b, &length, 1);
    }
    if (error == kNoError) {
        error = TRKTargetAccessExtended1(0, 0x60, b, &length, 1);
    }
    if (error == kNoError) {
        error = TRKTargetAccessExtended2(0, 0x1F, b, &length, 1);
    }

    if (error != kNoError) {
        switch (error) {
        case 0x703:
            replyError = 0x12;
            break;
        case 0x701:
            replyError = 0x14;
            break;
        case 0x702:
            replyError = 0x15;
            break;
        case 0x704:
            replyError = 0x21;
            break;
        case 0x705:
            replyError = 0x22;
            break;
        case 0x706:
            replyError = 0x20;
            break;
        default:
            replyError = 0x03;
            break;
        }
        return TRKStandardACK(b, 0x80, replyError);
    }

    return TRKMessageSend(b);
}

DSError TRKDoWriteMemory(TRKBuffer* b) {
    ui8 replyError;
    ui8 __attribute__((aligned(32))) buf[0x820];
    DSError error;
    ui8 options;
    ui32 start;
    ui32 length;
    ui8 header[0x40];

    ui16 len;
    options = b->data[8];
    start = *(ui32*)(b->data + 16);
    len = *(ui16*)(b->data + 12);

    if (options & 2) {
        return TRKStandardACK(b, 0x80, 0x12);
    }

    length = len;
    TRKSetBufferPosition(b, 0x40);
    TRKReadBuffer(b, buf, length);

    error = TRKTargetAccessMemory(buf, start, &length, (options & 8) ? 0 : 1, 0);
    TRKResetBuffer(b, 0);

    if (error == kNoError) {
        TRK_memset(header, 0, 0x40);
        *(ui32*)(header + 0x00) = 0x40;
        header[4] = 0x80;
        header[8] = (ui8)error;
        *(ui32*)(header + 0x0C) = gTRKMsgSequence++;
        error = TRKAppendBuffer(b, header, 0x40);
    }

    if (error != kNoError) {
        switch (error) {
        case 0x700:
            replyError = 0x15;
            break;
        case 0x702:
            replyError = 0x13;
            break;
        case 0x704:
            replyError = 0x21;
            break;
        case 0x705:
            replyError = 0x22;
            break;
        case 0x706:
            replyError = 0x20;
            break;
        default:
            replyError = 0x03;
            break;
        }
        return TRKStandardACK(b, 0x80, replyError);
    }

    return TRKMessageSend(b);
}

DSError TRKDoReadMemory(TRKBuffer* b) {
    ui8 __attribute__((aligned(32))) buf[0x820];
    DSError error;
    ui8 replyError;
    ui8 options;
    ui32 start;
    ui32 length;
    ui8 header[0x40];

    ui16 len;
    options = b->data[8];
    start = *(ui32*)(b->data + 16);
    len = *(ui16*)(b->data + 12);

    if (options & 2) {
        return TRKStandardACK(b, 0x80, 0x12);
    }

    length = len;
    error = TRKTargetAccessMemory(buf, start, &length, (options & 8) ? 0 : 1, 1);
    TRKResetBuffer(b, 0);

    if (error == kNoError) {
        TRK_memset(header, 0, 0x40);
        *(ui32*)(header + 0x00) = length + 0x40;
        header[8] = (ui8)error;
        header[4] = 0x80;
        *(ui32*)(header + 0x0C) = gTRKMsgSequence++;
        TRKAppendBuffer(b, header, 0x40);
        if (options & 0x40) {
            error = TRKAppendBuffer(b, buf + (start & 0x1F), length);
        } else {
            error = TRKAppendBuffer(b, buf, length);
        }
    }

    if (error != kNoError) {
        switch (error) {
        case 0x700:
            replyError = 0x15;
            break;
        case 0x702:
            replyError = 0x13;
            break;
        case 0x704:
            replyError = 0x21;
            break;
        case 0x705:
            replyError = 0x22;
            break;
        case 0x706:
            replyError = 0x20;
            break;
        default:
            replyError = 0x03;
            break;
        }
        return TRKStandardACK(b, 0x80, replyError);
    }

    return TRKMessageSend(b);
}

DSError TRKDoSupportMask(TRKBuffer* b) {
    return kNoError;
}

DSError TRKDoVersions(TRKBuffer* b) {
    return kNoError;
}

DSError TRKDoOverride(TRKBuffer* b) {
    TRKStandardACK(b, 0x80, 0);
    __TRK_copy_vectors();
    return kNoError;
}

DSError TRKDoReset(TRKBuffer* b) {
    TRKStandardACK(b, 0x80, 0);
    __TRK_reset();
    return kNoError;
}

DSError TRKDoDisconnect(TRKBuffer* b) {
    TRKEvent event;

    gTRKConnected = 0;
    TRKStandardACK(b, 0x80, 0);
    TRKConstructEvent(&event, kShutdownEvent);
    TRKPostEvent(&event);
    return kNoError;
}

DSError TRKDoConnect(TRKBuffer* b) {
    gTRKConnected = 1;
    return TRKStandardACK(b, 0x80, 0);
}

void SetTRKConnected(BOOL connected) {
    gTRKConnected = connected;
}

BOOL GetTRKConnected(void) {
    return gTRKConnected;
}
