#include "process.h"

static ProcessWork prcWork = {0};

void MIi_CpuClear32(u32 value, void *dst, u32 size); // MIi_CpuClear32
u32 OS_GetArenaHi(s32 id);
u32 OS_GetArenaLo(s32 id);
void *HuMemAlloc(u32 size, s32 heap);
void HuMemFree(void *ptr);

static Process *AllocProcess(void);
static void LinkProcess(Process *process);
static void UnlinkProcess(Process *process);

asm s32 HuSetJmp(JmpBuf *jump) {
    stmia r0, {r4-r11, sp, lr}
    mov r0, #0
    bx lr
}

asm s32 HuLongJmp(JmpBuf *jump, s32 unused, s32 value) {
    ldmia r0, {r4-r11, sp, lr}
    movs r0, r1
    moveq r0, #1
    movs r0, r2
    bx lr
}

void HuPrcSysInit(void) {
    MIi_CpuClear32(0, &prcWork, sizeof(ProcessWork));
    prcWork.pool[0].active = 1;
    prcWork.pool[0].priority = 1;
    prcWork.pool[0].sleepTime = PROCESS_SLEEP_FOREVER;
}

void HuPrcCall(void) {
    Process *process = &prcWork.pool[0];

    if (HuSetJmp(&prcWork.jump)) {
        process = prcWork.current;
    }
    while (process != NULL) {
        process = process->next;
        if (process == NULL) {
            break;
        }
        if (process->priority == 1 || process->paused || process->sleepTime == PROCESS_SLEEP_FOREVER) {
            continue;
        }
        process->sleepTime--;
        if (process->sleepTime < 0) {
            process->sleepTime = 0;
        }
        if (process->sleepTime == 0) {
            prcWork.current = process;
            HuLongJmp(&process->jump, 1, (s32)process);
        }
    }
    prcWork.current = NULL;
}

void HuPrcKillAll(void) {
    s32 i;

    for (i = 0; i < PROCESS_MAX; i++) {
        if (prcWork.pool[i].priority >= 16 && prcWork.pool[i].active) {
            HuPrcKill(&prcWork.pool[i]);
        }
    }
}

Process *HuPrcCurrentGet(void) {
    return prcWork.current;
}

void HuPrcSuspendAll(void) {
    s32 i;

    for (i = 0; i < PROCESS_MAX; i++) {
        if (prcWork.pool[i].priority > 2 && prcWork.pool[i].active) {
            prcWork.pool[i].sleepTime = PROCESS_SLEEP_FOREVER;
        }
    }
}

static Process *AllocProcess(void) {
    s32 i;
    s32 slot = prcWork.nextSlot;
    Process *process = &prcWork.pool[slot];

    for (i = 0; i < PROCESS_MAX; i++) {
        if (!process->active) {
            prcWork.nextSlot = slot;
            return process;
        }
        slot++;
        if (slot >= PROCESS_MAX) {
            slot = 0;
            process = prcWork.pool;
        } else {
            process++;
        }
    }
    return NULL;
}

static void LinkProcess(Process *process) {
    Process *src = prcWork.pool;

    if (process == NULL) {
        return;
    }
    while (src != NULL) {
        if (process->priority < src->priority) {
            if (src->prev != NULL) {
                src->prev->next = process;
            }
            process->prev = src->prev;
            process->next = src;
            src->prev = process;
            return;
        }
        if (src->next == NULL) {
            process->prev = src;
            src->next = process;
            return;
        }
        src = src->next;
    }
}

static void UnlinkProcess(Process *process) {
    if (process == NULL) {
        return;
    }
    if (process->prev != NULL) {
        process->prev->next = process->next;
    }
    if (process->next != NULL) {
        process->next->prev = process->prev;
    }
    process->prev = NULL;
    process->next = NULL;
}

Process *HuPrcCreate(u8 priority, ProcessFunc func, void *stack, u32 stackSize) {
    Process *process = AllocProcess();

    if (process != NULL) {
        MIi_CpuClear32(0, process, sizeof(Process));
        process->active = 1;
        process->priority = priority;
        process->func = func;
        process->destructor = NULL;
        process->stack = stack;
        LinkProcess(process);
        HuSetJmp(&process->jump);
        process->jump.sp = (u32)stack + stackSize - 4;
        process->jump.lr = (u32)func;
    }
    return process;
}

Process *HuPrcCreateEx(u8 priority, ProcessFunc func, ProcessFunc destructor, void *stack, u32 stackSize, u16 userDataSize) {
    Process *process = HuPrcCreate(priority, func, stack, stackSize);

    if (process != NULL) {
        HuPrcDtor(process, destructor);
        HuPrcUserDataAlloc(process, userDataSize);
    }
    return process;
}

void HuPrcKill(Process *process) {
    u32 arenaLo;
    u32 arenaHi;

    if (process == NULL) {
        return;
    }
    if (process->destructor != NULL) {
        process->destructor(process);
    }
    HuPrcUserDataFree(process);
    UnlinkProcess(process);
    arenaLo = OS_GetArenaLo(0);
    if ((u32)process->stack >= arenaLo) {
        arenaHi = OS_GetArenaHi(0);
        if ((u32)process->stack < arenaHi) {
            HuMemFree(process->stack);
        }
    }
    process->active = 0;
    if (prcWork.current == process) {
        HuPrcVSleep(prcWork.current);
    }
}

void HuPrcVSleep(Process *process) {
    if (process != NULL) {
        if (!HuSetJmp(&process->jump)) {
            HuLongJmp(&prcWork.jump, 1, (s32)process);
        }
    }
}

void HuPrcPauseSet(Process *process, u32 paused) {
    if (process != NULL) {
        process->paused = paused;
    }
}

s8 HuPrcPauseGet(Process *process) {
    if (process == NULL) {
        return 0;
    }
    return process->paused;
}

void HuPrcSleep(Process *process, s32 time) {
    if (process != NULL) {
        process->sleepTime = time;
        HuPrcVSleep(process);
    }
}

void HuPrcDtor(Process *process, ProcessFunc destructor) {
    if (process != NULL) {
        process->destructor = destructor;
    }
}

void *HuPrcUserDataAlloc(Process *process, u16 size) {
    void *data = NULL;

    if (process != NULL && process->userData == NULL) {
        data = HuMemAlloc(size, 2);
        process->userData = data;
        process->userDataSize = size;
    }
    return data;
}

void HuPrcUserDataFree(Process *process) {
    if (process != NULL) {
        if (process->userData != NULL && process->userDataSize != 0) {
            HuMemFree(process->userData);
        }
        process->userData = NULL;
        process->userDataSize = 0;
    }
}

void HuPrcUserDataSet(Process *process, void *userData) {
    if (process != NULL) {
        process->userData = userData;
        process->userDataSize = 0;
    }
}
