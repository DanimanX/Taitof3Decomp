/* ROM 0x009EDA: display service-mode DEFAULT confirmation prompt via Pb_00A24C; on YES (D0==0), reset defaults via Pb_000C9E and flag 0x407B58, then clear text layer. */
#include "pb_auto.h"

int Pb_009EDA(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x00009F00u: goto L_009F00;
    default: break;
    }

    push_long(m, r, 0x00009EE0u);                   /* 0x009EDA jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;

    push_word(m, r, 0x0005u);                       /* 0x009EE0 move.w #$5, -(a7) */
    push_long(m, r, 0x0061C19Au);                   /* 0x009EE4 pea.l $61c19a.l */
    push_long(m, r, 0x00031B5Fu);                   /* 0x009EEA pea.l $31b5f.l */
    push_long(m, r, 0x00009EF6u);                   /* 0x009EF0 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 0x0Au;                               /* 0x009EF6 lea.l $a(a7), a7 */

    push_long(m, r, 0x00009F00u);                   /* 0x009EFA jsr $a24c.l */
    r->pc = 0x0000A24Cu;
    return Pb_00A24C(m, r);

L_009F00:
    if (r->d[0] == 0u) {                            /* 0x009F00 tst.l d0 ; 0x009F02 bne.b $9f12 */
        push_long(m, r, 0x00009F0Au);               /* 0x009F04 jsr $c9e.l */
        if ((rc = Pb_000C9E(m, r)) < 0) return rc;
        wr16(m, 0x00407B58u, 0x0001u);              /* 0x009F0A move.w #$1, $407b58.l */
    }

    push_long(m, r, 0x00009F18u);                   /* 0x009F12 jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;
    r->pc = 0x00009F18u;                            /* 0x009F18 rts */
    return 0;
}
