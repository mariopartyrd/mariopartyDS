#ifndef OV075_H
#define OV075_H

#include "types.h"
#include "fx.h"
#include "process.h"

// Model object from main (only the parts used here are known)
typedef struct UnkStruct_02012d50 {
    /* 0x00 */ u8 unk00[0x20];
    /* 0x20 */ VecFx32 unk20;
    /* 0x2C */ s32 unk2C[3];
    /* 0x38 */ VecFx32 unk38;
} UnkStruct_02012d50;

// Node object from main (only the parts used here are known)
typedef struct UnkStruct_02012e14 {
    /* 0x00 */ u8 unk00[0x24];
    /* 0x24 */ VecFx32 unk24;
} UnkStruct_02012e14;

typedef struct UnkStruct_02020fdc {
    /* 0x00 */ u8 unk00[0x18];
    /* 0x18 */ void *unk18;
} UnkStruct_02020fdc;

// Work data of the object made in func_ov075_0217bb40
typedef struct UnkStruct_ov075_0217bd10 {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s8 unk04;
    /* 0x05 */ s8 unk05;
    /* 0x06 */ s8 unk06;
    /* 0x07 */ s8 unk07;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ fx32 unk18;
    /* 0x1C */ fx32 unk1C;
    /* 0x20 */ VecFx32 unk20;
    /* 0x2C */ VecFx32 unk2C;
    /* 0x38 */ VecFx32 unk38;
} UnkStruct_ov075_0217bd10; // size 0x44

typedef struct UnkStruct_ov075_021987c8 {
    /* 0x0 */ void *unk0;
    /* 0x4 */ s32 unk4;
} UnkStruct_ov075_021987c8;

typedef struct UnkStruct_ov075_021986e8 {
    /* 0x000 */ u8 unk000[0x74];
    /* 0x074 */ void *unk74[11];
    /* 0x0A0 */ s32 unkA0[16];
    /* 0x0E0 */ UnkStruct_ov075_021987c8 unkE0[2];
    /* 0x0F0 */ UnkStruct_ov075_021987c8 unkF0[2];
    /* 0x100 */ void *unk100[2];
    /* 0x108 */ void *unk108[2];
    /* 0x110 */ void *unk110[2];
    /* 0x118 */ UnkStruct_02020fdc *unk118;
    /* 0x11C */ u8 unk11C[4];
    /* 0x120 */ s32 unk120;
    /* 0x124 */ s8 unk124;
    /* 0x125 */ s8 unk125;
} UnkStruct_ov075_021986e8;

extern UnkStruct_ov075_021986e8 data_ov075_021986e8;

void *func_02011300(void *model, s32 index);
UnkStruct_02012e14 *func_02012e14(void *model);
void func_020103a4(void *model, s32 a, s32 b, s32 c, s32 d);
void func_020103f8(void *model, s32 a, s32 b);
void func_02010408(void *model, s32 a);
void func_02010428(void *model, s32 a);
void func_02010438(void *model, s32 a, s32 b);
void func_02010488(void *model, s32 a, s32 b);
s32 func_020104d8(void *model, s32 a);
void func_020104a8(void *model, s32 a, s32 b);
void func_02010538(void *model, s32 a);
void func_0201059c(void *model, s32 a);
void func_02010658(void *model, s32 a, s32 b);
void func_02033c68(s32 player, s32 b, fx32 x, fx32 y, fx32 z);
void func_02033ca8(s32 player, s32 b, VecFx32 *pos);
void func_02033ce0(s32 player, s32 b, VecFx32 *pos);
void func_02012d50(void *model, fx32 x, fx32 y, fx32 z);
void func_02012d84(void *model, s32 x, s32 y, s32 z);
void func_02012db8(void *model, fx32 x, fx32 y, fx32 z);
void func_020133f0(void *model);
UnkStruct_02020fdc *func_02020fdc(s32 priority, void (*func)(UnkStruct_02020fdc *), void (*dtor)(UnkStruct_02020fdc *), s32 size);
void func_02021010(UnkStruct_02020fdc *obj);
void func_02018228(void *ptr, s32 size);       // clears memory
void func_02032970(s32 a, u16 b, s32 c, s32 d, s16 *handle);
void func_02036314(s32 a, s32 b);
void func_02036390(VecFx32 *pos, fx32 a);
s8 func_020363dc(s8 a);
void func_0205e258(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);              // VEC_Add
void func_0205e28c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);              // VEC_Subtract
void func_0205e658(fx32 scale, const VecFx32 *a, const VecFx32 *b, VecFx32 *out);  // VEC_MultAdd
fx32 func_0205ea6c(fx32 y, fx32 x);                                                 // FX_Atan2

extern s8 data_020aa61c;
extern s32 data_0214c734;
extern void (*data_0214c634)(s32 player, s32 a, s32 b);
extern void (*data_0214c640)(s32 player);
extern void (*data_0214c674)(VecFx32 *pos, fx32 a, fx32 b, fx32 c, s32 d);
extern void (*data_0214c67c)(s32 player, s32 a, s32 b, s32 c);
extern void (*data_0214c728)(s32 player, fx32 a, s32 b, s32 c);
extern void (*data_0214c76c)(s32 player, s32 a);
extern void (*data_0214c778)(s32 player);
extern void (*data_0214c638)(s32 player, s32 coins, s32 a, s32 b, s32 c);
extern void (*data_0214c680)(VecFx32 *pos, s32 a, s32 b);
extern void (*data_0214c714)(s32 space, s32 a);

