/* ROM 0x000C28: clear the 0x5E-byte work RAM block at 0x407A08..0x407A65 via 0x000E32. */
#include "pb_auto.h"

/* ROM 0x000E32: clear 0x5E bytes starting at 0x407A08. */
static int fn_000E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = 0u;
    uint32_t d1 = 0u;                               /* 0x000E32 moveq #$0, d1 */

    do {
        wr8(m, 0x00407A08u + d1, 0u);               /* 0x000E34 clr.b $407a08(d1.l) */
        d1 += 1u;                                   /* 0x000E3C addq.l #$1, d1 */
        d0 = 0x5Eu;                                 /* 0x000E3E moveq #$5e, d0 */
    } while ((int32_t)d1 < (int32_t)d0);            /* 0x000E40..0x000E42 cmp.l d0, d1 ; blt.b $e34 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x000E44 rts */
    return 0;
}

int Pb_000C28(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00000C2Eu);                   /* 0x000C28 jsr $e32.l */
    fn_000E32(m, r);
    r->a[7] += 4u;                                  /* 0x000C2E rts */
    return 0;
}
