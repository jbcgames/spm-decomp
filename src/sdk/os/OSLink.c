#include <common.h>

typedef struct OSModuleInfo OSModuleInfo;
typedef struct OSModuleLink {
    OSModuleInfo *next;
    OSModuleInfo *prev;
} OSModuleLink;

typedef struct OSModuleQueue {
    OSModuleInfo *head;
    OSModuleInfo *tail;
} OSModuleQueue;

struct OSModuleInfo {
    u32 id;
    OSModuleLink link;
    u32 numSections;
    u32 sectionInfoOffset;
    u32 nameOffset;
    u32 nameSize;
    u32 version;
};

typedef struct OSModuleHeader {
    OSModuleInfo info;
    u32 bssSize;
    u32 relOffset;
    u32 impOffset;
    u32 impSize;
    u8 prologSection;
    u8 epilogSection;
    u8 unresolvedSection;
    u8 bssSection;
    u32 prolog;
    u32 epilog;
    u32 unresolved;
    u32 align;
    u32 bssAlign;
    u32 fixSize;
} OSModuleHeader;

typedef struct OSSectionInfo {
    u32 offset;
    u32 size;
} OSSectionInfo;

typedef struct OSImportInfo {
    u32 id;
    u32 offset;
} OSImportInfo;

typedef struct OSRel {
    u16 offset;
    u8 type;
    u8 section;
    u32 addend;
} OSRel;

extern void *memset(void *dst, s32 val, u32 n);
extern void DCFlushRange(void *addr, u32 nBytes);
extern void ICInvalidateRange(void *addr, u32 nBytes);
extern void OSReport(const char *msg, ...);

#define OS_MODULE_INFO_LIST (*(OSModuleQueue *)0x800030C8)
#define OS_STRING_TABLE (*(const void **)0x800030D0)

#define OSGetSectionInfo(module) ((OSSectionInfo *)(((OSModuleInfo *)(module))->sectionInfoOffset))

#define R_PPC_NONE 0
#define R_PPC_ADDR32 1
#define R_PPC_ADDR24 2
#define R_PPC_ADDR16 3
#define R_PPC_ADDR16_LO 4
#define R_PPC_ADDR16_HI 5
#define R_PPC_ADDR16_HA 6
#define R_PPC_ADDR14 7
#define R_PPC_ADDR14_BRTAKEN 8
#define R_PPC_ADDR14_BRNTAKEN 9
#define R_PPC_REL24 10
#define R_PPC_REL14 11
#define R_PPC_EMB_SDA21 109
#define R_DOLPHIN_NOP 201
#define R_DOLPHIN_SECTION 202
#define R_DOLPHIN_END 203
#define R_DOLPHIN_MRKREF 204

void OSNotifyLink(OSModuleInfo *module);
void OSNotifyUnlink(OSModuleInfo *module);
void OSNotifyPreLink(void);
void OSNotifyPostLink(void);
s32 Relocate(OSModuleHeader *newModule, OSModuleHeader *module);
s32 Link(OSModuleInfo *newModule, void *bss, s32 fixed);
s32 OSLink(OSModuleInfo *newModule, void *bss);
s32 Undo(OSModuleHeader *newModule, OSModuleHeader *module);
s32 OSUnlink(OSModuleInfo *oldModule);
void __OSModuleInit(void);

void OSNotifyLink(OSModuleInfo *module) {
    (void)module;
}

void OSNotifyUnlink(OSModuleInfo *module) {
    (void)module;
}

void OSNotifyPreLink(void) {
}

void OSNotifyPostLink(void) {
}

