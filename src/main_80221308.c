#include <common.h>

extern "C" {

typedef struct Vec3_1308 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_1308;

typedef struct Part80221308 {
    u8 pad_00[0x8];
    Vec3_1308 pos; // 0x08
} Part80221308;

typedef struct NpcTemplate80221308 {
    u8 b0, b1, b2, b3;
    u32 f04, f08, f0c, f10, f14;
    char * name;
    u32 f1c;
    Vec3_1308 pos;
    u32 f2c, f30, f34, f38, f3c;
    u32 f40, f44, f48, f4c, f50;
    u32 f54, f58, f5c, f60, f64;
} NpcTemplate80221308; // size 0x68

typedef struct Npc80221308 {
    u8 pad_00[0x2ec];
    s32 is3D;      // 0x2ec
    u8 pad_2f0[0x8];
    s32 unk_2f8;   // 0x2f8
    u8 pad_2fc[0x90];
    s32 unk_38c;   // 0x38c
    u8 pad_390[0x4];
    s32 unk_394;   // 0x394
    u8 pad_398[0x2c];
    f32 unk_3c4;   // 0x3c4
    u8 pad_3c8[0xa4];
    u32 flags46c;  // 0x46c
    u8 pad_470[0x98];
    s32 dir;       // 0x508
} Npc80221308;

typedef struct Evt80221308 {
    u8 pad_00[0x158];
    s32 id;            // 0x158
    u8 pad_15c[0xc];
    Npc80221308 * npc; // 0x168
} Evt80221308;

extern NpcTemplate80221308 npcEnemyTemplates[];

extern Part80221308 * npcGetPartById(Npc80221308 * npc, s32 id);
extern s32 npcGetNextTemplateNpcId(void);
extern s32 sprintf(char * buf, const char * fmt, ...);
extern Npc80221308 * npcEntryFromTemplate(NpcTemplate80221308 * tmpl);
extern void * npcGetScript(Npc80221308 * npc, s32 idx);
extern Evt80221308 * evtEntry(void * script, s32 a, s32 b);
extern void npcSetAnim(Npc80221308 * npc, s32 a, s32 b, s32 c);
extern void func_801c23b0(Npc80221308 * npc, s32 partId);

void func_80221308(Npc80221308 * npc, s32 partId);

void func_80221308(Npc80221308 * npc, s32 partId) {
    char nameBuf[32];
    Part80221308 * part = npcGetPartById(npc, partId);
    NpcTemplate80221308 tmpl;
    tmpl = npcEnemyTemplates[8];
    tmpl.pos.x = part->pos.x;
    tmpl.pos.y = part->pos.y;
    tmpl.pos.z = part->pos.z;
    sprintf(nameBuf, "npc_%08x", npcGetNextTemplateNpcId());
    tmpl.name = nameBuf;

    Npc80221308 * child = npcEntryFromTemplate(&tmpl);
    child->dir = npc->dir;
    child->is3D = npc->is3D;
    child->unk_3c4 = npc->unk_3c4;

    Evt80221308 * e = evtEntry(npcGetScript(child, 1), 0, 0);
    e->npc = child;
    child->unk_394 = e->id;
    s32 one = 1;
    child->unk_2f8 = one;
    child->unk_38c = 0;
    child->flags46c |= 1;
    npcSetAnim(child, 4, 0, one);
    func_801c23b0(npc, partId);
}

}
