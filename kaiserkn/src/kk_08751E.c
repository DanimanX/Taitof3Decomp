/* ROM 0x08751E: emit a pair of scaled sprite nodes from table (A0)+ using Kk_087558. */
#include "kk_auto.h"

int Kk_08751E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2, d3, d4, d5;

    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, a0)));                /* 0x08751E add.w (a0)+,d0 */
    a0 += 2u;
    d5 = set_word(r->d[5], rd16(m, a0));                            /* 0x087520 move.w (a0)+,d5 */
    a0 += 2u;
    d2 = (uint32_t)(int32_t)(int16_t)rd16(m, a0);                   /* 0x087522 movem.w (a0)+,d2-d3 */
    a0 += 2u;
    d3 = (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    a0 += 2u;
    d4 = 0u;                                                        /* 0x087526 moveq #$0,d4 */
    d4 = set_word(d4, rd16(m, a0));                                 /* 0x087528 move.w (a0)+,d4 */
    a0 += 2u;
    d1 = set_word(d1, (uint16_t)d3);                                /* 0x08752A move.w d3,d1 */

    push_long(m, r, a0);                                            /* 0x08752C movem.l d1-d3/a0,-(a7) */
    push_long(m, r, d3);
    push_long(m, r, d2);
    push_long(m, r, d1);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;

    push_long(m, r, 0x00087534u);                                   /* 0x087530 jsr $87558(pc) */
    if (Kk_087558(m, r) < 0) {
        return -1;
    }

    d1 = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x087534 movem.l (a7)+,d1-d3/a0 */
    d2 = rd32(m, r->a[7]); r->a[7] += 4u;
    d3 = rd32(m, r->a[7]); r->a[7] += 4u;
    a0 = rd32(m, r->a[7]); r->a[7] += 4u;

    d0 = set_word(r->d[0], rd16(m, a0));                            /* 0x087538 move.w (a0)+,d0 */
    a0 += 2u;
    d4 = set_word(r->d[4], rd16(m, a0));                            /* 0x08753A move.w (a0)+,d4 */
    a0 += 2u;
    d4 = (d4 >> 16) | (d4 << 16);                                   /* 0x08753C swap d4 */
    d4 &= 0xFFFF0000u;                                              /* 0x08753E clr.w d4 */
    d5 = (r->d[5] & 0xFFFFFF00u) | 0x0Au;                           /* 0x087540 move.b #$a,d5 */
    d2 = set_word(d2, (uint16_t)(d2 + rd16(m, a0)));                /* 0x087544 add.w (a0)+,d2 */
    a0 += 2u;
    d3 = set_word(d3, (uint16_t)(d3 + rd16(m, a0)));                /* 0x087546 add.w (a0)+,d3 */
    a0 += 2u;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;

    return Kk_087558(m, r);                                         /* 0x087548 bra.b $87558 */
}
