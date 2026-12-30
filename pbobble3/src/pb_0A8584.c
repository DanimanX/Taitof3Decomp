/* ROM 0x0A8584: convert cleared/attack bubble counts (+0x3A/+0x3C) for P1/P2 into opponent garbage (+0x80) and anim state. */
#include "pb_auto.h"

/* ROM 0x0A8670: convert raw count D0.w and char id D2.b using remainder D1.w into garbage D0.w and new remainder D1.w. */
static int sub_0A8670(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint8_t d2b = (uint8_t)r->d[2];
    uint16_t step;
    (void)m;

    if (d0w != 0u) {                                /* 0x0A8670..0x0A8672 tst.w d0 ; beq.w $a86c2 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0A8676 subi.w #$1, d0 */
        switch (d2b) {                              /* 0x0A867A..0x0A86BE */
        case 1u:
            step = 4u;
            break;
        case 2u:
            step = 5u;
            break;
        case 3u:
        case 4u:
            step = 7u;
            break;
        case 5u:
        case 7u:
            step = 8u;
            break;
        case 6u:
            step = 9u;
            break;
        default:
            step = 6u;
            break;
        }
        do {
            d1w = (uint16_t)(d1w + step);
            d0w = (uint16_t)(d0w - 1u);             /* dbra d0, ... */
        } while (d0w != 0xFFFFu);

        d0w = (uint16_t)(d1w >> 2);                 /* lsr.w #$2, d0 */
        d1w = (uint16_t)(d1w & 3u);                 /* andi.w #$3, d1 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
    }

    r->a[7] += 4u;                                  /* 0x0A86C2 rts */
    return 0;
}

static uint16_t compute_attack_units(uint16_t c3a, uint16_t c3c)
{
    uint16_t d0w = (c3a >= 3u) ? (uint16_t)(c3a - 3u) : 0u; /* 0x0A85AA..0x0A85B4 */
    return (uint16_t)(d0w + c3c);                  /* 0x0A85B8 add.w d1, d0 */
}

int Pb_0A8584(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x00413410u;                      /* 0x0A8584 lea.l $413410.l, a1 */
    uint32_t a2 = 0x00413510u;                      /* 0x0A858A lea.l $413510.l, a2 */
    int rc;

    r->a[1] = a1;
    r->a[2] = a2;

    if ((rd8(m, 0x0041F836u) & 0x08u) == 0u) {      /* 0x0A8590..0x0A8598 btst.b #$3, $41f836.l ; bne.w $a85ee */
        uint16_t c3a = rd16(m, a1 + 0x3Au);         /* 0x0A859C move.w $3a(a1), d0 */
        uint16_t c3c = rd16(m, a1 + 0x3Cu);         /* 0x0A85A0 move.w $3c(a1), d1 */
        uint16_t d0w = compute_attack_units(c3a, c3c); /* 0x0A85A4 bcc.b $a85aa (always taken after move.w) */

        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], c3c);
        if (d0w != 0u) {                            /* 0x0A85BA..0x0A85BC tst.w d0 ; beq.w $a85e6 */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a1 + 0x3Fu); /* 0x0A85C0 move.b $3f(a1), d2 */
            r->d[3] = set_word(r->d[3], rd16(m, a1 + 0xE4u)); /* 0x0A85C4 move.w $e4(a1), d3 */
            r->d[1] = set_word(r->d[1], rd16(m, a1 + 0x84u)); /* 0x0A85C8 move.w $84(a1), d1 */
            push_long(m, r, 0x000A85D0u);           /* 0x0A85CC bsr.w $a8670 */
            sub_0A8670(m, r);

            wr16(m, a1 + 0x84u, (uint16_t)r->d[1]); /* 0x0A85D0 move.w d1, $84(a1) */
            wr16(m, a2 + 0x80u, (uint16_t)(rd16(m, a2 + 0x80u) + (uint16_t)r->d[0])); /* 0x0A85D4 */
            wr16(m, a1 + 0xE4u, (uint16_t)(rd16(m, a1 + 0xE4u) + 1u)); /* 0x0A85D8 */
            if ((uint16_t)r->d[0] != 0u) {          /* 0x0A85DE..0x0A85E0 tst.w d0 ; beq.b $a85e6 */
                push_long(m, r, 0x000A85E6u);       /* 0x0A85E2 bsr.w $a8730 */
                if ((rc = Pb_0A8730(m, r)) < 0) {
                    return rc;
                }
            }
        }
        wr16(m, a1 + 0x3Au, 0u);                    /* 0x0A85E6 clr.w $3a(a1) */
        wr16(m, a1 + 0x3Cu, 0u);                    /* 0x0A85EA clr.w $3c(a1) */
    }

    if ((rd8(m, 0x0041F837u) & 0x08u) == 0u) {      /* 0x0A85EE..0x0A85F6 btst.b #$3, $41f837.l ; bne.w $a8654 */
        uint16_t c3a = rd16(m, a2 + 0x3Au);         /* 0x0A85FA move.w $3a(a2), d0 */
        uint16_t c3c = rd16(m, a2 + 0x3Cu);         /* 0x0A85FE move.w $3c(a2), d1 */
        uint16_t d0w = compute_attack_units(c3a, c3c); /* 0x0A8602 bcc.b $a8608 (always taken after move.w) */

        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], c3c);
        if (d0w != 0u) {                            /* 0x0A8618..0x0A861A tst.w d0 ; beq.b $a864c */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a2 + 0x3Fu); /* 0x0A861C move.b $3f(a2), d2 */
            r->d[3] = set_word(r->d[3], rd16(m, a2 + 0xE4u)); /* 0x0A8620 move.w $e4(a2), d3 */
            r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x84u)); /* 0x0A8624 move.w $84(a2), d1 */
            push_long(m, r, 0x000A862Cu);           /* 0x0A8628 bsr.w $a8670 */
            sub_0A8670(m, r);

            wr16(m, a2 + 0x84u, (uint16_t)r->d[1]); /* 0x0A862C move.w d1, $84(a2) */
            wr16(m, a1 + 0x80u, (uint16_t)(rd16(m, a1 + 0x80u) + (uint16_t)r->d[0])); /* 0x0A8630 */
            wr16(m, a2 + 0xE4u, (uint16_t)(rd16(m, a2 + 0xE4u) + 1u)); /* 0x0A8634 */
            if ((uint16_t)r->d[0] != 0u) {          /* 0x0A863A..0x0A863C tst.w d0 ; beq.b $a864c */
                uint32_t save_sp = r->a[7] - 8u;    /* 0x0A863E movem.l a1-a2, -(a7) */
                r->a[7] = save_sp;
                wr32(m, save_sp + 0u, a1);
                wr32(m, save_sp + 4u, a2);
                r->a[1] = a2;                       /* 0x0A8642 movea.l a2, a1 */
                push_long(m, r, 0x000A8648u);       /* 0x0A8644 bsr.w $a8730 */
                if ((rc = Pb_0A8730(m, r)) < 0) {
                    return rc;
                }
                a1 = rd32(m, save_sp + 0u);         /* 0x0A8648 movem.l (a7)+, a1-a2 */
                a2 = rd32(m, save_sp + 4u);
                r->a[7] = save_sp + 8u;
                r->a[1] = a1;
                r->a[2] = a2;
            }
        }
        wr16(m, a2 + 0x3Au, 0u);                    /* 0x0A864C clr.w $3a(a2) */
        wr16(m, a2 + 0x3Cu, 0u);                    /* 0x0A8650 clr.w $3c(a2) */
    }

    {
        uint8_t d0b = rd8(m, a1 + 0x1Cu);           /* 0x0A8654 move.b $1c(a1), d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != rd8(m, a2 + 0x1Cu)) {            /* 0x0A8658..0x0A865C cmp.b $1c(a2), d0 ; beq.b $a866e */
            wr8(m, 0x0041F839u, (uint8_t)(rd8(m, 0x0041F839u) | 0x02u)); /* 0x0A865E */
            wr8(m, 0x0041F83Au, (uint8_t)(rd8(m, 0x0041F83Au) | 0x02u)); /* 0x0A8666 */
        }
    }

    r->a[7] += 4u;                                  /* 0x0A866E rts */
    return 0;
}
