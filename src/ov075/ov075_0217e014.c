#include "ov075/ov075.h"

void func_ov075_0217e014(void) {
    s8 spaces[2] = {29, 34};
    s32 nodes[2] = {16, 17};
    s32 i;
    void *model;
    void *node;
    UnkStruct_ov075_021987c8 *entry;
    UnkStruct_ov075_021986e8 *data;

    data = &data_ov075_021986e8;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            model = data->unk74[1];
        } else {
            model = func_02010db8(data->unk74[1], 0);
        }
        func_ov075_021976dc(model, data->unkA0[0], 1, 1);
        entry = &data->unkE0[i];
        func_0203c948(spaces[i], entry);
        func_02012d50(entry->unk0, 0, 0x400, 0);
        func_02012dec(func_02011300(model, 1), entry->unk0);
        node = func_02011300(data->unk74[0], nodes[i]);
        func_02012dec(node, model);
        func_02012e14(node);
        func_02010658(model, 1, 1);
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

    player = func_0204b47c(func_0204a8a4());
    model = data_ov075_021986e8.unk100[index];
    joint = func_02011300(model, 1);
    func_02032970(0x68, 2, 0x7f, 0, NULL);
    func_020103f8(model, 0, data_ov075_021986e8.unkA0[1]);
    func_020104a8(model, 0, 0);
    func_0201059c(model, 1);
    for (i = 0; i < 8; i++) {
        HuPrcSleep(HuPrcCurrentGet(), 1);
        node = func_02012e14(joint);
        func_02033c68(player, 0, node->unk24.x, node->unk24.y + 0x2000, node->unk24.z);
        if (func_020104d8(model, 0)) {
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

    func_02026cdc();
    space = func_0203bb04(0);
    player = func_0204b47c(func_0204a8a4());
    if (!func_0204b504(player)) {
        func_02049fcc(0x42);
    }
    model = data_ov075_021986e8.unk100[index];
    joint = func_02011300(model, 1);
    if (data_0214c580->unk33A[player] != 6) {
        func_020103f8(model, 0, data_ov075_021986e8.unkA0[1]);
        func_020104a8(model, 0, 0);
        func_0201059c(model, 1);
    }
    func_02033990(player, 0, 15, 1, data_0214c734);
    do {
        HuPrcSleep(HuPrcCurrentGet(), 1);
        node = func_02012e14(joint);
        func_02033c68(player, 0, node->unk24.x, node->unk24.y + 0x2000, node->unk24.z);
    } while (data_0214c580->unk33A[player] != 6 && func_020104d8(model, 0) == 0);
    data_0214c67c(func_0204b47c(func_0204a8a4()), 1, 15, 1);
    func_02033840(player);
    func_02036828();
    func_02032970(0x68, 6, 0x7f, 0, NULL);
    func_020103f8(model, 0, data_ov075_021986e8.unkA0[2]);
    func_020104a8(model, 0, 0);
    func_0201059c(model, 1);
    HuPrcSleep(HuPrcCurrentGet(), 30);
    func_020332b0(player, 0x17, 0, 10);
    jumped = 0;
    while (1) {
        func_02012e14(func_02011300(model, 1));
        frame = func_02010508(model, 0);
        if (frame >= 0x6c000) {
            func_02033ce0(player, 0, &pos);
            pos.y += 0x5000;
            func_02033ca8(player, 0, &pos);
        }
        if (jumped == 0 && frame > 0x64000) {
            func_020332b0(player, 0x19, 0, 10);
            func_02035ccc(player, 6, 0x7f, 0, 0);
            jumped = 1;
        }
        if (func_020104d8(model, 0)) {
            break;
        }
        HuPrcSleep(HuPrcCurrentGet(), 1);
    }
    func_0204be2c(player, space);
    data_0214c714(space, 1);
    func_0203c890(space, &target);
    func_0205e258(&target, &offset, &dest);
    data_0214c680(&dest, 1, 0x20);
    func_02033c68(player, 0, target.x, target.y + 0x50000, target.z + 0x14000);
    func_02033c68(player, 1, 0, 0, 0);
    data_0214c728(player, target.y, 0, 0);
    handle = func_0203635c(player);
    func_020331e8(player, 0x11, 1);
    HuPrcSleep(HuPrcCurrentGet(), 120);
    func_020103f8(model, 0, data_ov075_021986e8.unkA0[0]);
    func_020104a8(model, 0, 1);
    func_0201059c(model, 1);
    func_02036314(handle, 10);
}
