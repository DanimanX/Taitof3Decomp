/* ROM 0x007F00: Display and adjust the diagnostic selection or clear the screen on exit. */
#include "gl_auto.h"

/* ROM 0x001E5A: select one hexadecimal digit. */
static void print_digit(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, r->d[2]);                           /* 0x001E5A */
    push_word(m, r, 0);                                 /* 0x001E5C */
    /* ROM 0x001E74: the first ROL cancels ROR at 0x001E60, 0x001E62. */
    unsigned digit = r->d[0] & 15u;                     /* 0x001E76, 0x001E78 */
    r->d[1] = (r->d[1] & ~255u) | rd8(m, 0x1E90u + digit); /* 0x001E7C */
    wr16(m, r->a[0], r->d[1]);                         /* 0x001E80 */
    r->a[0] += 128u;                                    /* 0x001E82 */
    wr16(m, r->a[7], 0xFFFFu);                         /* 0x001E86, 0x001E88 */
    r->a[7] += 8u;                                      /* 0x001E8A, 0x001E8C, 0x001E8E */
}

/* ROM 0x00273A: clear the text plane. */
static void clear_text(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x61C000u;                                /* 0x00273A */
    r->d[1] = 0x2000u;                                  /* 0x002740, 0x002746 */
    /* ROM 0x002914: zero a byte range in words. */
    r->d[0] &= 0xFFFF0000u;                             /* 0x002914 */
    for (unsigned i = r->d[1] >> 1; i; --i) {           /* 0x002916, 0x002918, 0x00291C */
        wr16(m, r->a[0], 0);                            /* 0x00291A */
        r->a[0] += 2u;
    }
    r->d[1] = 0xFFFFu;
    r->a[7] += 4u;                                      /* 0x002920 */
}

int Gl_007F00(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t base = r->a[5], value = base - 0x5CECu;
    r->d[0] = (r->d[0] & ~255u) | rd8(m, value + 1u);  /* 0x007F00, 0x007F02 */
    push_long(m, r, 0x7F0Cu);                           /* 0x007F06 */
    print_digit(m, r);
    uint8_t input = rd8(m, base - 0x7F64u);             /* 0x007F0C */
    r->d[0] = (r->d[0] & ~255u) | input;
    uint8_t exit_key = ~input & 0x90u;                  /* 0x007F10, 0x007F12, 0x007F14 */
    r->d[1] = (r->d[1] & ~255u) | exit_key;
    if (exit_key) {                                     /* 0x007F18 */
        push_long(m, r, 0x7F4Cu);                       /* 0x007F46 */
        clear_text(m, r);
        wr8(m, base - 0x5CE0u, 0);                     /* 0x007F4C */
        wr16(m, base - 0x5D9Cu, 9);                    /* 0x007F50 */
        r->pc = 0x7F56u;                               /* capture stops before RTS */
        return 0;
    }
    if (!(input & 4u)) {                                /* 0x007F1A, 0x007F1E */
        uint16_t v = rd16(m, value) - 1u;               /* 0x007F20 */
        wr16(m, value, v ? v : 7u);                     /* 0x007F24, 0x007F26 */
    }
    if (!(input & 8u)) {                                /* 0x007F2C, 0x007F30 */
        uint16_t v = rd16(m, value) + 1u;               /* 0x007F32 */
        wr16(m, value, v <= 7u ? v : 1u);               /* 0x007F36, 0x007F3C, 0x007F3E */
    }
    r->pc = 0x7EE0u;                                    /* 0x007F44 */
    return 0;
}
