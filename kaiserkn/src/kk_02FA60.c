/* ROM 0x02FA60: AI guard loop: while D6 bit 29 is set, refresh the stick byte (Kk_02A770), request action 0x1B in A2+0x58 and yield a frame through 0x02A8A2; else leave to 0x02E88C. */
#include "kk_auto.h"

int Kk_02FA60(const f3mem_t *m, f3regs_t *r)
{
    if ((r->d[6] & 0x20000000u) == 0u) {                           /* 0x02FA60 btst #$1d,d6 ; 0x02FA64 beq.w $2e88c */
        r->pc = 0x0002E88Cu;
        return 0;                                                  /* jump out, stack untouched */
    }

    push_long(m, r, 0x0002FA6Eu);                                  /* 0x02FA68 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }
    wr16(m, r->a[2] + 0x58u, 0x001Bu);                             /* 0x02FA6E move.w #$1b,$58(a2) */

    push_long(m, r, 0x0002FA7Au);                                  /* 0x02FA74 jsr $2a8a2.l */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
    /* 0x02FA7A bra.b $2fa60 runs after the yield (no capture reaches it yet, not counted) */
}
