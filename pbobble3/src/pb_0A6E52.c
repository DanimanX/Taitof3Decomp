/* ROM 0x0A6E52: clear bytes +0..+2 of active (bit 7 set, +5 >= 7, +2 != 0xFF) 16-byte entries starting at A4 over (RAM_41F788 + 1) slots. */
#include "pb_auto.h"

int Pb_0A6E52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];                          /* 0x0A6E52 movea.l a4, a1 */
    uint16_t d0w = rd16(m, 0x0041F788u);            /* 0x0A6E54 move.w $41f788.l, d0 */

    do {                                            /* 0x0A6E5A..0x0A6E82 */
        if (rd8(m, a1 + 5u) >= 7u) {                /* 0x0A6E5A cmpi.b #$7, $5(a1) ; bcs.b $a6e7c */
            if ((rd8(m, a1) & 0x80u) != 0u) {       /* 0x0A6E62 btst.b #$7, (a1) ; beq.b $a6e7c */
                if (rd8(m, a1 + 2u) != 0xFFu) {     /* 0x0A6E68 cmpi.b #$ff, $2(a1) ; beq.b $a6e7c */
                    wr8(m, a1 + 2u, 0u);            /* 0x0A6E70 move.b #$0, $2(a1) */
                    wr8(m, a1, 0u);                 /* 0x0A6E76 clr.b (a1) */
                    wr8(m, a1 + 1u, 0u);            /* 0x0A6E78 clr.b $1(a1) */
                }
            }
        }
        a1 += 0x10u;                                /* 0x0A6E7C adda.l #$10, a1 */
    } while (d0w-- != 0u);                          /* 0x0A6E82 dbra d0, $a6e5a */

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0A6E86 rts */
    return 0;
}
