#include <MetroTRK/trk.h>

typedef int (*DBCommInitFunc)(volatile ui8**, void*);
typedef int (*DBCommFunc)(void);
typedef int (*DBCommReadFunc)(void*, ui32);
typedef int (*DBCommWriteFunc)(const void*, ui32);

typedef struct {
    DBCommInitFunc initialize_func;
    DBCommFunc init_interrupts_func;
    DBCommFunc shutdown_func;
    DBCommFunc peek_func;
    DBCommReadFunc read_func;
    DBCommWriteFunc write_func;
    DBCommFunc open_func;
    DBCommFunc close_func;
    DBCommFunc pre_continue_func;
    DBCommFunc post_stop_func;
} DBCommTable;

extern DBCommTable gDBCommTable;
extern ui8 TRK_Use_BBA;

extern void TRKInterruptHandler(void);
extern void PPCHalt(void);
extern void ICInvalidateRange(void* addr, ui32 size);
extern void DCFlushRange(void* addr, ui32 size);
extern void OSReport(const char* fmt, ...);
extern void OSEnableScheduler(void);

extern int udp_cc_initialize(volatile ui8**, void*);
extern int udp_cc_open(void);
extern int udp_cc_close(void);
extern int udp_cc_read(void*, ui32);
extern int udp_cc_write(const void*, ui32);
extern int udp_cc_shutdown(void);
extern int udp_cc_peek(void);
extern int udp_cc_pre_continue(void);
extern int udp_cc_post_stop(void);

extern int gdev_cc_initialize(volatile ui8**, void*);
extern int gdev_cc_open(void);
extern int gdev_cc_close(void);
extern int gdev_cc_read(void*, ui32);
extern int gdev_cc_write(const void*, ui32);
extern int gdev_cc_shutdown(void);
extern int gdev_cc_peek(void);
extern int gdev_cc_pre_continue(void);
extern int gdev_cc_post_stop(void);
extern int gdev_cc_initinterrupts(void);

void TRKEXICallBack(int r3, void* ctx);

asm void TRKLoadContext(void* ctx, ui32 r4) {
    nofralloc
    lwz r0, 0(r3)
    lwz r1, 4(r3)
    lwz r2, 8(r3)
    lhz r5, 0x1a2(r3)
    rlwinm. r6, r5, 0, 30, 30
    beq L_not_exc
    rlwinm r5, r5, 0, 31, 29
    sth r5, 0x1a2(r3)
    lmw r5, 0x14(r3)
    b L_done_gprs
L_not_exc:
    lmw r13, 0x34(r3)
L_done_gprs:
    mr r31, r3
    mr r3, r4
    lwz r4, 0x80(r31)
    mtcrf 255, r4
    lwz r4, 0x84(r31)
    mtlr r4
    lwz r4, 0x88(r31)
    mtctr r4
    lwz r4, 0x8c(r31)
    mtxer r4
    mfmsr r4
    rlwinm r4, r4, 0, 17, 15
    rlwinm r4, r4, 0, 31, 29
    mtmsr r4
    mtsprg 1, r2
    lwz r4, 0xc(r31)
    mtsprg 2, r4
    lwz r4, 0x10(r31)
    mtsprg 3, r4
    lwz r2, 0x198(r31)
    lwz r4, 0x19c(r31)
    lwz r31, 0x7c(r31)
    b TRKInterruptHandler
}

void TRKUARTInterruptHandler(void) {
}

void InitializeProgramEndTrap(void) {
    static const ui32 EndofProgramInstruction = 0x00454E44;
    ui8* p = (ui8*)PPCHalt;
    TRK_memcpy(p + 4, &EndofProgramInstruction, 4);
    ICInvalidateRange(p + 4, 4);
    DCFlushRange(p + 4, 4);
}

void TRK_board_display(char* str) {
    OSReport("%s\n", str);
}

void UnreserveEXI2Port(void) {
    gDBCommTable.pre_continue_func();
}

void ReserveEXI2Port(void) {
    gDBCommTable.post_stop_func();
}

int TRKWriteUARTN(const void* bytes, ui32 length) {
    int err = gDBCommTable.write_func(bytes, length);
    return (err == 0) ? 0 : -1;
}

int TRKReadUARTN(void* bytes, ui32 length) {
    int err = gDBCommTable.read_func(bytes, length);
    return (err == 0) ? 0 : -1;
}

int TRKPollUART(void) {
    return gDBCommTable.peek_func();
}

void EnableEXI2Interrupts(void) {
    if (!TRK_Use_BBA && gDBCommTable.init_interrupts_func != 0) {
        gDBCommTable.init_interrupts_func();
    }
}

DSError TRKInitializeIntDrivenUART(ui32 r3, ui8 r4, ui8 r5, volatile ui8** ptr) {
    gDBCommTable.initialize_func(ptr, (void*)TRKEXICallBack);
    gDBCommTable.open_func();
    return 0;
}

int InitMetroTRKCommTable(int hwId) {
    int result = 0;

    OSReport("Devkit set to : %ld\n", hwId);
    OSReport("MetroTRK : Sizeof Reply - %ld bytes\n", 0x40);
    TRK_Use_BBA = 0;

    if (hwId == 2) {
        OSReport("MetroTRK : Set to BBA\n");
        TRK_Use_BBA = 1;
        gDBCommTable.initialize_func = udp_cc_initialize;
        gDBCommTable.open_func = udp_cc_open;
        gDBCommTable.close_func = udp_cc_close;
        gDBCommTable.read_func = udp_cc_read;
        gDBCommTable.write_func = udp_cc_write;
        gDBCommTable.shutdown_func = udp_cc_shutdown;
        gDBCommTable.peek_func = udp_cc_peek;
        gDBCommTable.pre_continue_func = udp_cc_pre_continue;
        gDBCommTable.post_stop_func = udp_cc_post_stop;
        gDBCommTable.init_interrupts_func = 0;
    } else if (hwId == 1) {
        OSReport("MetroTRK : Set to NDEV hardware\n");
        gDBCommTable.initialize_func = gdev_cc_initialize;
        gDBCommTable.open_func = gdev_cc_open;
        gDBCommTable.close_func = gdev_cc_close;
        gDBCommTable.read_func = gdev_cc_read;
        gDBCommTable.write_func = gdev_cc_write;
        gDBCommTable.shutdown_func = gdev_cc_shutdown;
        gDBCommTable.peek_func = gdev_cc_peek;
        gDBCommTable.pre_continue_func = gdev_cc_pre_continue;
        gDBCommTable.post_stop_func = gdev_cc_post_stop;
        gDBCommTable.init_interrupts_func = gdev_cc_initinterrupts;
    } else {
        OSReport("MetroTRK : Set to UNKNOWN hardware. (%ld)\n", hwId);
        OSReport("MetroTRK : Invalid hardware ID passed from OS\n");
        OSReport("MetroTRK : Defaulting to GDEV Hardware\n");
        return 1;
    }

    return result;
}

void TRKEXICallBack(int r3, void* ctx) {
    OSEnableScheduler();
    TRKLoadContext(ctx, 0x500);
}
