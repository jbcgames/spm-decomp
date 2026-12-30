#include "MetroTRK/trk.h"

DSError TRKDispatchMessage(TRKBuffer* msg) {
    DSError err = kDispatchError;

    TRKSetBufferPosition(msg, 0);

    switch (msg->data[4]) {
    case 0x01:
        err = TRKDoConnect(msg);
        break;
    case 0x02:
        err = TRKDoDisconnect(msg);
        break;
    case 0x03:
        err = TRKDoReset(msg);
        break;
    case 0x07:
        err = TRKDoOverride(msg);
        break;
    case 0x04:
        err = TRKDoVersions(msg);
        break;
    case 0x05:
        err = TRKDoSupportMask(msg);
        break;
    case 0x10:
        err = TRKDoReadMemory(msg);
        break;
    case 0x11:
        err = TRKDoWriteMemory(msg);
        break;
    case 0x12:
        err = TRKDoReadRegisters(msg);
        break;
    case 0x13:
        err = TRKDoWriteRegisters(msg);
        break;
    case 0x18:
        err = TRKDoContinue(msg);
        break;
    case 0x19:
        err = TRKDoStep(msg);
        break;
    case 0x1A:
        err = TRKDoStop(msg);
        break;
    case 0x17:
        err = TRKDoSetOption(msg);
        break;
    }

    return err;
}

DSError TRKInitializeDispatcher(void) {
    return kNoError;
}
