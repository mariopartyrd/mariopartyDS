#include "main_02020bc4.h"

UnkStruct_020c9190 data_020c9190;

// Seeds the RNG from the time
void func_02020bc4(void) {
    UnkStruct_0206b8e4 time;

    func_0206b8e4(&time);
    func_02020c00(time.hour + time.min + time.sec + 0x335577AA);
}

void func_02020c00(u32 seed) {
    data_020c9190.seed = seed;
    data_020c9190.count = 0;
}

u32 func_02020c18(void) {
    return data_020c9190.seed;
}

s16 func_02020c28(void) {
    data_020c9190.count++;
    data_020c9190.seed = data_020c9190.seed * 0x123967 + 0x1E43F;
    return (data_020c9190.seed & 0x7FFF0000) >> 16;
}

// Returns 0 to max - 1
s16 func_02020c74(s32 max) {
    return func_02020c28() % max;
}

void func_02020c94(u8 *a, u8 *b) {
    u8 temp = *a;
    *a = *b;
    *b = temp;
}

void func_02020ca8(u16 *a, u16 *b) {
    u16 temp = *a;
    *a = *b;
    *b = temp;
}
