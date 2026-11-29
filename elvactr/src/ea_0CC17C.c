/* ROM 0x0CC17C: pick this frame's scroll/shake speed step from the timer at
 * A5+0x1C5A -- mode byte A5+0x1C4B nonzero forces (5,2); timer above 0x3C
 * keeps the old value; 0x1F..0x3C -> (2,1); 0..0x1E -> (3,1); negative ->
 * (5,2).  Roll the RNG word at A5-0x785E doubled through mulu, swap halves,
 * subtract the second constant and store the word to A5+0xA3C and A5+0x1C6E. */
#include "ea_auto.h"

int Ea_0CC17C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t t = rd16(m, a5 + 0x1C5Au);

    if (rd8(m, a5 + 0x1C4Bu) != 0) {                   /* 0x0CC17C tst.b / bne */
        d1 = 5u;                                       /* 0x0CC1A0 moveq #5,d1 */
        d2 = 2u;                                       /* 0x0CC1A2 moveq #2,d2 */
    } else if ((int16_t)t > 0x3C) {                    /* 0x0CC182 cmpi.w #$3c / bgt */
        r->a[7] = r->a[7] + 4u;                        /* 0x0CC1B8 rts */
        return 0;
    } else {
        d1 = 2u;                                       /* 0x0CC18A moveq #2,d1 */
        d2 = 1u;                                       /* 0x0CC18C moveq #1,d2 */
        if (t > 0x1Eu) {                               /* 0x0CC18E cmpi.w #$1e / bhi */
            /* keep (2,1) */
        } else {
            d1 = 3u;                                   /* 0x0CC196 moveq #3,d1 */
            d2 = 1u;                                   /* 0x0CC198 moveq #1,d2 */
            if ((int16_t)t < 0) {                      /* 0x0CC19A tst.w / bpl */
                d1 = 5u;                               /* 0x0CC1A0 */
                d2 = 2u;                               /* 0x0CC1A2 */
            }
        }
    }

    /* 0x0CC1A4 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 - 0x785Eu);   /* move.w -$785e(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | (((d0 + d0) & 0xFFFFu)); /* 0x0CC1A8 add.w d0,d0 */
    d0 = (uint32_t)(uint16_t)d0 * (uint32_t)(uint16_t)d1;   /* 0x0CC1AA mulu.w d1,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                      /* 0x0CC1AC swap d0 */
    d0 = (d0 & 0xFFFF0000u) | ((d0 - d2) & 0xFFFFu);   /* 0x0CC1AE sub.w d2,d0 */
    wr16(m, a5 + 0x0A3Cu, (uint16_t)d0);               /* 0x0CC1B0 move.w d0,$a3c(a5) */
    wr16(m, a5 + 0x1C6Eu, (uint16_t)d0);               /* 0x0CC1B4 move.w d0,$1c6e(a5) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] = r->a[7] + 4u;                            /* 0x0CC1B8 rts */
    return 0;
}
