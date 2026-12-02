/* ROM 0x01BA06: deactivate all 16 enemy slots at A5-0x3EB8 (0x80 apart) by
 * clearing bit 7 of byte 0. d0-d1/a6 are saved and restored. */
#include "bb_auto.h"

int Bb_01BA06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = r->a[5] - 0x3EB8u;
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv6 = r->a[6];
    int i;

    wr32(m, sp - 12u, sv0); wr32(m, sp - 8u, sv1); wr32(m, sp - 4u, sv6); /* 0x01BA06 movem.l */
    r->a[7] = sp - 12u;
    for (i = 0x0F; i >= 0; i--) {                         /* 0x01BA0E move.w #$f,d1 ... dbra */
        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x80u));       /* 0x01BA12 */
        a6 += 0x80u;                                      /* 0x01BA16 */
    }
    r->d[0] = sv0; r->d[1] = sv1; r->a[6] = sv6;          /* 0x01BA1E movem.l (a7)+ */
    r->a[7] = sp + 4u;                                    /* 0x01BA22 rts */
    return 0;
}
