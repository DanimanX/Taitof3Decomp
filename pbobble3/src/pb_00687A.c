/* ROM 0x00687A: palette editor task coroutine; draws RGB window, adjusts R/G/B component at A5-0x584 and palette RAM 0x440000, updates hex/bar gauges, and yields via trap #5. */
#include "pb_auto.h"

static uint32_t ror32(uint32_t v, uint32_t cnt)
{
    uint32_t s = cnt & 31u;
    return s ? ((v >> s) | (v << (32u - s))) : v;
}

static uint32_t rol32(uint32_t v, uint32_t cnt)
{
    uint32_t s = cnt & 31u;
    return s ? ((v << s) | (v >> (32u - s))) : v;
}

static void rgb_bar_step(const f3mem_t *m, f3regs_t *r, uint32_t a2, uint16_t row_id,
                         uint32_t *d0_io, uint32_t *d1_io, uint32_t d2)
{
    uint32_t d0 = *d0_io;
    uint32_t d1 = *d1_io;
    uint32_t d3 = d2 & 0x000000FFu;
    uint16_t d0w = (uint16_t)d0;
    uint16_t d1w = (uint16_t)d1;
    uint16_t d3w = (uint16_t)d3;
    uint16_t x_flag = (uint16_t)((d3w >> 2) & 1u);
    uint16_t nx;
    uint32_t save_sp;

    d3w = (uint16_t)(d3w >> 3);                     /* lsr.w #$3, d3 */
    d3 = (d3 & 0xFFFF0000u) | d3w;
    d0w |= d3w;                                     /* or.w d3, d0 */
    nx = d0w & 1u;                                  /* roxr.w #$1, d0 */
    d0w = (uint16_t)((d0w >> 1) | (x_flag << 15));
    x_flag = nx;
    d1w = (uint16_t)((d1w >> 1) | (x_flag << 15));  /* roxr.w #$1, d1 */
    d0 = (d0 & 0xFFFF0000u) | d0w;
    d1 = (d1 & 0xFFFF0000u) | d1w;
    d0 = ror32(d0, 4u);                             /* ror.l #$4, d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;

    save_sp = r->a[7] - 20u;                        /* movem.l d0-d2/a0-a1, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);

    push_word(m, r, row_id);                        /* move.w #row_id, -(a7) */
    push_long(m, r, 4u);                            /* move.l #$4, -(a7) */
    push_long(m, r, d3);                            /* move.l d3, -(a7) */
    push_long(m, r, a2);                            /* move.l a2, -(a7) */
    push_long(m, r, row_id == 4u ? 0x00006A22u : (row_id == 3u ? 0x00006A5Au : 0x00006A92u));
    Pb_00A1E0(m, r);
    r->a[7] += 14u;                                 /* lea.l $e(a7), a7 */

    r->d[0] = rd32(m, save_sp + 0u);                /* movem.l (a7)+, d0-d2/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 20u;

    *d0_io = r->d[0];
    *d1_io = r->d[1];
}

int Pb_00687A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00687Au: goto L_00687A;
    case 0x0068DAu: goto L_0068DA;
    default: return -1;
    }

L_00687A:
    {
        uint32_t save_sp = r->a[7] - 28u;           /* 0x00687A movem.l d0-d3/a0-a2, -(a7) */
        uint32_t a0;
        uint16_t d0w, d1w, sumw;
        uint32_t save2;

        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->d[2]);
        wr32(m, save_sp + 12u, r->d[3]);
        wr32(m, save_sp + 16u, r->a[0]);
        wr32(m, save_sp + 20u, r->a[1]);
        wr32(m, save_sp + 24u, r->a[2]);

        a0 = rd32(m, a5 - 0x562u);                  /* 0x00687E movea.l -$562(a5), a0 */
        r->a[0] = a0;
        r->a[1] = 0x00440000u;                      /* 0x006882 lea.l $440000.l, a1 */

        push_long(m, r, a0);                        /* 0x006888 move.l a0, -(a7) */
        push_word(m, r, 0x0006u);                   /* 0x00688A move.w #$6, -(a7) */
        push_word(m, r, 0x0006u);                   /* 0x00688E move.w #$6, -(a7) */
        push_word(m, r, 0x0008u);                   /* 0x006892 move.w #$8, -(a7) */
        push_long(m, r, 0x0000689Cu);               /* 0x006896 jsr $5f96.l */
        if (Pb_005F96(m, r) < 0) return -1;
        r->a[7] += 10u;                             /* 0x00689C lea.l $a(a7), a7 */

        d0w = (uint16_t)(rd16(m, a0) + 2u);         /* 0x0068A0..0x0068A2 move.w (a0), d0 ; addq.w #$2, d0 */
        d1w = rd16(m, a0 + 2u);                     /* 0x0068A4..0x0068A8 move.w $2(a0), d1 ; addi.w #$0, d1 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);

        save2 = r->a[7] - 8u;                       /* 0x0068AC movem.l d0-d1, -(a7) */
        r->a[7] = save2;
        wr32(m, save2 + 0u, r->d[0]);
        wr32(m, save2 + 4u, r->d[1]);

        push_word(m, r, 0x0005u);                   /* 0x0068B0 move.w #$5, -(a7) */
        d1w = (uint16_t)(d1w << 7);                 /* 0x0068B4 lsl.w #$7, d1 */
        d0w = (uint16_t)(d0w + d0w);                /* 0x0068B6 add.w d0, d0 */
        sumw = (uint16_t)(d0w + d1w);               /* 0x0068B8 add.w d1, d0 */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[0] = (uint32_t)(int32_t)(int16_t)sumw + 0x0061C000u; /* 0x0068BA..0x0068BC ext.l d0 ; addi.l #$61c000, d0 */
        push_long(m, r, r->d[0]);                   /* 0x0068C2 move.l d0, -(a7) */
        push_long(m, r, 0x0000616Au);               /* 0x0068C4 move.l #$616a, -(a7) */
        push_long(m, r, 0x000068D0u);               /* 0x0068CA jsr $5688.l */
        if (Pb_005688(m, r) < 0) return -1;
        r->a[7] += 10u;                             /* 0x0068D0 lea.l $a(a7), a7 */

        r->d[0] = rd32(m, save2 + 0u);              /* 0x0068D4 movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, save2 + 4u);
        r->a[7] = save2 + 8u;

        r->pc = 0x000068D8u;                        /* 0x0068D8 trap #$5 */
        return 0;
    }

