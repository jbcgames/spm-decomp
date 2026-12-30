#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef struct VIGammaTable {
    u16 a[6];
    u8 b[7];
    u16 c[7];
} VIGammaTable;

extern VIGammaTable lbl_804f8f40[];
extern u8 lbl_8054eb70[26];

extern u8 lbl_805ae308;
extern u8 lbl_805ae309;
extern u8 lbl_805ae30a;
extern u8 lbl_805ae30b;
extern u8 lbl_805ae30c;
extern u8 lbl_805ae30d;
extern u8 lbl_805ae30e;
extern u8 lbl_805ae30f;
extern u8 lbl_805ae310;
extern u8 lbl_805ae311;
extern u8 lbl_805ae312;
extern u8 lbl_805ae318;

extern u32 lbl_805aed98;
extern s32 lbl_805aed9c;
extern u32 lbl_805aeda0;
extern s32 lbl_805aeda4;
extern s32 lbl_805aeda8;
extern s32 lbl_805ae314;

extern BOOL __VISendI2CData(u8 slaveAddr, u8 *pData, s32 nBytes);
extern void WaitMicroTime(s32 micro);
extern u32 VIGetDTVStatus(void);

void __VISetYUVSEL(u8 dtvStatus);
void __VISetFilter4EURGB60(u8 enable);
void __VISetCGMS(void);
void __VISetWSS(void);
void __VISetClosedCaption(void);
void __VISetMacrovision(void);
void __VISetGammaImm(const VIGammaTable *table);
void __VISetGamma(void);
void __VISetTrapFilter(void);
void __VISetRGBOverDrive(void);
void VISetRGBModeImm(void);
void __VISetRGBModeImm(void);
void __VISetRevolutionModeSimple(void);

static const VIGammaTable gamma_tbl[31] = {{{1}}};
static const u8 mv_ntsc_1[28] = {1};
static const u8 mv_ntsc_2[28] = {1};
static const u8 mv_ntsc_3[28] = {1};
static const u8 mv_pal_1[28] = {1};
static const u8 mv_pal_2[28] = {1};
static const u8 mv_pal_3[28] = {1};
static const u8 mv_eu60_1[28] = {1};
static const u8 mv_eu60_2[28] = {1};
static const u8 mv_eu60_3[28] = {1};
static const u8 mv_mpal_1[28] = {1};
static const u8 mv_mpal_2[28] = {1};
static const u8 mv_mpal_3[28] = {1};

static inline void writeI2C(u8 *buf, s32 len) {
    __VISendI2CData(0xE0, buf, len);
    WaitMicroTime(2);
}

static inline void writeMV(const u8 *data) {
    u8 buf[27];
    s32 i;
    buf[0] = 0x40;
    for (i = 1; i <= 26; i++) {
        buf[i] = data[i - 1];
    }
    writeI2C(buf, 27);
}

#pragma dont_inline on
void __VISetYUVSEL(u8 dtvStatus) {
    u8 buf[2];
    s32 tvFormat = *(s32 *)0x800000CC;

    switch (tvFormat) {
        case 1:
        case 5:
            lbl_805aeda8 = 2;
            break;
        case 2:
            lbl_805aeda8 = 1;
            break;
        case 0:
            lbl_805aeda8 = 0;
            break;
        default:
            lbl_805aeda8 = 0;
            break;
    }

    buf[0] = 0x01;
    buf[1] = (u8)((dtvStatus << 5) | lbl_805aeda8);
    writeI2C(buf, 2);
}
#pragma dont_inline off

void __VISetFilter4EURGB60(u8 enable) {
    u8 buf[2];

    buf[0] = 0x6E;
    buf[1] = enable;
    writeI2C(buf, 2);
}

void __VISetCGMS(void) {
    u8 buf[3];

    buf[0] = 0x05;
    buf[1] = (u8)(((lbl_805ae309 & 0x0F) << 2) | (lbl_805ae308 & 0x03));
    buf[2] = lbl_805ae30a;
    writeI2C(buf, 3);
}

