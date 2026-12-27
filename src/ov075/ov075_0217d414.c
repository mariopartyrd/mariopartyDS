#include "ov075/ov075.h"

typedef struct UnkStruct_ov075_02198568 {
    /* 0x0 */ s8 unk0;
    /* 0x2 */ s16 unk2;
} UnkStruct_ov075_02198568;

typedef struct UnkStruct_ov075_0217de0c {
    /* 0x00 */ s8 unk00;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ u8 unk08[0x24 - 0x08];
    /* 0x24 */ void *unk24;
    /* 0x28 */ void *unk28;
} UnkStruct_ov075_0217de0c; // size 0x2C

typedef struct UnkStruct_ov075_0217d604 {
    /* 0x0 */ UnkStruct_02012d50 *unk0;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ u16 unk6;
} UnkStruct_ov075_0217d604;

s32 data_ov075_02198104[2] = {14, 21};
UnkStruct_ov075_02198568 data_ov075_02198568 = {0};

void func_ov075_0217d414(void) {
    s32 i;
    void *model;
    UnkStruct_02012e14 *node;
    UnkStruct_ov075_021986e8 *data = &data_ov075_021986e8;

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            model = data->unk74[3];
        } else {
            model = Hu3DModelLink(data->unk74[3], 0);
        }
        node = Hu3DObjWorldMtxGet(Hu3DModelObjGet(data->unk74[0], data_ov075_02198104[i]));
        func_ov075_021976dc(model, data->unkA0[5], 1, 1);
        Hu3DObjPosSet(model, node->unk24.x, node->unk24.y, node->unk24.z);
        Hu3DModelCullOffSet(model, 1, 1);
        data->unk110[i] = model;
    }
}

void func_ov075_0217d4b8(void) {
}

void func_ov075_0217d4bc(void) {
    s32 i;
    void *model;
    UnkStruct_ov075_021986e8 *data;

    data = &data_ov075_021986e8;
    for (i = 0; i < 2; i++) {
        model = data->unk110[i];
        Hu3DMotionSet(model, 0, data->unkA0[5]);
        Hu3DMotionLoopSet(model, 0, 1);
        Hu3DMotionSpeedSet(model, 0, 0x1000);
        Hu3DMotionPlaySet(model, 1);
        Hu3DObjScaleSet(Hu3DModelObjGet(model, 3), 0, 0, 0);
    }
}

s32 func_ov075_0217d550(s32 a, void *model) {
    UnkStruct_ov075_0217de0c *work;
    UnkStruct_02020fdc *obj = omAddObj(0x40, func_ov075_0217de0c, func_ov075_0217ded4, sizeof(UnkStruct_ov075_0217de0c));

    work = obj->unk18;
    work->unk00 = 1;
    work->unk04 = 0;
    work->unk02 = 0;
    work->unk01 = a;
    work->unk24 = data_0214c75c(0);
    work->unk28 = Hu3DRootObjCreate(work->unk24);
    Hu3DObjMtxSet(work->unk28, 1, Hu3DObjWorldMtxGet(Hu3DModelObjGet(model, 1)));
    Hu3DModelDispSet(work->unk28, 0);
    Hu3DObjHookSet(work->unk28, work->unk24);
    Hu3DObjRotSet(work->unk24, 0x4000, 0, 0);
    return 1;
}

void func_ov075_0217d604(void *arg) {
    UnkStruct_ov075_0217d604 *data = arg;

    if (data->unk4 != 0) {
        Hu3DObjRotSet(data->unk0, data->unk0->unk2C[0], data->unk6, data->unk0->unk2C[2]);
    }
}

