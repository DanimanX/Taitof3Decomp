/* ROM 0x0924D0: wait out timer at (A4), then pick random diagonal velocity (cos/sin at 0x00A65C), reset object (A4), and set (A6) = 0x09251C. */
#include "pb_auto.h"

/* partial 0x000F1E: advance LCG PRNG seed at A5-0x250A (seed = seed * 7 + 5) and return swapped long in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = rd32(m, addr);

    d0 = (uint32_t)((int32_t)d0 * 7) + 5u;
    wr32(m, addr, d0);
    r->d[0] = (d0 << 16) | (d0 >> 16);
    r->a[7] += 4u;
    return 0;
}

int Pb_0924D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd32(m, a4);                      /* 0x0924D0 movem.l (a4), d0 */
    uint32_t d1;
    uint32_t d2;
    uint32_t d3;
    uint32_t d4;
    uint32_t a0;
    uint16_t cnt = (uint16_t)(d0 - 1u);

    d0 = set_word(d0, cnt);
    if (cnt != 0xFFFFu) {                           /* 0x0924D4 dbra d0, $924c4 */
        wr32(m, a4, d0);                            /* 0x0924C4 movem.l d0, (a4) */
        wr32(m, a6, 0x000924D0u);                   /* 0x0924C8 move.l #$924d0, (a6) */
        r->d[0] = d0;
        r->a[7] += 4u;                              /* 0x0924CE rts */
        return 0;
    }

    r->d[0] = d0;
    push_long(m, r, 0x000924DEu);                   /* 0x0924D8 jsr $f1e.l */
    sub_000F1E(m, r);
    d0 = r->d[0];

    d0 = (d0 & 0xFFFFFF00u) | (d0 & 0xC0u);         /* 0x0924DE andi.b #$c0, d0 */
    d2 = (r->d[2] & 0xFFFFFF00u) | (d0 & 0xFFu);    /* 0x0924E2 move.b d0, d2 */
    d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(d2 + 0x20u); /* 0x0924E4 addi.b #$20, d2 */
    d2 = set_word(d2, (uint16_t)(int16_t)(int8_t)d2); /* 0x0924E8 ext.w d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 1)); /* 0x0924EA add.w d2, d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 1)); /* 0x0924EC add.w d2, d2 */
    d3 = set_word(r->d[3], (uint16_t)d2);           /* 0x0924EE move.w d2, d3 */
    d3 = set_word(d3, (uint16_t)(d3 - 0x0100u));    /* 0x0924F0 subi.w #$100, d3 */
    a0 = 0x0000A65Cu;                               /* 0x0924F4 lea.l $a65c.l, a0 */
    d3 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d3); /* 0x0924FA move.l (a0, d3.w), d3 */
    d2 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d2); /* 0x0924FE move.l (a0, d2.w), d2 */
    d0 = 0xFFF00000u;                               /* 0x092502 move.l #$fff00000, d0 */
    d1 = 0x00D00000u;                               /* 0x092508 move.l #$d00000, d1 */
    d4 = 0u;                                        /* 0x09250E moveq #$0, d4 */

    wr32(m, a4 + 0u, d0);                           /* 0x092510 movem.l d0-d4, (a4) */
    wr32(m, a4 + 4u, d1);
    wr32(m, a4 + 8u, d2);
    wr32(m, a4 + 12u, d3);
    wr32(m, a4 + 16u, d4);
    wr32(m, a6, 0x0009251Cu);                       /* 0x092514 move.l #$9251c, (a6) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x09251A rts */
    return 0;
}
