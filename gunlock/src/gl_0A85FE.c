/* ROM 0x0A85FE: step a 16.16 fixed-point scroll/velocity pair.
 *
 *   0a85fe  movem.l d5,-(a7)
 *   0a8602  D5 = D4 >> 4 (word); if 0 then D5 = 1
 *   0a860c  D0 = $40F05A (long) ; divs.l D5,D0  (32/32 signed)
 *   0a8616  A2[+4] += D0                     (vertical fixed point)
 *   0a861a  clamp A2[+4] to 0x0000ffff..0xffff0000: when it overflows the
 *           integer part is subtracted from D1 and the fraction is pinned
 *           to 0x0000 / 0xffff (and D4's fraction is rebuilt in the second
 *           block below)
 *   0a865e  D0 = $40F052 (long) >> 1 ; A2[+0] += D0   (horizontal 16.16)
 *   0a8668  same clamp, this time adjusting the low byte of D4 by the
 *           overflowed high byte (clamped to 0x00 / 0xff on a borrow)
 *   0a86b0  D0.w = 0xff98 ; restore D5 ; rts
 *
 * Only D0 (low word 0xff98), D1, D4, D5 and A2[+0]/A2[+4] change. */
#include "gl_auto.h"

int Gl_0A85FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2 = r->a[2];
    uint32_t d4 = r->d[4];
    uint16_t d5w;
    uint32_t div, v, q, d0;
    int32_t sd;

    /* 0x0a85fe movem.l d5,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->d[5]);

    d5w = (uint16_t)((uint16_t)d4 >> 4);           /* 0x0a8602 move.w d4,d5 */
    if (d5w == 0u) {                               /* 0x0a8604 bne ; 0x0a860a */
        r->d[5] = 1u;                              /* moveq #$1,d5 (whole long) */
        div = 1u;
    } else {
        r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
        div = r->d[5];
    }

    /* 0x0a860c move.l $40f05a.l,d0 ; 0x0a8612 divs.l d5,d0 */
    sd = (int32_t)rd32(m, 0x0040F05Au);
    q = (uint32_t)(int32_t)((int32_t)div != 0 ? sd / (int32_t)div : 0);
    d0 = q;                                        /* divs.l 32/32: whole long = quotient */
    v = rd32(m, a2 + 4u) + q;                      /* 0x0a8616 add.l d0,$4(a2) */
    wr32(m, a2 + 4u, v);

    if ((int32_t)v >= 0x10000) {                   /* 0x0a861a bge ; 0x0a8626 ble */
        r->d[1] = (r->d[1] & 0xFFFF0000u) |
                  (uint16_t)((uint16_t)r->d[1] - (uint16_t)(v >> 16)); /* 0x0a863c */
        wr32(m, a2 + 4u, 0u);                      /* 0x0a863e..0x0a8644 */
        d0 = 0u;                                   /* 0x0a863e move.w #0,d0 ; swap */
    } else if ((int32_t)v <= (int32_t)0xFFFF0000) {
        r->d[1] = (r->d[1] & 0xFFFF0000u) |
                  (uint16_t)((uint16_t)r->d[1] - (uint16_t)(v >> 16)); /* 0x0a8652 */
        wr32(m, a2 + 4u, 0xFFFFFFFFu);             /* 0x0a8654..0x0a865a */
        d0 = 0xFFFFFFFFu;                          /* 0x0a8654 move.w #$ffff,d0 ; swap */
    }

    /* 0x0a865e move.l $40f052.l,d0 ; asr.l #1 ; add.l d0,(a2) */
    v = rd32(m, a2) + ((uint32_t)((int32_t)rd32(m, 0x0040F052u) >> 1));
    wr32(m, a2, v);

    if ((int32_t)v >= 0x10000) {                   /* 0x0a8668 bge */
        uint32_t h = (v >> 16) & 0xFFu;
        uint32_t b = d4 & 0xFFu;
        d4 = (d4 & 0xFFFFFF00u) | ((uint32_t)(uint8_t)(b - h));
        if (b < h) d4 = (d4 & 0xFFFFFF00u) | 0x00u; /* 0x0a8686 bcc ; 0x0a868a */
        wr32(m, a2, 0u);                           /* 0x0a868e..0x0a8694 */
    } else if ((int32_t)v <= (int32_t)0xFFFF0000) { /* 0x0a8678 ble */
        uint32_t h = (v >> 16) & 0xFFu;
        uint32_t b = d4 & 0xFFu;
        d4 = (d4 & 0xFFFFFF00u) | ((uint32_t)(uint8_t)(b - h));
        if (b < h) d4 = (d4 & 0xFFFFFF00u) | 0xFFu; /* 0x0a86a0 bcc ; 0x0a86a4 */
        wr32(m, a2, 0xFFFFFFFFu);                  /* 0x0a86a8..0x0a86ae */
    }

    r->d[4] = d4;
    r->d[0] = (d0 & 0xFFFF0000u) | 0xFF98u;        /* 0x0a86b0 move.w #$ff98,d0 */
    r->d[5] = rd32(m, r->a[7]);                    /* 0x0a86b4 movem.l (a7)+,d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x0a86b8 rts */
    return 0;
}
