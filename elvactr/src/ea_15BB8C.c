/* ROM 0x15BB8C: countdown step for a state whose timer is at A4+0x56. It
 * decrements that word; when it reaches zero it re-arms the object with the
 * 0x15BBAE script (A4+0x1C), points A4+0x20 at A4+0x34 and clears A4+0x44,
 * then tail-jumps into 0x003AAC (the screen-enter step) in both cases:
 *
 *   15BB8C  subq.w #$1,$56(a4) ; bne.w $15bba8
 *   15BB94  A4+0x1C = 0x15BBAE ; A4+0x20 = A4+0x34 ; clr.w A4+0x44
 *   15BBA8  jmp $3aac.l
 */
#include "ea_auto.h"

int Ea_15BB8C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t t = (uint16_t)(rd16(m, a4 + 0x0056u) - 1u);

    wr16(m, a4 + 0x0056u, t);                      /* 0x15BB8C subq.w #$1,$56(a4) */
    if (t == 0u) {                                 /* 0x15BB90 bne.w $15bba8 */
        wr32(m, a4 + 0x001Cu, 0x0015BBAEu);        /* 0x15BB94 move.l #$15bbae,$1c(a4) */
        r->a[0] = a4 + 0x0034u;                    /* 0x15BB9C lea.l $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);            /* 0x15BBA0 move.l a0,$20(a4) */
        wr16(m, a4 + 0x0044u, 0u);                 /* 0x15BBA4 clr.w $44(a4) */
    }

    (void)Ea_003AAC(m, r);                         /* 0x15BBA8 jmp $3aac.l */
    return 0;                                      /* 0x003AAC's rts pops the caller PC */
}
