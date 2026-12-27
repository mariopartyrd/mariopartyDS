#include "ov075/ov075.h"

typedef struct UnkStruct_ov075_02198560 {
    /* 0x0 */ s8 unk0;
} UnkStruct_ov075_02198560;

UnkStruct_ov075_02198560 data_ov075_02198560 = {0};

void func_ov075_0217bb40(void) {
    UnkStruct_02012e14 *node = Hu3DObjWorldMtxGet(Hu3DModelObjGet(data_ov075_021986e8.unk74[0], 15));

    Hu3DModelMotPlayerCreate(data_ov075_021986e8.unk74[8], 2, 1, 1, 1);
    Hu3DMotionSlotSet(data_ov075_021986e8.unk74[8], 0);
    Hu3DMotionSet(data_ov075_021986e8.unk74[8], 0, data_ov075_021986e8.unkA0[15]);
    Hu3DMotionLoopSet(data_ov075_021986e8.unk74[8], 0, 1);
    Hu3DMotionPlaySet(data_ov075_021986e8.unk74[8], 1);
    Hu3DObjPosSet(data_ov075_021986e8.unk74[8], node->unk24.x, node->unk24.y, node->unk24.z);
    Hu3DModelCullOffSet(data_ov075_021986e8.unk74[8], 1, 1);
    Hu3DModelDispSet(data_ov075_021986e8.unk74[9], 0);
    Hu3DModelDispSet(data_ov075_021986e8.unk74[10], 0);
    Hu3DMotionPlaySet(data_ov075_021986e8.unk74[9], 0);
    Hu3DMotionPlaySet(data_ov075_021986e8.unk74[10], 0);
    data_ov075_021986e8.unk118 = omAddObj(0x40, func_ov075_0217c220, func_ov075_0217c2d0, sizeof(UnkStruct_ov075_0217bd10));
    HuMemClear(data_ov075_021986e8.unk118->unk18, sizeof(UnkStruct_ov075_0217bd10));
    data_ov075_021986e8.unk120 = 0;
}

void func_ov075_0217bc78(void) {
    if (data_ov075_021986e8.unk118 != NULL) {
        omDelObj(data_ov075_021986e8.unk118);
    }
}

void func_ov075_0217bc98(s8 a) {
    UnkStruct_ov075_0217bd10 *work;

    if (data_ov075_021986e8.unk118 == NULL) {
        return;
    }
    work = data_ov075_021986e8.unk118->unk18;
    work->unk04 = a;
    work->unk05 = 0;
    work->unk08 = 0;
}

s32 func_ov075_0217bcc4(void) {
    if (data_ov075_021986e8.unk118 != NULL) {
        return ((UnkStruct_ov075_0217bd10 *)data_ov075_021986e8.unk118->unk18)->unk08;
    }
    return 0;
}

void func_ov075_0217bce4(VecFx32 *pos) {
    if (data_ov075_021986e8.unk118 == NULL) {
        return;
    }
    ((UnkStruct_ov075_0217bd10 *)data_ov075_021986e8.unk118->unk18)->unk20 = *pos;
}

void func_ov075_0217bd0c(UnkStruct_ov075_0217bd10 *work) {
}