void __VISetWSS(void) {
    u8 buf[3];

    buf[0] = 0x08;
    buf[1] = (u8)(((lbl_805ae30c & 0x0F) << 4) | (lbl_805ae30b & 0x0F));
    buf[2] = (u8)(((lbl_805ae30e & 0x07) << 3) | (lbl_805ae30d & 0x07));
    writeI2C(buf, 3);
}

void __VISetClosedCaption(void) {
    u8 buf[5];

    buf[0] = 0x7A;
    buf[1] = (u8)(lbl_805ae30f & 0x7F);
    buf[2] = (u8)(lbl_805ae310 & 0x7F);
    buf[3] = (u8)(lbl_805ae311 & 0x7F);
    buf[4] = (u8)(lbl_805ae312 & 0x7F);
    writeI2C(buf, 5);
}

void __VISetMacrovision(void) {
    switch (lbl_805aeda4) {
        case 2:
            switch (lbl_805ae314) {
                case 0:
                    writeMV(mv_ntsc_1);
                    break;
                case 1:
                    writeMV(mv_pal_1);
                    break;
                case 2:
                    writeMV(mv_mpal_1);
                    break;
                case 5:
                    writeMV(mv_eu60_1);
                    break;
            }
            break;
        case 3:
            switch (lbl_805ae314) {
                case 0:
                    writeMV(mv_ntsc_2);
                    break;
                case 1:
                    writeMV(mv_pal_2);
                    break;
                case 2:
                    writeMV(mv_mpal_2);
                    break;
                case 5:
                    writeMV(mv_eu60_2);
                    break;
            }
            break;
        case 4:
            switch (lbl_805ae314) {
                case 0:
                    writeMV(mv_ntsc_3);
                    break;
                case 1:
                    writeMV(mv_pal_3);
                    break;
                case 2:
                    writeMV(mv_mpal_3);
                    break;
                case 5:
                    writeMV(mv_eu60_3);
                    break;
            }
            break;
        case 1:
            writeMV(lbl_8054eb70);
            break;
    }
}

void __VISetGammaImm(const VIGammaTable *table) {
    volatile u8 buf[34];
    const volatile VIGammaTable *t = table;

    buf[0] = 0x10;
    buf[1] = (u8)((u32)t->a[0] >> 8);
    buf[2] = (u8)(t->a[0]);
    buf[3] = (u8)((u32)t->a[1] >> 8);
    buf[4] = (u8)(t->a[1]);
    buf[5] = (u8)((u32)t->a[2] >> 8);
    buf[6] = (u8)(t->a[2]);
    buf[7] = (u8)((u32)t->a[3] >> 8);
    buf[8] = (u8)(t->a[3]);
    buf[9] = (u8)((u32)t->a[4] >> 8);
    buf[10] = (u8)(t->a[4]);
    buf[11] = (u8)((u32)t->a[5] >> 8);
    buf[12] = (u8)(t->a[5]);
    buf[13] = t->b[0];
    buf[14] = t->b[1];
    buf[15] = t->b[2];
    buf[16] = t->b[3];
    buf[17] = t->b[4];
    buf[18] = t->b[5];
    buf[19] = t->b[6];
    buf[20] = (u8)((u32)t->c[0] >> 8);
    buf[21] = (u8)(t->c[0] & 0xC0);
    buf[22] = (u8)((u32)t->c[1] >> 8);
    buf[23] = (u8)(t->c[1] & 0xC0);
    buf[24] = (u8)((u32)t->c[2] >> 8);
    buf[25] = (u8)(t->c[2] & 0xC0);
    buf[26] = (u8)((u32)t->c[3] >> 8);
    buf[27] = (u8)(t->c[3] & 0xC0);
    buf[28] = (u8)((u32)t->c[4] >> 8);
    buf[29] = (u8)(t->c[4] & 0xC0);
    buf[30] = (u8)((u32)t->c[5] >> 8);
    buf[31] = (u8)(t->c[5] & 0xC0);
    buf[32] = (u8)((u32)t->c[6] >> 8);
    buf[33] = (u8)(t->c[6] & 0xC0);
    writeI2C((u8 *)buf, 34);
}

