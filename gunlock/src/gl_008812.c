/* ROM 0x008812: enter the one-frame delay through its first yield. */
#include "gl_auto.h"

/* ROM 0x001D58: print inline glyphs and advance the stacked return PC. */
static void inline_text(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = rd32(m, r->a[7]);                         /* 0x001D58 */
    uint8_t ch;
    while ((ch = rd8(m, p++)) != 0) {                      /* 0x001D5A..0x001D5C */
        wr16(m, r->a[0], (r->d[1] & 0xFF00u) | ch);        /* 0x001D5E */
        r->a[0] += 0x80u;                                  /* 0x001D60..0x001D64 */
    }
    r->a[1] = p;
    r->d[0] = (p + 1u) & ~1u;                             /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                             /* 0x001D6E */
    r->a[7] += 4u;                                         /* 0x001D70 */
}

/* ROM 0x001E74: print hexadecimal digits using the stacked counter. */
static void digits(const f3mem_t *m, f3regs_t *r)
{
    uint16_t n;
    do {
        r->d[0] = (r->d[0] << 4) | (r->d[0] >> 28);         /* 0x001E74 */
        unsigned digit = r->d[0] & 15u;                    /* 0x001E76..0x001E78 */
        uint8_t ch = rd8(m, 0x001E90u + digit);            /* 0x001E7C */
        wr16(m, r->a[0], (r->d[1] & 0xFF00u) | ch);        /* 0x001E80 */
        r->a[0] += 0x80u;                                  /* 0x001E82 */
        n = rd16(m, r->a[7]) - 1u;                         /* 0x001E86 */
        wr16(m, r->a[7], n);
    } while ((int16_t)n >= 0);                             /* 0x001E88 */
    r->a[7] += 8u;                                         /* 0x001E8A..0x001E8E */
}

/* ROM 0x001E50: select two digits of D0. */
static void hex_byte(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, r->d[2]);                              /* 0x001E50 */
    push_word(m, r, 1);                                    /* 0x001E52 */
    r->d[0] = (r->d[0] >> 8) | (r->d[0] << 24);            /* 0x001E56 */
    digits(m, r);                                          /* 0x001E58 */
}

/* ROM 0x0055B6: draw the counter and restore the display registers. */
static void counter(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x4600u);                  /* 0x0055B6 */
    r->a[0] = 0x61C680u;                                   /* 0x0055BA */
    r->d[0] = (r->d[0] & ~255u) | rd8(m, r->a[5] - 0x5D9Bu); /* 0x0055C0 */
    push_long(m, r, 0x0055CAu);                            /* 0x0055C4 */
    hex_byte(m, r);
    uint32_t sp = r->a[7];                                 /* 0x0055CA */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[1] = rd32(m, sp + 12u);
    r->a[7] += 16u;
}

/* ROM 0x00559C: draw the label before waiting. */
static void display(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[1]);                              /* 0x00559C */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[1] = set_word(r->d[1], 0x4400u);                  /* 0x0055A0 */
    r->a[0] = 0x61C602u;                                   /* 0x0055A4 */
    push_long(m, r, 0x0055B0u);                            /* 0x0055AA */
    inline_text(m, r);
    counter(m, r);
}

/* ROM 0x008926: update the palette and delay display. */
static int delay_frame(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);                              /* 0x008926 */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x008930u);                            /* 0x00892A */
    if (Gl_005950(m, r) < 0) return -1;
    r->d[0] = 1;                                           /* 0x008930 */
    push_long(m, r, 0x008938u);                            /* 0x008932 */
    display(m, r);
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);             /* 0x0055CE..0x0055D0 */
    push_word(m, r, 1);                                    /* 0x0055D2 */
    push_long(m, r, 0x0055DCu);                            /* 0x0055D6 */
    r->pc = 0x0014F2u;
    return 0;
}

int Gl_008812(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 1;                                           /* 0x008812 */
    push_long(m, r, 0x008818u);                            /* 0x008814 */
    return delay_frame(m, r);
}
