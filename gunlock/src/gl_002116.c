/* ROM 0x002116: decompress RLE tilemap block from A1 to tilemap A0 (XY-flipped, flags 0xC4000000) */
#include "gl_auto.h"

int Gl_002116(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = (r->d[0] & 0x01FFFFFFu) | 0xC4000000u; /* 0x00211A..0x002120 */
    uint32_t d1 = r->d[1];
    uint32_t d5 = r->d[5];
    uint32_t d6 = 0u, d7 = 0u;                           /* 0x002126..0x002128 */
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t w1;
    int mode = 0;                                        /* 0=direct, 1=rep_same, 2=rep_inc */

    /* 0x002116 movem.l d5-d7/a2,-(a7) */
    r->a[7] = sp - 16u;
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);

    d6 = rd8(m, a1++);                                   /* 0x00212A move.b (a1)+,d6 */
    d7 = rd8(m, a1++);                                   /* 0x00212C move.b (a1)+,d7 */
    d1 = ((d1 & 0xFFFF0000u) | (uint16_t)d7) << 8;       /* 0x00212E move.w d7,d1 ; 0x002130 lsl.l #8,d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1;                /* 0x002132 adda.w d1,a0 */
    w1 = (uint16_t)(d6 + 1u);                            /* 0x002134..0x002136 move.w d6,d1 ; addq.w #1,d1 */
    d1 = (d1 & 0xFFFF0000u) | w1;
    a0 += (uint32_t)((int32_t)(int16_t)w1 * 4);          /* 0x002138 lea (a0,d1.w*4),a0 */

    for (;;) {
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)d6;          /* 0x00213C move.w d6,d5 */
        a2 = a0;                                         /* 0x00213E lea (a0),a2 */
        for (;;) {
            if (mode == 0) {
                uint16_t w = rd16(m, a1);                /* 0x002140 move.w (a1)+,d0 */
                a1 += 2u;
                d0 = (d0 & 0xFFFF0000u) | w;
                if ((w & 0x8000u) != 0u) {               /* 0x002142 bmi */
                    d1 = (d1 & 0xFFFF0000u) | (w & 0x0FFFu); /* 0x00215E..0x002160 / 0x002182..0x002184 */
                    mode = (w < 0xF000u) ? 1 : 2;        /* 0x002158 cmpi.w #$f000,d0 ; 0x00215C bcc */
                    w = rd16(m, a1);                     /* 0x002164 / 0x002188 move.w (a1)+,d0 */
                    a1 += 2u;
                    d0 = (d0 & 0xFFFF0000u) | w;
                }
            }
            a2 -= 4u;                                    /* 0x002144 / 0x002166 / 0x00218A move.l d0,-(a2) */
            wr32(m, a2, d0);
            if (mode == 2) {
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 1u); /* 0x00218C addq.w #1,d0 */
            }
            if (mode != 0) {
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 1u); /* 0x002168 / 0x00218E subq.w #1,d1 */
                if ((d1 & 0x8000u) != 0u) {              /* 0x00216A / 0x002190 bmi */
                    mode = 0;
                }
            }
            d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 - 1u); /* 0x002146 / 0x00216C / 0x002192 dbra d5 */
            if ((d5 & 0xFFFFu) != 0xFFFFu) {
                continue;
            }
            break;
        }
        a0 -= 0x100u;                                    /* 0x00214A / 0x002170 / 0x002196 lea -$100(a0),a0 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 - 1u);   /* 0x00214E / 0x002178 / 0x00219E dbra d7 */
        if ((d7 & 0xFFFFu) == 0xFFFFu) {
            break;
        }
    }

    /* 0x002152 / 0x00217C / 0x0021A2 movem.l (a7)+,d5-d7/a2 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[5] = rd32(m, r->a[7] + 0u);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                   /* 0x002156 / 0x002180 / 0x0021A6 rts */
    return 0;
}
