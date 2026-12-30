/* ROM 0x002D5E: copy null-terminated list of palette blocks from (A0) into palette RAM 0x440000. */
#include "pb_auto.h"

int Pb_002D5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];

    for (;;) {
        uint32_t src = rd32(m, a0);                 /* 0x002D5E move.l (a0)+,d0 */
        uint16_t row_off;
        uint16_t cnt;

        a0 += 4u;
        d0 = src;
        if (src == 0u) {                            /* 0x002D60 beq.b $2d7c */
            break;
        }
        a1 = src;                                   /* 0x002D62 movea.l d0,a1 */
        row_off = (uint16_t)(rd16(m, a0) << 6);     /* 0x002D64..0x002D66 move.w (a0)+,d0 ; lsl.w #$6,d0 */
        a0 += 2u;
        d0 = set_word(d0, row_off);
        a2 = 0x00440000u + (uint32_t)(int32_t)(int16_t)row_off; /* 0x002D68..0x002D6E lea $440000,a2 ; adda.w d0,a2 */

        cnt = (uint16_t)(rd16(m, a0) - 1u);         /* 0x002D70..0x002D72 move.w (a0)+,d1 ; subq.w #$1,d1 */
        a0 += 2u;
        d1 = set_word(d1, cnt);
        do {                                        /* 0x002D74..0x002D76 move.l (a1)+,(a2)+ ; dbra d1,$2d74 */
            wr32(m, a2, rd32(m, a1));
            a1 += 4u;
            a2 += 4u;
            cnt = (uint16_t)(cnt - 1u);
            d1 = set_word(d1, cnt);
        } while (cnt != 0xFFFFu);
    }                                               /* 0x002D7A bra.b $2d5e */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x002D7C rts */
    return 0;
}
