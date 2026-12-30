#include <MetroTRK/trk.h>

extern ui8 GetUseSerialIO(void);
extern ui8 TRKAccessFile(ui32 cmd, ui32 handle, ui32* count, ui8* buffer);

int __TRK_write_console(ui32 handle, ui8* buffer, ui32* count, void* ref_con) {
    ui8 err;
    int result;
    ui32 r_count;

    if (GetUseSerialIO() == 0) {
        return 1;
    }
    if (GetTRKConnected() == 0) {
        return 1;
    }

    r_count = *count;
    err = TRKAccessFile(0xd0, 1, &r_count, buffer);
    *count = r_count;

    switch (err) {
    case 0:
        result = 0;
        break;
    case 2:
        result = 2;
        break;
    case 1:
    default:
        result = 1;
        break;
    }
    return result;
}

int __read_console(ui32 handle, ui8* buffer, ui32* count, void* ref_con) {
    ui8 err;
    int result;
    ui32 r_count;

    if (GetUseSerialIO() == 0) {
        return 1;
    }
    if (GetTRKConnected() == 0) {
        return 1;
    }

    r_count = *count;
    err = TRKAccessFile(0xd1, 0, &r_count, buffer);
    *count = r_count;

    switch (err) {
    case 0:
        result = 0;
        break;
    case 2:
        result = 2;
        break;
    case 1:
    default:
        result = 1;
        break;
    }
    return result;
}
