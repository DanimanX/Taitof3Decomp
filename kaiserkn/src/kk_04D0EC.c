/* ROM 0x04D0EC: fade D0.w+1 RGB longs from A2 to A0 by subtracting 1/4 from the lower 3 bytes of each long, then queue palette DMA via 0x002CC2. */
#include "kk_auto.h"

int Kk_04D0EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[0];                                         /* 0x04D0EC lea.l (a0),a3 */
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint16_t d3w = (uint16_t)r->d[0];                              /* 0x04D0EE move.w d0,d3 */

    for (;;) {
        uint8_t d2b;
        uint8_t b;

        d1 = rd32(m, a2);                                          /* 0x04D0F0 move.l (a2)+,d1 */
        a2 += 4u;

        d2b = (uint8_t)(d1 & 0xFFu);                               /* 0x04D0F2..0x04D0F6 move.b d1,d2 ; lsr.b #$2,d2 */
        d2b >>= 2;
        b = (uint8_t)((uint8_t)d1 - d2b);                          /* 0x04D0F8 sub.b d2,d1 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        d1 = (d1 >> 8) | (d1 << 24);                               /* 0x04D0FA ror.l #$8,d1 */

        d2b = (uint8_t)(d1 & 0xFFu);                               /* 0x04D0FC..0x04D0FE move.b d1,d2 ; lsr.b #$2,d2 */
        d2b >>= 2;
        b = (uint8_t)((uint8_t)d1 - d2b);                          /* 0x04D100 sub.b d2,d1 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        d1 = (d1 >> 8) | (d1 << 24);                               /* 0x04D102 ror.l #$8,d1 */

        d2b = (uint8_t)(d1 & 0xFFu);                               /* 0x04D104..0x04D106 move.b d1,d2 ; lsr.b #$2,d2 */
        d2b >>= 2;
        b = (uint8_t)((uint8_t)d1 - d2b);                          /* 0x04D108 sub.b d2,d1 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x04D10A swap d1 */
        d2 = (d2 & 0xFFFFFF00u) | d2b;

        wr32(m, a3, d1);                                           /* 0x04D10C move.l d1,(a3)+ */
        a3 += 4u;

        d3w = (uint16_t)(d3w - 1u);                                /* 0x04D10E dbra d3,$4d0f0 */
        if (d3w == 0xFFFFu) {
            break;                                                 /* 0x04D112 bra.w $4d19c */
        }
    }

    r->a[2] = a2;
    r->a[3] = a3;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = set_word(r->d[3], d3w);
    r->d[0] &= 0x0000FFFFu;                                        /* 0x04D19C..0x04D1A0 swap d0 ; clr.w d0 ; swap d0 */

    push_long(m, r, 0x0004D1A6u);                                  /* 0x04D1A2 jsr $2cc2.w */
    if (Kk_002CC2(m, r) < 0) return -1;
    if (r->d[1] != 0u) {                                           /* 0x04D1A6 beq.b $4d1b4 */
        push_word(m, r, 0x0001u);                                  /* 0x04D1A8 move.w #$1, -(a7) */
        push_long(m, r, 0x0004D1B0u);                              /* 0x04D1AC jsr $a86.w: the task goes on in Kk_04D176 at 0x04D1B0 */
        r->pc = 0x00000A86u;
        return 0;
    }

    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x04D1B4 rts */
    return 0;
}
