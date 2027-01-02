#include <common.h>

extern "C" {

typedef struct Vec3_C7A4 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_C7A4;

typedef struct Setup8022C7A4 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0c;
    s32 unk_10;
    void * unk_14;
    s32 unk_18;
    u8 pad_1c[0x34];
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    f32 unk_5c;
} Setup8022C7A4;

typedef struct Part8022C7A4 {
    u8 pad_00[0x3c];
    Vec3_C7A4 unk_3c; // 0x3c
} Part8022C7A4;

typedef struct Npc8022C7A4 {
    u8 pad_00[0x24];
    char unk_24[0x27c]; // 0x24
    Vec3_C7A4 pos;      // 0x2a0
    u8 pad_2ac[0x40];
    s32 is3D;           // 0x2ec
    u8 pad_2f0[0xa0];
    s32 unk_390;        // 0x390
    s32 unk_394;        // 0x394
    u8 pad_398[0x4];
    f32 unk_39c;        // 0x39c
    f32 unk_3a0;        // 0x3a0
    f32 unk_3a4;        // 0x3a4
    u8 pad_3a8[0x80];
    s32 unk_428;        // 0x428
    s32 unk_42c;        // 0x42c
    u8 pad_430[0x8c];
    f32 unk_4bc;        // 0x4bc
    u8 pad_4c0[0x48];
    s32 dir;            // 0x508
    u8 pad_50c[0x10c];
    f32 unk_618;        // 0x618
} Npc8022C7A4;

typedef struct Evt8022C7A4 {
    u8 pad_00[0x14];
    s32 * pCurData;      // 0x14
    u8 pad_18[0x5c];
    Npc8022C7A4 * child; // 0x74
    s32 unk_78;          // 0x78
    u8 pad_7c[0xdc];
    s32 id;              // 0x158
    u8 pad_15c[0xc];
    Npc8022C7A4 * npc;   // 0x168
} Evt8022C7A4;

extern const u8 _pad_rodata_8022c7a4[0x140] = { 0 };

extern u8 * lbl_805aea10;
extern const char lbl_803431c0[];

extern s32 evtGetValue(Evt8022C7A4 * evt, s32 expr);
extern void * memset(void * ptr, s32 val, u32 size);
extern Npc8022C7A4 * npcEntryFromSetupEnemy(const char * name, Vec3_C7A4 * pos, s32 enemyId, Setup8022C7A4 * setup);
extern void spsndSFXOn_3D(const char * name, Vec3_C7A4 * pos);
extern Part8022C7A4 * npcGetPartById(Npc8022C7A4 * npc, s32 id);
extern char * strcpy(char * dst, const char * src);
extern s32 evtCheckID(s32 id);
extern void * npcGetScript(Npc8022C7A4 * npc, s32 idx);
extern Evt8022C7A4 * evtEntry(void * script, s32 a, s32 b);

s32 func_8022c7a4(Evt8022C7A4 * evt, s32 isFirstCall);

s32 func_8022c7a4(Evt8022C7A4 * evt, s32 isFirstCall) {
    s32 type = evtGetValue(evt, evt->pCurData[0]);
    Npc8022C7A4 * npc = evt->npc;
    Npc8022C7A4 * child;
    Setup8022C7A4 setup;
    Setup8022C7A4 * pSetup = &setup;

    if (isFirstCall != 0) {
        Vec3_C7A4 pos;
        pos.x = npc->pos.x;
        pos.y = npc->pos.y;
        pos.z = npc->pos.z;
        pos.y += 30.0f;
        if (npc->is3D == 0) {
            pos.z += 5.0f;
        } else {
            pos.x -= 5.0f;
        }

        memset(&setup, 0, sizeof(setup));
        setup.unk_04 = 4000;
        setup.unk_08 = 4000;
        setup.unk_50 = npc->dir;
        setup.unk_54 = npc->is3D;
        setup.unk_58 = 4;
        setup.unk_5c = npc->unk_618;
        setup.unk_10 = type;
        setup.unk_14 = lbl_805aea10 + 0x24;
        setup.unk_18 = 0;

        child = npcEntryFromSetupEnemy(NULL, &pos, 0xb3, pSetup);
        evt->child = child;
        spsndSFXOn_3D(lbl_803431c0 + 0xb9, &child->pos);
        Part8022C7A4 * part = npcGetPartById(child, 1);

        switch (type) {
            case 2:
                part->unk_3c = (Vec3_C7A4){ 32.0f, 32.0f, 32.0f };
                child->unk_3a4 = 32.0f;
                child->unk_3a0 = 32.0f;
                child->unk_39c = 32.0f;
                strcpy((char *)(lbl_805aea10 + 0xa4), child->unk_24);
                child->unk_4bc = 30.0f;
                break;
            case 3:
                part->unk_3c = (Vec3_C7A4){ 32.0f, 32.0f, 32.0f };
                child->unk_3a4 = 32.0f;
                child->unk_3a0 = 32.0f;
                child->unk_39c = 32.0f;
                strcpy((char *)(lbl_805aea10 + 0xc4), child->unk_24);
                child->unk_4bc = 30.0f;
                break;
            case 4:
                part->unk_3c = (Vec3_C7A4){ 20.0f, 20.0f, 20.0f };
                child->unk_3a4 = 20.0f;
                child->unk_3a0 = 20.0f;
                child->unk_39c = 20.0f;
                strcpy((char *)(lbl_805aea10 + 0xe4), child->unk_24);
                child->unk_4bc = 20.0f;
                break;
        }

        evt->unk_78 = child->unk_390;
    }

    child = evt->child;
    if (evt->unk_78 != 0) {
        if (evtCheckID(evt->unk_78) != 0) {
            return 0;
        }
        evt->unk_78 = 0;
    }
    if (evt->unk_78 == 0) {
        Evt8022C7A4 * e = evtEntry(npcGetScript(child, 1), 0, 0x20);
        e->npc = child;
        child->unk_394 = e->id;
        child->unk_42c = 0;
        child->unk_428 = 0;
        return 2;
    }
    return 0;
}

}
