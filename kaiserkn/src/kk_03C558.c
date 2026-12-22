/* ROM 0x03C558: append an object hitbox/box list from A0+8 to the frame buffer at A5+0x40F8, offsetting by (A2+4, A2+8) and flipping X when bit 0 of A2+0xC is clear. */
#include "kk_auto.h"

int Kk_03C558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w = 1u;                                             /* 0x03C558 move.w #$1,d0 */
    uint32_t d1;
    uint16_t d1w, d2w, d3w;
    uint32_t a1;

    if ((rd8(m, a2 + 1u) & 0x40u) != 0u) {                         /* 0x03C55C..0x03C562 btst.b #$6,$1(a2) ; beq.b $3c568 */
        d0w = 2u;                                                  /* 0x03C564 move.w #$2,d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);

    d1 = rd32(m, a0 + 8u);                                         /* 0x03C568 move.l $8(a0),d1 */
    r->d[1] = d1;
    if (d1 == 0u) {                                                /* 0x03C56C beq.b $3c5ca */
        r->a[7] += 4u;                                             /* 0x03C5CA rts */
        return 0;
    }

    push_word(m, r, (uint16_t)r->d[3]);                            /* 0x03C56E move.w d3,-(a7) */
    push_word(m, r, (uint16_t)r->d[2]);                            /* 0x03C570 move.w d2,-(a7) */
    d2w = rd16(m, a2 + 4u);                                        /* 0x03C572 move.w $4(a2),d2 */
    d3w = rd16(m, a2 + 8u);                                        /* 0x03C576 move.w $8(a2),d3 */
    a0 = d1;                                                       /* 0x03C57A movea.l d1,a0 */
    a1 = rd32(m, a5 + 0x40F8u);                                    /* 0x03C57C movea.l $40f8(a5),a1 */

    wr16(m, a1, d0w);                                              /* 0x03C580 move.w d0,(a1) */
    wr32(m, a1 + 2u, a2);                                          /* 0x03C582 move.l a2,$2(a1) */
    a1 += 6u;                                                      /* 0x03C586 lea.l $6(a1),a1 */
    d1w = rd16(m, a0);                                             /* 0x03C58A move.w (a0)+,d1 */
    a0 += 2u;
    wr16(m, a1, d1w);                                              /* 0x03C58C move.w d1,(a1)+ */
    a1 += 2u;

    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x03C58E..0x03C594 btst.b #$0,$c(a2) ; beq.b $3c5a8 */
        for (;;) {
            wr32(m, a1, rd32(m, a0));                              /* 0x03C596 move.l (a0)+,(a1)+ */
            a0 += 4u;
            a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d2w));  /* 0x03C598 add.w d2,-$4(a1) */
            wr32(m, a1, rd32(m, a0));                              /* 0x03C59C move.l (a0)+,(a1)+ */
            a0 += 4u;
            a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3w));  /* 0x03C59E add.w d3,-$4(a1) */
            d1w = (uint16_t)(d1w - 1u);                            /* 0x03C5A2 dbra d1,$3c596 */
            if (d1w == 0xFFFFu) {
                break;                                             /* 0x03C5A6 bra.b $3c5c0 */
            }
        }
    } else {
        for (;;) {
            uint16_t xw = rd16(m, a0);                             /* 0x03C5A8 move.w (a0)+,d0 */
            uint32_t d0l;
            a0 += 2u;
            xw = (uint16_t)(-(int16_t)xw);                         /* 0x03C5AA neg.w d0 */
            xw = (uint16_t)(xw - rd16(m, a0));                     /* 0x03C5AC sub.w (a0),d0 */
            xw = (uint16_t)(xw + d2w);                             /* 0x03C5AE add.w d2,d0 */
            d0w = rd16(m, a0);                                     /* 0x03C5B0..0x03C5B2 swap d0 ; move.w (a0)+,d0 */
            a0 += 2u;
            d0l = ((uint32_t)xw << 16) | d0w;
            r->d[0] = d0l;
            wr32(m, a1, d0l);                                      /* 0x03C5B4 move.l d0,(a1)+ */
            a1 += 4u;
            wr32(m, a1, rd32(m, a0));                              /* 0x03C5B6 move.l (a0)+,(a1)+ */
            a0 += 4u;
            a1 += 4u;
            wr16(m, a1 - 4u, (uint16_t)(rd16(m, a1 - 4u) + d3w));  /* 0x03C5B8 add.w d3,-$4(a1) */
            d1w = (uint16_t)(d1w - 1u);                            /* 0x03C5BC dbra d1,$3c5a8 */
            if (d1w == 0xFFFFu) {
                break;
            }
        }
    }

    wr32(m, a5 + 0x40F8u, a1);                                     /* 0x03C5C0 move.l a1,$40f8(a5) */
    wr8(m, a1, 0xFFu);                                             /* 0x03C5C4 st.b (a1) */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));                 /* 0x03C5C6 move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], rd16(m, r->a[7]));                 /* 0x03C5C8 move.w (a7)+,d3 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                                 /* 0x03C5CA rts */
    return 0;
}
