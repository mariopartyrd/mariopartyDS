#ifndef PROCESS_H
#define PROCESS_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PROCESS_MAX 16
#define PROCESS_SLEEP_FOREVER -1

// r4-r11, sp, lr
typedef struct JmpBuf {
    /* 0x00 */ u32 regs[8];
    /* 0x20 */ u32 sp;
    /* 0x24 */ u32 lr;
    /* 0x28 */ u32 unk28[6];
} JmpBuf; // size 0x40

struct Process;
typedef void (*ProcessFunc)(struct Process *process);

typedef struct Process {
    /* 0x00 */ JmpBuf jump;
    /* 0x40 */ struct Process *prev;
    /* 0x44 */ struct Process *next;
    /* 0x48 */ u16 active : 1;
               u16 priority : 8; // lower runs first
               u16 paused : 1;
    /* 0x4A */ s16 sleepTime;
    /* 0x4C */ u16 userDataSize;
    /* 0x50 */ void *stack;
    /* 0x54 */ ProcessFunc func;
    /* 0x58 */ ProcessFunc destructor;
    /* 0x5C */ void *userData;
} Process; // size 0x60

typedef struct ProcessWork {
    /* 0x000 */ JmpBuf jump;
    /* 0x040 */ Process pool[PROCESS_MAX]; // pool[0] is the list head
    /* 0x640 */ Process *current;
    /* 0x644 */ u32 nextSlot : 8;
} ProcessWork; // size 0x648

s32 HuSetJmp(JmpBuf *jump);
s32 HuLongJmp(JmpBuf *jump, s32 unused, s32 value);

void HuPrcSysInit(void);
void HuPrcCall(void);
void HuPrcKillAll(void);
Process *HuPrcCurrentGet(void);
void HuPrcSuspendAll(void);
Process *HuPrcCreate(u8 priority, ProcessFunc func, void *stack, u32 stackSize);
Process *HuPrcCreateEx(u8 priority, ProcessFunc func, ProcessFunc destructor, void *stack, u32 stackSize, u16 userDataSize);
void HuPrcKill(Process *process);
void HuPrcVSleep(Process *process);
void HuPrcPauseSet(Process *process, u32 paused);
s8 HuPrcPauseGet(Process *process);
void HuPrcSleep(Process *process, s32 time);
void HuPrcDtor(Process *process, ProcessFunc destructor);
void *HuPrcUserDataAlloc(Process *process, u16 size);
void HuPrcUserDataFree(Process *process);
void HuPrcUserDataSet(Process *process, void *userData);

#ifdef __cplusplus
}
#endif
#endif
