#include <common.h>
#include <msl/string.h>

extern "C" {
const char *func_80c78334(const char *name);

const char *func_80c78334(const char *name) {
    if (strcmp(name, "S_1") == 0) {
        return "S_4";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_12";
}
}
