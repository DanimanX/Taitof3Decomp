/* ROM 0x002000: decompress RLE tilemap block from A1 to tilemap A0 (X-flipped, flags 0x44000000) */
#include "gl_auto.h"

int Gl_002000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = (r->d[0] & 0x01FFFFFFu) | 0x44000000u; /* 0x002004..0x00200A */
    uint32_t d1 = r->d[1];
    uint32_t d5 = r->d[5];
    uint32_t d6 = 0u, d7 = 0u;                           /* 0x002010..0x002012 */
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t w1;
    int mode = 0;                                        /* 0=direct, 1=rep_same, 2=rep_inc */

    /* 0x002000 movem.l d5-d7/a2,-(a7) */
    r->a[7] = sp - 16u;
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);

    d6 = rd8(m, a1++);                                   /* 0x002014 move.b (a1)+,d6 */
    d7 = rd8(m, a1++);                                   /* 0x002016 move.b (a1)+,d7 */
    w1 = (uint16_t)(d6 + 1u);                            /* 0x002018..0x00201A move.w d6,d1 ; addq.w #1,d1 */
    d1 = (d1 & 0xFFFF0000u) | w1;
    a0 += (uint32_t)((int32_t)(int16_t)w1 * 4);          /* 0x00201C lea (a0,d1.w*4),a0 */

    for (;;) {
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)d6;          /* 0x002020 move.w d6,d5 */
        a2 = a0;                                         /* 0x002022 lea (a0),a2 */
        for (;;) {
            if (mode == 0) {
                uint16_t w = rd16(m, a1);                /* 0x002024 move.w (a1)+,d0 */
                a1 += 2u;
                d0 = (d0 & 0xFFFF0000u) | w;
                if ((w & 0x8000u) != 0u) {               /* 0x002026 bmi */
                    d1 = (d1 & 0xFFFF0000u) | (w & 0x0FFFu); /* 0x002042..0x002044 / 0x002066..0x002068 */
                    mode = (w < 0xF000u) ? 1 : 2;        /* 0x00203C cmpi.w #$f000,d0 ; 0x002040 bcc */
                    w = rd16(m, a1);                     /* 0x002048 / 0x00206C move.w (a1)+,d0 */
                    a1 += 2u;
                    d0 = (d0 & 0xFFFF0000u) | w;
                }
            }
            a2 -= 4u;                                    /* 0x002028 / 0x00204A / 0x00206E move.l d0,-(a2) */
            wr32(m, a2, d0);
            if (mode == 2) {
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 1u); /* 0x002070 addq.w #1,d0 */
            }
            if (mode != 0) {
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 1u); /* 0x00204C / 0x002072 subq.w #1,d1 */
                if ((d1 & 0x8000u) != 0u) {              /* 0x00204E / 0x002074 bmi */
                    mode = 0;
                }
            }
            d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 - 1u); /* 0x00202A / 0x002050 / 0x002076 dbra d5 */
            if ((d5 & 0xFFFFu) != 0xFFFFu) {
                continue;
            }
            break;
        }
        a0 += 0x100u;                                    /* 0x00202E / 0x002054 / 0x00207A lea $100(a0),a0 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 - 1u);   /* 0x002032 / 0x00205C / 0x002082 dbra d7 */
        if ((d7 & 0xFFFFu) == 0xFFFFu) {
            break;
        }
    }

    /* 0x002036 / 0x002060 / 0x002086 movem.l (a7)+,d5-d7/a2 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[5] = rd32(m, r->a[7] + 0u);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                   /* 0x00203A / 0x002064 / 0x00208A rts */
    return 0;
}