void __VISetGamma(void) {
    __VISetGammaImm(&gamma_tbl[lbl_805aeda0]);
}

void __VISetTrapFilter(void) {
    u8 buf[2];

    buf[0] = 0x03;
    if (lbl_805ae318 == 1) {
        buf[1] = 0;
    } else {
        buf[1] = 1;
    }
    writeI2C(buf, 2);
}

void __VISetRGBOverDrive(void) {
    u8 buf[2];

    if (lbl_805aeda8 == 3) {
        buf[0] = 0x0A;
        buf[1] = (u8)((lbl_805aed9c << 1) | 1);
        writeI2C(buf, 2);
    } else {
        buf[0] = 0x0A;
        buf[1] = 0;
        writeI2C(buf, 2);
    }
}

void VISetRGBModeImm(void) {
    lbl_805aed98 |= 0x80;
}

void __VISetRGBModeImm(void) {
    u8 buf[2];

    lbl_805aeda8 = 3;
    buf[0] = 0x01;
    buf[1] = 0x03;
    writeI2C(buf, 2);
}

static inline void writeI2C2(u8 a, u8 b) {
    u8 buf[2];
    buf[0] = a;
    buf[1] = b;
    writeI2C(buf, 2);
}

void __VISetRevolutionModeSimple(void) {
    {
        u8 buf[2];
        buf[0] = 0x6A;
        buf[1] = 0x01;
        writeI2C(buf, 2);
    }
    {
        u8 buf[2];
        buf[0] = 0x65;
        buf[1] = 0x01;
        writeI2C(buf, 2);
    }

    __VISetYUVSEL((u8)VIGetDTVStatus());

    {
        u8 buf[2];
        buf[0] = 0x00;
        buf[1] = 0x00;
        writeI2C(buf, 2);
    }
    {
        u8 buf[3];
        buf[0] = 0x71;
        buf[1] = 0x8E;
        buf[2] = 0x8E;
        writeI2C(buf, 3);
    }
    {
        u8 buf[2];
        buf[0] = 0x02;
        buf[1] = 0x07;
        writeI2C(buf, 2);
    }

    lbl_805ae308 = 0;
    lbl_805ae309 = 0;
    lbl_805ae30a = 0;
    {
        u8 buf[3];
        buf[0] = 0x05;
        buf[1] = 0;
        buf[2] = 0;
        writeI2C(buf, 3);
    }

    if (lbl_805ae30b != 0 || lbl_805ae30c != 0 || lbl_805ae30d != 0 || lbl_805ae30e != 0) {
        lbl_805ae30b = 0;
        lbl_805ae30c = 0;
        lbl_805ae30d = 0;
        lbl_805ae30e = 0;
        lbl_805aed98 |= 0x02;
    }
    __VISetWSS();

    if (lbl_805ae30f != 0 || lbl_805ae310 != 0 || lbl_805ae311 != 0 || lbl_805ae312 != 0) {
        lbl_805ae30f = 0;
        lbl_805ae310 = 0;
        lbl_805ae311 = 0;
        lbl_805ae312 = 0;
        lbl_805aed98 |= 0x04;
    }
    __VISetClosedCaption();

    writeMV(lbl_8054eb70);

    if (lbl_805aed9c != 1) {
        lbl_805aed9c = 1;
        lbl_805aed98 |= 0x40;
    }
    __VISetRGBOverDrive();

    writeI2C2(0x03, 0x01);

    __VISetGammaImm(&gamma_tbl[10]);
}
