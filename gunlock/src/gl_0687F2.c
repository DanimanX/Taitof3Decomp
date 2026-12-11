/* ROM 0x0687F2: queue 6 orbiting/ring sprite primitives around A4 position with perspective projection. */
#include "gl_auto.h"

/* ROM 0x009E4E / 0x009E5E: 256-entry signed word sin/cos table lookups. */
static uint32_t s_tbl_lookup(const f3mem_t *m, uint32_t base, uint32_t d0)
{
    uint32_t idx = d0 & 0xFFu;
    uint16_t w = rd16(m, base + idx * 2u);
    return (uint32_t)(int32_t)(int16_t)w;
}

static uint32_t s_divs_w(uint32_t num, uint16_t den)
{
    int16_t d = (int16_t)den;
    int32_t n = (int32_t)num;
    int32_t q = n / d;
    int32_t rem = n % d;
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

int Gl_0687F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t limit = rd32(m, rd32(m, a5 + 0x6204u) + 0x60u); /* 0x0687F2 */

    if ((int32_t)a0 <= (int32_t)limit) {                     /* 0x0687FA ble.w $688b0 */
        goto tail;
    }

    uint16_t d7w = 5u;                                       /* 0x0687FE move.w #$5, d7 */
    uint32_t d5 = rd32(m, a4 + 0x08u);                       /* 0x068802 move.l $8(a4), d5 */
    uint32_t d6 = rd32(m, a4 + 0x0Cu);                       /* 0x068806 move.l $c(a4), d6 */
    uint32_t d4 = set_word(r->d[4], rd16(m, a4 + 0x62u));    /* 0x06880A move.w $62(a4), d4 */
    uint32_t a3 = a4 + 0x80u;                                /* 0x06880E lea $80(a4), a3 */
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t a2;

    do {
        a0 -= 8u;                                            /* 0x068812 subq.w #$8, a0 */
        wr16(m, a0, rd16(m, a4 + 0x46u));                    /* 0x068814 move.w $46(a4), (a0) */
        a2 = a0;                                             /* 0x068818 movea.l a0, a2 */
        wr16(m, a3 + 2u, (uint16_t)d4);                      /* 0x06881A move.w d4, $2(a3) */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a3 + 2u);           /* 0x06881E move.b $2(a3), d1 */

        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)d1;               /* 0x068822 move.b d1, d0 */
        push_long(m, r, 0x0006882Au);                        /* 0x068824 jsr $9e5e.l */
        d0 = s_tbl_lookup(m, 0x00009F76u, d0);
        r->a[7] += 4u;
        d0 = (uint32_t)((int32_t)d0 >> 4);                   /* 0x06882A asr.l #$4, d0 */
        d2 = d0;                                             /* 0x06882C move.l d0, d2 */
        d0 = (uint32_t)((int32_t)d0 >> 2);                   /* 0x06882E asr.l #$2, d0 */
        d2 -= d0;                                            /* 0x068830 sub.l d0, d2 */

        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)d1;               /* 0x068832 move.b d1, d0 */
        push_long(m, r, 0x0006883Au);                        /* 0x068834 jsr $9e4e.l */
        d0 = s_tbl_lookup(m, 0x00009EF6u, d0);
        r->a[7] += 4u;
        d0 = (uint32_t)((int32_t)d0 >> 4);                   /* 0x06883A asr.l #$4, d0 */
        d3 = d0;                                             /* 0x06883C move.l d0, d3 */
        d0 = (uint32_t)((int32_t)d0 >> 2);                   /* 0x06883E asr.l #$2, d0 */
        d3 -= d0;                                            /* 0x068840 sub.l d0, d3 */

        a0 = a2;                                             /* 0x068842 movea.l a2, a0 */
        d2 += d5;                                            /* 0x068844 add.l d5, d2 */
        d3 += d6;                                            /* 0x068846 add.l d6, d3 */
        wr32(m, a3 + 0x0Cu, d2);                             /* 0x068848 move.l d2, $c(a3) */
        wr32(m, a3 + 0x10u, d3);                             /* 0x06884C move.l d3, $10(a3) */
        d2 -= rd32(m, a5 - 0x2968u);                         /* 0x068850 sub.l -$2968(a5), d2 */

        d0 = set_word(d0, rd16(m, a4 + 0x11u));              /* 0x068854 move.w $11(a4), d0 */
        d0 = set_word(d0, (uint16_t)(d0 + 0x0100u));         /* 0x068858 addi.w #$100, d0 */
        d1 = 0x00000800u;                                    /* 0x06885C move.l #$800, d1 */
        d1 = s_divs_w(d1, (uint16_t)d0);                     /* 0x068862 divs.w d0, d1 */
        d2 = s_divs_w(d2, (uint16_t)d0);                     /* 0x068864 divs.w d0, d2 */
        d3 = s_divs_w(d3, (uint16_t)d0);                     /* 0x068866 divs.w d0, d3 */
        d2 -= d1;                                            /* 0x068868 sub.l d1, d2 */
        d3 -= d1;                                            /* 0x06886A sub.l d1, d3 */
        d2 = set_word(d2, (uint16_t)d2 & 0x0FFFu);           /* 0x06886C andi.w #$fff, d2 */
        d3 = set_word(d3, (uint16_t)d3 & 0x0FFFu);           /* 0x068870 andi.w #$fff, d3 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d2);                 /* 0x068874 move.w d2, -(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d3);                 /* 0x068876 move.w d3, -(a0) */

        d1 = 0x00010000u;                                    /* 0x068878 move.l #$10000, d1 */
        d1 = s_divs_w(d1, (uint16_t)d0);                     /* 0x06887E divs.w d0, d1 */
        d0 = set_word(d0, 0x0100u);                          /* 0x068880 move.w #$100, d0 */
        d0 -= d1;                                            /* 0x068884 sub.l d1, d0 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);                 /* 0x068886 move.w d0, -(a0) */

        d2 = set_word(d2, d7w & 1u);                         /* 0x068888..0x06888A */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 2));    /* 0x06888E..0x068890 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a4 + 0x74u))); /* 0x068892 */
        d2 = set_word(d2, (uint16_t)d2 & 0x000Cu);           /* 0x068896 */
        a2 = 0x000C799Au;                                    /* 0x06889A lea $c799a.l, a2 */
        a0 -= 2u;
        wr16(m, a0, rd16(m, a2 + 2u + (uint32_t)(int16_t)d2)); /* 0x0688A0 */

        d4 = set_word(d4, (uint16_t)(d4 + 0x2AAAu));         /* 0x0688A4 addi.w #$2aaa, d4 */
        a3 += 0x20u;                                         /* 0x0688A8 adda.w #$20, a3 */
        d7w = (uint16_t)(d7w - 1u);                          /* 0x0688AC dbra d7, $68812 */
    } while (d7w != 0xFFFFu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[3] = a3;

tail:
    wr16(m, a4 + 0x74u, (uint16_t)(rd16(m, a4 + 0x74u) + 1u) & 0x000Fu); /* 0x0688B0..0x0688B4 */
    r->a[7] += 4u;                                           /* 0x0688BA rts */
    return 0;
}
