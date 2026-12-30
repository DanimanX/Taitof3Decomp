/* ROM 0x04C860: switch active sound/command slot at A5+0x2E6A to arg0 (word), flushing previous via Pb_003E92 and starting new via Pb_003D04. */
#include "pb_auto.h"

int Pb_04C860(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a6_frame = sp - 4u;                            /* 0x04C860 link.w a6, #$0 */
    uint16_t d0_w, d1_w;

    wr32(m, a6_frame, r->a[6]);

    r->a[7] = a6_frame - 8u;                                /* 0x04C864 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    d0_w = rd16(m, a6_frame + 8u);                          /* 0x04C868 move.w $8(a6), d0 */
    d1_w = rd16(m, a5 + 0x2E6Au);                           /* 0x04C86C move.w $2e6a(a5), d1 */
    r->d[0] = set_word(r->d[0], d0_w);
    r->d[1] = set_word(r->d[1], d1_w);

    if ((int16_t)d1_w >= 0) {                               /* 0x04C870 bmi.b $4c882 */
        if (d0_w == d1_w) {                                 /* 0x04C872..0x04C874 cmp.w d1, d0 ; beq.b $4c892 */
            goto done;
        }
        push_word(m, r, d1_w);                              /* 0x04C876 move.w d1, -(a7) */
        push_long(m, r, 0x0004C87Eu);                       /* 0x04C878 jsr $3e92.l */
        if (Pb_003E92(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                      /* 0x04C87E lea.l $2(a7), a7 */
    }

    wr16(m, a5 + 0x2E6Au, (uint16_t)r->d[0]);               /* 0x04C882 move.w d0, $2e6a(a5) */
    push_word(m, r, (uint16_t)r->d[0]);                     /* 0x04C886 move.w d0, -(a7) */
    push_long(m, r, 0x0004C88Eu);                           /* 0x04C888 jsr $3d04.l */
    if (Pb_003D04(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                          /* 0x04C88E lea.l $2(a7), a7 */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                        /* 0x04C892 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[6] = rd32(m, a6_frame);                            /* 0x04C896 unlk a6 */
    r->a[7] = sp + 4u;                                      /* 0x04C898 rts */
    return 0;
}
