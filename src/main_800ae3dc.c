#include <common.h>
#include <msl/string.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

extern "C" {

typedef struct {
    u8 unknown_0x0[0x44];
    char mapName[32];
} SpmGp;

extern SpmGp *gp;

EffEntry *func_800b1670(void);
EffEntry *func_800b2978(void);
void func_800ae880(EffEntry *entry);
void func_800aea50(EffEntry *entry);
void func_800aec00(EffEntry *entry);
void func_800aedc0(EffEntry *entry);
void func_800aef28(EffEntry *entry);
void func_800af0ac(EffEntry *entry);

EffEntry *func_800ae3dc(s32 type);

EffEntry *func_800ae3dc(s32 type) {
    EffEntry *entry;
    f32 *wp;
    const char *mapName;
    if (type == 0) {
        mapName = gp->mapName;
        if (strncmp(mapName, "he1", 3) != 0) {
            if (strncmp(mapName, "gn", 2) == 0) {
                if (strcmp(mapName, "gn1_01") == 0 ||
                    strcmp(mapName, "gn1_02") == 0 ||
                    strcmp(mapName, "gn1_03") == 0 ||
                    strcmp(mapName, "gn2_01") == 0 ||
                    strcmp(mapName, "gn2_02") == 0 ||
                    strcmp(mapName, "gn2_03") == 0 ||
                    strcmp(mapName, "gn2_04") == 0) {
                    type = 4;
                }
            } else if (strncmp(mapName, "wa", 2) == 0) {
                if (strcmp(mapName, "wa1_27") != 0) {
                    type = 5;
                }
            } else if (strncmp(mapName, "an", 2) == 0) {
                if (strcmp(mapName, "an1_01") == 0 ||
                    strcmp(mapName, "an1_02") == 0 ||
                    strcmp(mapName, "an1_03") == 0 ||
                    strcmp(mapName, "an1_04") == 0 ||
                    strcmp(mapName, "an1_07") == 0 ||
                    strcmp(mapName, "an1_08") == 0 ||
                    strcmp(mapName, "an2_08") == 0) {
                    type = 6;
                }
            } else if (strncmp(mapName, "ls", 2) == 0) {
                if (strcmp(mapName, "ls1_01") == 0 ||
                    strcmp(mapName, "ls1_02") == 0 ||
                    strcmp(mapName, "ls1_04") == 0 ||
                    strcmp(mapName, "ls1_06") == 0 ||
                    strcmp(mapName, "ls1_08") == 0 ||
                    strcmp(mapName, "ls2_01") == 0 ||
                    strcmp(mapName, "ls2_08") == 0 ||
                    strcmp(mapName, "ls3_01") == 0 ||
                    strcmp(mapName, "ls4_01") == 0 ||
                    strcmp(mapName, "ls4_06") == 0) {
                    type = 7;
                }
            } else if (strncmp(mapName, "aa", 2) == 0) {
                if (strcmp(mapName, "aa4_01") == 0) {
                    type = 7;
                }
            }
        }
    }

    switch (type) {
        case 1:
            return func_800b1670();
        case 2: {
            entry = effEntry();
            *(const char **)&entry->unknown_0x14 = "map_fall_stg1";
            wp = (f32 *)__memAlloc(4, 4);
            entry->userWork = wp;
            entry->mainFunc = func_800ae880;
            *wp = 0.0f;
            return entry;
        }
        case 3:
            return func_800b1670();
        case 4: {
            entry = effEntry();
            *(const char **)&entry->unknown_0x14 = "map_fall_stg5";
            wp = (f32 *)__memAlloc(4, 4);
            entry->userWork = wp;
            if (strcmp(gp->mapName, "gn2_01") == 0) {
                entry->mainFunc = func_800aec00;
            } else {
                entry->mainFunc = func_800aea50;
            }
            *wp = 0.0f;
            return entry;
        }
        case 5:
            return func_800b1670();
        case 6: {
            entry = effEntry();
            *(const char **)&entry->unknown_0x14 = "map_fall1";
            wp = (f32 *)__memAlloc(4, 4);
            entry->userWork = wp;
            if (strcmp(gp->mapName, "an1_03") == 0) {
                entry->mainFunc = func_800aef28;
            } else if (strcmp(gp->mapName, "an1_04") == 0) {
                entry->mainFunc = func_800af0ac;
            } else {
                entry->mainFunc = func_800aedc0;
            }
            *wp = 0.0f;
            return entry;
        }
        case 7:
            return func_800b2978();
        default:
            return NULL;
    }
}

}
