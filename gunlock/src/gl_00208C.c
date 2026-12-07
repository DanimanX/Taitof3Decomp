/* ROM 0x00208C: decompress RLE tilemap block from A1 to tilemap A0 (Y-flipped, flags 0x84000000) */
#include "gl_auto.h"

int Gl_00208C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = (r->d[0] & 0x01FFFFFFu) | 0x84000000u; /* 0x002090..0x002096 */
    uint32_t d1 = r->d[1];
    uint32_t d5 = r->d[5];
    uint32_t d6 = 0u, d7 = 0u;                           /* 0x00209C..0x00209E */
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    int mode = 0;                                        /* 0=direct, 1=rep_same, 2=rep_inc */

    /* 0x00208C movem.l d5-d7/a2,-(a7) */
    r->a[7] = sp - 16u;
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);

    d6 = rd8(m, a1++);                                   /* 0x0020A0 move.b (a1)+,d6 */
    d7 = rd8(m, a1++);                                   /* 0x0020A2 move.b (a1)+,d7 */
    d1 = ((d1 & 0xFFFF0000u) | (uint16_t)d7) << 8;       /* 0x0020A4 move.w d7,d1 ; 0x0020A6 lsl.l #8,d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1;                /* 0x0020A8 adda.w d1,a0 */

    for (;;) {
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)d6;          /* 0x0020AA move.w d6,d5 */
        a2 = a0;                                         /* 0x0020AC lea (a0),a2 */
        for (;;) {
            if (mode == 0) {
                uint16_t w = rd16(m, a1);                /* 0x0020AE move.w (a1)+,d0 */
                a1 += 2u;
                d0 = (d0 & 0xFFFF0000u) | w;
                if ((w & 0x8000u) != 0u) {               /* 0x0020B0 bmi */
                    d1 = (d1 & 0xFFFF0000u) | (w & 0x0FFFu); /* 0x0020CC..0x0020CE / 0x0020F0..0x0020F2 */
                    mode = (w < 0xF000u) ? 1 : 2;        /* 0x0020C6 cmpi.w #$f000,d0 ; 0x0020CA bcc */
                    w = rd16(m, a1);                     /* 0x0020D2 / 0x0020F6 move.w (a1)+,d0 */
                    a1 += 2u;
                    d0 = (d0 & 0xFFFF0000u) | w;
                }
            }
            wr32(m, a2, d0);                             /* 0x0020B2 / 0x0020D4 / 0x0020F8 move.l d0,(a2)+ */
            a2 += 4u;
            if (mode == 2) {
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 1u); /* 0x0020FA addq.w #1,d0 */
            }
            if (mode != 0) {
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 1u); /* 0x0020D6 / 0x0020FC subq.w #1,d1 */
                if ((d1 & 0x8000u) != 0u) {              /* 0x0020D8 / 0x0020FE bmi */
                    mode = 0;
                }
            }
            d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 - 1u); /* 0x0020B4 / 0x0020DA / 0x002100 dbra d5 */
            if ((d5 & 0xFFFFu) != 0xFFFFu) {
                continue;
            }
            break;
        }
        a0 -= 0x100u;                                    /* 0x0020B8 / 0x0020DE / 0x002104 lea -$100(a0),a0 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 - 1u);   /* 0x0020BC / 0x0020E6 / 0x00210C dbra d7 */
        if ((d7 & 0xFFFFu) == 0xFFFFu) {
            break;
        }
    }

    /* 0x0020C0 / 0x0020EA / 0x002110 movem.l (a7)+,d5-d7/a2 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[5] = rd32(m, r->a[7] + 0u);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                   /* 0x0020C4 / 0x0020EE / 0x002114 rts */
    return 0;
}
