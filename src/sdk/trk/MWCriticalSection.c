#include <common.h>

extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int level);

void MWExitCriticalSection(u32* section) {
    OSRestoreInterrupts(*section);
}

void MWEnterCriticalSection(u32* section) {
    *section = OSDisableInterrupts();
}

void MWInitializeCriticalSection(u32* section) {
    (void)section;
}
