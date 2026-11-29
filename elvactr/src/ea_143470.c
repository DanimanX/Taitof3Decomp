/* ROM 0x143470: if the gate flag word at A5+0x34FE is clear, run the
 * 0x143494 emitter twice — once for the record at A5-0x842 with the
 * geometry at A4+0x24, once for the record at A5+0x9A with the geometry
 * at A4+0x42. With the flag set it does nothing.
 *
 *   143470  tst.w $34fe(a5) ; beq.w $14347a ; rts
 *   14347A  a0 = a5-0x842 ; a1 = a4+0x24 ; bsr $143494
 *   143486  a0 = a5+0x9A  ; a1 = a4+0x42 ; bsr $143494 ; rts
 *
 * Capture (elvactr/work/recipes/143470.env): P_play5000, gate opened
 * (A5+0x34FE poked 0), P2 state word 0x40809A forced negative, A4 = 0x41A000
 * with both cursor records armed and stride 1; both 0x143494 calls emit
 * (list count 0x20 -> 0x1E, two commands at 0x41A7DC..0x41A7FF).
 * 3/3 pairs BIT-EXACT; an empty function fails.
 */
#include "ea_auto.h"

int Ea_143470(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x34FEu) != 0u) {             /* 0x143470 tst.w $34fe(a5) ; beq */
        r->a[7] += 4u;                             /* 0x143478 rts */
        return 0;
    }

    r->a[0] = a5 - 0x0842u;                        /* 0x14347A lea.l -$842(a5),a0 */
    r->a[1] = r->a[4] + 0x0024u;                   /* 0x14347E lea.l $24(a4),a1 */
    push_long(m, r, 0x143486u);                    /* 0x143482 bsr.w $143494 */
    (void)Ea_143494(m, r);

    r->a[0] = a5 + 0x009Au;                        /* 0x143486 lea.l $9a(a5),a0 */
    r->a[1] = r->a[4] + 0x0042u;                   /* 0x14348A lea.l $42(a4),a1 */
    push_long(m, r, 0x143492u);                    /* 0x14348E bsr.w $143494 */
    (void)Ea_143494(m, r);

    r->a[7] += 4u;                                 /* 0x143492 rts */
    return 0;
}
