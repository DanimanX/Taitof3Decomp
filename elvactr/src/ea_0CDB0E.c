/* ROM 0x0CDB0E: push a word, call two routines, pop the word back, set a4 to a jump target, and return */
#include "ea_auto.h"

int Ea_0CDB0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    r->a[7] = sp - 2;                             /* 0x0CDB0E move.w $4(a4), -(a7) */
    wr16(m, r->a[7], rd16(m, a4 + 4));

    push_long(m, r, 0x0CDB16);                    /* 0x0CDB12 bsr.w $ce038 */
    if (Ea_0CE038(m, r) != 0) return -1;

    push_long(m, r, 0x0CDB1A);                    /* 0x0CDB16 bsr.w $cd960 */
    Ea_0CD960(m, r);

    wr16(m, a4 + 0x4Au, rd16(m, r->a[7]));        /* 0x0CDB1A move.w (a7)+, $4a(a4) */
    r->a[7] += 2;

    wr32(m, a4, 0x0CDB26);                        /* 0x0CDB1E move.l #$cdb26, (a4) */

    r->a[7] += 4;                                 /* 0x0CDB24 rts */
    return 0;
}
