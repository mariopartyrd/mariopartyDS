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

s32 func_0206b8e4(UnkStruct_0206b8e4 *out);

void func_02020bc4(void);
void func_02020c00(u32 seed);
u32 func_02020c18(void);
s16 func_02020c28(void);
s16 func_02020c74(s32 max);
void func_02020c94(u8 *a, u8 *b);
void func_02020ca8(u16 *a, u16 *b);

#ifdef __cplusplus
}
#endif

#endif // MAIN_02020BC4_H
