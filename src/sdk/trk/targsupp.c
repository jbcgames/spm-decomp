#include <MetroTRK/trk.h>

asm DSError TRKAccessFile(ui32 cmd, ui32 handle, ui32* count, ui8* buffer) {
    nofralloc
    opword 0x0FE00000
    blr
}

asm DSError TRKOpenFile(ui32 cmd, ui32 handle, ui32* count, ui8* buffer) {
    nofralloc
    opword 0x0FE00000
    blr
}

asm DSError TRKCloseFile(ui32 cmd, ui32 handle, ui32* count, ui8* buffer) {
    nofralloc
    opword 0x0FE00000
    blr
}

asm DSError TRKPositionFile(ui32 cmd, ui32 handle, ui32* count, ui8* buffer) {
    nofralloc
    opword 0x0FE00000
    blr
}
