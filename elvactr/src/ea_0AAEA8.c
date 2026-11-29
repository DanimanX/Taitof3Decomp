/* ROM 0x0AAEA8: arm the 16x16 hit box at A5-0xAE4 from the object pointer at
 * 0x402494 and let the active-cell sweep stamp the cells it overlaps. */
#include "ea_auto.h"

static int ea_h_0A66FE(const f3mem_t *m, f3regs_t *r);
static int ea_h_0A6854(const f3mem_t *m, f3regs_t *r);
static int ea_h_0A6ACE(const f3mem_t *m, f3regs_t *r);
static void ea_h_0A6870(const f3mem_t *m, uint32_t a0, uint32_t a5,
                        uint16_t d0, uint16_t d1, uint16_t d2, uint16_t d3,
                        uint16_t d5);

int Ea_0AAEA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint16_t w1, w2;

    /* 0x0AAEA8 move.l $4(a4),d0 ; 0x0AAEAC beq.b 0x0AAF06 (rts) */
    if (rd32(m, a4 + 0x04u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }
    r->d[0] = rd32(m, a4 + 0x04u);
    r->a[0] = r->d[0];                              /* 0x0AAEAE movea.l d0,a0 */

    /* 0x0AAEB0..0x0AAEC2: box = (x-16..x+4, y-32..y+4) before the offsets */
    wr16(m, a5 - 0x0AE4u, 0xFFF4u);
    wr16(m, a5 - 0x0AE2u, 0x0004u);
    wr16(m, a5 - 0x0AE0u, 0xFFE4u);
    wr16(m, a5 - 0x0ADEu, 0x0004u);

    /* 0x0AAEC8..0x0AAED4: shift the x range by the word at 0x4024D6 */
    w1 = rd16(m, a4 + 0x46u);
    r->d[0] = set_word(r->d[0], w1);
    wr16(m, a5 - 0x0ADCu, w1);
    wr16(m, a5 - 0x0AE4u, (uint16_t)(rd16(m, a5 - 0x0AE4u) + w1));
    wr16(m, a5 - 0x0AE2u, (uint16_t)(rd16(m, a5 - 0x0AE2u) + w1));

    /* 0x0AAED8..0x0AAEE4: shift the y range by the word at 0x4024DA */
    w2 = rd16(m, a4 + 0x4Au);
    r->d[0] = set_word(r->d[0], w2);
    wr16(m, a5 - 0x0ADAu, w2);
    wr16(m, a5 - 0x0AE0u, (uint16_t)(rd16(m, a5 - 0x0AE0u) + w2));
    wr16(m, a5 - 0x0ADEu, (uint16_t)(rd16(m, a5 - 0x0ADEu) + w2));

    /* 0x0AAEE8 clr.w -$ad8(a5) ; 0x0AAEEC bset.b #1,-$ad8(a5) */
    wr16(m, a5 - 0x0AD8u, 0u);
    wr8(m, a5 - 0x0AD8u, (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x02u));

    /* 0x0AAEF2 btst.b #3,$10(a0) ; 0x0AAEF8 beq.b 0x0AAF00 */
    if (rd8(m, r->a[0] + 0x10u) & 0x08u)
        wr8(m, a5 - 0x0AD8u, (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x04u)); /* 0x0AAEFA */

    /* 0x0AAF00 jsr 0x0A66FE ; 0x0AAF06 rts */
    push_long(m, r, 0x0AAF06u);
    ea_h_0A66FE(m, r);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0A66FE: load the box into D0-D4 and the flags into D5, then run the
 * cell sweep (0x0A6854) and, for flag bit 0, the second sweep (0x0A6ACE).
 * D2-D5/D7 are preserved; D0/D1 low words keep the box values; A0 ends at
 * the sweep's dump pointer. */
static int ea_h_0A66FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t d5 = r->d[5], d7 = r->d[7];

    /* 0x0A66FE movem.l d2-d5/d7,-(a7): highest register first */
    push_long(m, r, d7);
    push_long(m, r, d5);
    push_long(m, r, d4);
    push_long(m, r, d3);
    push_long(m, r, d2);

    /* 0x0A6702..0x0A6716 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x0AE4u));
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x0AE0u));
    r->d[2] = set_word(r->d[2], rd16(m, a5 - 0x0AE2u));
    r->d[3] = set_word(r->d[3], rd16(m, a5 - 0x0ADEu));
    r->d[4] = set_word(r->d[4], rd16(m, a5 - 0x0ADCu));
    r->d[5] = set_word(r->d[5], 0u);

    /* 0x0A6718..0x0A672C: D5 = 0x10 for bit 0, 0x40 for bit 1 */
    if (rd8(m, a5 - 0x0AD8u) & 0x01u)
        r->d[5] |= 0x0010u;
    if (rd8(m, a5 - 0x0AD8u) & 0x02u)
        r->d[5] |= 0x0040u;

    /* 0x0A6730 bsr.w 0x0A6854 */
    push_long(m, r, 0x0A6734u);
    ea_h_0A6854(m, r);

    /* 0x0A6734 btst.b #0,-$ad8(a5) ; 0x0A673A beq.b 0x0A6740 */
    if (rd8(m, a5 - 0x0AD8u) & 0x01u) {
        push_long(m, r, 0x0A6740u);
        ea_h_0A6ACE(m, r);
    }

    /* 0x0A6740 movem.l (a7)+,d2-d5/d7 ; 0x0A6744 rts */
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[7] = d7;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x0A6854: sweep the 0x60 active-cell records at A5-0x1568 (24 bytes
 * each), stamping the ones flagged at +0x13 that overlap the box. Leaves A0
 * one past the last record and D7.w = -1 (both restored by the caller's
 * MOVEM). */
static int ea_h_0A6854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];
    uint16_t d5 = (uint16_t)r->d[5];
    uint16_t n = 0x5Fu;

    r->a[0] = a5 - 0x1568u;                         /* 0x0A6854 lea */
    for (;;) {
        if (rd8(m, r->a[0] + 0x13u) != 0u)          /* 0x0A685A tst.b $13(a0) */
            ea_h_0A6870(m, r->a[0], a5, d0, d1, d2, d3, d5);
        r->a[0] += 0x18u;                           /* 0x0A6866 lea $18(a0),a0 */
        if (n-- == 0u)                              /* 0x0A686A dbra d7 */
            break;
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[7] += 4u;                                  /* 0x0A686E rts */
    return 0;
}

