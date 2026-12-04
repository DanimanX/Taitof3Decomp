/* ROM 0x0ED628: latch the JAMMA inputs once per frame. Port 1's high nibble
 * and port 2's low nibble form the new input byte at A5-0x7DC4 (the previous
 * one goes to A5-0x7DC3); the edge masks are A5-0x7DC2 (newly pressed) and
 * A5-0x7DC1 (newly released). Also copies the two sound volume bytes at
 * A5-0x7D8A / A5-0x7D89 to the mixer ports 0x4A0004 / 0x4A0014. */
#include "bb_auto.h"

int Bb_0ED628(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0, d2, d3;

    d3 = rd8(m, a5 - 0x7DC4u);                 /* 0x0ED628 move.b -$7dc4(a5),d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    d0 = rd8(m, 0x4A0001u);                    /* 0x0ED62C move.b $4a0001.l,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    d2 = rd8(m, 0x4A0002u);                    /* 0x0ED632 move.b $4a0002.l,d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d0 = (uint8_t)(d0 & 0xF0u);                /* 0x0ED638 andi.b #$f0,d0 */
    d2 = (uint8_t)(d2 & 0x0Fu);                /* 0x0ED63C andi.b #$f,d2 */
    d0 = (uint8_t)(d0 | d2);                   /* 0x0ED640 or.b d2,d0 */
    wr8(m, a5 - 0x7DC4u, d0);                  /* 0x0ED642 move.b d0,-$7dc4(a5) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    wr8(m, a5 - 0x7DC3u, d3);                  /* 0x0ED646 move.b d3,-$7dc3(a5) */
    wr8(m, 0x4A0004u, rd8(m, a5 - 0x7D8Au));   /* 0x0ED64A move.b -$7d8a(a5),$4a0004.l */
    wr8(m, 0x4A0014u, rd8(m, a5 - 0x7D89u));   /* 0x0ED652 move.b -$7d89(a5),$4a0014.l */
    d0 = (uint8_t)~d0;                         /* 0x0ED65A not.b d0 */
    d2 = d3;                                   /* 0x0ED65C move.b d3,d2 */
    d3 = (uint8_t)(d3 & d0);                   /* 0x0ED65E and.b d0,d3 */
    wr8(m, a5 - 0x7DC2u, d3);                  /* 0x0ED660 move.b d3,-$7dc2(a5) */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    d0 = (uint8_t)~d0;                         /* 0x0ED664 not.b d0 */
    d2 = (uint8_t)~d2;                         /* 0x0ED666 not.b d2 */
    d2 = (uint8_t)(d2 & d0);                   /* 0x0ED668 and.b d0,d2 */
    wr8(m, a5 - 0x7DC1u, d2);                  /* 0x0ED66A move.b d2,-$7dc1(a5) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    r->a[7] += 4u;                             /* 0x0ED66E rts */
    return 0;
}
