/* ROM 0x007A7E: draw the second player's additional coin requirement. */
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

int Gl_007A7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    if (rd16(m, base - 0x5D9Cu) == 0u) {              /* 0x007A7E, 0x007A82 */
        uint16_t coins = 0u;
        if ((uint8_t)r->d[0] != 0u)                    /* 0x007A86, 0x007A88 */
            coins = rd16(m, base - 0x5D90u);           /* 0x007A8A */
        if (coins == 0u)                              /* 0x007A8E */
            coins = rd16(m, base - 0x5D94u);           /* 0x007A90 */
        coins -= rd16(m, base - 0x5D78u);               /* 0x007A94 */
        r->d[2] = set_word(r->d[2], coins);
        if ((int16_t)coins > 0) {                      /* 0x007A98, 0x007A9C */
            if (coins == 1u) {                         /* 0x007A9E, 0x007AA2 */
                draw_inline(m, r, 0x007AAAu);           /* 0x007AA4 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)coins; /* 0x007AB2 */
                draw_digit(m, r, 0x007ABAu);            /* 0x007AB4 */
                draw_inline(m, r, 0x007AC0u);           /* 0x007ABA */
            } else {
                draw_inline(m, r, 0x007ACEu);           /* 0x007AC8 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)coins; /* 0x007AD4 */
                draw_digit(m, r, 0x007ADCu);            /* 0x007AD6 */
                draw_inline(m, r, 0x007AE2u);           /* 0x007ADC */
            }
            r->a[7] += 4u;                              /* 0x007AC6, 0x007AEA */
            return 0;
        }
    }
    if (r->a[2] != 0x007C9Eu)                          /* 0x007A84 */
        return -1;
    r->a[0] = 0x61C848u;                               /* 0x007C9E */
    draw_inline(m, r, 0x007CAAu);                       /* 0x007CA4 */
    r->a[0] = 0x61C846u;                               /* 0x007CB8 */
    r->d[0] = set_word(r->d[0], rd16(m, base - 0x5D18u)); /* 0x007CBE */
    /* 0x007CC2: tail branch to the second player's prompt suffix. */
    if ((uint8_t)r->d[0] != 0u)                        /* 0x007B1C, 0x007B1E */
        draw_inline(m, r, 0x007B26u);                   /* 0x007B20 */
    else
        draw_inline(m, r, 0x007B3Cu);                   /* 0x007B36 */
    r->a[7] += 4u;                                      /* 0x007B34, 0x007B4A */
    return 0;
}
