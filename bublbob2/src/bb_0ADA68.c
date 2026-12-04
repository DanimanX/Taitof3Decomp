/* ROM 0x0ADA68: burst state: count the byte timer at A4+0x26 down; when it
 * runs out reload it to 0x40, spawn one sparkle per pass (index +0x27 & 3
 * selects the column flag table A5+0x6A4C), store the sparkle's D0 at its
 * +0x2C, and after 4 sparkles set timer 0x258 and state +0x24 = 0x37. */
#include "bb_auto.h"

/* 0x0AFC24 with (x, y, value) pushed; returns 1 on carry (no free sparkle). */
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

int Bb_0ADA68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if (rd8(m, a4 + 0x26u) != 0u) {             /* 0x0ADA68 subq.b ; 0x0ADA6C bcc */
        wr8(m, a4 + 0x26u, (uint8_t)(rd8(m, a4 + 0x26u) - 1u));
        r->a[7] += 4u;                          /* 0x0ADAAC rts */
        return 0;
    }
    wr8(m, a4 + 0x26u, 0x40u);                  /* 0x0ADA6E */
    r->d[0] = set_word(r->d[0], rd8(m, a4 + 0x27u));          /* 0x0ADA74 move.b */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));    /* 0x0ADA78 andi.w */
    if (rd8(m, a5 + 0x6A4Cu + (r->d[0] & 3u)) != 0u) {        /* 0x0ADA7C */
        int fail = sparkle(m, r, rd16(m, a4 + 0x0Au), rd16(m, a4 + 6u),
                           0x013Cu, 0x000ADA96u);             /* 0x0ADA84-0x0ADA90 */
        if (fail < 0)
            return -1;
        if (!fail)                              /* 0x0ADA9A bcs */
            wr16(m, r->a[3] + 0x2Cu, (uint16_t)r->d[0]); /* 0x0ADA9C move.w d0,$2c(a3) */
    }
    {
        uint8_t n = (uint8_t)(rd8(m, a4 + 0x27u) + 1u);       /* 0x0ADAA0 addq.b */
        wr8(m, a4 + 0x27u, n);
        if ((int8_t)n < 4) {                    /* 0x0ADAA4-0x0ADAAA bge */
            r->a[7] += 4u;                      /* 0x0ADAAC rts */
            return 0;
        }
    }
    wr16(m, a4 + 0x26u, 0x0258u);               /* 0x0ADAAE */
    wr8(m, a4 + 0x24u, 0x37u);                  /* 0x0ADAB4 */
    r->a[7] += 4u;                              /* 0x0ADABA rts */
    return 0;
}
