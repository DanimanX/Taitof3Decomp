/* ROM 0x04210C: initialize the 15 sub-slots at A4+0x90 (stride 0x10): set
 * +0x00/+0x02 to 0x00020001 for indices 0..+0x6A (else 0), clear +0x04..+0x0F,
 * then configure slot 0 (+0x00=1,+0x02=1) and slot 14 (+0x00=3,+0x02=1) with
 * the parent's X/Y position (+0x08/+0x0C). */
#include "gl_auto.h"

int Gl_04210C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0x90u;                           /* 0x04210C lea.l $90(a4), a3 */
    uint16_t d1w = 0u;
    uint16_t d2w = 0u;
    uint16_t count = rd16(m, a4 + 0x6Au);

    r->d[0] = 0u;                                       /* 0x042110 moveq #$0, d0 */
    do {
        wr32(m, a3, 0u);                                /* 0x042116 move.l d0, (a3) */
        if ((int16_t)d2w <= (int16_t)count) {           /* 0x042118 cmp.w $6a(a4), d2 ; 0x04211C bgt.b $42124 */
            wr32(m, a3, 0x00020001u);                   /* 0x04211E move.l #$20001, (a3) */
        }
        a3 += 4u;                                       /* 0x042124 addq.w #$4, a3 */
        wr32(m, a3, 0u); a3 += 4u;                      /* 0x042126 move.l d0, (a3)+ */
        wr32(m, a3, 0u); a3 += 4u;                      /* 0x042128 move.l d0, (a3)+ */
        wr32(m, a3, 0u); a3 += 4u;                      /* 0x04212A move.l d0, (a3)+ */
        d2w = (uint16_t)(d2w + 1u);                     /* 0x04212C addq.w #$1, d2 */
        d1w = (uint16_t)(d1w + 1u);                     /* 0x04212E addq.w #$1, d1 */
    } while (d1w != 0x000Fu);                           /* 0x042130 cmpi.w #$f, d1 ; 0x042134 bne.b $42116 */

    a3 = a4 + 0x90u;                                    /* 0x042136 lea.l $90(a4), a3 */
    wr16(m, a3 + 0x00u, 1u);                            /* 0x04213A move.w #$1, (a3) */
    wr16(m, a3 + 0x02u, 1u);                            /* 0x04213E move.w #$1, $2(a3) */
    wr32(m, a3 + 0x08u, rd32(m, a4 + 0x08u));           /* 0x042144 move.l $8(a4), $8(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, a4 + 0x0Cu));           /* 0x04214A move.l $c(a4), $c(a3) */

    a3 += 0xE0u;                                        /* 0x042150 adda.w #$e0, a3 */
    wr16(m, a3 + 0x00u, 3u);                            /* 0x042154 move.w #$3, (a3) */
    wr16(m, a3 + 0x02u, 1u);                            /* 0x042158 move.w #$1, $2(a3) */
    wr32(m, a3 + 0x08u, rd32(m, a4 + 0x08u));           /* 0x04215E move.l $8(a4), $8(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, a4 + 0x0Cu));           /* 0x042164 move.l $c(a4), $c(a3) */

    r->d[1] = d1w;
    r->d[2] = d2w;
    r->a[3] = a3;
    r->a[7] += 4u;                                      /* 0x04216A rts */
    return 0;
}
