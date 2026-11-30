/* ROM 0x0B66D8: redraw ranking line D6 of the high-score table: the score
 * (A5+0x6D6C+4*D6, 10 digits through 0x0062D4) and round (A5+0x6DA4+2*D6,
 * capped at 9) by 0x0B676C, the rank glyph by 0x0B67B4, the rank number and
 * round digits D3/D4 (A5+0x6D8C/0x6D98) by 0x0B6830 and the name
 * (A5+0x6DCC+8*D6) by 0x0B67D0, all in the colour of the line's rank
 * (A5+0x6DFC+D6 & 0xF). The sprite block is A0. */
#include "bb_auto.h"

/* ROM 0x0B676C: score digits into the records from A0+0x84 with the colour
 * *(0x0B589C+2*D1), then the round glyph (0x0B672C) 0x64 bytes further */
static void h_0B676C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[0] + 0x84u;
    uint16_t d2 = rd16(m, 0x000B589Cu + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u), d5; /* 0x0B676C */

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[1] = a1;                              /* 0x0B6772-0x0B6774 */
    r->a[7] -= 4u; wr32(m, r->a[7], a1);       /* 0x0B677A */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x000062ACu); /* 0x0B677C */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x000Au);  /* 0x0B6782 */
    r->a[7] -= 4u; wr32(m, r->a[7], r->d[0]);  /* 0x0B6786 */
    r->a[7] -= 2u; wr16(m, r->a[7], d2);       /* 0x0B6788 */
    push_long(m, r, 0x000B6790u);              /* 0x0B678A jsr 0x0062D4 */
    Bb_0062D4_draw(m, r);
    r->a[7] += 0x10u;                          /* 0x0B6790 lea $10(a7),a7 */
    a1 += 0x64u;                               /* 0x0B6794 */
    r->a[1] = a1;
    d5 = rd16(m, r->a[5] + 0x6DA4u + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u); /* 0x0B679A */
    if (d5 > 9u)                               /* 0x0B67A0 cmpi.w #9 ; bls */
        d5 = 9u;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    wr32(m, a1, rd32(m, 0x000B672Cu + (uint32_t)d5 * 4u)); /* 0x0B67AA */
    wr8(m, a1 + 9u, (uint8_t)d2);              /* 0x0B67AE */
    r->a[7] += 4u;                             /* 0x0B67B2 rts */
}

/* ROM 0x0B67B4: rank glyph *(0x0B56DC+4*D1) at A0+0x2A with the colour
 * *(0x0B587C+2*D1) */
static void h_0B67B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[0] + 0x2Au, i = (uint32_t)(int32_t)(int16_t)r->d[1];

    r->a[1] = a1;                              /* 0x0B67B4-0x0B67B6 */
    r->d[0] = rd32(m, 0x000B56DCu + i * 4u);   /* 0x0B67BC */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, 0x000B587Cu + i * 2u); /* 0x0B67C2 */
    wr32(m, a1, r->d[0]);                      /* 0x0B67C8 */
    wr8(m, a1 + 9u, (uint8_t)r->d[2]);         /* 0x0B67CA */
    r->a[7] += 4u;                             /* 0x0B67CE rts */
}

int Bb_0B66D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], i = (uint32_t)(int32_t)(int16_t)r->d[6];

    r->a[2] = a5 + 0x6DCCu + i * 8u;           /* 0x0B66D8 */
    r->d[0] = rd32(m, a5 + 0x6D6Cu + i * 4u);  /* 0x0B66DE */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 + 0x6DFCu + i); /* 0x0B66E4 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[1] & 0x0Fu); /* 0x0B66EA andi.w #$f */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a5 + 0x6D8Cu + i * 2u); /* 0x0B66EE */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a5 + 0x6D98u + i * 2u); /* 0x0B66F4 */
    push_long(m, r, 0x000B66FEu);              /* 0x0B66FA bsr.w 0x0B676C */
    h_0B676C(m, r);
    push_long(m, r, 0x000B6702u);              /* 0x0B66FE bsr.w 0x0B67B4 */
    h_0B67B4(m, r);
    push_long(m, r, 0x000B6706u);              /* 0x0B6702 bsr.w 0x0B6830 */
    Bb_0B6830(m, r);
    push_long(m, r, 0x000B670Au);              /* 0x0B6706 bsr.w 0x0B67D0 */
    Bb_0B67D0_draw(m, r);
    r->a[7] += 4u;                             /* 0x0B670A rts */
    return 0;
}