typedef struct UnkStruct_0214c580 {
    /* 0x000 */ u8 unk000[0x33A];
    /* 0x33A */ s8 unk33A[4];
} UnkStruct_0214c580;

extern UnkStruct_0214c580 *data_0214c580;

extern s8 data_ov075_02198100[3];
extern s32 data_ov075_02198104[2];

extern void *(*data_0214c75c)(s32 a);
extern s32 (*data_0214c754)(s32 player, s32 x, s32 y, s32 size);

void func_02010398(void *model);
void func_02010470(void *model, s32 a, s32 b);
void func_02010498(void *model, s32 a, s32 b);
void *func_02010db8(void *model, s32 a);
s32 func_0201d34c(s8 player);
s32 func_0204b504(s32 player);
s32 func_0204b558(s32 player);
void func_02049fcc(s32 a);
void func_02036ac0(VecFx32 *pos, fx32 a, fx32 b, fx32 c, s32 d);
void func_020365f8(void);
void func_0203c948(s8 space, UnkStruct_ov075_021987c8 *out);
s32 func_0203bb04(s32 a);
void func_0203ba2c(s32 space);
void func_0204be2c(s32 player, s32 space);
s32 func_0203635c(s32 player);
void func_020331e8(s32 player, s32 a, s32 b);
void func_02033058(s32 player, s32 a);
void func_02010458(void *model, s32 a, s32 b);
fx32 func_0205e080(fx32 a, fx32 b);
void *func_0201085c(void *model);
void func_02012dec(void *a, void *b);
void func_02012e58(void *model, s32 a, UnkStruct_02012e14 *node);
void func_02006370(s32 a, s32 b, s32 c);
void func_02006694(s32 a, s32 b, s32 c);
void func_02006478(void);
s32 func_020068a0(void);
void func_0200a808(void (*func)(void *), void *arg);
u32 func_0201d418(s8 player);
s32 func_0201d5d4(s8 player, s32 a);
s32 func_0201d698(s8 player, s32 a);
s32 func_020104c8(void *model, s32 a);
fx32 func_02010508(void *model, s32 a);
void func_02032578(s16 handle, s32 a);
void func_02032820(s16 handle, s32 a, s8 volume);

s32 func_0204a8a4(void);
s32 func_0204b47c(s32 a);
s8 func_0204be4c(s32 a);
s16 func_0204bec0(s32 player);
void func_0204befc(s32 player, s32 a);
void func_02026cdc(void);
s16 func_02020c74(s32 max);
void func_0203a424(s32 a, void *values, s32 type);
s32 func_02048a24(s32 player);
void func_02033840(s32 player);
void func_02033810(s32 player);
void func_02033990(s32 player, s32 a, s32 b, s32 c, s32 d);
void func_020332b0(s32 player, s32 a, s32 b, s32 c);
void func_02035ccc(s32 player, s32 a, s32 b, s32 c, s32 d);
void func_0203a774(s32 player);
void func_0203a944(s32 a);
void func_0203a8a8(s32 a, s32 b);
void func_0203a8b8(void);
void func_02036828(void);
s32 func_0203c890(s32 space, VecFx32 *pos);

void func_ov075_0217bd0c(UnkStruct_ov075_0217bd10 *work);
void func_ov075_0217bd10(UnkStruct_ov075_0217bd10 *work);
void func_ov075_0217c15c(s32 index, s32 a);
void func_ov075_0217c220(UnkStruct_02020fdc *obj);
void func_ov075_0217c2d0(UnkStruct_02020fdc *obj);
void func_ov075_0217bb40(void);
void func_ov075_0217bc78(void);
void func_ov075_0217bc98(s8 a);
s32 func_ov075_0217bcc4(void);
void func_ov075_0217bce4(VecFx32 *pos);
void func_ov075_0217c208(s32 a);
void func_ov075_0217c2e4(s32 player);
void func_ov075_0217c3ec(void);
void func_ov075_0217c480(s32 space);
void func_ov075_0217c9d8(void);
void func_ov075_0217ca74(void);
void func_ov075_0217cb18(void);
s32 func_ov075_0217cb1c(s32 player, s32 roll);
void func_ov075_0217cb90(s32 player, s32 result);
void func_ov075_0217cc74(UnkStruct_02020fdc *obj);
void func_ov075_0217cc88(UnkStruct_02020fdc *obj);
void func_ov075_0217ccfc(s32 player, s32 index, s8 *results);
s32 func_ov075_0217d0ec(s32 player);
void func_ov075_0217d1a0(void);

void func_ov075_0217d414(void);
void func_ov075_0217d4b8(void);
void func_ov075_0217d4bc(void);
s32 func_ov075_0217d550(s32 a, void *model);
void func_ov075_0217d604(void *arg);
s16 func_ov075_0217d630(s32 player, s32 index);
void func_ov075_0217dba4(s32 space, s32 index);
void func_ov075_0217de0c(UnkStruct_02020fdc *obj);
void func_ov075_0217ded4(UnkStruct_02020fdc *obj);
s32 func_ov075_0217def0(s32 player, s32 roll);
void func_ov075_0217df58(s32 player, s16 coins);
void func_ov075_0217e014(void);
void func_ov075_0217e114(void);
void func_ov075_0217e118(s32 space, s32 index);
void func_ov075_0217e20c(s32 index);
void func_ov075_0217e5f0(void);
void func_ov075_0217e714(void);
void func_ov075_0217e718(s32 space, s32 index);
void func_ov075_0217e770(s32 space, s32 index);

void func_ov075_021976dc(void *model, s32 a, s32 b, s32 c);

#endif
