/* ROM 0x04D14C: attenuate D0+1 palette longs from A2+ to A0+ by 7/8 per RGB byte and queue palette DMA via 0x002CC2. */
#include "kk_auto.h"

int Kk_04D14C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[0];                                         /* 0x04D14C lea.l (a0),a3 */
    uint16_t d3w = (uint16_t)r->d[0];                              /* 0x04D14E move.w d0,d3 */
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];

    do {
        uint8_t b;

        d1 = rd32(m, a2);                                          /* 0x04D150 move.l (a2)+,d1 */
        a2 += 4u;

        b = (uint8_t)d1;                                           /* 0x04D152..0x04D154 move.b d1,d2 */
        d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(b >> 3);               /* 0x04D156 lsr.b #$3,d2 */
        d1 = (d1 & 0xFFFFFF00u) | (uint8_t)(b - (uint8_t)d2);      /* 0x04D158 sub.b d2,d1 */
        d1 = (d1 >> 8) | (d1 << 24);                               /* 0x04D15A ror.l #$8,d1 */

        b = (uint8_t)d1;                                           /* 0x04D15C move.b d1,d2 */
        d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(b >> 3);               /* 0x04D15E lsr.b #$3,d2 */
        d1 = (d1 & 0xFFFFFF00u) | (uint8_t)(b - (uint8_t)d2);      /* 0x04D160 sub.b d2,d1 */
        d1 = (d1 >> 8) | (d1 << 24);                               /* 0x04D162 ror.l #$8,d1 */

        b = (uint8_t)d1;                                           /* 0x04D164 move.b d1,d2 */
        d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(b >> 3);               /* 0x04D166 lsr.b #$3,d2 */
        d1 = (d1 & 0xFFFFFF00u) | (uint8_t)(b - (uint8_t)d2);      /* 0x04D168 sub.b d2,d1 */
        d1 = (d1 >> 16) | (d1 << 16);                              /* 0x04D16A swap d1 */

        wr32(m, a3, d1);                                           /* 0x04D16C move.l d1,(a3)+ */
        a3 += 4u;
        d3w = (uint16_t)(d3w - 1u);                                /* 0x04D16E dbra d3,$4d150 */
    } while (d3w != 0xFFFFu);                                      /* 0x04D172 bra.w $4d19c */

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
