/* ROM 0x001F7C: decompress RLE tilemap block from A1 to tilemap A0 (normal orientation, flags 0x04000000) */
#include "gl_auto.h"

int Gl_001F7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = (r->d[0] & 0x01FFFFFFu) | 0x04000000u; /* 0x001F80..0x001F86 */
    uint32_t d1 = r->d[1];
    uint32_t d5 = r->d[5];
    uint32_t d6 = 0u, d7 = 0u;                           /* 0x001F8C..0x001F8E */
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    int mode = 0;                                        /* 0=direct, 1=rep_same, 2=rep_inc */

    /* 0x001F7C movem.l d5-d7/a2,-(a7) */
    r->a[7] = sp - 16u;
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);

    d6 = rd8(m, a1++);                                   /* 0x001F90 move.b (a1)+,d6 */
    d7 = rd8(m, a1++);                                   /* 0x001F92 move.b (a1)+,d7 */

    for (;;) {
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)d6;          /* 0x001F94 move.w d6,d5 */
        a2 = a0;                                         /* 0x001F96 lea (a0),a2 */
        for (;;) {
            if (mode == 0) {
                uint16_t w = rd16(m, a1);                /* 0x001F98 move.w (a1)+,d0 */
                a1 += 2u;
                d0 = (d0 & 0xFFFF0000u) | w;
                if ((w & 0x8000u) != 0u) {               /* 0x001F9A bmi */
                    d1 = (d1 & 0xFFFF0000u) | (w & 0x0FFFu); /* 0x001FB6..0x001FB8 / 0x001FDA..0x001FDC */
                    mode = (w < 0xF000u) ? 1 : 2;        /* 0x001FB0 cmpi.w #$f000,d0 ; 0x001FB4 bcc */
                    w = rd16(m, a1);                     /* 0x001FBC / 0x001FE0 move.w (a1)+,d0 */
                    a1 += 2u;
                    d0 = (d0 & 0xFFFF0000u) | w;
                }
            }
            wr32(m, a2, d0);                             /* 0x001F9C / 0x001FBE / 0x001FE2 move.l d0,(a2)+ */
            a2 += 4u;
            if (mode == 2) {
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 1u); /* 0x001FE4 addq.w #1,d0 */
            }
            if (mode != 0) {
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 1u); /* 0x001FC0 / 0x001FE6 subq.w #1,d1 */
                if ((d1 & 0x8000u) != 0u) {              /* 0x001FC2 / 0x001FE8 bmi */
                    mode = 0;
                }
            }
            d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 - 1u); /* 0x001F9E / 0x001FC4 / 0x001FEA dbra d5 */
            if ((d5 & 0xFFFFu) != 0xFFFFu) {
                continue;
            }
            break;
        }
        a0 += 0x100u;                                    /* 0x001FA2 / 0x001FC8 / 0x001FEE lea $100(a0),a0 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 - 1u);   /* 0x001FA6 / 0x001FD0 / 0x001FF6 dbra d7 */
        if ((d7 & 0xFFFFu) == 0xFFFFu) {
            break;
        }
    }

    /* 0x001FAA / 0x001FD4 / 0x001FFA movem.l (a7)+,d5-d7/a2 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[5] = rd32(m, r->a[7] + 0u);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                   /* 0x001FAE / 0x001FD8 / 0x001FFE rts */
    return 0;
}
