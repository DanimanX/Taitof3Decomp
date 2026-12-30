/* ROM 0x0078DC: format "ON " or "OFF" via Pb_005688 according to (*arg0 & (int16_t)arg2) != 0 into dst arg1. */
#include "pb_auto.h"

int Pb_0078DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t a0;
    uint32_t d0, d1;

    wr32(m, a6_frame, r->a[6]);                    /* 0x0078DC link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = a6_frame;

    a0 = rd32(m, a6_frame + 8u);                   /* 0x0078E0 movea.l $8(a6), a0 */
    d0 = rd8(m, a0);                               /* 0x0078E4..0x0078E6 moveq #$0, d0 ; move.b (a0), d0 */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a6_frame + 16u); /* 0x0078E8..0x0078EC move.w $10(a6), d1 ; ext.l d1 */
    d0 &= d1;                                      /* 0x0078EE and.l d1, d0 */

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;

    if (d0 != 0u) {                                /* 0x0078F0 beq.b $7902 */
        push_word(m, r, 3u);                       /* 0x0078F2 move.w #$3, -(a7) */
        push_long(m, r, rd32(m, a6_frame + 12u));  /* 0x0078F6 move.l $c(a6), -(a7) */
        push_long(m, r, 0x000316F5u);              /* 0x0078FA pea.l $316f5.l */
    } else {                                       /* 0x007902 */
        push_word(m, r, 4u);                       /* 0x007902 move.w #$4, -(a7) */
        push_long(m, r, rd32(m, a6_frame + 12u));  /* 0x007906 move.l $c(a6), -(a7) */
        push_long(m, r, 0x000316F9u);              /* 0x00790A pea.l $316f9.l */
    }

    push_long(m, r, 0x00007916u);                  /* 0x007910 jsr $5688.l */
    if (Pb_005688(m, r) < 0) {
        return -1;
    }
    r->a[7] += 10u;                                /* 0x007916 lea.l $a(a7), a7 */

    r->a[7] = a6_frame;                            /* 0x00791A unlk a6 */
    r->a[6] = rd32(m, a6_frame);
    r->a[7] = sp + 4u;                             /* 0x00791C rts */
    return 0;
}
