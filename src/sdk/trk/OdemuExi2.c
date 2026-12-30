#include <common.h>
#define TRUE 1
#define FALSE 0

extern u32 __OSMaskInterrupts(u32 mask);

#define EXI2_CSR  (*(volatile u32*)0xCD006828)
#define EXI2_CR   (*(volatile u32*)0xCD006834)
#define EXI2_DATA (*(volatile u32*)0xCD006838)

static BOOL __EXI2Imm(void* mem, s32 size, u32 type) {
    u32 data;
    int i;

    if (type != 0) {
        data = 0;
        for (i = 0; i < size; i++) {
            data |= ((u8*)mem)[i] << ((3 - i) * 8);
        }
        EXI2_DATA = data;
    }

    EXI2_CR = 1 | (type << 2) | ((size - 1) << 4);
    while (EXI2_CR & 1) {
    }

    if (type == 0) {
        data = EXI2_DATA;
        for (i = 0; i < size; i++) {
            *((u8*)mem) = (u8)(data >> ((3 - i) * 8));
            mem = (u8*)mem + 1;
        }
    }

    return TRUE;
}

void __DBEXIInit(void) {
    u32 val0, val1;

    __OSMaskInterrupts(0x18000);
    while ((EXI2_CR & 1) == 1) {
    }
    EXI2_CSR = 0;
    val0 = 0xB4000000;
    val1 = 0xD4000000;
    EXI2_CSR = (EXI2_CSR & 0x405) | 0xC0;
    __EXI2Imm(&val0, 4, 1);
    while (EXI2_CR & 1) {
    }
    __EXI2Imm(&val1, 4, 1);
    while (EXI2_CR & 1) {
    }
    EXI2_CSR &= 0x405;
}

BOOL __DBEXIReadReg(u32 cmd, void* mem, s32 size) {
    BOOL err = FALSE;
    u32 read_val = 0;

    EXI2_CSR = (EXI2_CSR & 0x405) | 0xC0;
    err |= !__EXI2Imm(&cmd, 4, 1);
    while (EXI2_CR & 1) {
    }
    err |= !__EXI2Imm(&read_val, 4, 0);
    while (EXI2_CR & 1) {
    }
    EXI2_CSR &= 0x405;

    switch (size) {
    case 1:
        *(u8*)mem = (u8)(read_val >> 24);
        break;
    case 2:
        *(u16*)mem = (u16)(((read_val >> 24) & 0x00FF) | ((read_val >> 8) & 0xFF00));
        break;
    default:
        *(u32*)mem = ((read_val >> 24) & 0x000000FF) | ((read_val >> 8) & 0x0000FF00) |
                     ((read_val << 8) & 0x00FF0000) | ((read_val << 24) & 0xFF000000);
        break;
    }

    return !err;
}

BOOL __DBEXIWriteReg(u32 cmd, const void* mem, s32 size) {
    BOOL err = FALSE;
    u32 write_val;

    switch (size) {
    case 1:
        write_val = (u32)(*(u8*)mem) << 24;
        break;
    case 2: {
        u16 v = *(u16*)mem;
        write_val = (((u32)v << 24) & 0xFF000000) | (((u32)v << 8) & 0x00FF0000);
        break;
    }
    default: {
        u32 v = *(u32*)mem;
        write_val = ((v >> 24) & 0x000000FF) | ((v >> 8) & 0x0000FF00) |
                    ((v << 8) & 0x00FF0000) | ((v << 24) & 0xFF000000);
        break;
    }
    }

    EXI2_CSR = (EXI2_CSR & 0x405) | 0xC0;
    err |= !__EXI2Imm(&cmd, 4, 1);
    while (EXI2_CR & 1) {
    }
    err |= !__EXI2Imm(&write_val, 4, 1);
    while (EXI2_CR & 1) {
    }
    { BOOL ret = !err; EXI2_CSR &= 0x405; return ret; }
}

BOOL __DBEXIReadRam(u32 cmd, void* mem, s32 size) {
    BOOL err = FALSE;
    u32 read_val;
    u32* ptr = (u32*)mem;

    EXI2_CSR = (EXI2_CSR & 0x405) | 0xC0;
    err |= !__EXI2Imm(&cmd, 4, 1);
    while (EXI2_CR & 1) {
    }
    while (size > 0) {
        err |= !__EXI2Imm(&read_val, 4, 0);
        while (EXI2_CR & 1) {
        }
        *ptr++ = read_val;
        size -= 4;
    }
    { BOOL ret = !err; EXI2_CSR &= 0x405; return ret; }
}

BOOL __DBEXIWriteRam(u32 cmd, const void* mem, s32 size) {
    BOOL err = FALSE;
    u32 write_val;
    const u32* ptr = (const u32*)mem;

    EXI2_CSR = (EXI2_CSR & 0x405) | 0xC0;
    err |= !__EXI2Imm(&cmd, 4, 1);
    while (EXI2_CR & 1) {
    }
    while (size > 0) {
        write_val = *ptr++;
        err |= !__EXI2Imm(&write_val, 4, 1);
        while (EXI2_CR & 1) {
        }
        size -= 4;
    }
    { BOOL ret = !err; EXI2_CSR &= 0x405; return ret; }
}