s16 func_ov075_0217d630(s32 player, s32 index) {
    void *model = data_ov075_021986e8.unk110[index];
    UnkStruct_ov075_0217d604 bone = {0};
    s16 count = 0;
    s32 touching = 0;
    s32 playing = 0;
    s32 grown = 0;
    s32 distance = 0;
    s32 frame = 0;
    s16 sound = 0;
    s32 moved = 0;
    s32 x;
    s32 y;
    s32 lastX;
    s32 lastY;
    s32 diff;
    s8 id;

    bone.unk0 = Hu3DModelObjGet(model, 2);
    HuWHPlayerSync();
    HuPrcSleep(HuPrcCurrentGet(), 60);
    CountdownGfxCreate(0, -1, -1);
    CountdownCreate(5, 0x80, 0);
    Hu3DUpdateHookSet(func_ov075_0217d604, &bone);
    id = player;
    while (1) {
        HuPrcSleep(HuPrcCurrentGet(), 1);
        if (!CountdownTimeGet()) {
            break;
        }
        diff = 0;
        if (playing != 0) {
            if (Hu3DMotionEndCheck(model, diff) != 0) {
                if (distance < 0x140) {
                    Hu3DMotionSet(model, diff, data_ov075_021986e8.unkA0[5]);
                    Hu3DMotionLoopSet(model, diff, 1);
                    Hu3DMotionSpeedSet(model, diff, 0x1000);
                    Hu3DMotionTimeSet(model, diff, diff);
                    Hu3DObjScaleSet(Hu3DModelObjGet(model, 3), diff, diff, diff);
                }
            } else if (grown == 0 && Hu3DMotionTimeGet(model, diff) >= 0x4000) {
                playing = diff;
                grown = 1;
                func_ov075_0217d550(player, model);
                count++;
            }
        } else if (distance >= 0x140) {
            HuAudFXPlay(0x68, 8, 0x7f, diff, NULL);
            Hu3DMotionSet(model, diff, data_ov075_021986e8.unkA0[6]);
            Hu3DMotionLoopSet(model, diff, diff);
            Hu3DMotionTimeSet(model, diff, diff);
            Hu3DMotionPlaySet(model, 1);
            Hu3DMotionSpeedSet(model, 0, (distance >= 0x280 ? 0x1000 : diff) + 0x1000);
            playing = 1;
            grown = 0;
            distance -= 0x140;
        }
        if (touching == 0) {
            if (HuPadTouchHoldTimeGet(id)) {
                x = (s16)HuPadTouchXGet(id, 0);
                y = (s16)HuPadTouchYGet(id, 0);
                if (x >= 0x66 && x <= 0x98 && y >= 0x32 && y <= 0x5a) {
                    touching = 1;
                    if (sound == 0) {
                        HuAudFXPlay(0x68, 0x12, 0x7f, 0, &sound);
                        frame = 5;
                        moved = 0;
                    }
                    lastX = x;
                    lastY = y;
                }
            }
            bone.unk4 = 0;
        } else if (!HuPadTouchHoldTimeGet(id)) {
            bone.unk4 = 0;
            touching = 0;
            distance = 0;
            if (sound != 0) {
                HuAudFXStop(sound, distance);
                sound = distance;
            }
        } else {
            x = (s16)HuPadTouchXGet(id, 0);
            y = (s16)HuPadTouchYGet(id, 0);
            if (x < 0x40) {
                x = 0x40;
            } else if (x > 0xc0) {
                x = 0xc0;
            }
            bone.unk4 = 1;
            bone.unk6 = (x - 0x80) * 0x2400 / 64;
            if (HuPadTouchHoldTimeGet(id) > 1 && !(lastX == x && lastY == y)) {
                diff = x - lastX;
                if (diff < 0) {
                    diff = -diff;
                }
                distance += diff;
            }
            lastX = x;
            lastY = y;
        }
        if (sound != 0) {
            if (frame == 5) {
                s32 volume = moved * 127 / 20;

                if (volume > 0x7f) {
                    volume = 0x7f;
                }
                HuAudFXLocalVarSet(sound, 1, volume);
                frame = 0;
                moved = frame;
            }
            moved += diff;
            frame++;
        }
    }
    if (sound != 0) {
        HuAudFXStop(sound, 0);
        sound = 0;
    }
    Hu3DUpdateHookSet(NULL, NULL);
    HuPrcSleep(HuPrcCurrentGet(), 30);
    CountdownGfxKill();
    if (!Hu3DMotionLoopCheck(model, 0)) {
        if (!Hu3DMotionEndCheck(model, 0)) {
            do {
                if (grown == 0 && Hu3DMotionTimeGet(model, 0) >= 0x4000) {
                    grown = 1;
                    func_ov075_0217d550(player, model);
                    count++;
                }
				HuPrcSleep(HuPrcCurrentGet(), 1);
            } while (!Hu3DMotionEndCheck(model, 0));
        }
		while(1) {
			if(Hu3DMotionEndCheck(model, 0)) {
				break;
			}
			HuPrcSleep(HuPrcCurrentGet(), 1);
		}
        Hu3DMotionSet(model, 0, data_ov075_021986e8.unkA0[5]);
        Hu3DMotionLoopSet(model, 0, 1);
        Hu3DMotionPlaySet(model, 1);
    }
    Hu3DObjScaleSet(Hu3DModelObjGet(model, 3), 0, 0, 0);
    return count;
}

