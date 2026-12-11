/* ROM 0x095D4A: update 4-segment articulated object positions and segment step vector. */
#include "gl_auto.h"

/* ROM 0x009E4E / 0x009E5E: 256-entry signed word sin/cos table lookups. */
static uint32_t s_tbl_lookup(const f3mem_t *m, uint32_t base, uint32_t d0)
{
    uint32_t idx = d0 & 0xFFu;
    uint16_t w = rd16(m, base + idx * 2u);
    return (uint32_t)(int32_t)(int16_t)w;
}

int Gl_095D4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t a2, a3;

    push_long(m, r, r->a[0]);                               /* 0x095D4A move.l a0, -(a7) */

    if (rd16(m, a4 + 0x7Cu) == 0u) {                         /* 0x095D4C..0x095D50 */
        d0 = rd32(m, a4 + 0x18u);                            /* 0x095D52 */
        d1 = rd32(m, a4 + 0x1Cu);                            /* 0x095D56 */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);       /* 0x095D5A */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);       /* 0x095D5E */
        d0 = rd32(m, a4 + 0x08u);                            /* 0x095D62 */
        d1 = rd32(m, a4 + 0x0Cu);                            /* 0x095D66 */
        a3 = a4 + 0xA0u;                                     /* 0x095D6A */
        wr32(m, a3, d0);                                     /* 0x095D6E */
        wr32(m, a3 + 4u, d1);                                /* 0x095D70 */
        d1 = set_word(d1, rd16(m, a4 + 0x74u));              /* 0x095D74 */
        wr16(m, a4 + 0x84u, (uint16_t)(rd16(m, a4 + 0x84u) + (uint16_t)d1)); /* 0x095D78 */
        d1 = rd16(m, a4 + 0x84u);                            /* 0x095D7C..0x095D7E */
        if ((int16_t)(uint16_t)d1 > 0x3000) {                /* 0x095D82..0x095D86 */
            d1 = 0x3000u;                                    /* 0x095D88 */
            wr16(m, a4 + 0x84u, 0x3000u);                    /* 0x095D8C */
        }
    } else {
        d1 = set_word(d1, rd16(m, a4 + 0x74u));              /* 0x095D92 */
        wr16(m, a4 + 0x84u, (uint16_t)(rd16(m, a4 + 0x84u) - (uint16_t)d1)); /* 0x095D96 */
        d1 = rd16(m, a4 + 0x84u);                            /* 0x095D9A..0x095D9C */
        if ((int16_t)(uint16_t)d1 <= 0x0200) {               /* 0x095DA0..0x095DA4 */
            wr16(m, a4 + 0x7Cu, 0u);                         /* 0x095DA6 */
            wr16(m, a4 + 0x84u, 0u);                         /* 0x095DAA */
            d1 = 0x0200u;                                    /* 0x095DAE */
        }
    }

    {
        int32_t num = (int32_t)d1;                           /* 0x095DB4 divs.w #$3, d1 */
        int16_t q = (int16_t)(num / 3);
        int16_t rem = (int16_t)(num % 3);
        d1 = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
    }

    d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u); /* 0x095DB8..0x095DBC */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)d2;                   /* 0x095DC0 */
    push_long(m, r, 0x00095DC8u);                            /* 0x095DC2 jsr $9e5e.l */
    d0 = s_tbl_lookup(m, 0x00009F76u, d0);
    r->a[7] += 4u;
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1); /* 0x095DC8 muls.w d1, d0 */
    d0 = (uint32_t)((int32_t)d0 >> 14);                      /* 0x095DCA..0x095DCC asr.l #8 ; asr.l #6 */
    wr32(m, a4 + 0x68u, d0);                                 /* 0x095DCE */

    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)d2;                   /* 0x095DD2 */
    push_long(m, r, 0x00095DDAu);                            /* 0x095DD4 jsr $9e4e.l */
    d0 = s_tbl_lookup(m, 0x00009EF6u, d0);
    r->a[7] += 4u;
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1); /* 0x095DDA muls.w d1, d0 */
    d0 = (uint32_t)((int32_t)d0 >> 14);                      /* 0x095DDC..0x095DDE asr.l #8 ; asr.l #6 */
    wr32(m, a4 + 0x6Cu, d0);                                 /* 0x095DE0 */

    a3 = a4 + 0xA0u;                                         /* 0x095DE4 */
    a2 = a3;                                                 /* 0x095DE8 */
    a3 += 8u;                                                /* 0x095DEA */
    uint16_t d7w = 2u;                                       /* 0x095DEC */
    do {
        d0 = rd32(m, a2) + rd32(m, a4 + 0x68u);              /* 0x095DF0, 0x095DF6 */
        d1 = rd32(m, a2 + 4u) + rd32(m, a4 + 0x6Cu);         /* 0x095DF2, 0x095DFA */
        wr32(m, a3, d0);                                     /* 0x095DFE */
        wr32(m, a3 + 4u, d1);                                /* 0x095E00 */
        a2 = a3;                                             /* 0x095E04 */
        a3 += 8u;                                            /* 0x095E06 */
        d7w = (uint16_t)(d7w - 1u);                          /* 0x095E0A dbra d7, $95df0 */
    } while (d7w != 0xFFFFu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[0] = rd32(m, r->a[7]);                              /* 0x095E0E movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                           /* 0x095E10 rts */
    return 0;
}
