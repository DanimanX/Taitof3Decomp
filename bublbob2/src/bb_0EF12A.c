/* ROM 0x0EF12A: close this frame's sprite list: terminate it (word -8 of the
 * last entry A5-0x7394 - 6), remember its end in A5-0x7390+4*buffer and clear
 * the entries the previous frame used beyond it (16 bytes apart), then set
 * the sprite control word (0x0EF230) and write it with the buffer's bank
 * bits (table 0x0EF18E) to 0x60002A and 0x60802A. */
#include "bb_auto.h"

int Bb_0EF12A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, a1, d1;
    uint16_t d0;

    a0 = rd32(m, a5 - 0x7394u) - 6u;           /* 0x0EF12A-0x0EF12E */
    wr16(m, a0 - 8u, 0u);                      /* 0x0EF130 */
    d0 = rd16(m, a5 - 0x7386u);                /* 0x0EF134 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = rd32(m, a5 - 0x7390u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0EF138 */
    wr32(m, a5 - 0x7390u + (uint32_t)(int32_t)(int16_t)d0 * 4u, a0); /* 0x0EF13E */
    if (d1 != 0u) {                            /* 0x0EF144 */
        d1 -= a0;                              /* 0x0EF14C sub.l a0,d1 ; bpl */
        if (d1 & 0x80000000u) {
            uint16_t n;

            d1 = (uint32_t)-(int32_t)((int32_t)d1 >> 4); /* 0x0EF150 asr.l #4 ; neg.l */
            r->d[3] = 0u;                      /* 0x0EF154 moveq #0,d3 */
            r->d[5] = 0xFFFFFFF0u;             /* 0x0EF156 moveq #$f0,d5 */
            n = (uint16_t)d1;
            for (;;) {
                a0 -= 0x10u;                   /* 0x0EF158 adda.w d5,a0 */
                wr16(m, a0, 0u);               /* 0x0EF15A */
                n = (uint16_t)(n - 1u);        /* 0x0EF15C dbra d1 */
                if (n == 0xFFFFu)
                    break;
            }
            d1 = (d1 & 0xFFFF0000u) | n;
        }
    }
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x000EF164u);              /* 0x0EF160 bsr.w 0x0EF230 */
    Bb_0EF230(m, r);
    d0 = rd16(m, a5 - 0x7386u);                /* 0x0EF164 */
    a1 = rd32(m, 0x000EF18Eu + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0EF168 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, a5 - 0x7388u) | rd16(m, a1 + 2u)); /* 0x0EF170-0x0EF174 */
    wr16(m, 0x0060002Au, (uint16_t)r->d[1]);   /* 0x0EF178 */
    wr16(m, 0x0060802Au, (uint16_t)r->d[1]);   /* 0x0EF17E */
    r->a[7] += 4u;                             /* 0x0EF184 rts */
    return 0;
}