void func_ov075_0217dba4(s32 space, s32 index) {
    UnkStruct_ov075_021986e8 *data = &data_ov075_021986e8;
    s32 player = func_0204b47c(func_0204a8a4());
    void *model = data_ov075_021986e8.unk110[index];
    UnkStruct_02012e14 *node;
    VecFx32 pos;
    s16 coins;

    HuWHPlayerSync();
    data_ov075_02198568.unk0 = frandmod(100);
    func_0203a424(0, &data_ov075_02198568.unk0, 1);
    func_02033990(player, 0, 15, 1, data_0214c734);
    func_02033840(player);
    if (func_0204b504(player)) {
        func_ov075_0217df58(player, func_ov075_0217def0(player, data_ov075_02198568.unk0));
        return;
    }
    func_02049fcc(0x41);
    func_02036828();
    node = Hu3DObjWorldMtxGet(Hu3DModelObjGet(data_ov075_021986e8.unk74[0], data_ov075_02198104[index]));
    VEC_Set(&pos, node->unk24.x, node->unk24.y + 0xa000, node->unk24.z);
    mbCameraFocusPosSet(&pos, -0x19000, 0, 0xfa000, 60);
    HuAudFXPlay(0x68, 0x11, 0x7f, 0, NULL);
    Hu3DMotionSet(model, 0, data->unkA0[7]);
    Hu3DMotionSpeedSet(model, 0, 0x1000);
    Hu3DMotionLoopSet(model, 0, 0);
    Hu3DMotionPlaySet(model, 1);
	while(1) {
		if(Hu3DMotionEndCheck(model, 0)) {
			break;
		}
		HuPrcSleep(HuPrcCurrentGet(), 1);
	}
    Hu3DMotionSet(model, 0, data->unkA0[5]);
    Hu3DMotionLoopSet(model, 0, 1);
    Hu3DMotionPlaySet(model, 1);
    Hu3DObjScaleSet(Hu3DModelObjGet(model, 3), 0, 0, 0);
    func_0203a774(player);
    func_0203a8a8(0x70000, 0);
    func_0203a8a8(0x70001, 0);
    func_0203a8b8();
    coins = func_ov075_0217d630(player, index);
    mbCameraFocusViewSet(func_0204b47c(func_0204a8a4()), 1, 15, 1);
    func_ov075_0217df58(player, coins);
}

void func_ov075_0217de0c(UnkStruct_02020fdc *obj) {
    UnkStruct_ov075_0217de0c *work = obj->unk18;

    switch (work->unk00) {
    case 0:
        break;
    case 1:
        work->unk04 = 0;
        Hu3DModelDispSet(work->unk28, 1);
        Hu3DModelDispSet(work->unk24, 1);
        Hu3DMotionPlaySet(work->unk24, 1);
        work->unk00 = 2;
        break;
    case 2:
        work->unk04 += 0x89;
        work->unk02 += 0x8c9f;
        Hu3DObjPosSet(work->unk24, 0, 0, work->unk04 * 100);
        Hu3DObjRotSet(work->unk24, 0x4000, 0, work->unk02);
        if (work->unk04 >= 0x1000) {
            work->unk00 = 3;
        }
        break;
    case 3:
        omDelObj(obj);
        break;
    }
}

void func_ov075_0217ded4(UnkStruct_02020fdc *obj) {
    UnkStruct_ov075_0217de0c *work = obj->unk18;

    Hu3DModelKill(work->unk24);
    Hu3DModelKill(work->unk28);
}

s32 func_ov075_0217def0(s32 player, s32 roll) {
    s32 base[4] = {10, 13, 16, 19};
    s32 range[4] = {10, 9, 6, 4};
    s32 index = func_0204b558(player);

    return base[index] + roll % range[index];
}

void func_ov075_0217df58(s32 player, s16 coins) {
    HuWHPlayerSync();
    data_ov075_02198568.unk2 = coins;
    func_0203a424(0, &data_ov075_02198568.unk2, 2);
    if (data_ov075_02198568.unk2 != 0) {
        func_0204befc(player, data_ov075_02198568.unk2);
        mbCoinNumCreate(player, data_ov075_02198568.unk2, 0);
        func_020332b0(player, 8, 0, 5);
        mbCoinNumWait(player);
    } else {
        func_020332b0(player, 9, 0, 5);
    }
    func_02033810(player);
    HuPrcSleep(HuPrcCurrentGet(), 60);
}