L_0068DA:
    {
        uint32_t a0 = r->a[0];
        uint32_t a1 = r->a[1];
        uint32_t a2;
        uint16_t d0w, d1w, selw;
        uint32_t d0, d1, d2, d3, pal_off, save_d12a1, save_d0, save_a0, save_d12;
        uint8_t inp;

        a2 = 0x0061C000u;                           /* 0x0068DA lea.l $61c000.l, a2 */
        d0w = (uint16_t)(rd16(m, a0) + 1u);         /* 0x0068E0..0x0068E2 */
        a2 += (uint32_t)(int32_t)(int16_t)d0w * 2u; /* 0x0068E4 lea.l (a2, d0.w * 2), a2 */
        d0w = (uint16_t)((rd16(m, a0 + 2u) + 1u) << 7); /* 0x0068E8..0x0068EE */
        a2 += (uint32_t)(int32_t)(int16_t)d0w;      /* 0x0068F0 adda.w d0, a2 */

        d0w = (uint16_t)(rd16(m, a5 - 0x584u) << 7); /* 0x0068F2..0x0068F6 */
        wr16(m, a2 + (uint32_t)(int32_t)(int16_t)d0w, 0u); /* 0x0068F8 move.w #$0, (a2, d0.w) */

        inp = rd8(m, a5 - 0x6ABu);
        if ((inp & 0x01u) != 0u) {                  /* 0x0068FE..0x006904 btst.b #$0, -$6ab(a5) ; beq.w $690c */
            wr16(m, a5 - 0x584u, (uint16_t)(rd16(m, a5 - 0x584u) - 1u)); /* 0x006908 subq.w #$1, -$584(a5) */
        }
        if ((inp & 0x02u) != 0u) {                  /* 0x00690C..0x006912 btst.b #$1, -$6ab(a5) ; beq.w $691a */
            wr16(m, a5 - 0x584u, (uint16_t)(rd16(m, a5 - 0x584u) + 1u)); /* 0x006916 addq.w #$1, -$584(a5) */
        }
        selw = rd16(m, a5 - 0x584u);
        if ((int16_t)selw < 0) {                    /* 0x00691A..0x006920 cmpi.w #$0, -$584(a5) ; bge.w $692a */
            selw = 0u;
            wr16(m, a5 - 0x584u, selw);             /* 0x006924 move.w #$0, -$584(a5) */
        }
        if ((int16_t)selw > 2) {                    /* 0x00692A..0x006930 cmpi.w #$2, -$584(a5) ; ble.w $693a */
            selw = 2u;
            wr16(m, a5 - 0x584u, selw);             /* 0x006934 move.w #$2, -$584(a5) */
        }

        d0w = (uint16_t)(selw << 7);                /* 0x00693A..0x00693E */
        d1w = 0x0A0Au;                              /* 0x006940..0x006948 move.w #$5,d1 ; lsl.w #8,d1 ; lsl.w #1,d1 ; move.b #$a,d1 */
        wr16(m, a2 + (uint32_t)(int32_t)(int16_t)d0w, d1w); /* 0x00694C move.w d1, (a2, d0.w) */

        d0w = (uint16_t)((rd16(m, a5 - 0x588u) << 6) + (rd16(m, a5 - 0x586u) << 2)); /* 0x006950..0x00695C */
        d1w = (uint16_t)((2u - selw) << 3);         /* 0x00695E..0x006966 */
        pal_off = (uint32_t)(int32_t)(int16_t)d0w;
        d2 = rd32(m, a1 + pal_off);                 /* 0x006968 move.l (a1, d0.w), d2 */
        d2 = ror32(d2, d1w);                        /* 0x00696C ror.l d1, d2 */
        d3 = d2 & 0x000000FFu;                      /* 0x00696E,0x006976 */
        d2 &= 0xFFFFFF00u;                          /* 0x006970 andi.l #$ffffff00, d2 */

        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = d2;
        r->d[3] = d3;

        save_d12a1 = r->a[7] - 12u;                 /* 0x00697C movem.l d1-d2/a1, -(a7) */
        r->a[7] = save_d12a1;
        wr32(m, save_d12a1 + 0u, r->d[1]);
        wr32(m, save_d12a1 + 4u, r->d[2]);
        wr32(m, save_d12a1 + 8u, r->a[1]);

        save_d0 = r->a[7] - 4u;                     /* 0x006980 movem.l d0, -(a7) */
        r->a[7] = save_d0;
        wr32(m, save_d0, r->d[0]);

        save_a0 = r->a[7] - 4u;                     /* 0x006984 movem.l a0, -(a7) */
        r->a[7] = save_a0;
        wr32(m, save_a0, r->a[0]);

        push_word(m, r, 0x0008u);                   /* 0x006988 move.w #$8, -(a7) */
        push_word(m, r, 0x00FFu);                   /* 0x00698C move.w #$ff, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x006990 move.w #$0, -(a7) */
        push_word(m, r, (uint16_t)d3);              /* 0x006994 move.w d3, -(a7) */
        push_word(m, r, (uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x6ACu)); /* 0x006996..0x00699C */
        push_long(m, r, 0x000069A4u);               /* 0x00699E jsr $a154.l */
        if (Pb_00A154(m, r) < 0) return -1;
        r->a[7] += 10u;                             /* 0x0069A4 lea.l $a(a7), a7 */

        a0 = rd32(m, save_a0);                      /* 0x0069A8 movem.l (a7)+, a0 */
        r->a[0] = a0;
        r->a[7] = save_a0 + 4u;
        d3 = set_word(d3, (uint16_t)r->d[0]);       /* 0x0069AC move.w d0, d3 */
        d0 = rd32(m, save_d0);                      /* 0x0069AE movem.l (a7)+, d0 */
        r->a[7] = save_d0 + 4u;
        d1 = rd32(m, save_d12a1 + 0u);              /* 0x0069B2 movem.l (a7)+, d1-d2/a1 */
        d2 = rd32(m, save_d12a1 + 4u);
        a1 = rd32(m, save_d12a1 + 8u);
        r->a[1] = a1;
        r->a[7] = save_d12a1 + 12u;

        d2 |= d3;                                   /* 0x0069B6 or.l d3, d2 */
        d2 = rol32(d2, (uint16_t)d1);               /* 0x0069B8 rol.l d1, d2 */
        wr32(m, a1 + pal_off, d2);                  /* 0x0069BA move.l d2, (a1, d0.w) */

        d0w = rd16(m, a5 - 0x586u);                 /* 0x0069BE move.w -$586(a5), d0 */
        if ((int16_t)d0w >= 0x000F) {               /* 0x0069C2..0x0069C6 cmpi.w #$f, d0 ; blt.w $69d6 */
            d0w = (uint16_t)(d0w + 1u);             /* 0x0069CA addq.w #$1, d0 */
            if ((int16_t)d0w >= 0x001F) {           /* 0x0069CC..0x0069D0 cmpi.w #$1f, d0 ; blt.w $69d6 */
                d0w = (uint16_t)(d0w + 1u);         /* 0x0069D4 addq.w #$1, d0 */
            }
        }
        wr32(m, a1 + 0x0F44u + (uint32_t)(int32_t)(int16_t)d0w * 4u, d2); /* 0x0069D6 move.l d2, $f44(a1, d0.w * 4) */

        a2 = 0x0061C000u;                           /* 0x0069DC lea.l $61c000.l, a2 */
        d0w = (uint16_t)(rd16(m, a0) + 2u);         /* 0x0069E2..0x0069E4 */
        a2 += (uint32_t)(int32_t)(int16_t)d0w * 2u; /* 0x0069E6 lea.l (a2, d0.w * 2), a2 */
        d0w = (uint16_t)((rd16(m, a0 + 2u) + 3u) << 7); /* 0x0069EA..0x0069F0 */
        a2 += (uint32_t)(int32_t)(int16_t)d0w;      /* 0x0069F2 adda.w d0, a2 */

        d0 = 0u;                                    /* 0x0069F4 moveq #$0, d0 */
        d1 = 0u;                                    /* 0x0069F6 move.l d0, d1 */
        rgb_bar_step(m, r, a2, 4u, &d0, &d1, d2);   /* 0x0069F8..0x006A26 */
        a2 -= 0x80u;                                /* 0x006A2A lea.l -$80(a2), a2 */
        d2 >>= 8;                                   /* 0x006A2E lsr.l #$8, d2 */
        rgb_bar_step(m, r, a2, 3u, &d0, &d1, d2);   /* 0x006A30..0x006A5E */
        a2 -= 0x80u;                                /* 0x006A62 lea.l -$80(a2), a2 */
        d2 >>= 8;                                   /* 0x006A66 lsr.l #$8, d2 */
        rgb_bar_step(m, r, a2, 2u, &d0, &d1, d2);   /* 0x006A68..0x006A96 */

        d1w = (uint16_t)(((uint16_t)d1 << 4) | ((uint16_t)d1 >> 12)); /* 0x006A9A rol.w #$4, d1 */
        d0 = (d0 << 16) | (d0 >> 16);               /* 0x006A9C swap d0 */
        d0 = (d0 & 0xFFFF0000u) | ((uint16_t)d0 | d1w); /* 0x006A9E or.w d1, d0 */

        d1 = set_word(d1, (uint16_t)(rd16(m, a0) + 2u)); /* 0x006AA0..0x006AA2 */
        d2 = set_word(d2, (uint16_t)(rd16(m, a0 + 2u) + 4u)); /* 0x006AA4..0x006AA8 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[2] = a2;

        save_d12 = r->a[7] - 8u;                    /* 0x006AAA movem.l d1-d2, -(a7) */
        r->a[7] = save_d12;
        wr32(m, save_d12 + 0u, d1);
        wr32(m, save_d12 + 4u, d2);

        push_word(m, r, 0x0008u);                   /* 0x006AAE move.w #$8, -(a7) */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 7)); /* 0x006AB2 lsl.w #$7, d2 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d1)); /* 0x006AB4 add.w d1, d1 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d2)); /* 0x006AB6 add.w d2, d1 */
        d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1 + 0x0061C000u; /* 0x006AB8..0x006ABA */
        r->d[1] = d1;
        r->d[2] = d2;
        push_long(m, r, d1);                        /* 0x006AC0 move.l d1, -(a7) */
        push_word(m, r, 0x0004u);                   /* 0x006AC2 move.w #$4, -(a7) */
        push_long(m, r, d0);                        /* 0x006AC6 move.l d0, -(a7) */
        push_long(m, r, 0x00006ACEu);               /* 0x006AC8 jsr $56b2.l */
        if (Pb_0056B2(m, r) < 0) return -1;
        r->a[7] += 12u;                             /* 0x006ACE lea.l $c(a7), a7 */

        r->d[1] = rd32(m, save_d12 + 0u);           /* 0x006AD2 movem.l (a7)+, d1-d2 */
        r->d[2] = rd32(m, save_d12 + 4u);
        r->a[7] = save_d12 + 8u;

        inp = rd8(m, a5 - 0x6ABu);
        if ((inp & 0x20u) == 0u && (inp & 0x10u) == 0u) { /* 0x006AD6..0x006AEA */
            r->pc = 0x000068D8u;                    /* 0x006AEA bra.w $68d8 */
            return 0;
        }

        push_long(m, r, a0);                        /* 0x006AEE move.l a0, -(a7) */
        push_word(m, r, 0x0006u);                   /* 0x006AF0 move.w #$6, -(a7) */
        push_word(m, r, 0x0008u);                   /* 0x006AF4 move.w #$8, -(a7) */
        push_long(m, r, 0x00006AFEu);               /* 0x006AF8 jsr $604a.l */
        if (Pb_00604A(m, r) < 0) return -1;
        r->a[7] += 8u;                              /* 0x006AFE lea.l $8(a7), a7 */

        {
            uint32_t sp = r->a[7];                  /* 0x006B02 movem.l (a7)+, d0-d3/a0-a2 */
            r->d[0] = rd32(m, sp + 0u);
            r->d[1] = rd32(m, sp + 4u);
            r->d[2] = rd32(m, sp + 8u);
            r->d[3] = rd32(m, sp + 12u);
            r->a[0] = rd32(m, sp + 16u);
            r->a[1] = rd32(m, sp + 20u);
            r->a[2] = rd32(m, sp + 24u);
            r->a[7] = sp + 28u;
        }
        r->pc = 0x00006B06u;                        /* 0x006B06 rts */
        return 0;
    }
}
