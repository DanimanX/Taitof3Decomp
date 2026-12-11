/* ROM 0x007A26: draw the first player's additional coin requirement. */
#include "gl_auto.h"

/* ROM 0x001D58: draw the inline string and advance its return address. */
static void draw_inline(const f3mem_t *m, f3regs_t *r, uint32_t start)
{
    push_long(m, r, start);
    r->a[1] = rd32(m, r->a[7]);                        /* 0x001D58 */
    uint8_t glyph;
    while ((glyph = rd8(m, r->a[1]++)) != 0u) {        /* 0x001D5A, 0x001D5C, 0x001D64 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        wr16(m, r->a[0], (uint16_t)r->d[1]);           /* 0x001D5E */
        r->a[0] += 0x80u;                              /* 0x001D60 */
    }
    r->d[1] &= 0xFFFFFF00u;                             /* 0x001D5A */
    r->d[0] = (r->a[1] + 1u) & ~1u;                    /* 0x001D66, 0x001D68, 0x001D6A */
    wr32(m, r->a[7], r->d[0]);                          /* 0x001D6E */
    r->a[7] += 4u;                                      /* 0x001D70 */
}

/* ROM 0x001E5A: draw the low hexadecimal digit. */
static void draw_digit(const f3mem_t *m, f3regs_t *r, uint32_t return_pc)
{
    push_long(m, r, return_pc);
    push_word(m, r, (uint16_t)r->d[2]);                 /* 0x001E5A */
    push_word(m, r, 0u);                               /* 0x001E5C */
    uint8_t glyph = rd8(m, 0x001E90u + (r->d[0] & 15u)); /* 0x001E60, 0x001E62, 0x001E74–0x001E7C */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
    wr16(m, r->a[0], (uint16_t)r->d[1]);               /* 0x001E80 */
    r->a[0] += 0x80u;                                  /* 0x001E82 */
    wr16(m, r->a[7], 0xFFFFu);                         /* 0x001E86, 0x001E88 */
    r->a[7] += 2u;                                      /* 0x001E8A */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));     /* 0x001E8C */
    r->a[7] += 6u;                                      /* 0x001E8C, 0x001E8E */
}

/* ROM 0x007AEC: draw the start or continue suffix for the first player. */
static void draw_prompt_suffix(const f3mem_t *m, f3regs_t *r)
{
    if ((uint8_t)r->d[0] != 0u)                        /* 0x007AEC, 0x007AEE */
        draw_inline(m, r, 0x007AF6u);                   /* 0x007AF0 */
    else
        draw_inline(m, r, 0x007B0Cu);                   /* 0x007B06 */
    r->a[7] += 4u;                                      /* 0x007B04, 0x007B1A */
}

int Gl_007A26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    if (rd16(m, base - 0x5D9Cu) == 0u) {              /* 0x007A26, 0x007A2A */
        uint16_t coins = 0u;
        if ((uint8_t)r->d[0] != 0u)                    /* 0x007A2E, 0x007A30 */
            coins = rd16(m, base - 0x5D90u);           /* 0x007A32 */
        if (coins == 0u)                              /* 0x007A36 */
            coins = rd16(m, base - 0x5D94u);           /* 0x007A38 */
        coins -= rd16(m, base - 0x5D78u);               /* 0x007A3C */
        r->d[2] = set_word(r->d[2], coins);
        if ((int16_t)coins > 0) {                      /* 0x007A40, 0x007A44 */
            draw_inline(m, r, 0x007A4Cu);               /* 0x007A46 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)coins; /* 0x007A52 */
            draw_digit(m, r, 0x007A5Au);                /* 0x007A54 */
            r->d[2] = set_word(r->d[2], --coins);       /* 0x007A5A */
            if (coins == 0u)                            /* 0x007A5C */
                draw_inline(m, r, 0x007A64u);           /* 0x007A5E */
            else
                draw_inline(m, r, 0x007A74u);           /* 0x007A6E */
            r->a[7] += 4u;                              /* 0x007A6C, 0x007A7C */
            return 0;
        }
    }
    if (r->a[2] != 0x0079FEu)                          /* 0x007A2C */
        return -1;
    r->a[0] = 0x61C048u;                               /* 0x0079FE */
    draw_inline(m, r, 0x007A0Au);                       /* 0x007A04 */
    r->a[0] = 0x61C046u;                               /* 0x007A18 */
    r->d[0] = set_word(r->d[0], rd16(m, base - 0x5D1Au)); /* 0x007A1E */
    draw_prompt_suffix(m, r);                           /* 0x007A22 */
    return 0;
}
