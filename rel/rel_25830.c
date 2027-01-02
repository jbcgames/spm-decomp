#include <common.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {
const char *func_80c6b12c(const char *name);

const char *func_80c6b12c(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) == 1) {
        if (strcmp(name, "S_1") == 0) {
            return "S_1B";
        }
    }
    return name;
}
}
