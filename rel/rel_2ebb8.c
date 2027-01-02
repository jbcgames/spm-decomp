#include <common.h>
#include <msl/string.h>

extern "C" {
const char *func_80c744b4(void *unused, const char *name);
const char *func_80c7452c(void *unused, const char *name);

const char *func_80c744b4(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_5";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_5";
}

const char *func_80c7452c(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_7";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_7";
}
}