void func_ov075_0217bd10(UnkStruct_ov075_0217bd10 *work) {
    UnkStruct_ov075_021986e8 *data = &data_ov075_021986e8;
    VecFx32 zero = {0, 0, 0};
    UnkStruct_02012e14 *node;
    fx32 angle;

    switch (work->unk05) {
    case 0:
        func_ov075_0217c15c(13, 0);
        HuAudFXPlay(0x68, 9, 0x7f, 0, NULL);
        node = Hu3DObjWorldMtxGet(Hu3DModelObjGet(data_ov075_021986e8.unk74[0], 15));
        angle = FX_RAD_TO_DEG(FX_Atan2(work->unk20.x - node->unk24.x, work->unk20.z - node->unk24.z));
        if (angle > 180 * FX32_ONE) {
            angle -= 360 * FX32_ONE;
        }
        work->unk1C = 0;
        work->unk18 = angle / 16;
        work->unk05 = 1;
        work->unk00 = 0;
        break;
    case 1:
        if (work->unk00++ >= 16) {
            work->unk05 = 2;
            work->unk00 = 0;
        }
        work->unk1C += work->unk18;
        Hu3DObjRotSet(data_ov075_021986e8.unk74[8], 0, FX_DEG_TO_IDX(work->unk1C), 0);
        break;
    case 2:
        if (work->unk00++ < 0x91) {
            break;
        }
        Hu3DObjFlush(data->unk74[8]);
        node = Hu3DObjWorldMtxGet(Hu3DModelObjGet(data_ov075_021986e8.unk74[8], 2));
        VEC_Set(&work->unk2C, node->unk24.x, node->unk24.y, node->unk24.z);
        VEC_Subtract(&work->unk20, &work->unk2C, &work->unk38);
        if (data->unk124 == 0) {
            VEC_MultAdd(0x59a, &work->unk38, &work->unk2C, &work->unk2C);
            HuAudFXPlay(0x68, 13, 0x7f, 0, NULL);
            func_02036390(&work->unk2C, 0xa000);
            work->unk07 = func_020363dc(work->unk06);
            work->unk00 = 90;
            work->unk05 = 4;
            break;
        }
        HuAudFXPlay(0x68, 10, 0x7f, 0, NULL);
        Hu3DObjPosSet(data->unk74[9], work->unk2C.x, work->unk2C.y, work->unk2C.z);
        Hu3DObjScaleSet(data->unk74[9], 0x4000, 0x4000, 0x4000);
        Hu3DMotionLoopSet(data->unk74[9], 0, 1);
        Hu3DMotionPlaySet(data->unk74[9], 1);
        Hu3DModelDispSet(data->unk74[9], 1);
        Hu3DMotionTimeSecsSet(data->unk74[9], 0, 0);
        VEC_MultAdd(0xe1, &work->unk38, &zero, &work->unk38);
        work->unk05 = 3;
        work->unk00 = 0;
        break;
    case 3:
        VEC_Add(&work->unk38, &work->unk2C, &work->unk2C);
        Hu3DObjPosSet(data->unk74[9], work->unk2C.x, work->unk2C.y, work->unk2C.z);
        if (work->unk2C.y >= work->unk20.y) {
            break;
        }
        HuAudFXPlay(0x68, 11, 0x7f, 0, NULL);
        Hu3DMotionPlaySet(data->unk74[9], 0);
        Hu3DModelDispSet(data->unk74[9], 0);
        Hu3DObjPosSet(data->unk74[10], work->unk20.x, work->unk20.y, work->unk20.z);
        Hu3DObjScaleSet(data->unk74[10], 0x2800, 0x2800, 0x2800);
        Hu3DMotionLoopSet(data->unk74[10], 0, 0);
        Hu3DMotionPlaySet(data->unk74[10], 1);
        Hu3DModelDispSet(data->unk74[10], 1);
        Hu3DMotionTimeSecsSet(data->unk74[10], 0, 0);
        func_ov075_0217c15c(15, 1);
        work->unk05 = 5;
        work->unk08 = 1;
        break;
    case 5:
        if (Hu3DMotionEndCheck(data->unk74[10], 0) == 0) {
            break;
        }
        Hu3DMotionPlaySet(data->unk74[10], 0);
        Hu3DModelDispSet(data->unk74[10], 0);
        func_ov075_0217bc98(0);
        data_ov075_021986e8.unk120 = 0;
        break;
    case 4:
        if (work->unk00-- >= 0) {
            break;
        }
        data->unk120 = 0;
        func_02036314(work->unk07, 15);
        func_ov075_0217bc98(0);
        break;
    }
}

