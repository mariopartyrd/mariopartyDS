#include "ov075/ov075.h"

void func_ov075_0217e014(void) {
    s8 spaces[2] = {29, 34};
    s32 nodes[2] = {16, 17};
    s32 i;
    void *model;
    void *node;
    UnkStruct_ov075_021987c8 *entry;
    UnkStruct_ov075_021986e8 *data;

    data = &bd01Work;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            model = data->unk74[1];
        } else {
            model = Hu3DModelLink(data->unk74[1], 0);
        }
        bd01ev_MotionCreate(model, data->unkA0[0], 1, 1);
        entry = &data->unkE0[i];
        mbMasuEffectGet(spaces[i], entry);
        Hu3DObjPosSet(entry->unk0, 0, 0x400, 0);
        Hu3DObjHookSet(Hu3DModelObjGet(model, 1), entry->unk0);
        node = Hu3DModelObjGet(data->unk74[0], nodes[i]);
        Hu3DObjHookSet(node, model);
        Hu3DObjWorldMtxGet(node);
        Hu3DModelCullOffSet(model, 1, 1);
        data->unk100[i] = model;
    }
}

void func_ov075_0217e114(void) {
}

void func_ov075_0217e118(s32 space, s32 index) {
    void *model;
    void *joint;
    UnkStruct_02012e14 *node;
    s32 i;
    s32 player;

    player = GwMBCurPlayerGet(GwMBSaveModeGet());
    model = bd01Work.unk100[index];
    joint = Hu3DModelObjGet(model, 1);
    HuAudFXPlay(0x68, 2, 0x7f, 0, NULL);
    Hu3DMotionSet(model, 0, bd01Work.unkA0[1]);
    Hu3DMotionLoopSet(model, 0, 0);
    Hu3DMotionPlaySet(model, 1);
    for (i = 0; i < 8; i++) {
        HuPrcSleep(HuPrcCurrentGet(), 1);
        node = Hu3DObjWorldMtxGet(joint);
        MPPlayerXFormSet(player, 0, node->unk24.x, node->unk24.y + 0x2000, node->unk24.z);
        if (Hu3DMotionEndCheck(model, 0)) {
            return;
        }
    }
}

void func_ov075_0217e20c(s32 index) {
    VecFx32 target;
    VecFx32 pos;
    VecFx32 dest;
    VecFx32 offset = {0, 0xf000, 0};
    s32 space;
    s32 player;
    void *model;
    void *joint;
    UnkStruct_02012e14 *node;
    fx32 frame;
    s32 jumped;
    s32 handle;

    HuWHPlayerSync();
    space = mbMasuIdSearchSafe(0);
    player = GwMBCurPlayerGet(GwMBSaveModeGet());
    if (!GwPlayerTypeGet(player)) {
        GwCollectMapCountUp(0x42);
    }
    model = bd01Work.unk100[index];
    joint = Hu3DModelObjGet(model, 1);
    if (mbWork->unk33A[player] != 6) {
        Hu3DMotionSet(model, 0, bd01Work.unkA0[1]);
        Hu3DMotionLoopSet(model, 0, 0);
        Hu3DMotionPlaySet(model, 1);
    }
    MPPlayerRunSet(player, 0, 15, 1, mbPlayerPosFixMotPlay);
    do {
        HuPrcSleep(HuPrcCurrentGet(), 1);
        node = Hu3DObjWorldMtxGet(joint);
        MPPlayerXFormSet(player, 0, node->unk24.x, node->unk24.y + 0x2000, node->unk24.z);
    } while (mbWork->unk33A[player] != 6 && Hu3DMotionEndCheck(model, 0) == 0);
    mbCameraFocusViewSet(GwMBCurPlayerGet(GwMBSaveModeGet()), 1, 15, 1);
    MPPlayerRunWait(player);
    MPCameraIdleSet();
    HuAudFXPlay(0x68, 6, 0x7f, 0, NULL);
    Hu3DMotionSet(model, 0, bd01Work.unkA0[2]);
    Hu3DMotionLoopSet(model, 0, 0);
    Hu3DMotionPlaySet(model, 1);
    HuPrcSleep(HuPrcCurrentGet(), 30);
    MPPlayerMotionShiftSet(player, 0x17, 0, 10);
    jumped = 0;
    while (1) {
        Hu3DObjWorldMtxGet(Hu3DModelObjGet(model, 1));
        frame = Hu3DMotionTimeGet(model, 0);
        if (frame >= 0x6c000) {
            MPPlayerXFormGet(player, 0, &pos);
            pos.y += 0x5000;
            MPPlayerXFormSetV(player, 0, &pos);
        }
        if (jumped == 0 && frame > 0x64000) {
            MPPlayerMotionShiftSet(player, 0x19, 0, 10);
            MPPlayerVoicePlay(player, 6, 0x7f, 0, 0);
            jumped = 1;
        }
        if (Hu3DMotionEndCheck(model, 0)) {
            break;
        }
        HuPrcSleep(HuPrcCurrentGet(), 1);
    }
    GwPlayerMasuSet(player, space);
    mbPlayerPosFixPosSet(space, 1);
    mbMasuPosGet(space, &target);
    VEC_Add(&target, &offset, &dest);
    mbCameraFocusPlayerSet(&dest, 1, 0x20);
    MPPlayerXFormSet(player, 0, target.x, target.y + 0x50000, target.z + 0x14000);
    MPPlayerXFormSet(player, 1, 0, 0, 0);
    mbPlayerKnockbackExec(player, target.y, 0, 0);
    handle = MPEffectStunCreate(player);
    MPPlayerMotionSet(player, 0x11, 1);
    HuPrcSleep(HuPrcCurrentGet(), 120);
    Hu3DMotionSet(model, 0, bd01Work.unkA0[0]);
    Hu3DMotionLoopSet(model, 0, 1);
    Hu3DMotionPlaySet(model, 1);
    MPEffectKill(handle, 10);
}