s32 Relocate(OSModuleHeader *newModule, OSModuleHeader *module) {
    u32 idNew;
    OSImportInfo *imp;
    OSRel *rel;
    OSSectionInfo *si;
    OSSectionInfo *siFlush;
    u32 *p;
    u32 offset;
    u32 x;

    idNew = newModule ? newModule->info.id : 0;
    for (imp = (OSImportInfo *)module->impOffset;
         imp < (OSImportInfo *)(module->impOffset + module->impSize); imp++) {
        if (imp->id == idNew) {
            goto Found;
        }
    }
    return 1;

Found:
    siFlush = NULL;
    for (rel = (OSRel *)imp->offset; rel->type != R_DOLPHIN_END; rel++) {
        (u8 *)p += rel->offset;
        if (idNew) {
            si = &OSGetSectionInfo(newModule)[rel->section];
            offset = si->offset & ~1;
        } else {
            offset = 0;
        }

        switch (rel->type) {
        case R_PPC_NONE:
            break;
        case R_PPC_ADDR32:
            x = offset + rel->addend;
            *p = x;
            break;
        case R_PPC_ADDR24:
            x = offset + rel->addend;
            *p = (*p & ~0x03FFFFFC) | (x & 0x03FFFFFC);
            break;
        case R_PPC_ADDR16:
            x = offset + rel->addend;
            *(u16 *)p = (u16)(x & 0xFFFF);
            break;
        case R_PPC_ADDR16_LO:
            x = offset + rel->addend;
            *(u16 *)p = (u16)(x & 0xFFFF);
            break;
        case R_PPC_ADDR16_HI:
            x = offset + rel->addend;
            *(u16 *)p = (u16)((x >> 16) & 0xFFFF);
            break;
        case R_PPC_ADDR16_HA:
            x = offset + rel->addend;
            *(u16 *)p = (u16)(((x >> 16) + ((x & 0x8000) ? 1 : 0)) & 0xFFFF);
            break;
        case R_PPC_REL24:
            x = offset + rel->addend - (u32)p;
            *p = (*p & ~0x03FFFFFC) | (x & 0x03FFFFFC);
            break;
        case R_PPC_ADDR14:
        case R_PPC_ADDR14_BRTAKEN:
        case R_PPC_ADDR14_BRNTAKEN:
            x = offset + rel->addend;
            *p = (*p & ~0x0000FFFC) | (x & 0x0000FFFC);
            break;
        case R_PPC_REL14:
            x = offset + rel->addend - (u32)p;
            *p = (*p & ~0x0000FFFC) | (x & 0x0000FFFC);
            break;
        case R_DOLPHIN_NOP:
            break;
        case R_DOLPHIN_SECTION:
            si = &OSGetSectionInfo(module)[rel->section];
            p = (u32 *)(si->offset & ~1);
            if (siFlush != NULL) {
                offset = siFlush->offset & ~1;
                DCFlushRange((void *)offset, siFlush->size);
                ICInvalidateRange((void *)offset, siFlush->size);
            }
            siFlush = (si->offset & 1) ? si : NULL;
            break;
        case R_DOLPHIN_MRKREF:
            break;
        default:
            OSReport("OSLink: unknown relocation type %3d\n", rel->type);
            break;
        }
    }

    if (siFlush != NULL) {
        offset = siFlush->offset & ~1;
        DCFlushRange((void *)offset, siFlush->size);
        ICInvalidateRange((void *)offset, siFlush->size);
    }

    OSNotifyPreLink();
    OSNotifyPostLink();
    return 1;
}

