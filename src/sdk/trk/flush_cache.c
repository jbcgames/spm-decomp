#include "MetroTRK/trk.h"

asm void TRK_flush_cache(register ui32 addr, register int length) {
    nofralloc
    lis r5, 0xFFFF
    ori r5, r5, 0xFFF1
    and r5, r5, r3
    subf r3, r5, r3
    add r4, r4, r3
loop:
    dcbst 0, r5
    dcbf 0, r5
    sync
    icbi 0, r5
    addic r5, r5, 8
    subic. r4, r4, 8
    bge loop
    isync
    blr
}
