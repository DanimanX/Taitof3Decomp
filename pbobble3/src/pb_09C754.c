/* ROM 0x09C754: tick D7 delay counter, re-arming 0x09C754 while D7.w != 0 or advancing A5-0x3DA to 0x09C762. */
#include "pb_auto.h"

int Pb_09C754(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)r->d[7];

    if (d7w != 0u) {                                /* 0x09C754 dbra d7, $9c74a */
        r->d[7] = set_word(r->d[7], (uint16_t)(d7w - 1u));
        wr32(m, a5 - 0x03DAu, 0x0009C754u);         /* 0x09C74A move.l #$9c754, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x09C752 rts */
        return 0;
    }

    r->d[7] = set_word(r->d[7], 0xFFFFu);
    wr32(m, a5 - 0x03DAu, 0x0009C762u);             /* 0x09C758 move.l #$9c762, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09C760 rts */
    return 0;
}
