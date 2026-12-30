#include "MetroTRK/trk.h"

void TRKNubMainLoop(void) {
    TRKEvent event;
    BOOL isShutdownRequested = 0;
    BOOL isNewInput = 0;

    while (!isShutdownRequested) {
        if (TRKGetNextEvent(&event)) {
            isNewInput = 0;
            switch (event.eventType) {
            case kNullEvent:
                break;
            case kRequestEvent:
                TRKDispatchMessage(TRKGetBuffer(event.msgBufID));
                break;
            case kShutdownEvent:
                isShutdownRequested = 1;
                break;
            case kBreakpointEvent:
            case kExceptionEvent:
                TRKTargetInterrupt(&event);
                break;
            case kSupportEvent:
                TRKTargetSupportRequest();
                break;
            }
            TRKDestructEvent(&event);
        } else if (!isNewInput || *gTRKInputPendingPtr != 0) {
            isNewInput = 1;
            TRKGetInput();
        } else {
            if (!TRKTargetStopped()) {
                TRKTargetContinue();
            }
            isNewInput = 0;
        }
    }
}
