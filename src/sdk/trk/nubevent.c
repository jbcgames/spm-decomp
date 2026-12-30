#include "MetroTRK/trk.h"

static TRKEventQueue gTRKEventQueue;

void TRKDestructEvent(TRKEvent* event) {
    TRKReleaseBuffer(event->msgBufID);
}

void TRKConstructEvent(TRKEvent* event, NubEventType eventType) {
    event->eventType = eventType;
    event->eventID = 0;
    event->msgBufID = kInvalidMessageBufferId;
}

DSError TRKPostEvent(TRKEvent* event) {
    DSError err = kNoError;
    int nextEventID;

    TRKAcquireMutex(&gTRKEventQueue);

    if (gTRKEventQueue.count == 2) {
        err = kEventQueueFull;
    } else {
        nextEventID = (gTRKEventQueue.next + gTRKEventQueue.count) % 2;
        TRK_memcpy(&gTRKEventQueue.events[nextEventID], event, sizeof(TRKEvent));
        gTRKEventQueue.events[nextEventID].eventID = gTRKEventQueue.nextID;
        if (++gTRKEventQueue.nextID < 0x100) {
            gTRKEventQueue.nextID = 0x100;
        }
        gTRKEventQueue.count++;
    }

    TRKReleaseMutex(&gTRKEventQueue);
    return err;
}

BOOL TRKGetNextEvent(TRKEvent* event) {
    BOOL status = 0;

    TRKAcquireMutex(&gTRKEventQueue);

    if (gTRKEventQueue.count > 0) {
        TRK_memcpy(event, &gTRKEventQueue.events[gTRKEventQueue.next], sizeof(TRKEvent));
        gTRKEventQueue.count--;
        if (++gTRKEventQueue.next == 2) {
            gTRKEventQueue.next = 0;
        }
        status = 1;
    }

    TRKReleaseMutex(&gTRKEventQueue);
    return status;
}

DSError TRKInitializeEventQueue(void) {
    TRKInitializeMutex(&gTRKEventQueue);
    TRKAcquireMutex(&gTRKEventQueue);
    gTRKEventQueue.count = 0;
    gTRKEventQueue.next = 0;
    gTRKEventQueue.nextID = 0x100;
    TRKReleaseMutex(&gTRKEventQueue);
    return kNoError;
}
