/* ROM 0x04B976: compute 0x10000 - (0x40000000 / (D0.l >> 2)) (or 0 if (D0.l >> 2) == 0), negated when A5-0x628 is nonzero. */
#include "pb_auto.h"

int Pb_04B976(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    int32_t s = (int32_t)r->d[0];
    int32_t d1 = (s < 0) ? (int32_t)(~((uint32_t)(~s) >> 2)) : (s >> 2);
    uint32_t d0;

    r->a[7] = save_sp;                              /* 0x04B976 movem.l d1, -(a7) */
    wr32(m, save_sp, r->d[1]);

    if (d1 != 0) {                                  /* 0x04B97A..0x04B97E move.l d0, d1 ; asr.l #2, d1 ; beq.b $4b994 */
        int32_t q = (int32_t)0x40000000 / d1;       /* 0x04B980..0x04B986 move.l #$40000000, d0 ; divs.l d1, d0 */
        d0 = (uint32_t)(-(int32_t)q) + 0x10000u;    /* 0x04B98A..0x04B98C neg.l d0 ; addi.l #$10000, d0 */
    } else {
        d0 = 0u;                                    /* 0x04B994 moveq #0, d0 */
    }
    if (rd16(m, r->a[5] - 0x628u) != 0u) {          /* 0x04B996..0x04B99A tst.w -$628(a5) ; beq.b $4b99e */
        d0 = 0u - d0;                               /* 0x04B99C neg.l d0 */
    }

    r->d[0] = d0;
    r->d[1] = rd32(m, save_sp);                     /* 0x04B99E movem.l (a7)+, d1 */
    r->a[7] = sp + 4u;                              /* 0x04B9A2 rts */
    return 0;
}
