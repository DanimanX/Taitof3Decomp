/* ROM 0x0B12CC: scan bubble grid A4 from last slot downward for active bubbles at row >= 5/7/9/11 and update warning/danger flags in 0x41F83E and 0x41F844. */
#include "pb_auto.h"

int Pb_0B12CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w, d1w;
    uint32_t a1;

    r->a[7] = sp - 8u;                                  /* 0x0B12CC movem.l d0/a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & (uint8_t)~0x02u)); /* 0x0B12D0 bclr #$1, $41f83e */
    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) & (uint8_t)~0x20u)); /* 0x0B12D8 bclr #$5, $41f844 */
    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) & (uint8_t)~0x08u)); /* 0x0B12E0 bclr #$3, $41f844 */
    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) & (uint8_t)~0x04u)); /* 0x0B12E8 bclr #$2, $41f844 */

    a1 = r->a[4];                                       /* 0x0B12F0 movea.l a4, a1 */
    d0w = rd16(m, 0x0041F788u);                         /* 0x0B12F2 move.w $41f788.l, d0 */
    d1w = (uint16_t)(d0w << 4);                         /* 0x0B12F8..0x0B12FA move.w d0, d1 ; lsl.w #4, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    a1 += (uint32_t)(int32_t)(int16_t)d1w;              /* 0x0B12FC adda.w d1, a1 */

    for (;;) {                                          /* 0x0B12FE..0x0B134C */
        if ((rd8(m, a1) & 0x80u) != 0u) {               /* 0x0B12FE..0x0B1302 btst #7, (a1) ; beq $b1346 */
            uint8_t row = rd8(m, a1 + 5u);
            if (row >= 5u) {                            /* 0x0B1304..0x0B130A cmpi.b #5, $5(a1) ; bcs $b1346 */
                wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x08u)); /* 0x0B130C bset #3, $41f844 */
                if (row >= 7u) {                        /* 0x0B1314..0x0B131A */
                    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x20u)); /* 0x0B131C bset #5, $41f844 */
                    if (row >= 9u) {                    /* 0x0B1324..0x0B132A */
                        wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) | 0x02u)); /* 0x0B132C bset #1, $41f83e */
                        if (row >= 11u) {               /* 0x0B1334..0x0B133A */
                            wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x04u)); /* 0x0B133C bset #2, $41f844 */
                            break;                      /* 0x0B1344 bra.b $b1350 */
                        }
                    }
                }
            }
        }
        a1 -= 0x10u;                                    /* 0x0B1346 suba.l #$10, a1 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0B134C dbra d0, $b12fe */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B1350 movem.l (a7)+, d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                  /* 0x0B1354 rts */
    return 0;
}
