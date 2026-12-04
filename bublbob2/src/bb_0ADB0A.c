/* ROM 0x0ADB0A: boss "attack start" state: if the flag at A5+0x6CE9 is set,
 * clear it and arm the 0x0A timer; then step the timer at A4+0x26 (reaching
 * 0x1E0 sets A5+0x6CE8 = 1). On underflow: in a plain round (bytes at
 * A5+0x6A4C == 01 01 01 01) spawn the 0x13B sparkle, set state +0x24 = 0x0A
 * and command D2 = 0x22; otherwise (two-player ending) reload the timer to
 * 0xB4, mark the hazards for removal (0x0C97C8), set A5+0x6CE5 = 0xFF,
 * state +0x24 = 0x35 and set the low 2-bit field 1 of both A5+0x28A and
 * A5+0x28E. */
#include "bb_auto.h"

/* ROM 0x0C97C8: mark the active hazards at A5-0x43B8 (4 x 0x40) for removal
 * (timer +0x36 = 0, +0x31 = 1, bit 7 of +1 set).  D0/A0 are preserved. */
static void h_0C97C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x43B8u;           /* 0x0C97CC */
    int i;

    for (i = 3; i >= 0; i--) {
        if (rd8(m, a0) & 0x80u) {              /* 0x0C97D4-0x0C97D8 */
            wr8(m, a0 + 0x36u, 0u);            /* 0x0C97DA */
            wr8(m, a0 + 0x31u, 1u);            /* 0x0C97DE */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x80u)); /* 0x0C97E4 */
        }
        a0 += 0x40u;                           /* 0x0C97EA */
    }
    r->a[7] += 4u;                             /* 0x0C97F2-0x0C97F6 */
}

/* ROM 0x0AFC24 with (x, y, value) pushed; returns 1 on carry (no sparkle). */
static int sparkle(const f3mem_t *m, f3regs_t *r, uint16_t x, uint16_t y,
                   uint16_t value, uint32_t ret)
{
    push_word(m, r, value);
    push_word(m, r, y);
    push_word(m, r, x);
    push_long(m, r, ret);
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return (r->sr & 1u) ? 1 : 0;
}

int Bb_0ADB0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if (rd8(m, a5 + 0x6CE9u) != 0u) {           /* 0x0ADB0A tst.b ; 0x0ADB0E beq */
        wr8(m, a5 + 0x6CE9u, 0u);               /* 0x0ADB10 */
        wr16(m, a4 + 0x26u, 0x000Au);           /* 0x0ADB14 */
    }
    if (rd16(m, a4 + 0x26u) != 0u) {            /* 0x0ADB1A subq.w ; 0x0ADB1E bcs */
        wr16(m, a4 + 0x26u, (uint16_t)(rd16(m, a4 + 0x26u) - 1u));
        if (rd16(m, a4 + 0x26u) == 0x01E0u)     /* 0x0ADB20-0x0ADB26 */
            wr8(m, a5 + 0x6CE8u, 1u);           /* 0x0ADB28 */
        r->a[7] += 4u;                          /* 0x0ADB2E rts */
        return 0;
    }
    wr16(m, a4 + 0x26u, 0xFFFFu);               /* 0x0ADB1A subq.w on 0 */
    if (rd32(m, a5 + 0x6A4Cu) == 0x01010101u) { /* 0x0ADB30-0x0ADB38 */
        int fail = sparkle(m, r, rd16(m, a4 + 0x0Au), rd16(m, a4 + 6u),
                           0x013Bu, 0x000ADB4Cu); /* 0x0ADB3A-0x0ADB46 */
        if (fail < 0)
            return -1;
        wr8(m, a4 + 0x24u, 0x0Au);              /* 0x0ADB50 */
        wr8(m, a5 + 0x6CE6u, 0u);               /* 0x0ADB56 */
        wr8(m, a5 + 0x6CE4u, 0u);               /* 0x0ADB5A */
        r->d[2] = set_word(r->d[2], 0x0022u);   /* 0x0ADB5E move.w #$22,d2 */
        push_long(m, r, 0x000ADB66u);           /* 0x0ADB62 bsr.w 0x0ABE70 */
        if (Bb_0ABE70(m, r) < 0)
            return -1;
        r->a[7] += 4u;                          /* 0x0ADB66 rts */
        return 0;
    }
    wr16(m, a4 + 0x26u, 0x00B4u);               /* 0x0ADB68 */
    push_long(m, r, 0x000ADB74u);               /* 0x0ADB6E jsr 0x0C97C8 */
    h_0C97C8(m, r);
    wr8(m, a5 + 0x6CE5u, 0xFFu);                /* 0x0ADB74 st.b */
    wr8(m, a4 + 0x24u, 0x35u);                  /* 0x0ADB78 */
    r->d[2] = 1u;                               /* 0x0ADB7E moveq #1,d2 */
    r->d[5] = set_word(r->d[5], 0u);            /* 0x0ADB80 clr.w d5 */
    wr8(m, a5 + 0x28Au, (uint8_t)((rd8(m, a5 + 0x28Au) & 0x3Fu) | 0x40u)); /* 0x0ADB82 bfins */
    r->d[5] = set_word(r->d[5], 1u);            /* 0x0ADB8A move.w #1,d5 */
    wr8(m, a5 + 0x28Eu, (uint8_t)((rd8(m, a5 + 0x28Eu) & 0x3Fu) | 0x40u)); /* 0x0ADB8E bfins */
    r->a[7] += 4u;                              /* 0x0ADB96 rts */
    return 0;
}