void func_ov075_0217c15c(s32 index, s32 a) {
    UnkStruct_ov075_0217bd10 *work = data_ov075_021986e8.unk118->unk18;
    s32 next;
    s32 cur;

    cur = work->unk0C;
    next = cur ^ 1;

    Hu3DMotionSet(data_ov075_021986e8.unk74[8], next, data_ov075_021986e8.unkA0[index]);
    Hu3DMotionWeightSet(data_ov075_021986e8.unk74[8], cur, 0x1000);
    Hu3DMotionWeightSet(data_ov075_021986e8.unk74[8], next, 0);
    Hu3DMotionLoopSet(data_ov075_021986e8.unk74[8], next, a);
    Hu3DMotionBlendSet(data_ov075_021986e8.unk74[8], 1);
    Hu3DMotionPlaySet(data_ov075_021986e8.unk74[8], 1);
    work->unk10 = 1;
    work->unk14 = 0;
}

void func_ov075_0217c208(s32 a) {
    ((UnkStruct_ov075_0217bd10 *)data_ov075_021986e8.unk118->unk18)->unk06 = a;
}

void func_ov075_0217c220(UnkStruct_02020fdc *obj) {
    UnkStruct_ov075_0217bd10 *work = obj->unk18;

    switch (work->unk04) {
    case 0:
        func_ov075_0217bd0c(work);
        break;
    case 1:
        func_ov075_0217bd10(work);
        break;
    }
    if (work->unk10 == 0) {
        return;
    }
    if (work->unk14 < 0x1000) {
        work->unk14 += 0x100;
    } else {
        work->unk14 = 0x1000;
        work->unk10 = 0;
    }
    Hu3DMotionWeightSet(data_ov075_021986e8.unk74[8], work->unk0C, 0x1000 - work->unk14);
    Hu3DMotionWeightSet(data_ov075_021986e8.unk74[8], work->unk0C ^ 1, work->unk14);
    if (work->unk10 == 0) {
        work->unk0C ^= 1;
    }
}

void func_ov075_0217c2d0(UnkStruct_02020fdc *obj) {
    data_ov075_021986e8.unk118 = NULL;
}

void func_ov075_0217c2e4(s32 a) {
    VecFx32 pos2;
    VecFx32 pos;
    fx32 height;
    fx32 t;

    func_02033ce0(a, 1, &pos);
    height = 0x21c000 - pos.y;
    for (t = 0; t < FX32_ONE; t += 0x199) {
        pos.y = FX_Mul(FX_SinIdx(FX_DEG_TO_IDX(t * 90)), height);
        func_02033ce0(a, 0, &pos2);
        func_02033c68(a, 0, pos2.x, pos2.y + 0xd9a, pos2.z);
        func_02033ca8(a, 1, &pos);
        HuPrcSleep(HuPrcCurrentGet(), 1);
    }
}

void func_ov075_0217c3ec(void) {
    UnkStruct_ov075_0217bd10 *work = data_ov075_021986e8.unk118->unk18;

    work->unk0C = 0;
    work->unk14 = 0;
    work->unk10 = 0;
    work->unk08 = 0;
    Hu3DMotionSlotSet(data_ov075_021986e8.unk74[8], 0);
    Hu3DMotionSet(data_ov075_021986e8.unk74[8], 0, data_ov075_021986e8.unkA0[15]);
    Hu3DMotionLoopSet(data_ov075_021986e8.unk74[8], 0, 1);
    Hu3DMotionPlaySet(data_ov075_021986e8.unk74[8], 1);
    Hu3DMotionBlendSet(data_ov075_021986e8.unk74[8], 0);
    Hu3DObjRotSet(data_ov075_021986e8.unk74[8], 0, 0, 0);
}

