/* ROM 0x094B76: reset attract/menu substate variables and initialize 0x40B03E from 0x41F85E/0x41F868 after Pb_096154. */
#include "pb_auto.h"

int Pb_094B76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint8_t d1_b;

    push_long(m, r, 0x00094B7Au);                       /* 0x094B76 bsr.w $96154 */
    if (Pb_096154(m, r) < 0) {
        return -1;
    }

    wr8(m, a5 + 0x303Du, 0u);                           /* 0x094B7A sf.b $303d(a5) */
    wr16(m, a5 - 0x03F8u, 0u);                          /* 0x094B7E clr.w -$3f8(a5) */
    wr16(m, a5 - 0x03F2u, 0u);                          /* 0x094B82 clr.w -$3f2(a5) */
    d0 = (uint32_t)rd8(m, 0x0041F85Eu);                 /* 0x094B86..0x094B88 moveq #0,d0 ; move.b $41f85e.l,d0 */
    wr16(m, a5 + 0x302Cu, (uint16_t)d0);                /* 0x094B8E move.w d0, $302c(a5) */
    wr16(m, a5 + 0x3058u, 0u);                          /* 0x094B92 clr.w $3058(a5) */

    if (rd16(m, a5 + 0x305Au) != 2u && (uint16_t)d0 == 3u) { /* 0x094B96..0x094BA2 */
        d1_b = rd8(m, 0x0041F868u);                     /* 0x094BA4 move.b $41f868.l, d1 */
    } else {
        d1_b = 0u;                                      /* 0x094BAC move.b #$0, d1 */
    }
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1_b;

    d0 = 0u;                                            /* 0x094BB0 moveq #$0, d0 */
    if (d1_b != 0u) {                                   /* 0x094BB2..0x094BB4 tst.b d1 ; beq.b $94bc0 */
        d0 = 1u;                                        /* 0x094BB6 moveq #$1, d0 */
        if ((d1_b & 1u) != 0u) {                        /* 0x094BB8..0x094BBC btst.b #0,d1 ; beq.b $94bc0 */
            d0 = 2u;                                    /* 0x094BBE moveq #$2, d0 */
        }
    }
    r->d[0] = d0;
    wr8(m, a5 + 0x303Eu, (uint8_t)d0);                  /* 0x094BC0 move.b d0, $303e(a5) */
    r->a[7] += 4u;                                      /* 0x094BC4 rts */
    return 0;
}
