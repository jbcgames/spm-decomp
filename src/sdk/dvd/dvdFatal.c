#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

extern u8 SCGetLanguage(void);
extern void OSSetFontEncode(u16 encode);
extern void OSFatal(GXColor fg, GXColor bg, const char *msg);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);

extern const char * const __DVDErrorMessageDefault[];

static void (*FatalFunc)(void) = NULL;

void __DVDShowFatalMessage(void);
BOOL DVDSetAutoFatalMessaging(BOOL enable);
BOOL __DVDGetAutoFatalMessaging(void);
void __DVDPrintFatalMessage(void);

void __DVDShowFatalMessage(void) {
    const char *msg;
    GXColor bg = {0, 0, 0, 0};
    GXColor fg = {255, 255, 255, 0};

    if (SCGetLanguage() == 0) {
        OSSetFontEncode(1);
    } else {
        OSSetFontEncode(0);
    }

    if (SCGetLanguage() > 6) {
        msg = __DVDErrorMessageDefault[1];
    } else {
        msg = __DVDErrorMessageDefault[SCGetLanguage()];
    }

    OSFatal(fg, bg, msg);
}

BOOL DVDSetAutoFatalMessaging(BOOL enable) {
    BOOL enabled;
    BOOL prev;

    enabled = OSDisableInterrupts();
    prev = FatalFunc ? TRUE : FALSE;
    FatalFunc = enable ? __DVDShowFatalMessage : NULL;
    OSRestoreInterrupts(enabled);
    return prev;
}

BOOL __DVDGetAutoFatalMessaging(void) {
    return FatalFunc ? TRUE : FALSE;
}

void __DVDPrintFatalMessage(void) {
    if (FatalFunc) {
        FatalFunc();
    }
}
