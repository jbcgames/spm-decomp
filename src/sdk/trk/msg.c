#include "MetroTRK/trk.h"

DSError TRKMessageSend(TRKBuffer* msg) {
    TRKWriteUARTN(msg->data, msg->length);
    return kNoError;
}
