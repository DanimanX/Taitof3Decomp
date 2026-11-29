/* ROM 0x0BFF30: cell-entry predicate used by the map-cell handler walk at
 * 0x0BFB20. A4 is the cell record, A3 the current 10-byte handler entry
 * {u32 fn; u32 data; u16 kind}. Returns 0 unless the cell's data word (long
 * at A4+0x76) equals the data field of the entry handled by 0x0BFF10
 * (A3+0x18) or by 0x0BFF6C (A3+0x2C), and A4+0xB2 is zero:
 *
 *   0BFF30  tst.w $b2(a4)
 *   0BFF34  bne.b $bff46        ; not this cell kind -> 0
 *   0BFF36  move.l $76(a4),d0
 *   0BFF3A  cmp.l $18(a3),d0
 *   0BFF3E  beq.b $bff4a        ; data == entry+3's data -> 0xFF
 *   0BFF40  cmp.l $2c(a3),d0
 *   0BFF44  beq.b $bff4a        ; data == entry+5's data -> 0xFF
 *   0BFF46  moveq #$0,d0 ; rts
 *   0BFF4A  moveq #$ff,d0 ; rts
 *
 * No memory is written; D0 is the result (0x00000000 / 0xFFFFFFFF). */
#include "ea_auto.h"

int Ea_0BFF30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    /* 0BFF30 tst.w $b2(a4) */
    if (rd16(m, a4 + 0x00B2u) != 0u)
        goto L_0BFF46;                             /* 0BFF34 bne.b */

    /* 0BFF36 move.l $76(a4), d0 */
    d0 = rd32(m, a4 + 0x0076u);
    r->d[0] = d0;
    /* 0BFF3A cmp.l $18(a3), d0 */
    if (d0 == rd32(m, r->a[3] + 0x0018u))
        goto L_0BFF4A;                             /* 0BFF3E beq.b */
    /* 0BFF40 cmp.l $2c(a3), d0 */
    if (d0 == rd32(m, r->a[3] + 0x002Cu))
        goto L_0BFF4A;                             /* 0BFF44 beq.b */
L_0BFF46:
    r->d[0] = 0u;                                  /* 0BFF46 moveq #$0,d0 */
    r->a[7] += 4u;                                 /* 0BFF48 rts */
    return 0;
L_0BFF4A:
    r->d[0] = 0xFFFFFFFFu;                         /* 0BFF4A moveq #$ff,d0 */
    r->a[7] += 4u;                                 /* 0BFF4C rts */
    return 0;
}
