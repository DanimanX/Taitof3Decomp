/* partial 0x0803D6: draw CREDIT / FREE PLAY / ENJOY / blank status text to the
 * text plane at 0x61CE3C depending on game state and coin settings. */
#include "pb_auto.h"

/* ROM 0x005688: write NUL-terminated string (SP+4) to text plane (SP+8)
 * with palette/attr word (SP+12) shifted left by 1, returning end ptr in D0. */
static void pb_005688(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a1;
    uint16_t d7;

    push_long(m, r, r->a[6]);                           /* 0x005688 link.w a6,#0 */
    r->a[6] = r->a[7];

    r->a[7] -= 12u;                                     /* 0x00568C movem.l d7/a0-a1,-(SP) */
    wr32(m, r->a[7] + 0u, r->d[7]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    a0 = rd32(m, r->a[6] + 8u);                         /* 0x005690 movea.l $8(a6),a0 */
    a1 = rd32(m, r->a[6] + 12u);                        /* 0x005694 movea.l $c(a6),a1 */
    d7 = rd16(m, r->a[6] + 16u);                        /* 0x005698 move.w $10(a6),d7 */
    d7 = (uint16_t)(d7 + d7);                           /* 0x00569C add.w d7,d7 */

    for (;;) {                                          /* 0x00569E..0x0056A6 */
        uint8_t ch = rd8(m, a0++);
        if (ch == 0u) {
            break;
        }
        wr8(m, a1++, (uint8_t)(d7 & 0xFFu));            /* 0x0056A2 move.b d7,(a1)+ */
        wr8(m, a1++, ch);                               /* 0x0056A4 move.b d0,(a1)+ */
    }
    r->d[0] = a1;                                       /* 0x0056A8 move.l a1,d0 */

    r->d[7] = rd32(m, r->a[7] + 0u);                    /* 0x0056AA movem.l (SP)+,d7/a0-a1 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] = r->a[6];                                  /* 0x0056AE unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0056B0 rts */
}

/* ROM 0x0056B2: format value (SP+4) as (SP+8) hex digits right-aligned at
 * text plane (SP+10) with palette/attr word (SP+14). */
static void pb_0056B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d7, a0;
    uint16_t d1, d2, d3;

    push_long(m, r, r->a[6]);                           /* 0x0056B2 link.w a6,#0 */
    r->a[6] = r->a[7];

    r->a[7] -= 20u;                                     /* 0x0056B6 movem.l d1-d3/d7/a0,-(SP) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    wr32(m, r->a[7] + 16u, r->a[0]);

    d7 = rd32(m, r->a[6] + 8u);                         /* 0x0056BA move.l $8(a6),d7 */
    d1 = rd16(m, r->a[6] + 12u);                        /* 0x0056BE move.w $c(a6),d1 */
    a0 = rd32(m, r->a[6] + 14u);                        /* 0x0056C2 movea.l $e(a6),a0 */
    d3 = rd16(m, r->a[6] + 18u);                        /* 0x0056C6 move.w $12(a6),d3 */
    d3 = (uint16_t)((d3 + d3) & 0x003Eu);               /* 0x0056CA..0x0056CC */
    d2 = (uint16_t)(d1 + d1);                           /* 0x0056D0..0x0056D2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2;               /* 0x0056D4 adda.w d2,a0 */
    r->d[0] = a0;                                       /* 0x0056D6 move.l a0,d0 */

    for (;;) {                                          /* 0x0056D8..0x0056F8 */
        d1 = (uint16_t)(d1 - 1u);
        if ((int16_t)d1 < 0) {                          /* 0x0056DA blt.b $56fa */
            break;
        }
        d2 = (uint16_t)(d7 & 0x000Fu);                  /* 0x0056DC..0x0056DE */
        if ((int16_t)d2 >= 0x000A) {                    /* 0x0056E2..0x0056E6 */
            d2 = (uint16_t)(d2 + 0x0037u);              /* 0x0056EE */
        } else {
            d2 = (uint16_t)(d2 + 0x0030u);              /* 0x0056E8 */
        }
        a0 -= 1u;
        wr8(m, a0, (uint8_t)(d2 & 0xFFu));              /* 0x0056F2 move.b d2,-(a0) */
        a0 -= 1u;
        wr8(m, a0, (uint8_t)(d3 & 0xFFu));              /* 0x0056F4 move.b d3,-(a0) */
        d7 >>= 4;                                       /* 0x0056F6 lsr.l #4,d7 */
    }

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x0056FA movem.l (SP)+,d1-d3/d7/a0 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[7] = r->a[6];                                  /* 0x0056FE unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x005700 rts */
}

