#include <MetroTRK/trk.h>

static ui8 bUseSerialIO;

ui8 GetUseSerialIO(void) {
    return bUseSerialIO;
}

void SetUseSerialIO(ui8 sio) {
    bUseSerialIO = sio;
}
