/* ROM 0x0686B0: queue up to 6 sprite entries around A4 in a hexagon using sin/cos tables 0x009E5E/0x009E4E. */
#include "gl_auto.h"

/* ROM 0x009E4E: lookup signed 32-bit sine value for byte angle D0 from 0x009EF6. */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint8_t idx = (uint8_t)r->d[0];
    int16_t val;

    r->a[0] = 0x00009EF6u;                               /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = set_word(r->d[0], idx);                    /* 0x009E52 andi.w #$ff, d0 */
    val = (int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0, d0.w * 2), d0 */
    r->d[0] = (uint32_t)(int32_t)val;                    /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                       /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: lookup signed 32-bit cosine value for byte angle D0 from 0x009F76. */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint8_t idx = (uint8_t)r->d[0];
    int16_t val;

    r->a[0] = 0x00009F76u;                               /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = set_word(r->d[0], idx);                    /* 0x009E62 andi.w #$ff, d0 */
    val = (int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0, d0.w * 2), d0 */
    r->d[0] = (uint32_t)(int32_t)val;                    /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                       /* 0x009E6C rts */
    return 0;
}

int Gl_0686B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, a5 + 0x6204u);                 /* 0x0686B0 movea.l $6204(a5), a1 */

    r->a[1] = a1;
    if ((int32_t)a0 > (int32_t)a1) {                     /* 0x0686B4..0x0686B6 cmpa.l a1, a0 ; ble.w $68754 */
        uint16_t d7 = 5u;                                /* 0x0686BA move.w #$5, d7 */
        uint32_t d5 = rd32(m, a4 + 0x08u);               /* 0x0686BE move.l $8(a4), d5 */
        uint32_t d6 = rd32(m, a4 + 0x0Cu);               /* 0x0686C2 move.l $c(a4), d6 */
        uint16_t d4 = rd16(m, a4 + 0x62u);               /* 0x0686C6 move.w $62(a4), d4 */
        uint32_t a3 = a4 + 0x80u;                        /* 0x0686CA lea.l $80(a4), a3 */

        r->d[5] = d5;
        r->d[6] = d6;
        for (;;) {
            uint32_t a2;
            uint8_t ang;
            int32_t dx, dy, t;
            uint16_t sx, sy, idx;

            a0 -= 8u;                                    /* 0x0686CE subq.w #$8, a0 */
            wr16(m, a0, rd16(m, a4 + 0x46u));            /* 0x0686D0 move.w $46(a4), (a0) */
            a2 = a0;                                     /* 0x0686D4 movea.l a0, a2 */
            wr16(m, a3 + 2u, d4);                        /* 0x0686D6 move.w d4, $2(a3) */
            ang = rd8(m, a3 + 2u);                       /* 0x0686DA move.b $2(a3), d1 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | ang;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;     /* 0x0686DE move.b d1, d0 */
            push_long(m, r, 0x000686E6u);                /* 0x0686E0 jsr $9e5e.l */
            sGl_009E5E(m, r);

            t = (int32_t)r->d[0] >> 4;                   /* 0x0686E6 asr.l #$4, d0 */
            dx = t;                                      /* 0x0686E8 move.l d0, d2 */
            t >>= 2;                                     /* 0x0686EA asr.l #$2, d0 */
            dx -= t;                                     /* 0x0686EC sub.l d0, d2 */

            r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;     /* 0x0686EE move.b d1, d0 */
            push_long(m, r, 0x000686F6u);                /* 0x0686F0 jsr $9e4e.l */
            sGl_009E4E(m, r);

            t = (int32_t)r->d[0] >> 4;                   /* 0x0686F6 asr.l #$4, d0 */
            dy = t;                                      /* 0x0686F8 move.l d0, d3 */
            t >>= 2;                                     /* 0x0686FA asr.l #$2, d0 */
            dy -= t;                                     /* 0x0686FC sub.l d0, d3 */

            a0 = a2;                                     /* 0x0686FE movea.l a2, a0 */
            dx += (int32_t)d5;                           /* 0x068700 add.l d5, d2 */
            dy += (int32_t)d6;                           /* 0x068702 add.l d6, d3 */
            wr32(m, a3 + 0x0Cu, (uint32_t)dx);           /* 0x068704 move.l d2, $c(a3) */
            wr32(m, a3 + 0x10u, (uint32_t)dy);           /* 0x068708 move.l d3, $10(a3) */

            dx -= (int32_t)rd32(m, a5 - 0x2968u);        /* 0x06870C sub.l -$2968(a5), d2 */
            dx >>= 8;                                    /* 0x068710 asr.l #$8, d2 */
            dy >>= 8;                                    /* 0x068712 asr.l #$8, d3 */
            dx -= 8;                                     /* 0x068714 subq.l #$8, d2 */
            dy -= 8;                                     /* 0x068716 subq.l #$8, d3 */
            sx = (uint16_t)dx & 0x0FFFu;                 /* 0x068718 andi.w #$fff, d2 */
            sy = (uint16_t)dy & 0x0FFFu;                 /* 0x06871C andi.w #$fff, d3 */
            dx = (int32_t)(((uint32_t)dx & 0xFFFF0000u) | sx);
            dy = (int32_t)(((uint32_t)dy & 0xFFFF0000u) | sy);

            a0 -= 2u; wr16(m, a0, sx);                   /* 0x068720 move.w d2, -(a0) */
            a0 -= 2u; wr16(m, a0, sy);                   /* 0x068722 move.w d3, -(a0) */
            a0 -= 2u; wr16(m, a0, 0u);                   /* 0x068724 move.w #$0, -(a0) */

            idx = (d7 & 1u) << 2;                        /* 0x068728..0x068730 */
            idx = (uint16_t)(idx + rd16(m, a4 + 0x74u)); /* 0x068732 add.w $74(a4), d2 */
            idx &= 0x000Cu;                              /* 0x068736 andi.w #$c, d2 */
            dx = (int32_t)(((uint32_t)dx & 0xFFFF0000u) | idx);
            a2 = 0x000C799Au;                            /* 0x06873A lea.l $c799a.l, a2 */
            a0 -= 2u;
            wr16(m, a0, rd16(m, a2 + (uint32_t)(int16_t)idx + 2u)); /* 0x068740 move.w $2(a2, d2.w), -(a0) */

            r->d[0] = (uint32_t)t;
            r->d[2] = (uint32_t)dx;
            r->d[3] = (uint32_t)dy;
            r->d[4] = set_word(r->d[4], d4);
            r->d[7] = set_word(r->d[7], d7);
            r->a[0] = a0;
            r->a[2] = a2;
            r->a[3] = a3;

            if ((int32_t)a0 <= (int32_t)a1)              /* 0x068744..0x068746 cmpa.l a1, a0 ; ble.b $68754 */
                break;

            d4 = (uint16_t)(d4 + 0x2AAAu);               /* 0x068748 addi.w #$2aaa, d4 */
            a3 += 0x20u;                                 /* 0x06874C adda.w #$20, a3 */
            d7 = (uint16_t)(d7 - 1u);                    /* 0x068750 dbra d7, $686ce */
            r->d[4] = set_word(r->d[4], d4);
            r->d[7] = set_word(r->d[7], d7);
            r->a[3] = a3;
            if (d7 == 0xFFFFu)
                break;
        }
    }

    wr16(m, a4 + 0x74u, (uint16_t)(rd16(m, a4 + 0x74u) + 1u) & 0x000Fu); /* 0x068754..0x068758 */
    r->a[7] += 4u;                                       /* 0x06875E rts */
    return 0;
}