int Pb_0803D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x0690u) != 0u) {                  /* 0x0803D6 tst.w -$690(a5) ; bne.w $80462 */
        /* 0x080462 (no capture reaches it yet, not counted) */
        if ((rd8(m, a5 - 0x0621u) & 0x20u) != 0u) {
            push_word(m, r, 0x0005u);
            push_long(m, r, 0x0061CE3Cu);
            push_long(m, r, 0x00080527u);
            push_long(m, r, 0x00080480u);
            pb_005688(m, r);
            r->a[7] += 10u;
            r->a[7] += 4u;
            return 0;
        }
        /* 0x080446 (no capture reaches it yet, not counted) */
        push_word(m, r, 0x0008u);
        push_long(m, r, 0x0061CE3Cu);
        push_long(m, r, 0x0008050Au);
        push_long(m, r, 0x0008045Cu);
        pb_005688(m, r);
        r->a[7] += 10u;
        r->a[7] += 4u;
        return 0;
    }

    if (rd8(m, a5 - 0x0470u) != 0u) {                   /* 0x0803DE tst.b -$470(a5) ; bne.b $8042a */
        /* 0x08042A (no capture reaches it yet, not counted) */
        push_word(m, r, 0x0005u);
        push_long(m, r, 0x0061CE3Cu);
        push_long(m, r, 0x0008051Cu);
        push_long(m, r, 0x00080440u);
        pb_005688(m, r);
        r->a[7] += 10u;
        r->a[7] += 4u;
        return 0;
    }

    if (rd16(m, a5 - 0x046Eu) != 0u && rd16(m, a5 - 0x2420u) == 0u) { /* 0x0803E4..0x0803EE */
        /* 0x080446 (no capture reaches it yet, not counted) */
        push_word(m, r, 0x0008u);
        push_long(m, r, 0x0061CE3Cu);
        push_long(m, r, 0x0008050Au);
        push_long(m, r, 0x0008045Cu);
        pb_005688(m, r);
        r->a[7] += 10u;
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0803F0: "CREDIT" + 1-digit credit count */
    push_word(m, r, 0x0008u);                           /* 0x0803F0 */
    push_long(m, r, 0x0061CE3Cu);                       /* 0x0803F4 */
    push_long(m, r, 0x00080515u);                       /* 0x0803FA */
    push_long(m, r, 0x00080406u);                       /* 0x080400 jsr $5688.l */
    pb_005688(m, r);
    r->a[7] += 10u;                                     /* 0x080406 lea $a(a7),a7 */

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x2420u)); /* 0x08040A move.w -$2420(a5),d0 */
    push_word(m, r, 0x0008u);                           /* 0x08040E */
    push_long(m, r, 0x0061CE4Au);                       /* 0x080412 */
    push_word(m, r, 0x0001u);                           /* 0x080418 */
    push_long(m, r, r->d[0]);                           /* 0x08041C */
    push_long(m, r, 0x00080424u);                       /* 0x08041E jsr $56b2.l */
    pb_0056B2(m, r);
    r->a[7] += 12u;                                     /* 0x080424 lea $c(a7),a7 */
    r->a[7] += 4u;                                      /* 0x080428 rts */
    return 0;
}
