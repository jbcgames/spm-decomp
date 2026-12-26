#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr_cmd.h>
#include <spm/guide.h>
#include <spm/homebuttondrv.h>
#include <spm/hud.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/npcdrv.h>
#include <spm/seq_load.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>

extern "C" {

extern void VISetTimeToDimming(s32);
extern void loadInit(void);
extern void loadExit(void);
extern s32 loadMain(void);

s32 lbl_805ae920;
s32 lbl_805ae924;

void initNewSaveFile(void)
{
    pouchReInit();
    marioReset();
    lbl_805ae920 = 0;
    lbl_805ae924 = 0;
    marioGetPtr()->dispFlags &= ~0x400000;
    marioGetPtr()->dispFlags &= ~MARIO_DISP_FLAG_0x800000;
    guideGetWork()->flag0 &= ~GUIDE_FLAG0_DISABLE;
    ((void (*)(void *))func_801cb268)(npcGetWorkPtr()->unknown_0x728);
}

void seq_loadInit(SeqWork * work)
{
    (void) work;

    func_802421dc();
    VISetTimeToDimming(0);
    loadInit();
}

void seq_loadExit(SeqWork * work)
{
    (void) work;

    loadExit();
}

void seq_loadMain(SeqWork * work)
{
    switch (work->stage)
    {
        case 0:
            switch (loadMain())
            {
                case -1:
                    func_802421f0();
                    VISetTimeToDimming(2);
                    ((void (*)(s32, s32))func_8023cf14)(0, 500);
                    seqSetSeq(SEQ_TITLE, NULL, NULL);
                    break;

                case 1:
                    spsndBGMOff_f_d_alt(0, 2000);
                    seqSetSeq(SEQ_MAPCHANGE, "aa1_01", "pro_1_1");
                    break;

                case 2:
                    spsndBGMOff_f_d_alt(0, 2000);
                    gp->flags |= SPMARIO_FLAG_4;
                    hudLoadStats();
                    switch (evtGetValue(NULL, GSW(21)))
                    {
                        case 2:
                            seqSetSeq(SEQ_MAPCHANGE, "aa1_01", "pro_1_1");
                            break;
                        case 3:
                            seqSetSeq(SEQ_MAPCHANGE, "he2_01", NULL);
                            break;
                        case 4:
                            seqSetSeq(SEQ_MAPCHANGE, "he3_01", NULL);
                            break;
                        case 5:
                            seqSetSeq(SEQ_MAPCHANGE, "he4_01", NULL);
                            break;
                        case 7:
                            seqSetSeq(SEQ_MAPCHANGE, "mi2_01", NULL);
                            break;
                        case 8:
                            seqSetSeq(SEQ_MAPCHANGE, "mi3_01", NULL);
                            break;
                        case 9:
                            seqSetSeq(SEQ_MAPCHANGE, "mi4_01", NULL);
                            break;
                        case 11:
                            seqSetSeq(SEQ_MAPCHANGE, "ta2_01", NULL);
                            break;
                        case 12:
                            seqSetSeq(SEQ_MAPCHANGE, "ta3_01", NULL);
                            break;
                        case 13:
                            seqSetSeq(SEQ_MAPCHANGE, "ta4_01", NULL);
                            break;
                        case 15:
                            seqSetSeq(SEQ_MAPCHANGE, "sp2_01", NULL);
                            break;
                        case 16:
                            seqSetSeq(SEQ_MAPCHANGE, "sp3_01", NULL);
                            break;
                        case 17:
                            seqSetSeq(SEQ_MAPCHANGE, "sp4_01", NULL);
                            break;
                        case 19:
                            seqSetSeq(SEQ_MAPCHANGE, "gn2_01", NULL);
                            break;
                        case 20:
                            seqSetSeq(SEQ_MAPCHANGE, "gn3_01", NULL);
                            break;
                        case 21:
                            seqSetSeq(SEQ_MAPCHANGE, "gn4_01", NULL);
                            break;
                        case 23:
                            seqSetSeq(SEQ_MAPCHANGE, "wa2_01", NULL);
                            break;
                        case 24:
                            seqSetSeq(SEQ_MAPCHANGE, "wa3_01", NULL);
                            break;
                        case 25:
                            seqSetSeq(SEQ_MAPCHANGE, "wa4_01", NULL);
                            break;
                        case 27:
                            seqSetSeq(SEQ_MAPCHANGE, "an2_01", NULL);
                            break;
                        case 28:
                            seqSetSeq(SEQ_MAPCHANGE, "an3_01", NULL);
                            break;
                        case 29:
                            seqSetSeq(SEQ_MAPCHANGE, "an4_01", NULL);
                            break;
                        case 31:
                            seqSetSeq(SEQ_MAPCHANGE, "ls2_01", NULL);
                            break;
                        case 32:
                            seqSetSeq(SEQ_MAPCHANGE, "ls3_01", NULL);
                            break;
                        case 33:
                            seqSetSeq(SEQ_MAPCHANGE, "ls4_01", NULL);
                            break;
                        case 6:
                        case 10:
                        case 14:
                        case 18:
                        case 22:
                        case 26:
                        case 30:
                            seqSetSeq(SEQ_MAPCHANGE, "ls4_11", NULL);
                            break;
                        case 34:
                            seqSetSeq(SEQ_MAPCHANGE, "mac_02", NULL);
                            break;
                        case 35:
                            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa6_l");
                            break;
                        case 36:
                            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa8_l");
                            break;
                        case 37:
                            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa9_l");
                            break;
                        case 38:
                            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa10_l");
                            break;
                        case 39:
                            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa11_l");
                            break;
                        case 40:
                            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa12_l");
                            break;
                        case 41:
                            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa13_l");
                            break;
                        case 42:
                            seqSetSeq(SEQ_MAPCHANGE, "mac_12", "doa6_l");
                            break;
                        default:
                            seqSetSeq(SEQ_MAPCHANGE, gp->mapName, "save");
                            break;
                    }
                    break;
            }
            break;
    }
}

}
