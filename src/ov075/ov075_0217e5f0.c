#include "ov075/ov075.h"

void func_ov075_0217e5f0(void) {
    u16 angles[2] = {0x2000, 0};
    u16 nodes[2] = {18, 19};
    s8 spaces[2] = {45, 56};
    s32 i;
    void *model;
    UnkStruct_ov075_021987c8 *entry;
    UnkStruct_ov075_021986e8 *data;

    data = &bd01Work;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            model = data->unk74[2];
        } else {
            model = Hu3DModelLink(data->unk74[2], 0);
        }
        bd01ev_MotionCreate(model, data->unkA0[3], 0, 0);
        entry = &data->unkF0[i];
        mbMasuEffectGet(spaces[i], entry);
        Hu3DObjPosSet(entry->unk0, 0, 0x1000, 0);
        Hu3DObjRotSet(entry->unk0, 0, angles[i], 0);
        Hu3DObjHookSet(Hu3DModelObjGet(model, 1), entry->unk0);
        Hu3DObjHookSet(Hu3DModelObjGet(data->unk74[0], nodes[i]), model);
        Hu3DModelCullOffSet(model, 1, 1);
        data->unk108[i] = model;
    }
}

void func_ov075_0217e714(void) {
}

void func_ov075_0217e718(s32 space, s32 index) {
    void *model = bd01Work.unk108[index];

    Hu3DMotionSet(model, 0, bd01Work.unkA0[3]);
    Hu3DMotionPlaySet(model, 1);
    HuAudFXPlay(0x68, 2, 0x7f, 0, NULL);
}

void func_ov075_0217e770(s32 space, s32 index) {
    s8 players[4] = {-1, -1, -1, -1};
    void *model;
    s32 started = 0;
    s8 handles[4] = {0};
    s8 count;
    s32 i;
    s32 player;
    fx32 t;
    s32 coins;

    HuWHPlayerSync();
    model = bd01Work.unk108[index];
    mbMasuGet(space);
    count = 0;
    for (i = 0; i < mbPlayerNum; i++) {
        if (space == GwPlayerMasuGet(i)) {
            players[count++] = i;
        }
    }
    player = GwMBCurPlayerGet(GwMBSaveModeGet());
    MPPlayerRunSet(player, 0, 15, 1, mbPlayerPosFixMotPlay);
    mbCameraFocusViewSet(GwMBCurPlayerGet(GwMBSaveModeGet()), 1, 15, 1);
    MPPlayerRunWait(player);
    for (i = 0; i < count; i++) {
        MPPlayerMotionShiftSet(players[i], 0x19, 0, 5);
    }
    MPPlayerMotionWait(players[count - 1]);
    HuAudFXPlay(0x68, 3, 0x7f, 0, NULL);
    Hu3DMotionSlotSet(model, 0);
    Hu3DMotionSet(model, 0, bd01Work.unkA0[4]);
    Hu3DMotionDeltaTimeSet(model, 0, 0x44);
    Hu3DMotionPlaySet(model, 1);
    HuAudFXPlay(0x68, 4, 0x7f, 0, NULL);
    for (t = 0x5000; t >= 0; t -= 0x1000) {
        if (started == 0 && t < 0x2800) {
            for (i = 0; i < count; i++) {
                MPPlayerVoicePlay(players[i], 6, 0x7f, 0, 0);
                MPPlayerDispSet(players[i], 0);
            }
            started = 1;
        }
        for (i = 0; i < count; i++) {
            MPPlayerXFormSet(players[i], 2, 0x1000, FX_Div(t, 0x5000), 0x1000);
        }
        HuPrcSleep(HuPrcCurrentGet(), 1);
    }
    HuPrcSleep(HuPrcCurrentGet(), 100);
    for (i = 0; i < count; i++) {
        MPPlayerDispSet(players[i], 1);
    }
    HuPrcSleep(HuPrcCurrentGet(), 50);
    for (i = 0; i < count; i++) {
        handles[i] = MPEffectStunCreate(players[i]);
        MPPlayerMotionSet(players[i], 0x11, 1);
    }
    for (t = 0; t < 0x2800; t += 0x1000) {
        for (i = 0; i < count; i++) {
            MPPlayerXFormSet(players[i], 2, 0x1000, FX_Div(t, 0x5000), 0x1000);
        }
        HuPrcSleep(HuPrcCurrentGet(), 1);
    }
    for (t = 0x5000; t >= 0x2800; t -= 0x1000) {
        for (i = 0; i < count; i++) {
            MPPlayerXFormSet(players[i], 2, 0x1000, FX_Div(t, 0x5000), 0x1000);
        }
        HuPrcSleep(HuPrcCurrentGet(), 1);
    }
    for (i = 0; i < count; i++) {
        MPPlayerXFormSet(players[i], 2, 0x1000, 0x1000, 0x1000);
    }
    for (i = 0; i < count; i++) {
        coins = GwPlayerCoinGet(players[i]);
        if (coins != 0) {
            if (coins > 5) {
                coins = 5;
            }
            mbCoinBonusCreate(players[i], -coins);
            mbCoinBonusWait(players[i]);
            GwPlayerCoinAdd(players[i], -coins);
        }
        MPPlayerVoicePlay(players[i], 1, 0x7f, 0, 0);
        mbCoinNumCreateType(players[i], -coins, 0, 0, 1);
        mbCoinNumWait(players[i]);
    }
    Hu3DMotionSlotSet(model, 0);
    Hu3DMotionSet(model, 0, bd01Work.unkA0[3]);
    Hu3DMotionDeltaTimeSet(model, 0, 0);
    Hu3DMotionPlaySet(model, 1);
    for (i = 0; i < count; i++) {
        MPEffectKill(handles[i], 10);
    }
}
