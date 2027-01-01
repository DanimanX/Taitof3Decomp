/* ROM 0x00158E: tail-jump thunk to VBlank task-scheduler entry Pb_0013BE. */
#include "pb_auto.h"

int Pb_00158E(const f3mem_t *m, f3regs_t *r)
{
    return Pb_0013BE(m, r);                         /* 0x00158E jmp $13be.l */
}
