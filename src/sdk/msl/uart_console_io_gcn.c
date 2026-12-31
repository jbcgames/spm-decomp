typedef unsigned long size_t;
extern unsigned int OSGetConsoleType(void);
extern int InitializeUART(int baudRate);
extern int WriteUARTN(const void* buf, unsigned long len);
extern int __TRK_write_console(unsigned long handle, unsigned char* buffer, size_t* count, void* ref_con);

static inline int __init_uart_console(void) {
    int err = 0;
    static int initialized = 0;
    if (initialized == 0) {
        err = InitializeUART(57600);
        if (err == 0) {
            initialized = 1;
        }
    }
    return err;
}

int __write_console(unsigned long handle, unsigned char* buffer, size_t* count, void* ref_con) {
    if ((OSGetConsoleType() & 0x20000000) == 0) {
        int __r = 0;
        if (__init_uart_console() != 0) {
            return 1;
        }
        if (WriteUARTN(buffer, *count) != 0) {
            *count = 0;
            return 1;
        }
    }
    __TRK_write_console(handle, buffer, count, ref_con);
    return 0;
}

int __close_console(unsigned long handle) {
    return 0;
}