s32 Link(OSModuleInfo *newModule, void *bss, s32 fixed) {
    u32 i;
    OSSectionInfo *si;
    OSModuleHeader *moduleHeader;
    OSModuleInfo *moduleInfo;
    OSSectionInfo *bssSection;

    moduleHeader = (OSModuleHeader *)newModule;
    moduleHeader->bssSection = 0;

    if (newModule->version > 3) {
        return 0;
    }

    for (moduleInfo = OS_MODULE_INFO_LIST.head; moduleInfo != NULL; moduleInfo = moduleInfo->link.next) {
        if (moduleInfo == newModule) {
            return 0;
        }
    }

    {
        OSModuleInfo *prev = OS_MODULE_INFO_LIST.tail;
        if (prev == NULL) {
            OS_MODULE_INFO_LIST.head = newModule;
        } else {
            prev->link.next = newModule;
        }
        newModule->link.prev = prev;
        newModule->link.next = NULL;
        OS_MODULE_INFO_LIST.tail = newModule;
    }

    memset(bss, 0, moduleHeader->bssSize);
    newModule->sectionInfoOffset += (u32)newModule;
    moduleHeader->relOffset += (u32)newModule;
    moduleHeader->impOffset += (u32)newModule;

    if (newModule->version >= 2) {
        // nothing extra
    }

    bssSection = NULL;
    for (i = 1; i < newModule->numSections; i++) {
        si = &OSGetSectionInfo(newModule)[i];
        if (si->offset != 0) {
            si->offset += (u32)newModule;
        } else if (si->size != 0) {
            moduleHeader->bssSection = (u8)i;
            si->offset = (u32)bss;
            bssSection = si;
        }
    }

    for (i = 0; i < moduleHeader->impSize / sizeof(OSImportInfo); i++) {
        OSImportInfo *imp = &((OSImportInfo *)moduleHeader->impOffset)[i];
        imp->offset += (u32)newModule;
    }

    if (moduleHeader->prologSection != 0) {
        moduleHeader->prolog += OSGetSectionInfo(newModule)[moduleHeader->prologSection].offset & ~1;
    }
    if (moduleHeader->epilogSection != 0) {
        moduleHeader->epilog += OSGetSectionInfo(newModule)[moduleHeader->epilogSection].offset & ~1;
    }
    if (moduleHeader->unresolvedSection != 0) {
        moduleHeader->unresolved += OSGetSectionInfo(newModule)[moduleHeader->unresolvedSection].offset & ~1;
    }
    if (OS_STRING_TABLE != NULL) {
        newModule->nameOffset += (u32)OS_STRING_TABLE;
    }

    Relocate(NULL, moduleHeader);
    for (moduleInfo = OS_MODULE_INFO_LIST.head; moduleInfo != NULL; moduleInfo = moduleInfo->link.next) {
        Relocate(moduleHeader, (OSModuleHeader *)moduleInfo);
        if (moduleInfo != newModule) {
            Relocate((OSModuleHeader *)moduleInfo, moduleHeader);
        }
    }

    if (fixed) {
        for (i = 0; i < moduleHeader->impSize / sizeof(OSImportInfo); i++) {
            OSImportInfo *imp = &((OSImportInfo *)moduleHeader->impOffset)[i];
            if (imp->id == 0 || imp->id == newModule->id) {
                // fixed
            }
        }
    }

    OSNotifyLink(newModule);
    return 1;
}

s32 OSLink(OSModuleInfo *newModule, void *bss) {
    return Link(newModule, bss, 0);
}

s32 Undo(OSModuleHeader *newModule, OSModuleHeader *module) {
    u32 idNew;
    OSImportInfo *imp;
    OSRel *rel;
    OSSectionInfo *si;
    OSSectionInfo *siFlush;
    u32 *p;
    u32 offset;
    u32 x;

    idNew = newModule->info.id;
    for (imp = (OSImportInfo *)module->impOffset;
         imp < (OSImportInfo *)(module->impOffset + module->impSize); imp++) {
        if (imp->id == idNew) {
            goto Found;
        }
    }
    return 1;

Found:
    siFlush = NULL;
    for (rel = (OSRel *)imp->offset; rel->type != R_DOLPHIN_END; rel++) {
        (u8 *)p += rel->offset;
        si = &OSGetSectionInfo(newModule)[rel->section];
        offset = si->offset & ~1;
        x = (offset == 0) ? 0 : module->unresolved;

        switch (rel->type) {
        case R_PPC_NONE:
            break;
        case R_PPC_ADDR32:
            *p = x;
            break;
        case R_PPC_ADDR24:
            *p = (*p & ~0x03FFFFFC) | (x & 0x03FFFFFC);
            break;
        case R_PPC_ADDR16:
        case R_PPC_ADDR16_LO:
            *(u16 *)p = (u16)(x & 0xFFFF);
            break;
        case R_PPC_ADDR16_HI:
            *(u16 *)p = (u16)((x >> 16) & 0xFFFF);
            break;
        case R_PPC_ADDR16_HA:
            *(u16 *)p = (u16)(((x >> 16) + ((x & 0x8000) ? 1 : 0)) & 0xFFFF);
            break;
        case R_PPC_REL24:
            if (si->offset & 1) {
                x = module->unresolved - (u32)p;
                *p = (*p & ~0x03FFFFFC) | (x & 0x03FFFFFC);
            }
            break;
        case R_PPC_ADDR14:
        case R_PPC_ADDR14_BRTAKEN:
        case R_PPC_ADDR14_BRNTAKEN:
            *p = (*p & ~0x0000FFFC) | (x & 0x0000FFFC);
            break;
        case R_PPC_REL14:
            if (si->offset & 1) {
                x = module->unresolved - (u32)p;
                *p = (*p & ~0x0000FFFC) | (x & 0x0000FFFC);
            }
            break;
        case R_DOLPHIN_NOP:
            break;
        case R_DOLPHIN_SECTION:
            si = &OSGetSectionInfo(module)[rel->section];
            p = (u32 *)(si->offset & ~1);
            if (siFlush != NULL) {
                offset = siFlush->offset & ~1;
                DCFlushRange((void *)offset, siFlush->size);
                ICInvalidateRange((void *)offset, siFlush->size);
            }
            siFlush = (si->offset & 1) ? si : NULL;
            break;
        case R_DOLPHIN_MRKREF:
            break;
        default:
            OSReport("OSUnlink: unknown relocation type %3d\n", rel->type);
            break;
        }
    }

    if (siFlush != NULL) {
        offset = siFlush->offset & ~1;
        DCFlushRange((void *)offset, siFlush->size);
        ICInvalidateRange((void *)offset, siFlush->size);
    }

    OSNotifyPreLink();
    OSNotifyPostLink();
    return 1;
}

