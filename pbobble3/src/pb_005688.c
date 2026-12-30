/* ROM 0x005688: write null-terminated ASCII string at arg1 as (attr, char) byte pairs to dst arg2, returning end ptr in D0. */
#include "pb_auto.h"

int Pb_005688(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x005688 link.w a6,#$0 */
    uint32_t a0, a1;
    uint16_t d7_w;
    uint8_t ch;

    wr32(m, a6_frame, r->a[6]);

    r->a[7] = a6_frame - 12u;                       /* 0x00568C movem.l d7/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[7]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x005690 movea.l $8(a6),a0 */
    a1 = rd32(m, a6_frame + 12u);                   /* 0x005694 movea.l $c(a6),a1 */
    d7_w = rd16(m, a6_frame + 16u);                 /* 0x005698 move.w $10(a6),d7 */
    d7_w = (uint16_t)(d7_w + d7_w);                 /* 0x00569C add.w d7,d7 */

    for (;;) {
        ch = rd8(m, a0);                            /* 0x00569E move.b (a0)+,d0 */
        a0 += 1u;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0056A0 beq.b $56a8 */
            break;
        }
        wr8(m, a1, (uint8_t)d7_w);                  /* 0x0056A2 move.b d7,(a1)+ */
        a1 += 1u;
        wr8(m, a1, ch);                             /* 0x0056A4 move.b d0,(a1)+ */
        a1 += 1u;
    }

    r->d[0] = a1;                                   /* 0x0056A8 move.l a1,d0 */
    r->d[7] = rd32(m, r->a[7] + 0u);                /* 0x0056AA movem.l (a7)+,d7/a0-a1 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x0056AE unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x0056B0 rts */
    return 0;
}