/* ROM 0x0A6ACE: sweep the 0x10 records at A5-0xA6A (32 bytes each); an
 * allocated record whose point (+4/+8) is inside the box gets +0xE = -1.
 * Not reached from 0x0AAEA8 (flag bit 0 is cleared at 0x0AAEE8), kept for
 * the other callers of 0x0A66FE. */
static int ea_h_0A6ACE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t xl = (int16_t)rd16(m, a5 - 0x0AE4u);
    int16_t xh = (int16_t)rd16(m, a5 - 0x0AE2u);
    int16_t yl = (int16_t)rd16(m, a5 - 0x0AE0u);
    int16_t yh = (int16_t)rd16(m, a5 - 0x0ADEu);
    uint16_t n = 0x0Fu;

    r->a[0] = a5 - 0x0A6Au;                         /* 0x0A6ACE lea -$a6a(a5),a0 */
    for (;;) {
        if (rd32(m, r->a[0]) != 0u) {               /* 0x0A6AD6 tst.l (a0) */
            int16_t x = (int16_t)rd16(m, r->a[0] + 0x04u); /* 0x0A6ADA */
            int16_t y = (int16_t)rd16(m, r->a[0] + 0x08u); /* 0x0A6ADE */
            r->d[0] = set_word(r->d[0], (uint16_t)x);
            r->d[1] = set_word(r->d[1], (uint16_t)y);
            /* 0x0A6AE2..0x0A6AF0: both CMP2 bounds tests must stay in range */
            if (x >= xl && x <= xh && y >= yl && y <= yh)
                wr16(m, r->a[0] + 0x0Eu, 0xFFFFu);  /* 0x0A6AF2 */
        }
        r->a[0] += 0x20u;                           /* 0x0A6AF8 lea $20(a0),a0 */
        if (n-- == 0u)                              /* 0x0A6AFC dbra d7 */
            break;
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[7] += 4u;                                  /* 0x0A6B00 rts */
    return 0;
}

/* ROM 0x0A6870: test one cell against two box variants (x/y at +0..+7 and
 * +8..+0xF); on overlap stamp byte +0x10 with D5's low byte and set bit 3
 * when A5-0xAD8 bit 2 is set. The bset/bclr pair before the move.b is
 * overwritten, so only the move.b and the conditional bset matter. */
static void ea_h_0A6870(const f3mem_t *m, uint32_t a0, uint32_t a5,
                        uint16_t d0, uint16_t d1, uint16_t d2, uint16_t d3,
                        uint16_t d5)
{
    uint8_t b;

    /* 0x0A6870 cmp.w $2(a0),d0 ; bgt ; cmp.w $6(a0),d1 ; bgt ;
     * 0x0A687C cmp.w (a0),d2 ; blt ; cmp.w $4(a0),d3 ; blt */
    if ((int16_t)d0 <= (int16_t)rd16(m, a0 + 0x02u) &&
        (int16_t)d1 <= (int16_t)rd16(m, a0 + 0x06u) &&
        (int16_t)d2 >= (int16_t)rd16(m, a0 + 0x00u) &&
        (int16_t)d3 >= (int16_t)rd16(m, a0 + 0x04u)) {
        b = (uint8_t)d5;                            /* 0x0A6898 move.b d5,$10(a0) */
        wr8(m, a0 + 0x10u, b);
        if (rd8(m, a5 - 0x0AD8u) & 0x04u)           /* 0x0A689C btst.b #2 */
            wr8(m, a0 + 0x10u, (uint8_t)(b | 0x08u)); /* 0x0A68A4 bset.b #3 */
        return;
    }

    /* 0x0A68AC..0x0A68C2: second variant, offsets 0xA/0xE and 0x8/0xC */
    if ((int16_t)d0 <= (int16_t)rd16(m, a0 + 0x0Au) &&
        (int16_t)d1 <= (int16_t)rd16(m, a0 + 0x0Eu) &&
        (int16_t)d2 >= (int16_t)rd16(m, a0 + 0x08u) &&
        (int16_t)d3 >= (int16_t)rd16(m, a0 + 0x0Cu)) {
        b = (uint8_t)d5;                            /* 0x0A68D6 move.b d5,$10(a0) */
        wr8(m, a0 + 0x10u, b);
        if (rd8(m, a5 - 0x0AD8u) & 0x04u)           /* 0x0A68DA btst.b #2 */
            wr8(m, a0 + 0x10u, (uint8_t)(b | 0x08u)); /* 0x0A68E2 bset.b #3 */
    }
}
