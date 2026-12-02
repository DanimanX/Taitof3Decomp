/* ROM 0x000976: track changes to A5-0x7DDE against A5-0x3278; on change, set
 * timer A5-0x326A to 0x78 and write 0x04EC to A5-0x4280 and A5-0x4080. */
#include "bb_auto.h"

int Bb_000976(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x3278u);        /* 0x000976 move.w -$3278(a5), d0 */
    uint16_t v = rd16(m, a5 - 0x7DDEu);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a5 - 0x3278u, v);                   /* 0x00097A move.w -$7dde(a5), -$3278(a5) */
    if (d0 != rd16(m, a5 - 0x7DDEu)) {          /* 0x000980 cmp.w -$7dde(a5), d0 ; beq.b $998 */
        wr8(m, a5 - 0x326Au, 0x78u);            /* 0x000986 move.b #$78, -$326a(a5) */
        wr16(m, a5 - 0x4280u, 0x04ECu);         /* 0x00098C move.w #$4ec, -$4280(a5) */
        wr16(m, a5 - 0x4080u, 0x04ECu);         /* 0x000992 move.w #$4ec, -$4080(a5) */
    }

    r->a[7] += 4u;                              /* 0x000998 rts */
    return 0;
}
