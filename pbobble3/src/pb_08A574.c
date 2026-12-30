/* ROM 0x08A574: in-place quicksort of 8-byte entries at A0[D0.w .. D1.w] keyed by signed word +0. */
#include "pb_auto.h"

int Pb_08A574(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = d0;                               /* 0x08A574 move.w d0, d2 */
    uint16_t d3 = d1;                               /* 0x08A576 move.w d1, d3 */
    uint16_t d4;
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];
    uint16_t mid = (uint16_t)((uint16_t)(d2 + d3) >> 1); /* 0x08A578..0x08A57C add.w d3, d7 ; lsr.w #$1, d7 */

    d7 = set_word(d7, mid);
    r->d[7] = d7;
    d4 = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)mid * 8u); /* 0x08A57E move.w (a0, d7.w * 8), d4 */

    for (;;) {
        uint32_t e2, e3;
        while ((int16_t)d4 > (int16_t)rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d2 * 8u)) { /* 0x08A582..0x08A58A */
            d2++;
        }
        while ((int16_t)d4 < (int16_t)rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d3 * 8u)) { /* 0x08A58C..0x08A594 */
            d3--;
        }
        if ((int16_t)d3 <= (int16_t)d2) {           /* 0x08A596..0x08A598 cmp.w d2, d3 ; ble.b */
            break;
        }
        e2 = a0 + (uint32_t)(int32_t)(int16_t)d2 * 8u;
        e3 = a0 + (uint32_t)(int32_t)(int16_t)d3 * 8u;
        d6 = rd32(m, e2);                           /* 0x08A59A move.l (a0, d2.w * 8), d6 */
        d7 = rd32(m, e2 + 4u);                      /* 0x08A59E move.l $4(a0, d2.w * 8), d7 */
        wr32(m, e2, rd32(m, e3));                   /* 0x08A5A2 move.l (a0, d3.w * 8), (a0, d2.w * 8) */
        wr32(m, e2 + 4u, rd32(m, e3 + 4u));         /* 0x08A5A8 move.l $4(a0, d3.w * 8), $4(a0, d2.w * 8) */
        wr32(m, e3, d6);                            /* 0x08A5AE move.l d6, (a0, d3.w * 8) */
        wr32(m, e3 + 4u, d7);                       /* 0x08A5B2 move.l d7, $4(a0, d3.w * 8) */
        d2++;                                       /* 0x08A5B6 addq.w #$1, d2 */
        d3--;                                       /* 0x08A5B8 subq.w #$1, d3 */
    }

    d2--;                                           /* 0x08A5BC subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->d[4] = set_word(r->d[4], d4);
    r->d[6] = d6;
    if ((int16_t)d2 > (int16_t)d0) {                /* 0x08A5BE..0x08A5C0 cmp.w d0, d2 ; ble.b */
        push_long(m, r, r->d[1]);                   /* 0x08A5C2 movem.l d1, -(a7) */
        r->d[1] = set_word(r->d[1], d2);            /* 0x08A5C6 move.w d2, d1 */
        push_long(m, r, 0x0008A5CAu);               /* 0x08A5C8 bsr.b $8a574 */
        Pb_08A574(m, r);
        r->d[1] = rd32(m, r->a[7]);                 /* 0x08A5CA movem.l (a7)+, d1 */
        r->a[7] += 4u;
        d1 = (uint16_t)r->d[1];
        d2 = (uint16_t)r->d[2];
        d3 = (uint16_t)r->d[3];
        d4 = (uint16_t)r->d[4];
        d6 = r->d[6];
        d7 = r->d[7];
    }

    d3++;                                           /* 0x08A5CE addq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], d3);
    if ((int16_t)d1 > (int16_t)d3) {                /* 0x08A5D0..0x08A5D2 cmp.w d3, d1 ; ble.b */
        push_long(m, r, r->d[0]);                   /* 0x08A5D4 movem.l d0, -(a7) */
        r->d[0] = set_word(r->d[0], d3);            /* 0x08A5D8 move.w d3, d0 */
        push_long(m, r, 0x0008A5DCu);               /* 0x08A5DA bsr.b $8a574 */
        Pb_08A574(m, r);
        r->d[0] = rd32(m, r->a[7]);                 /* 0x08A5DC movem.l (a7)+, d0 */
        r->a[7] += 4u;
        r->a[7] += 4u;                              /* 0x08A5E0 rts */
        return 0;
    }

    r->d[7] = d7;
    r->a[7] += 4u;                                  /* 0x08A5E0 rts */
    return 0;
}
