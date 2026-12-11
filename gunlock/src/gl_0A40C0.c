/* ROM 0x0A40C0: convert 24-bit RGB D0.l to 16-bit palette word in D0.w via LUT 0x0A4132 and 0x0A3E4A. */
#include "gl_auto.h"

/* ROM 0x0A3E4A: pack 5-bit R/G/B and LSB from A5+0x6942..0x6948 into D0.w. */
static int pack_pal_word(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w0 = rd16(m, a5 + 0x6942u);                   /* 0x0A3E4A */
    uint16_t w1 = rd16(m, a5 + 0x6944u);                   /* 0x0A3E4E */
    uint16_t w2 = rd16(m, a5 + 0x6946u);                   /* 0x0A3E52 */
    uint16_t w3 = rd16(m, a5 + 0x6948u);                   /* 0x0A3E56 */
    uint32_t d0 = set_word(r->d[0], (uint16_t)((w0 >> 5) | (w0 << 11))); /* 0x0A3E5A ror.w #5,d0 */
    uint32_t d1 = set_word(r->d[1], (uint16_t)(w1 << 7));  /* 0x0A3E5C lsl.w #7,d1 */
    uint32_t d2 = set_word(r->d[2], (uint16_t)(w2 << 3));  /* 0x0A3E5E lsl.w #3,d2 */
    uint32_t d3 = set_word(r->d[3], w3);

    if ((d0 & (1u << 11)) != 0u) {                         /* 0x0A3E60..0x0A3E66 bclr #11,d0; bset #3,d0 */
        d0 &= ~(1u << 11);
        d0 |= (1u << 3);
    }
    if ((d1 & (1u << 7)) != 0u) {                          /* 0x0A3E6A..0x0A3E70 bclr #7,d1; bset #2,d1 */
        d1 &= ~(1u << 7);
        d1 |= (1u << 2);
    }
    if ((d2 & (1u << 3)) != 0u) {                          /* 0x0A3E74..0x0A3E7A bclr #3,d2; bset #1,d2 */
        d2 &= ~(1u << 3);
        d2 |= (1u << 1);
    }

    d0 = set_word(d0, (uint16_t)(d0 | d1 | d2 | d3));      /* 0x0A3E7E..0x0A3E82 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;

    r->a[7] += 4u;                                         /* 0x0A3E84 rts */
    return 0;
}

int Gl_0A40C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t tbl = 0x000A4132u;
    uint32_t orig = r->d[0];
    uint32_t d0 = (orig & 0x00FF0000u) >> 16;              /* 0x0A40C6, 0x0A40D8 */
    uint32_t d1 = (orig & 0x0000FF00u) >> 8;               /* 0x0A40C2, 0x0A40CC, 0x0A40DA */
    uint32_t d2 = orig & 0x000000FFu;                      /* 0x0A40C4, 0x0A40D2 */

    push_long(m, r, r->d[3]);                              /* 0x0A40C0 move.l d3, -(a7) */
    r->a[0] = tbl;                                         /* 0x0A40DC lea.l $a4132(pc), a0 */

    d0 = (uint32_t)rd8(m, tbl + (uint16_t)d0);             /* 0x0A40E0, 0x0A40EC */
    d1 = (uint32_t)rd8(m, tbl + (uint16_t)d1);             /* 0x0A40E4, 0x0A40F0 */
    d2 = (uint32_t)rd8(m, tbl + (uint16_t)d2);             /* 0x0A40E8, 0x0A40F4 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    wr16(m, a5 + 0x6942u, (uint16_t)d0);                   /* 0x0A40F8 */
    wr16(m, a5 + 0x6944u, (uint16_t)d1);                   /* 0x0A40FC */
    wr16(m, a5 + 0x6946u, (uint16_t)d2);                   /* 0x0A4100 */
    wr16(m, a5 + 0x6948u, 0u);                             /* 0x0A4104 */

    push_long(m, r, 0x000A410Eu);                          /* 0x0A410A jsr $a3e4a(pc) */
    if (pack_pal_word(m, r) < 0)
        return -1;

    r->d[3] = rd32(m, r->a[7]);                            /* 0x0A410E move.l (a7)+, d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                         /* 0x0A4110 rts */
    return 0;
}
