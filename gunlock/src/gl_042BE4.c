/* ROM 0x042BE4: pick two word entries out of the table at 0x42C04 (indexed by the
 * word at A4+0x68 and by that index +0x10 masked to 5 bits) and store them into
 * A4+0x6C and A4+0x6E.
 *
 *   042BE4  lea.l $42c04(pc),a0        ; A0 = 0x042C04 (table base)
 *   042BEA  move.w $68(a4),d0          ; D0 low word = word at A4+0x68 (high word kept)
 *   042BEE  move.w (a0,d0.w*2),$6c(a4) ; word table[D0]   -> A4+0x6C
 *   042BF4  addi.w #$10,d0
 *   042BF8  andi.w #$1f,d0             ; D0 = (D0+0x10) & 0x1F
 *   042BFC  move.w (a0,d0.w*2),$6e(a4) ; word table[D0]   -> A4+0x6E
 *   042C02  rts
 *
 * The capture shows D0's high word surviving the routine (FFFFFE2B -> FFFF000A),
 * so the load at 0x42BEA only replaces the low word of D0; the addi/andi that
 * follow also only touch the low word. Only A0, D0 and the two Work RAM words
 * change. */
#include "gl_auto.h"

int Gl_042BE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t tbl;
    uint32_t d0;

    /* 0x042BE4 lea.l $42c04(pc),a0 */
    tbl = 0x00042C04u;
    r->a[0] = tbl;

    /* 0x042BEA move.w $68(a4),d0 -- only the low word of D0 changes */
    d0 = rd16(m, a4 + 0x0068u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    /* 0x042BEE move.w (a0,d0.w*2),$6c(a4) */
    wr16(m, a4 + 0x006Cu, rd16(m, tbl + (d0 * 2u)));

    /* 0x042BF4 addi.w #$10,d0 ; 0x042BF8 andi.w #$1f,d0 (low word only) */
    d0 = (d0 + 0x0010u) & 0x001Fu;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    /* 0x042BFC move.w (a0,d0.w*2),$6e(a4) */
    wr16(m, a4 + 0x006Eu, rd16(m, tbl + (d0 * 2u)));

    /* 0x042C02 rts */
    r->a[7] = sp + 4u;
    return 0;
}