void func_ov075_0217c480(s32 space) {
    VecFx32 nodePos;
    VecFx32 pos;
    VecFx32 diff;
    VecFx32 playerPos;
    VecFx32 unused1[3] = {0};
    VecFx32 unused2[3] = {0};
    s32 player;
    s32 done = 0;
    s32 i;
    s32 limit;
    s32 coins;
    s32 motion;
    fx32 angle;
    UnkStruct_02012e14 *node;

    data_ov075_021986e8.unk120 = 1;
    player = func_0204b47c(func_0204a8a4());
    for (i = 0; i < mbPlayerNum; i++) {
        func_0204be4c(i);
    }
    HuWHPlayerSync();
    data_ov075_02198560.unk0 = frandmod(100);
    func_0203a424(0, &data_ov075_02198560.unk0, 1);
    switch (func_02048a24(player)) {
    case 0:
        limit = 10;
        break;
    case 1:
        limit = 20;
        break;
    case 2:
        limit = 30;
        break;
    case 3:
        limit = 50;
        break;
    }
    if (data_ov075_02198560.unk0 > limit) {
        data_ov075_021986e8.unk124 = 1;
    } else {
        data_ov075_021986e8.unk124 = 0;
    }
    node = Hu3DObjWorldMtxGet(Hu3DModelObjGet(data_ov075_021986e8.unk74[0], 15));
    VEC_Set(&nodePos, node->unk24.x, node->unk24.y, node->unk24.z);
    func_02033ce0(player, 0, &playerPos);
    VEC_Subtract(&nodePos, &playerPos, &diff);
    angle = FX_RAD_TO_DEG(FX_Atan2(diff.x, diff.z));
    func_02033990(player, angle, 15, 1, data_0214c734);
    func_02033840(player);
    func_0203a774(player);
    HuAudFXPlay(0x68, 12, 0x7f, 0, NULL);
    func_0203a944(11);
    func_0203a8a8(0x70002, 0);
    func_0203a8b8();
    func_02036828();
    func_0203c890(space, &pos);
    func_ov075_0217c208(player);
    mbCameraFocusPosSet(&nodePos, -0x1e000, 0, 0x1f4000, 30);
    pos.x += (fx32)((FX_SinIdx(0) * 0x6487FLL + 0x80000) >> 20) * 10;
    pos.z += (fx32)((FX_CosIdx(0) * 0x6487FLL + 0x80000) >> 20) * 10;
    func_ov075_0217bce4(&pos);
    func_ov075_0217bc98(1);
    while (data_ov075_021986e8.unk120 != 0) {
        if (done == 0 && func_ov075_0217bcc4() != 0) {
            func_02035ccc(player, 6, 0x7f, 0, 0);
            func_020332b0(player, 15, 1, 5);
            func_ov075_0217c2e4(player);
            data_0214c728(player, pos.y + FX32_ONE, 0, 0);
            done = 1;
        }
        HuPrcSleep(HuPrcCurrentGet(), 1);
    }
    mbCameraFocusViewSet(func_0204b47c(func_0204a8a4()), 1, 15, 1);
    if (data_ov075_021986e8.unk124 != 0) {
        coins = func_0204bec0(player);
        if (coins > 10) {
            coins = 10;
        }
        if (coins != 0) {
            data_0214c76c(player, -coins);
            data_0214c778(player);
        }
        func_0203a774(player);
        HuAudFXPlay(0x68, 12, 0x7f, 0, NULL);
        func_0203a944(11);
        func_0203a8a8(0x70003, 0);
        func_0203a8b8();
        func_020332b0(player, 0, 1, 5);
        HuPrcSleep(HuPrcCurrentGet(), 10);
        func_02036314(data_ov075_021986e8.unk125, 0);
        func_0204befc(player, -coins);
        mbCoinNumCreate(player, -coins, 0);
        motion = 9;
    } else {
        func_0203a774(player);
        HuAudFXPlay(0x68, 19, 0x7f, 0, NULL);
        func_0203a944(11);
        func_0203a8a8(0x70004, 0);
        func_ov075_0217c15c(15, 1);
        func_0203a8b8();
        coins = 0;
        motion = 8;
    }
    func_02033990(player, 0, 5, 1, data_0214c734);
    func_02033840(player);
    func_020332b0(player, (s8)motion, 0, 5);
    func_02033810(player);
    if (coins != 0) {
        mbCoinNumWait(player);
    }
}
