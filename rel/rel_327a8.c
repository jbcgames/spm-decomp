#include <common.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <wii/gx.h>
#include <msl/string.h>

extern "C" {
const char *func_80c780a4(const char *name);
const char *func_80c78114(const char *name);
const char *func_80c781a0(const char *name);
void func_80c7822c(void *param);

const char *func_80c780a4(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) != 1) {
        return name;
    }
    if (strcmp(name, "S_1") != 0) {
        return name;
    }
    return "S_1B";
}

const char *func_80c78114(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) != 2) {
        return name;
    }
    if (strcmp(name, "S_1") == 0) {
        return "S_1C";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "T_1C";
}

const char *func_80c781a0(const char *name) {
    if ((s32)*((u8 *)marioGetPtr() + 0x38) != 2) {
        return name;
    }
    if (strcmp(name, "S_1") == 0) {
        return "N_13B";
    }
    if (strcmp(name, "T_1") != 0) {
        return name;
    }
    return "N_13C";
}

void func_80c7822c(void *param) {
    u8 *p = (u8 *)param;
    s32 stage = *(s32 *)(p + 0x10);
    u8 *npc = (u8 *)npcNameToPtr("dodo");
    u8 c = (u8)(*(u32 *)(npc + 0x510));
    GXColor col = {0, 0, 0, 0};

    col.r = c;
    col.g = c;
    col.b = c;
    ((void (*)(s32, GXColor))GXSetTevKColor)(1, col);
    ((void (*)(s32, s32, s32, s32))GXSetTevOrder)(stage, 0xff, 0xff, 4);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevColorOp)(stage, 0, 0, 0, 1, 0);
    ((void (*)(s32, s32, s32, s32, s32, s32))GXSetTevAlphaOp)(stage, 0, 0, 0, 1, 0);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevColorIn)(stage, 0xe, 0xf, 0xf, 0);
    ((void (*)(s32, s32, s32, s32, s32))GXSetTevAlphaIn)(stage, 7, 7, 7, 0);
    ((void (*)(s32, s32))GXSetTevKColorSel)(stage, 0xd);
    *(s32 *)(p + 0x10) = stage + 1;
}
}
