#include "ov075/ov075.h"

typedef struct UnkStruct_ov075_0217cc88 {
    /* 0x00 */ void *unk00;
    /* 0x04 */ VecFx32 unk04;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ fx32 unk14;
    /* 0x18 */ s32 unk18;
} UnkStruct_ov075_0217cc88; // size 0x1C

s8 data_ov075_02198100[3] = {-1, -1, -1};
typedef struct UnkStruct_ov075_02198564 {
    /* 0x0 */ s8 unk0;
} UnkStruct_ov075_02198564;

UnkStruct_ov075_02198564 data_ov075_02198564 = {0};

void func_ov075_0217c9d8(void) {
    s32 nodes[3] = {0x16, 0x17, 0x18};
    s32 models[3] = {5, 6, 7};
    void *model;
    UnkStruct_02012e14 *node;
    UnkStruct_ov075_021986e8 *data;
    s32 i;

    data = &bd01Work;
    for (i = 0; i < 3; i++) {
        model = data->unk74[models[i]];
        node = Hu3DObjWorldMtxGet(Hu3DModelObjGet(data->unk74[0], nodes[i]));
        Hu3DObjPosSet(model, node->unk24.x, node->unk24.y, node->unk24.z);
        bd01ev_MotionCreate(model, data->unkA0[12], 1, 1);
    }
}

void func_ov075_0217ca74(void) {
    s32 models[3] = {5, 6, 7};
    void *model;
    UnkStruct_ov075_021986e8 *data;
    s32 i;

    data = &bd01Work;
    for (i = 0; i < 3; i++) {
        model = data->unk74[models[i]];
        Hu3DMotionSet(model, 0, data->unkA0[12]);
        Hu3DMotionSpeedSet(model, 0, 0x1000);
        Hu3DMotionTimeSet(model, 0, 0);
        Hu3DMotionLoopSet(model, 0, 1);
        Hu3DMotionPlaySet(model, 1);
    }
}

void func_ov075_0217cb18(void) {
}

s32 func_ov075_0217cb1c(s32 player, s32 roll) {
    s32 low[4] = {10, 40, 70, 80};
    s32 high[4] = {70, 70, 80, 98};
    s32 index = GwPlayerComDifGet(player);

    if (roll < low[index]) {
        return 0;
    }
    if (roll < high[index]) {
        return 1;
    }
    return 2;
}

void func_ov075_0217cb90(s32 player, s32 result) {
    s32 coins[3] = {30, 10, 1};
    s32 messages[3] = {0x70007, 0x70008, 0x70009};
    s32 amount;

    if (result == 0 && GwPlayerTypeGet(player) == 0) {
        GwCollectMapCountUp(0x43);
    }
    amount = coins[result];
    GwPlayerCoinAdd(player, amount);
    mbCoinNumCreate(player, amount, 0);
    MPPlayerMotionShiftSet(player, 8, 0, 5);
    mbMessOpen(player);
    mbMessSet(messages[result], 0);
    mbMessClose();
    mbCoinNumWait(player);
    MPPlayerMotionWait(player);
    HuPrcSleep(HuPrcCurrentGet(), 60);
}

void func_ov075_0217cc74(UnkStruct_02020fdc *obj) {
    Hu3DModelKill(((UnkStruct_ov075_0217cc88 *)obj->unk18)->unk00);
}

void func_ov075_0217cc88(UnkStruct_02020fdc *obj) {
    UnkStruct_ov075_0217cc88 *work = obj->unk18;

    if (work->unk10 != 0) {
        return;
    }
    if (work->unk18 != 0) {
        work->unk18--;
        return;
    }
    Hu3DModelDispSet(work->unk00, 1);
    work->unk04.y += 0x8000;
    if (work->unk04.y > work->unk14) {
        work->unk10 = 1;
        Hu3DModelDispSet(work->unk00, 0);
        return;
    }
    Hu3DObjPosSet(work->unk00, work->unk04.x, work->unk04.y, work->unk04.z);
}

