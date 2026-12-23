#ifndef FX_H
#define FX_H

#include "types.h"

// Fixed point types and conversions from the NitroSDK

typedef float f32;
typedef s32 fx32;
typedef s64 fx64;
typedef s64 fx64c;

#define FX32_SHIFT 12
#define FX32_ONE (1 << FX32_SHIFT)

#define FX32_CONST(x) ((fx32)(((x) > 0) ? ((x) * FX32_ONE + 0.5f) : ((x) * FX32_ONE - 0.5f)))

typedef struct VecFx32 {
    fx32 x;
    fx32 y;
    fx32 z;
} VecFx32;

#define FX64C_360_TWOPI ((fx64c)0x000000394BB834C8LL)
#define FX64C_65536_360 ((fx64c)0x000000B60B60B60BLL)

#define FX_RAD_TO_DEG(rad) ((fx32)((FX64C_360_TWOPI * (rad) + 0x80000000LL) >> 32))
#define FX_DEG_TO_IDX(deg) ((u16)((FX64C_65536_360 * (deg) + 0x80000000000LL) >> 44))

#define FX_MUL(a, b) ((fx32)(((fx64)(a) * (b) + 0x800LL) >> FX32_SHIFT))

extern s16 FX_SinCosTable_[]; // sine and cosine table

#define FX_SIN_IDX(idx) (FX_SinCosTable_[((idx) >> 4) * 2])
#define FX_COS_IDX(idx) (FX_SinCosTable_[((idx) >> 4) * 2 + 1])

static inline fx32 FX_RadToDeg(fx32 rad) {
    return FX_RAD_TO_DEG(rad);
}

static inline fx32 FX_SinIdx(u16 idx) {
    return FX_SIN_IDX(idx);
}

static inline fx32 FX_CosIdx(u16 idx) {
    return FX_COS_IDX(idx);
}

static inline fx32 FX_Mul(fx32 a, fx32 b) {
    return FX_MUL(a, b);
}

static inline void VEC_Set(VecFx32 *v, fx32 x, fx32 y, fx32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

#endif
