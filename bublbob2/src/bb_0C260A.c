/* ROM 0x0C260A: boss/enemy state handler: if +0x66 != 0, snapshot Y (+0x0A) to +0x64 and
 * advance state handler *(A4) to 0x0C265C; else run 0x0C2366 (0x0C2728, 0x0C269E, 0x0C2714). */
#include "bb_auto.h"

/* ROM 0x0C2714: clear +0x6D when +0x6D != 0 and bit 7 of +2(A6) is set. */
static int sBb_0C2714(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Du) != 0u && (rd8(m, a6 + 2u) & 0x80u) != 0u) { /* 0x0C2714-0x0C2720 */
        wr8(m, a6 + 0x6Du, 0u);                /* 0x0C2722 */
    }
    r->a[7] += 4u;                             /* 0x0C2726 rts */
    return 0;
}

int Bb_0C260A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x66u) != 0u) {            /* 0x0C260A-0x0C260E */
        wr16(m, a6 + 0x64u, rd16(m, a6 + 0x0Au)); /* 0x0C2610 */
        wr32(m, r->a[4], 0x000C265Cu);         /* 0x0C2616 bra 0x0C2654 */
        r->a[7] += 4u;                         /* 0x0C265A rts */
        return 0;
    }

    /* 0x0C2650 bra.w 0x0C2366 */
    push_long(m, r, 0x000C236Au);              /* 0x0C2366 bsr.w 0x0C2728 */
    if (Bb_0C2728(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C236Eu);              /* 0x0C236A bsr.w 0x0C269E */
    if (Bb_0C269E(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C2372u);              /* 0x0C236E bsr.w 0x0C2714 */
    if (sBb_0C2714(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0C2372 rts */
    return 0;
}
