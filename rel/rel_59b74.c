#include <common.h>
#define func_80058700 func_80058700_unused
#define func_800c7944 func_800c7944_unused
#define func_801c65e8 func_801c65e8_unused
#define func_8024f30c func_8024f30c_unused
#define func_80094020 func_80094020_unused
#include <wii/mtx.h>
#include <wii/os.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#define npcSetAnim npcSetAnim_unused
#include <spm/npcdrv.h>
#undef npcSetAnim
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#undef func_80058700
#undef func_800c7944
#undef func_801c65e8
#undef func_8024f30c
#undef func_80094020

extern "C" {
void npcSetAnim(NPCEntry *npc, s32 animId, s32 unk);
void func_80c9ee4c(s32 count, s32 *out, s32 maxCount);
void func_80058700(s32 a, s32 b, f32 c, f32 d, f32 e);
void func_800c7944(s32 a, f32 x, f32 y, f32 z, f32 s);
s32 func_80c9f368(NPCEntry *playerNpc, NPCEntry *targetNpc);
void func_801c65e8(void *a, NPCPart *part, s32 c, s32 d, s32 e, s32 f);
void func_8024f30c(s32 a, s32 b, f32 x, f32 y, f32 z, f32 s);
void func_80c9d7e0(s32 rank, f32 a, f32 b, f32 c, f32 d);
void func_80094020(s32 a, s32 b, f32 x, f32 y, f32 z);
void func_80ca3aa0(void *p);

typedef struct {
    /* 0x000 */ u8 unk_000[0x08];
    /* 0x008 */ s32 charaType;
    /* 0x00c */ u8 unk_00c[0x14];
    /* 0x020 */ OSTime startTime;
    /* 0x028 */ f32 dt;
    /* 0x02c */ f32 baseDelay;
    /* 0x030 */ s32 round;
    /* 0x034 */ u8 unk_034[0x08];
    /* 0x03c */ NPCEntry *targets[10];
    /* 0x064 */ s32 targetStates[10];
    /* 0x08c */ f32 targetTimers[10];
    /* 0x0b4 */ s32 targetCount;
    /* 0x0b8 */ NPCEntry *players[2];
    /* 0x0c0 */ s32 padIdx;
    /* 0x0c4 */ s32 hammerState;
    /* 0x0c8 */ f32 recoverTimer;
    /* 0x0cc */ u8 unk_0cc[0xbc0];
    /* 0xc8c */ s32 unk_c8c;
    /* 0xc90 */ u8 unk_c90[0x08];
    /* 0xc98 */ s32 unk_c98;
} Rel59b74Work;

extern Rel59b74Work *lbl_80f65bd0;
extern const f32 lbl_80cf30a8[];
extern const char lbl_80cf2eec[];
extern const f32 lbl_80e58b00[];

#define F_1       lbl_80cf30a8[0]
#define F_0       lbl_80cf30a8[1]
#define F_400     lbl_80cf30a8[8]
#define F_3       lbl_80cf30a8[12]
#define F_0_01    lbl_80cf30a8[13]
#define F_0_5     lbl_80cf30a8[14]
#define F_0_75    lbl_80cf30a8[15]
#define F_2_5     lbl_80cf30a8[16]
#define F_0_3     lbl_80cf30a8[17]
#define F_2       lbl_80cf30a8[18]
#define F_23      lbl_80cf30a8[19]
#define F_29      lbl_80cf30a8[20]
#define F_NEG29   lbl_80cf30a8[21]
#define F_NEG100  lbl_80cf30a8[22]
#define F_40      lbl_80cf30a8[23]
#define F_1_2     lbl_80cf30a8[24]
#define F_20      lbl_80cf30a8[25]
#define F_30      lbl_80cf30a8[26]

#define NPC_ANIM_POSE(npc) (*(s32 *)((u8 *)(npc) + 0x44))
#define NPC_POS(npc)       (*(Vec3 *)((u8 *)(npc) + 0x2a0))
#define NPC_TRIBE(npc)     (*(s32 *)((u8 *)(npc) + 0x49c))
#define NPC_UNK650(npc)    (*(f32 *)((u8 *)(npc) + 0x650))

s32 func_80c9f470(EvtEntry *evt, bool firstRun);

s32 func_80c9f470(EvtEntry *evt, bool firstRun) {
    EvtVar outVar = evt->pCurData[0];
    s32 i;
    s32 padIdx = lbl_80f65bd0->padIdx;

    if (firstRun) {
        lbl_80f65bd0->startTime = gp->time;
        lbl_80f65bd0->hammerState = 0;
        evtSetValue(evt, outVar, 0);

        s32 speedType;
        if (lbl_80f65bd0->round <= 2) {
            speedType = 0;
        } else {
            s32 r = irand(99);
            if (r < 88) {
                speedType = 0;
            } else {
                speedType = (r < 98) ? 1 : 2;
            }
        }

        switch (speedType) {
            case 2:
                lbl_80f65bd0->baseDelay = F_3;
                break;
            case 1:
                lbl_80f65bd0->baseDelay = F_0_01;
                break;
            default:
                lbl_80f65bd0->baseDelay = F_0_5 + frand(F_1);
                break;
        }

        f32 spawnX = F_400 + NPC_POS(lbl_80f65bd0->players[0]).x;
        s32 order[10];
        func_80c9ee4c(lbl_80f65bd0->targetCount, order, 10);

        for (i = 0; i < 10; i++) {
            lbl_80f65bd0->targetStates[i] = 0;
            lbl_80f65bd0->targetTimers[i] = F_0;
            if (i < lbl_80f65bd0->targetCount) {
                lbl_80f65bd0->targetTimers[i] = lbl_80f65bd0->baseDelay + F_0_75 * (f32)order[i];
                NPC_UNK650(lbl_80f65bd0->targets[i]) = F_0;
                NPC_POS(lbl_80f65bd0->targets[i]).x = spawnX;
                NPC_POS(lbl_80f65bd0->targets[i]).y = F_0;
            }
        }
    }

    for (i = 0; i < lbl_80f65bd0->targetCount; i++) {
        if (lbl_80f65bd0->targetTimers[i] > F_0) {
            lbl_80f65bd0->targetTimers[i] -= lbl_80f65bd0->dt;
            if (lbl_80f65bd0->targetTimers[i] <= F_0) {
                NPC_UNK650(lbl_80f65bd0->targets[i]) = F_1;
            }
        }
    }

    bool swinging = false;
    switch (lbl_80f65bd0->hammerState) {
        case 0:
            if (*(f32 *)((u8 *)&wpadGetWork()->statuses[padIdx][0] + 0x18) > F_2_5) {
                npcSetAnim(lbl_80f65bd0->players[padIdx], 0x13, 1);
                lbl_80f65bd0->hammerState = 1;
                swinging = true;
                lbl_80f65bd0->unk_c8c = 0;
                spsndSFXOn_3D(lbl_80cf2eec + 0x25, &NPC_POS(lbl_80f65bd0->players[padIdx]));
            }
            break;

        case 1: {
            f32 loopTimes = animPoseGetLoopTimes(NPC_ANIM_POSE(lbl_80f65bd0->players[padIdx]));
            swinging = true;
            if (loopTimes >= F_1) {
                lbl_80f65bd0->recoverTimer = F_0_3;
                lbl_80f65bd0->hammerState = 2;
                if (lbl_80f65bd0->unk_c8c == 0) {
                    func_80058700(5, 0x118, F_3, F_3, F_0);
                    f32 c, s;
                    sincosf(lbl_80e58b00[9], &s, &c);
                    Vec3 pos;
                    pos = NPC_POS(lbl_80f65bd0->players[0]);
                    pos.x = pos.x + F_2;
                    pos.y = pos.y + F_23;
                    pos.x = pos.x + F_29 * s;
                    pos.y = pos.y + F_NEG29 * c;
                    func_800c7944(0x15, pos.x, F_0, F_0, F_1);
                }
            }
            break;
        }

        case 2:
            lbl_80f65bd0->recoverTimer -= lbl_80f65bd0->dt;
            if (lbl_80f65bd0->recoverTimer <= F_0) {
                lbl_80f65bd0->recoverTimer = F_0;
                lbl_80f65bd0->hammerState = 3;
            }
            break;

        case 3:
            lbl_80f65bd0->hammerState = 0;
            npcSetAnim(lbl_80f65bd0->players[padIdx], 0x12, 1);
            break;

        case 4:
            break;
    }

    if (swinging) {
        for (i = 0; i < lbl_80f65bd0->targetCount; i++) {
            if (lbl_80f65bd0->targetStates[i] == 0) {
                NPCPart *targetPart = npcGetPartById(lbl_80f65bd0->targets[i], 1);
                NPCEntry *playerNpc = lbl_80f65bd0->players[padIdx];
                switch (NPC_TRIBE(playerNpc)) {
                    case 0x1cb:
                        npcGetPartById(playerNpc, 2);
                        break;
                    case 0x1cd:
                        npcGetPartById(playerNpc, 3);
                        break;
                    case 0x1cc:
                        npcGetPartById(playerNpc, 2);
                        break;
                    default:
                        npcGetPartById(playerNpc, 2);
                        break;
                }

                s32 hit = 0;
                if (padIdx == 0) {
                    hit = func_80c9f368(lbl_80f65bd0->players[padIdx], lbl_80f65bd0->targets[i]);
                }

                if (hit > 0) {
                    func_801c65e8(NULL, targetPart, 6, 1, 0x4000400, 0);
                    func_80058700(5, 0x118, F_3, F_3, F_0);
                    lbl_80f65bd0->targetStates[i] = hit;
                    spsndSFXOn_3D(lbl_80cf2eec + 0x39, &NPC_POS(lbl_80f65bd0->targets[i]));

                    f32 c, s;
                    sincosf(lbl_80e58b00[9], &s, &c);
                    Vec3 scrPos;
                    scrPos.x = NPC_POS(lbl_80f65bd0->players[0]).x;
                    f32 tx = scrPos.x + F_2;
                    scrPos.y = NPC_POS(lbl_80f65bd0->players[0]).y;
                    f32 ty = scrPos.y + F_23;
                    scrPos.z = NPC_POS(lbl_80f65bd0->players[0]).z;
                    scrPos.x = tx + F_29 * s;
                    scrPos.y = ty + F_NEG29 * c;
                    getScreenPoint(&scrPos, &scrPos);
                    func_8024f30c(2, 0xb, scrPos.x, scrPos.y, scrPos.z, F_1);

                    s32 rank = lbl_80f65bd0->targetStates[i] - 1;
                    if (rank >= 5) {
                        rank = 4;
                    }
                    Vec3 sfxPos = NPC_POS(lbl_80f65bd0->players[padIdx]);
                    spsndSFXOn_3D(lbl_80cf2eec + 0x4d, &sfxPos);
                    func_80c9d7e0(rank, F_NEG100, F_40, F_0, F_1_2);
                }
            }
        }
    }

    for (i = 0; i < lbl_80f65bd0->targetCount; i++) {
        if (lbl_80f65bd0->targetStates[i] == 0) {
            npcGetPartById(lbl_80f65bd0->targets[i], 1);
            NPCEntry *playerNpc = lbl_80f65bd0->players[padIdx];
            NPCPart *playerPart;
            switch (NPC_TRIBE(playerNpc)) {
                case 0x1cb:
                    playerPart = npcGetPartById(playerNpc, 2);
                    break;
                case 0x1cd:
                    playerPart = npcGetPartById(playerNpc, 3);
                    break;
                case 0x1cc:
                    playerPart = npcGetPartById(playerNpc, 2);
                    break;
                default:
                    playerPart = npcGetPartById(playerNpc, 2);
                    break;
            }

            s32 hit = 0;
            if (padIdx == 0) {
                hit = func_80c9f368(lbl_80f65bd0->players[padIdx], lbl_80f65bd0->targets[i]);
            }

            if (hit < 0) {
                lbl_80f65bd0->hammerState = 4;
                func_80094020(0, 0, F_20 + NPC_POS(lbl_80f65bd0->players[0]).x, F_30, F_0);
                spsndSFXOn_3D(lbl_80cf2eec + 0x5e, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                s32 voice = irand(2);
                switch (lbl_80f65bd0->charaType) {
                    case 1:
                        switch (voice) {
                            case 2:
                                spsndSFXOn_3D(lbl_80cf2eec + 0x72, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                            case 1:
                                spsndSFXOn_3D(lbl_80cf2eec + 0x88, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                            case 0:
                                spsndSFXOn_3D(lbl_80cf2eec + 0x9e, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                        }
                        break;
                    case 2:
                        switch (voice) {
                            case 2:
                                spsndSFXOn_3D(lbl_80cf2eec + 0xb4, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                            case 1:
                                spsndSFXOn_3D(lbl_80cf2eec + 0xca, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                            case 0:
                                spsndSFXOn_3D(lbl_80cf2eec + 0xe0, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                        }
                        break;
                    case 3:
                        switch (voice) {
                            case 2:
                                spsndSFXOn_3D(lbl_80cf2eec + 0xf6, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                            case 1:
                                spsndSFXOn_3D(lbl_80cf2eec + 0x10c, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                            case 0:
                                spsndSFXOn_3D(lbl_80cf2eec + 0x122, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                        }
                        break;
                    default:
                        switch (voice) {
                            case 2:
                                spsndSFXOn_3D(lbl_80cf2eec + 0x138, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                            case 1:
                                spsndSFXOn_3D(lbl_80cf2eec + 0x14e, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                            case 0:
                                spsndSFXOn_3D(lbl_80cf2eec + 0x164, &NPC_POS(lbl_80f65bd0->players[padIdx]));
                                break;
                        }
                        break;
                }
                func_801c65e8(NULL, playerPart, 1, 1, 0x4000400, 0);
                lbl_80f65bd0->targetStates[i] = -1;
                if (lbl_80f65bd0->unk_c98 == 0) {
                    func_80ca3aa0(&lbl_80f65bd0->unk_0cc);
                    lbl_80f65bd0->unk_c98 = 1;
                }
            }
        }
    }

    bool allDone = true;
    s32 missed = 0;
    for (i = 0; i < lbl_80f65bd0->targetCount; i++) {
        if (lbl_80f65bd0->targetStates[i] == 0) {
            allDone = false;
            break;
        }
        if (lbl_80f65bd0->targetStates[i] < 0) {
            missed++;
        }
    }

    if (allDone) {
        if (missed <= 0) {
            evtSetValue(evt, outVar, 1);
        } else {
            evtSetValue(evt, outVar, -1);
        }
        return 2;
    }

    return 0;
}
}
