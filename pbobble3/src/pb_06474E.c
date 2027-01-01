/* ROM 0x06474E: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; calls ROM data table 0x0BD76A in not_code.tsv): call 0x0BD76A, update D4.w if positive result, else clamp negative D4.w to 0. */
#include "pb_auto.h"

int Pb_06474E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00064754u);                   /* 0x06474E jsr $bd76a.l */
    r->pc = 0x000BD76Au;                            /* 0x0BD76A holds ROM data table (0003 0010 0000 0000...) */
    return 0;

    if ((int16_t)(uint16_t)r->d[0] < 0) {           /* 0x064754 blt.b $64762 */
        r->a[7] += 4u;                              /* 0x064762 rts */
        return 0;
    }
    if ((uint16_t)r->d[0] != 0u) {                  /* 0x064756 beq.b $6475c */
        r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]); /* 0x064758 move.w d0, d4 */
    } else {                                        /* 0x06475A bra.b $64762 */
        if ((int16_t)(uint16_t)r->d[4] < 0) {       /* 0x06475C..0x06475E tst.w d4 ; bge.b $64762 */
            r->d[4] = set_word(r->d[4], 0u);        /* 0x064760 clr.w d4 */
        }
    }

    r->a[7] += 4u;                                  /* 0x064762 rts */
    return 0;
}
