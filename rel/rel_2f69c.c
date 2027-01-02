#include <common.h>
#include <msl/string.h>

extern "C" {
const char *func_80c74f98(void *unused, const char *name);
const char *func_80c75010(void *unused, const char *name);

const char *func_80c74f98(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_8";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_8";
}

const char *func_80c75010(void *unused, const char *name) {
    (void)unused;
    if (strcmp(name, "S_1") == 0) {
        return "S_4";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_4";
}
}
