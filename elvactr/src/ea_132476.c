/* ROM 0x132476: walk the five 0x20-byte records at A5-0x4F70 and, for each
 * live one, push a 0x16-byte sprite descriptor onto the ring buffer whose
 * stack pointer lives at A5+0x1D00 (bounded by the count at A5+0x1CF0).
 * The descriptor command word is 0x011A and its first long is the ROM pointer
 * 0x1324C4 + (bit 0 of record+2)*4. */
#include "ea_auto.h"

int Ea_132476(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x4F70u;                     /* 0x132476 lea.l -$4f70(a5),a0 */
    uint32_t a1 = 0x001324C4u;                      /* 0x13247A lea.l $1324c4(pc),a1 */
    uint32_t d0 = 0x20u;                            /* 0x13247E moveq #$20,d0 */
    uint32_t d1 = set_word(r->d[1], 4u);            /* 0x132480 move.w #$4,d1 */

    for (;;) {
        if (rd16(m, a0) != 0u) {                    /* 0x132484 tst.w (a0) */
            uint32_t d2 = rd16(m, a0 + 0x02u) & 1u; /* 0x13248A andi.w #$1,d2 */
            r->d[2] = set_word(r->d[2], (uint16_t)d2);
            if (rd16(m, a5 + 0x1CF0u) != 0u) {      /* 0x132492 tst.w $1cf0(a5) */
                uint32_t a2 = rd32(m, a5 + 0x1D00u); /* 0x132498 movea.l $1d00(a5),a2 */

                a2 -= 2u; wr16(m, a2, 0u);          /* 0x13249C clr.w -(a2) */
                a2 -= 2u; wr16(m, a2, 0u);          /* 0x13249E */
                a2 -= 2u; wr16(m, a2, 0x011Au);     /* 0x1324A0 move.w #$11a,-(a2) */
                a2 -= 2u; wr16(m, a2, rd16(m, a0 + 0x0Au)); /* 0x1324A4 */
                a2 -= 2u; wr16(m, a2, rd16(m, a0 + 0x06u)); /* 0x1324A8 */
                a2 -= 2u; wr16(m, a2, 0u);          /* 0x1324AC */
                a2 -= 2u; wr16(m, a2, 0u);          /* 0x1324AE */
                a2 -= 4u;                           /* 0x1324B0 move.l (a1,d2.w*4),-(a2) */
                wr32(m, a2, rd32(m, a1 + d2 * 4u));
                wr16(m, a5 + 0x1CF0u,              /* 0x1324B4 subq.w #$1,$1cf0(a5) */
                     (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
                wr32(m, a5 + 0x1D00u, a2);         /* 0x1324B8 move.l a2,$1d00(a5) */
                r->a[2] = a2;
            }
        }
        a0 += d0;                                   /* 0x1324BC adda.l d0,a0 */
        d1 = set_word(d1, (uint16_t)(d1 - 1u));     /* 0x1324BE dbra d1 */
        if ((uint16_t)d1 == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x1324C2 rts */
    return 0;
}
