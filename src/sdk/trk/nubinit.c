#include "MetroTRK/trk.h"

BOOL gTRKBigEndian;

static BOOL TRKInitializeEndian(void) {
    ui8 endian[4];
    BOOL result = 1;

    gTRKBigEndian = 1;

    endian[0] = 0x12;
    endian[1] = 0x34;
    endian[2] = 0x56;
    endian[3] = 0x78;

    if (*(ui32*)endian == 0x12345678) {
        gTRKBigEndian = 1;
    } else if (*(ui32*)endian == 0x78563412) {
        gTRKBigEndian = 0;
    } else {
        result = 0;
    }

    return result;
}

void TRKNubWelcome(void) {
    TRK_board_display("MetroTRK for Revolution v0.1");
}

DSError TRKTerminateNub(void) {
    TRKTerminateSerialHandler();
    return kNoError;
}

DSError TRKInitializeNub(void) {
    DSError err = kNoError;
    DSError err2;

    if (!TRKInitializeEndian()) {
        err = kDefaultError;
    }

    if (err == kNoError) {
        usr_put_initialize();
    }
    if (err == kNoError) {
        err = TRKInitializeEventQueue();
    }
    if (err == kNoError) {
        err = TRKInitializeMessageBuffers();
    }
    if (err == kNoError) {
        err = TRKInitializeDispatcher();
    }
    InitializeProgramEndTrap();
    if (err == kNoError) {
        err = TRKInitializeSerialHandler();
    }
    if (err == kNoError) {
        err = TRKInitializeTarget();
    }
    if (err == kNoError) {
        err2 = TRKInitializeIntDrivenUART(0xE100, 1, 0, &gTRKInputPendingPtr);
        TRKTargetSetInputPendingPtr(gTRKInputPendingPtr);
        if (err2 != kNoError) {
            err = err2;
        }
    }

    return err;
}
