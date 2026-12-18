/* ROM 0x021000: queue a single sprite piece from A3 (+2 tile offset, +4 X, +6 Y) at priority 0x0F via Kk_003E34. */
#include "kk_auto.h"

int Kk_021000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d0w;
    int rc;

    d0w = (uint16_t)(rd16(m, a3 + 2u) + 0x1303u);                  /* 0x021000..0x021004 move.w $2(a3),d0 ; addi.w #$1303,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = set_word(r->d[2], rd16(m, a3 + 4u));                 /* 0x021008 move.w $4(a3),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a3 + 6u));                 /* 0x02100C move.w $6(a3),d3 */
    r->d[4] = 0x0000000Fu;                                         /* 0x021010..0x021012 moveq #$0,d4 ; move.w #$f,d4 */

    push_long(m, r, r->d[6]);                                      /* 0x021016 movem.l d5-d6,-(a7) */
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x0002101Eu);                                  /* 0x02101A jsr $3e34.w */
    rc = Kk_003E34(m, r);
    if (rc < 0) {
        return rc;
    }
    r->d[5] = rd32(m, r->a[7] + 0u);                               /* 0x02101E movem.l (a7)+,d5-d6 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] += 4u;                                                 /* 0x021022 rts */
    return 0;
}
