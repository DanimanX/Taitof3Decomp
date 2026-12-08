/* ROM 0x033D04: sprite-record builder reading the table upwards (move.w
 * (A4)+,(A0)) and rewinding A4 by 0x14 after each of four 5-entry groups, so
 * the same five table words are reused for 24 eight-byte records; the last
 * group takes 4 more. First command is 0x7600 written at the entry A0 with no
 * subq. Ends with D5 |= 0xA00 as the last command, then long D1, word D4 and a
 * word read at (A4) without advancing. A4 ends at entry-0x20, A0 at -0x188. */
#include "gl_auto.h"

int Gl_033D04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint16_t v;
    int b, i, d;

    wr16(m, a0, 0x7600u);                          /* 0x033D04 move.w #$7600,(a0) */
    a0 -= 8u;                                      /* 0x033D08 subq.l #8,a0 */
    v = rd16(m, a4);                               /* 0x033D0A move.w (a4)+,(a0) */
    a4 += 2u;
    wr16(m, a0, v);

    for (b = 0; b < 4; b++) {                      /* 0x033D0C .. 0x033D6A */
        d = (b == 0) ? 3 : 4;
        for (i = 0; i < d; i++) {
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, 0x7E00u);                  /* move.w #$7e00,(a0) */
            a0 -= 8u;                              /* subq.l #8,a0 */
            v = rd16(m, a4);                       /* move.w (a4)+,(a0) */
            a4 += 2u;
            wr16(m, a0, v);
        }
        a0 -= 8u;                                  /* subq.l #8,a0 */
        wr16(m, a0, 0xCE00u);                      /* move.w #$ce00,(a0) */
        a0 -= 8u;                                  /* subq.l #8,a0 */
        v = rd16(m, a4);                           /* move.w (a4)+,(a0) */
        a4 += 2u;
        wr16(m, a0, v);
        a4 -= 0x14u;                               /* lea -0x14(a4),a4 */
    }

    for (i = 0; i < 4; i++) {                      /* 0x033DDA .. 0x033E00 */
        a0 -= 8u;                                  /* subq.l #8,a0 */
        wr16(m, a0, 0x7E00u);                      /* move.w #$7e00,(a0) */
        a0 -= 8u;                                  /* subq.l #8,a0 */
        v = rd16(m, a4);                           /* move.w (a4)+,(a0) */
        a4 += 2u;
        wr16(m, a0, v);
    }

    a0 -= 8u;                                      /* 0x033E02 subq.l #8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((r->d[5] & 0xFFFFu) | 0xA00u);      /* 0x033E04 ori.w #$a00,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x033E08 move.w d5,(a0) */
    a0 -= 4u;                                      /* 0x033E0A move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                      /* 0x033E0C move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;                                      /* 0x033E0E move.w (a4),-(a0) */
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x033E10 rts */
    return 0;
}
