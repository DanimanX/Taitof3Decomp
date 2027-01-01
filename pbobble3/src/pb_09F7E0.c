/* ROM 0x09F7E0: apply gravity +0x2000 to Y velocity/position of object A4, draw sprite table 0xA00A0 via Pb_09F8C6, and clear (A6) when Y >= 0xE8 (plus 09F814..09F81A re-arm entry for 09F81C). */
#include "pb_auto.h"

int Pb_09F7E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    int rc;

    switch (r->pc) {
    case 0x0009F814u:
        /* Re-arm block jumped to by 0x09F822 (blt.b $9f814) in 09F81C. */
        wr32(m, r->a[6], 0x0009F81Cu);              /* 0x09F814 move.l #$9f81c, (a6) */
        r->pc = rd32(m, r->a[7]);                   /* 0x09F81A rts */
        r->a[7] += 4u;
        return 0;
    default:
        break;
    }

    d0 = rd32(m, a4 + 0x14u);                       /* 0x09F7E0 move.l $14(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);  /* 0x09F7E4 add.l d0, $c(a4) */
    d0 += 0x00002000u;                              /* 0x09F7E8 addi.l #$2000, d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x14u, d0);                        /* 0x09F7EE move.l d0, $14(a4) */

    r->a[0] = 0x000A00A0u;                          /* 0x09F7F2 lea.l $a00a0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x00A0u);           /* 0x09F7F8 move.w #$a0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0Cu)); /* 0x09F7FC move.w $c(a4), d1 */
    r->d[2] = set_word(r->d[2], 0x0001u);           /* 0x09F800 move.w #$1, d2 */
    push_long(m, r, 0x0009F808u);                   /* 0x09F804 bsr.w $9f8c6 */
    if ((rc = Pb_09F8C6(m, r)) < 0) {
        return rc;
    }

    if ((int16_t)rd16(m, a4 + 0x0Cu) < 0x00E8) {    /* 0x09F808..0x09F80E cmpi.w #$e8, $c(a4) ; blt.b $9f7d8 */
        wr32(m, r->a[6], 0x0009F7E0u);              /* re-arm 09F7D8..09F7DE (separate row, not counted) */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, r->a[6], 0u);                           /* 0x09F810 clr.l (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x09F812 rts */
    r->a[7] += 4u;
    return 0;
}