void func_ov075_0217ccfc(s32 player, s32 index, s8 *results) {
    s32 nodes[3] = {0x16, 0x17, 0x18};
    s32 models[3] = {5, 6, 7};
    VecFx32 pos;
    UnkStruct_02020fdc *objs[10];
    s32 motion;
    s32 sound;
    s32 type;
    void *model;
    UnkStruct_02012e14 *node;
    s32 i;
    s32 rand;
    UnkStruct_ov075_0217cc88 *work;
    void *firstModel;
    s32 done;

    MPPlayerXFormGet(player, 0, &pos);
    switch (results[index]) {
    case 0:
        motion = 11;
        sound = 14;
        type = 10;
        break;
    case 1:
        type = 10;
        motion = 10;
        sound = 16;
        break;
    default:
        motion = 9;
        sound = 15;
        type = 1;
        break;
    }
    model = bd01Work.unk74[models[index]];
    Hu3DMotionSet(model, 0, bd01Work.unkA0[8]);
    Hu3DMotionLoopSet(model, 0, 0);
    Hu3DMotionSpeedSet(model, 0, 0x2000);
    Hu3DMotionPlaySet(model, 1);
    while(1) {
		if (Hu3DMotionEndCheck(model, 0) != 0) {
			break;
		}
        HuPrcSleep(HuPrcCurrentGet(), 1);
    } 
    node = Hu3DObjWorldMtxGet(Hu3DModelObjGet(bd01Work.unk74[0], nodes[index]));
    for (i = 0; i < 10; i++) {
        rand = frandmod(0x1e1e);
        objs[i] = omAddObj(0x40, func_ov075_0217cc88, func_ov075_0217cc74, sizeof(UnkStruct_ov075_0217cc88));
        work = objs[i]->unk18;
        work->unk10 = 0;
        if (i != 0) {
            work->unk18 = (rand % 3 + 2) * i + 1;
        } else {
            work->unk18 = 0;
        }
        work->unk14 = node->unk24.y + 0x64000;
        if (i == 0) {
            firstModel = mbCoinCreate(0);
            work->unk00 = firstModel;
        } else {
            work->unk00 = Hu3DModelLink(firstModel, 0);
        }
        Hu3DObjScaleSet(work->unk00, 0x1800, 0x1800, 0x1800);
        Hu3DModelDispSet(work->unk00, 0);
        if (i != 0) {
            VEC_Set(&work->unk04, node->unk24.x + FX32_CONST(4 - (rand >> 8) % 8), node->unk24.y + 0x28000,
                    node->unk24.z + FX32_CONST(4 - rand % 8));
        } else {
            VEC_Set(&work->unk04, node->unk24.x, node->unk24.y + 0x28000, node->unk24.z);
        }
        if (type == 1 && i != 0) {
            work->unk10 = 1;
        }
    }
    done = 0;
    do {
        for (i = 0; i < 10; i++) {
            if (((UnkStruct_ov075_0217cc88 *)objs[i]->unk18)->unk10 != 0) {
                done = 1;
            }
        }
        HuPrcSleep(HuPrcCurrentGet(), 1);
    } while (done == 0);
    HuAudFXPlay(0x68, sound, 0x7f, 0, NULL);
    Hu3DMotionSet(model, 0, bd01Work.unkA0[motion]);
    Hu3DMotionLoopSet(model, 0, 0);
    Hu3DMotionSpeedSet(model, 0, 0x1000);
    Hu3DMotionTimeSet(model, 0, 0);
    Hu3DMotionPlaySet(model, 1);
    HuPrcSleep(HuPrcCurrentGet(), 30);
    for (i = 0; i < 10; i++) {
        omDelObj(objs[i]);
    }
}

s32 func_ov075_0217d0ec(s32 player) {
    s16 points[3][2] = {{0x28, 0x4a}, {0x80, 0x4a}, {0xd8, 0x4a}};
    s32 i;

    if (HuPadTouchDownChk(player)) {
        for (i = 0; i < 3; i++) {
            if (mbTouchCircleCheck(player, points[i][0], points[i][1], 0x20)) {
                return i;
            }
        }
    }
    return -1;
}

void func_ov075_0217d1a0(void) {
    s8 values[3] = {0, 1, 2};
    s32 i;
    s32 player;
    s32 count;
    s8 *value;
    s32 slot;
    VecFx32 pos;
    UnkStruct_02012e14 *node;
    s32 index;

    for (i = 0; i < 3; i++) {
        data_ov075_02198100[i] = -1;
    }
    player = GwMBCurPlayerGet(GwMBSaveModeGet());
    MPPlayerRunSet(player, 0, 15, 1, mbPlayerPosFixMotPlay);
    HuWHPlayerSync();
    data_ov075_02198564.unk0 = frandmod(100);
    mbDataSend(0, &data_ov075_02198564.unk0, 1);
    if (GwPlayerTypeGet(player)) {
        MPPlayerRunWait(player);
        func_ov075_0217cb90(player, func_ov075_0217cb1c(player, data_ov075_02198564.unk0));
        return;
    }
    value = values;
    count = 0;
    do {
        slot = frandmod(100) % 3;
        if (data_ov075_02198100[slot] == -1) {
            data_ov075_02198100[slot] = *value++;
            count++;
        }
    } while (count < 3);
    mbDataSend(0, data_ov075_02198100, 3);
    node = Hu3DObjWorldMtxGet(Hu3DModelObjGet(bd01Work.unk74[0], 0x17));
    VEC_Set(&pos, node->unk24.x, node->unk24.y + 0x23000, node->unk24.z);
    MPCameraIdleSet();
    MPCameraFocusRotSet(&pos, -0xc000, 0, 0x12c000, 45);
    MPCameraMotionWait();
    mbMessOpen(player);
    mbMessSet(0x70005, 0);
    mbMessSet(0x70006, 0);
    mbMessClose();
	while(1) {
		index = func_ov075_0217d0ec(player);
		if(index != -1) {
			break;
		}
		HuPrcSleep(HuPrcCurrentGet(), 1);
	}
    func_ov075_0217ccfc(player, index, data_ov075_02198100);
    mbCameraFocusViewSet(player, 2, 30, 1);
    mbCoinBonusCreate(player, data_ov075_02198100[index] == 2 ? 1 : 10);
    mbCoinBonusWait(player);
    func_ov075_0217cb90(player, data_ov075_02198100[index]);
}