s32 OSUnlink(OSModuleInfo *oldModule) {
    OSModuleHeader *moduleHeader;
    OSModuleInfo *moduleInfo;
    u32 i;
    OSSectionInfo *si;

    moduleHeader = (OSModuleHeader *)oldModule;
    if (oldModule->version > 3) {
        return 0;
    }

    for (moduleInfo = OS_MODULE_INFO_LIST.head; moduleInfo != NULL; moduleInfo = moduleInfo->link.next) {
        if (moduleInfo == oldModule) {
            break;
        }
    }
    if (moduleInfo == NULL) {
        return 0;
    }

    {
        OSModuleInfo *next = oldModule->link.next;
        OSModuleInfo *prev = oldModule->link.prev;
        if (next == NULL) {
            OS_MODULE_INFO_LIST.tail = prev;
        } else {
            next->link.prev = prev;
        }
        if (prev == NULL) {
            OS_MODULE_INFO_LIST.head = next;
        } else {
            prev->link.next = next;
        }
    }

    for (moduleInfo = OS_MODULE_INFO_LIST.head; moduleInfo != NULL; moduleInfo = moduleInfo->link.next) {
        Undo(moduleHeader, (OSModuleHeader *)moduleInfo);
    }

    OSNotifyUnlink(oldModule);

    if (OS_STRING_TABLE != NULL) {
        oldModule->nameOffset -= (u32)OS_STRING_TABLE;
    }
    if (moduleHeader->prologSection != 0) {
        moduleHeader->prolog -= OSGetSectionInfo(oldModule)[moduleHeader->prologSection].offset & ~1;
    }
    if (moduleHeader->epilogSection != 0) {
        moduleHeader->epilog -= OSGetSectionInfo(oldModule)[moduleHeader->epilogSection].offset & ~1;
    }
    if (moduleHeader->unresolvedSection != 0) {
        moduleHeader->unresolved -= OSGetSectionInfo(oldModule)[moduleHeader->unresolvedSection].offset & ~1;
    }

    for (i = 0; i < moduleHeader->impSize / sizeof(OSImportInfo); i++) {
        OSImportInfo *imp = &((OSImportInfo *)moduleHeader->impOffset)[i];
        imp->offset -= (u32)oldModule;
    }

    for (i = 1; i < oldModule->numSections; i++) {
        si = &OSGetSectionInfo(oldModule)[i];
        if (i == moduleHeader->bssSection) {
            si->offset = 0;
        } else if (si->offset != 0) {
            si->offset -= (u32)oldModule;
        }
    }

    oldModule->sectionInfoOffset -= (u32)oldModule;
    moduleHeader->relOffset -= (u32)oldModule;
    moduleHeader->impOffset -= (u32)oldModule;

    return 1;
}

void __OSModuleInit(void) {
    OS_MODULE_INFO_LIST.head = OS_MODULE_INFO_LIST.tail = NULL;
    OS_STRING_TABLE = NULL;
}
