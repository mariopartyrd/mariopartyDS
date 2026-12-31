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

extern UnkStruct_ov075_021986e8 bd01Work;

void *Hu3DModelObjGet(void *model, s32 index);
UnkStruct_02012e14 *Hu3DObjWorldMtxGet(void *model);
void Hu3DModelMotPlayerCreate(void *model, s32 a, s32 b, s32 c, s32 d);
void Hu3DMotionSet(void *model, s32 a, s32 b);
void Hu3DMotionSlotSet(void *model, s32 a);
void Hu3DMotionBlendSet(void *model, s32 a);
void Hu3DMotionWeightSet(void *model, s32 a, s32 b);
void Hu3DMotionTimeSecsSet(void *model, s32 a, s32 b);
s32 Hu3DMotionEndCheck(void *model, s32 a);
void Hu3DMotionLoopSet(void *model, s32 a, s32 b);
void Hu3DModelDispSet(void *model, s32 a);
void Hu3DMotionPlaySet(void *model, s32 a);
void Hu3DModelCullOffSet(void *model, s32 a, s32 b);
void MPPlayerXFormSet(s32 player, s32 b, fx32 x, fx32 y, fx32 z);
void MPPlayerXFormGet(s32 player, s32 b, VecFx32 *pos);
void MPPlayerXFormSetV(s32 player, s32 b, VecFx32 *pos);
void Hu3DObjPosSet(void *model, fx32 x, fx32 y, fx32 z);
void Hu3DObjRotSet(void *model, s32 x, s32 y, s32 z);
void Hu3DObjScaleSet(void *model, fx32 x, fx32 y, fx32 z);
void Hu3DObjFlush(void *model);
UnkStruct_02020fdc *omAddObj(s32 priority, void (*func)(UnkStruct_02020fdc *), void (*dtor)(UnkStruct_02020fdc *), s32 size);
void omDelObj(UnkStruct_02020fdc *obj);
void HuMemClear(void *ptr, s32 size);       // clears memory
void HuAudFXPlay(s32 a, u16 b, s32 c, s32 d, s16 *handle);
void MPEffectKill(s32 a, s32 b);
void MPEffectDustCreate(VecFx32 *pos, fx32 a);
s8 MPEffectSweatCreate(s8 a);
void VEC_Add(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);              // VEC_Add
void VEC_Subtract(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);              // VEC_Subtract
void VEC_MultAdd(fx32 scale, const VecFx32 *a, const VecFx32 *b, VecFx32 *out);  // VEC_MultAdd
fx32 FX_Atan2(fx32 y, fx32 x);                                                 // FX_Atan2

extern s8 mbPlayerNum;
extern s32 mbPlayerPosFixMotPlay;
extern void (*mbCoinNumCreate)(s32 player, s32 a, s32 b);
extern void (*mbCoinNumWait)(s32 player);
extern void (*mbCameraFocusPosSet)(VecFx32 *pos, fx32 a, fx32 b, fx32 c, s32 d);
extern void (*mbCameraFocusViewSet)(s32 player, s32 a, s32 b, s32 c);
extern void (*mbPlayerKnockbackExec)(s32 player, fx32 a, s32 b, s32 c);
extern void (*mbCoinBonusCreate)(s32 player, s32 a);
extern void (*mbCoinBonusWait)(s32 player);
extern void (*mbCoinNumCreateType)(s32 player, s32 coins, s32 a, s32 b, s32 c);
extern void (*mbCameraFocusPlayerSet)(VecFx32 *pos, s32 a, s32 b);
extern void (*mbPlayerPosFixPosSet)(s32 space, s32 a);

typedef struct UnkStruct_0214c580 {
    /* 0x000 */ u8 unk000[0x33A];
    /* 0x33A */ s8 unk33A[4];
} UnkStruct_0214c580;

extern UnkStruct_0214c580 *mbWork;

extern s8 data_ov075_02198100[3];
extern s32 data_ov075_02198104[2];

extern void *(*mbCoinCreate)(s32 a);
extern s32 (*mbTouchCircleCheck)(s32 player, s32 x, s32 y, s32 size);

void Hu3DModelKill(void *model);
void Hu3DMotionSpeedSet(void *model, s32 a, s32 b);
void Hu3DMotionTimeSet(void *model, s32 a, s32 b);
void *Hu3DModelLink(void *model, s32 a);
s32 HuPadTouchDownChk(s8 player);
s32 GwPlayerTypeGet(s32 player);
s32 GwPlayerComDifGet(s32 player);
void GwCollectMapCountUp(s32 a);
void MPCameraFocusRotSet(VecFx32 *pos, fx32 a, fx32 b, fx32 c, s32 d);
void MPCameraMotionWait(void);
void mbMasuEffectGet(s8 space, UnkStruct_ov075_021987c8 *out);
s32 mbMasuIdSearchSafe(s32 a);
void mbMasuGet(s32 space);
void GwPlayerMasuSet(s32 player, s32 space);
s32 MPEffectStunCreate(s32 player);
void MPPlayerMotionSet(s32 player, s32 a, s32 b);
void MPPlayerDispSet(s32 player, s32 a);
void Hu3DMotionDeltaTimeSet(void *model, s32 a, s32 b);
fx32 FX_Div(fx32 a, fx32 b);
void *Hu3DRootObjCreate(void *model);
void Hu3DObjHookSet(void *a, void *b);
void Hu3DObjMtxSet(void *model, s32 a, UnkStruct_02012e14 *node);
void CountdownGfxCreate(s32 a, s32 b, s32 c);
void CountdownCreate(s32 a, s32 b, s32 c);
void CountdownGfxKill(void);
s32 CountdownTimeGet(void);
void Hu3DUpdateHookSet(void (*func)(void *), void *arg);
u32 HuPadTouchHoldTimeGet(s8 player);
s32 HuPadTouchXGet(s8 player, s32 a);
s32 HuPadTouchYGet(s8 player, s32 a);
s32 Hu3DMotionLoopCheck(void *model, s32 a);
fx32 Hu3DMotionTimeGet(void *model, s32 a);
void HuAudFXStop(s16 handle, s32 a);
void HuAudFXLocalVarSet(s16 handle, s32 a, s8 volume);

s32 GwMBSaveModeGet(void);
s32 GwMBCurPlayerGet(s32 a);
s8 GwPlayerMasuGet(s32 a);
s16 GwPlayerCoinGet(s32 player);
void GwPlayerCoinAdd(s32 player, s32 a);
void HuWHPlayerSync(void);
s16 frandmod(s32 max);
void mbDataSend(s32 a, void *values, s32 type);
s32 GwPlayerRankGet(s32 player);
void MPPlayerRunWait(s32 player);
void MPPlayerMotionWait(s32 player);
void MPPlayerRunSet(s32 player, s32 a, s32 b, s32 c, s32 d);
void MPPlayerMotionShiftSet(s32 player, s32 a, s32 b, s32 c);
void MPPlayerVoicePlay(s32 player, s32 a, s32 b, s32 c, s32 d);
void mbMessOpen(s32 player);
void mbMessSpeakerSet(s32 a);
void mbMessSet(s32 a, s32 b);
void mbMessClose(void);
void MPCameraIdleSet(void);
s32 mbMasuPosGet(s32 space, VecFx32 *pos);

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

void bd01ev_MotionCreate(void *model, s32 a, s32 b, s32 c);

#endif
