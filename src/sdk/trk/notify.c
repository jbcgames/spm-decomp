#include "MetroTRK/trk.h"

void TRKTargetAddStopInfo(TRKBuffer* b);
void TRKTargetAddExceptionInfo(TRKBuffer* b);
DSError TRKRequestSend(TRKBuffer* msgBuf, int* bufferId, ui32 p1, ui32 p2, int p3);

DSError TRKDoNotifyStopped(int cmd) {
    int reqIdx;
    int bufIdx;
    TRKBuffer* msg;
    DSError err;

    err = TRKGetFreeBuffer(&bufIdx, &msg);
    if (err == kNoError) {
        if (err == kNoError) {
            if (cmd == 0x90) {
                TRKTargetAddStopInfo(msg);
            } else {
                TRKTargetAddExceptionInfo(msg);
            }
        }
        err = TRKRequestSend(msg, &reqIdx, 2, 3, 1);
        if (err == kNoError) {
            TRKReleaseBuffer(reqIdx);
        }
        TRKReleaseBuffer(bufIdx);
    }

    return err;
}
