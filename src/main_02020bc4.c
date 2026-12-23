#include "main_02020bc4.h"

UnkStruct_020c9190 data_020c9190;

// Seeds the RNG from the time
void frandInit(void) {
    UnkStruct_0206b8e4 time;

    RTC_GetTime(&time);
    frandSeedSet(time.hour + time.min + time.sec + 0x335577AA);
}

void frandSeedSet(u32 seed) {
    data_020c9190.seed = seed;
    data_020c9190.count = 0;
}

u32 frandSeedGet(void) {
    return data_020c9190.seed;
}

s16 frand(void) {
    data_020c9190.count++;
    data_020c9190.seed = data_020c9190.seed * 0x123967 + 0x1E43F;
    return (data_020c9190.seed & 0x7FFF0000) >> 16;
}

// Returns 0 to max - 1
s16 frandmod(s32 max) {
    return frand() % max;
}
