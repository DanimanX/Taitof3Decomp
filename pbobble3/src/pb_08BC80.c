/* ROM 0x08BC80: compute fixed-point step/position in D0 from D0.w, D1.l, D2 high word, and flip flag A5-0x0628. */
#include "pb_auto.h"

int Pb_08BC80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1 = r->d[1];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d2w;
    uint32_t d0, d2;

    push_long(m, r, r->d[2]);                      /* 0x08BC80 movem.l d2, -(a7) */

    if (rd16(m, a5 - 0x0628u) == 0u) {             /* 0x08BC84..0x08BC88 tst.w -$628(a5) ; bne.b $8bc8e */
        d2w = d0w;                                  /* 0x08BC8A move.w d0, d2 */
    } else {
        d2w = (uint16_t)(0x00E7u - d0w);            /* 0x08BC8E..0x08BC92 move.w #$e7, d2 ; sub.w d0, d2 */
        d0w = d2w;                                  /* 0x08BC94 move.w d2, d0 */
    }

    d0 = (uint32_t)(int32_t)(int16_t)d0w;           /* 0x08BC96 ext.l d0 */
    d2 = ((uint32_t)d2w << 16) | (r->d[2] >> 16);   /* 0x08BC98 swap d2 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 1u);  /* 0x08BC9A addq.w #$1, d0 */
    d0 *= d1;                                       /* 0x08BC9C mulu.l d1, d0 */
    d0 -= d2;                                       /* 0x08BCA0 sub.l d2, d0 */
    if (d1 != 0u) {                                 /* 0x08BCA2 divu.l d1, d0 */
        d0 /= d1;
    }

    if (rd16(m, a5 - 0x0628u) != 0u) {             /* 0x08BCA6..0x08BCAA tst.w -$628(a5) ; beq.b $8bcae */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(-(int16_t)(uint16_t)d0); /* 0x08BCAC neg.w d0 */
    }

    r->d[0] = d0;
    r->d[2] = rd32(m, r->a[7]);                     /* 0x08BCAE movem.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08BCB2 rts */
    return 0;
}
