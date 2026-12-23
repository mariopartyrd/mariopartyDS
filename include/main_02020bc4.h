#ifndef MAIN_02020BC4_H
#define MAIN_02020BC4_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct UnkStruct_0206b8e4 {
    /* 0x0 */ u32 hour;
    /* 0x4 */ u32 min;
    /* 0x8 */ u32 sec;
} UnkStruct_0206b8e4; // size 0xC

typedef struct UnkStruct_020c9190 {
    /* 0x0 */ u16 count;
    /* 0x4 */ u32 seed;
} UnkStruct_020c9190; // size 0x8

s32 RTC_GetTime(UnkStruct_0206b8e4 *out);

void frandInit(void);
void frandSeedSet(u32 seed);
u32 frandSeedGet(void);
s16 frand(void);
s16 frandmod(s32 max);

#ifdef __cplusplus
}
#endif

#endif // MAIN_02020BC4_H
