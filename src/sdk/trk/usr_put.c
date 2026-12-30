#include "MetroTRK/trk.h"
void OSReport(const char* str);


void usr_put_initialize(void) {
}

BOOL usr_puts_serial(const char* msg) {
    BOOL connect;
    char c;
    char buf[2];
    BOOL rv = 0;

    while (!rv && (c = *msg++) != '\0') {
        connect = GetTRKConnected();
        buf[0] = c;
        buf[1] = '\0';
        SetTRKConnected(0);
        OSReport(buf);
        SetTRKConnected(connect);
        rv = 0;
    }

    return rv;
}
