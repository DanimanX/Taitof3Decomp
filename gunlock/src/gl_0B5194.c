/* ROM 0x0B5194: queue a sound command (cmd | 0xA0) with a two-byte packed decimal argument. */
#include "gl_auto.h"

static void push_byte(const f3mem_t *m, f3regs_t *r, uint8_t value)
{
    r->a[7] -= 2u;
    wr8(m, r->a[7], value);
}

static void link_a6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
}

static void unlk_a6(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] = r->a[6] + 4u;
    r->a[6] = rd32(m, r->a[6]);
}

/* ROM 0x0B54F2: write a byte into the sound ring and advance its producer index. */
static void sGl_0B54F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t index = rd16(m, a5 - 0x7E80u);    /* 0x0B54F6 */
    r->a[0] = a5 - 0x7F02u;                    /* 0x0B54F2 */
    wr8(m, r->a[0] + (int16_t)index, rd8(m, r->a[7] + 4u)); /* 0x0B54FA */
    ++index;                                   /* 0x0B5500 */
    if (index == 0x80u)                        /* 0x0B5502..0x0B5508 (no capture reaches it yet, not counted) */
        index = 0u;
    r->d[0] = index != rd16(m, a5 - 0x7E7Eu);  /* 0x0B550A..0x0B5510 */
    if (r->d[0] != 0u)
        wr16(m, a5 - 0x7E80u, index);          /* 0x0B5514..0x0B5518 */
    r->a[7] += 4u;                             /* 0x0B551A */
}

/* ROM 0x0B551C: format the two decimal groups into a padded byte string. */
static void sGl_0B551C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t value, out, group, low_group, divisor;
    uint16_t width;
    uint8_t pad;
    uint8_t digits[8];
    unsigned i, first;
    int16_t padding;

    link_a6(m, r);                             /* 0x0B551C */
    push_movem(m, r, 0x01BEu);                 /* 0x0B5520: D1-D5/D7/A0 */
    value = rd32(m, r->a[6] + 8u);             /* 0x0B5524 */
    out = rd32(m, r->a[6] + 12u);              /* 0x0B5528 */
    pad = rd8(m, r->a[6] + 17u);               /* 0x0B552C */
    width = rd16(m, r->a[6] + 18u);            /* 0x0B5530 */

    group = value / 10000u;                    /* 0x0B5534 */
    low_group = value % 10000u;
    if (group > UINT16_MAX) {
        group = (uint16_t)value;
        low_group = value >> 16;
    }

    divisor = 1000u;                           /* 0x0B5538..0x0B5548 */
    for (i = 0u; i < 8u; ++i) {
        if (i == 4u) {
            group = low_group;
            divisor = 1000u;
        }
        digits[i] = (uint8_t)(group / divisor);
        group %= divisor;
        divisor /= 10u;
    }

    first = 0u;
    while (first < 7u && digits[first] == 0u)  /* 0x0B554A..0x0B5576 */
        ++first;
    padding = (int16_t)(width - (8u - first)); /* 0x0B5578 */
    while (padding-- > 0)                      /* 0x0B557A..0x0B5584 */
        wr8(m, out++, pad);
    for (i = first; i < 8u; ++i)               /* 0x0B5586..0x0B55B4 */
        wr8(m, out++, (uint8_t)(digits[i] | 0x30u));
    wr8(m, out, 0u);                           /* 0x0B55B6 */

    r->a[7] += 28u;                            /* 0x0B55BA */
    unlk_a6(m, r);                             /* 0x0B55BE */
    r->a[7] += 4u;                             /* 0x0B55C0 */
}

/* ROM 0x0B5498: format the argument and queue pairs of digits as packed bytes. */
static void sGl_0B5498(const f3mem_t *m, f3regs_t *r)
{
    uint16_t count;
    uint32_t digits;

    link_a6(m, r);                             /* 0x0B5498 */
    push_long(m, r, r->d[2]);                  /* 0x0B549C */
    count = rd16(m, r->a[6] + 12u);            /* 0x0B54A0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(count << 1)); /* 0x0B54A4 */
    push_word(m, r, (uint16_t)r->d[0]);        /* 0x0B54A6 */
    push_word(m, r, 0x30u);                   /* 0x0B54A8 */
    digits = r->a[5] - 0x7E7Cu;
    push_long(m, r, digits);                  /* 0x0B54AC */
    push_long(m, r, rd32(m, r->a[6] + 8u));   /* 0x0B54B0 */
    push_long(m, r, 0x000B54B8u);             /* 0x0B54B4 */
    sGl_0B551C(m, r);
    r->a[7] += 12u;                            /* 0x0B54B8 */
    r->a[0] = digits;                          /* 0x0B54BC */
    r->d[2] = set_word(r->d[2], (uint16_t)(count - 1u)); /* 0x0B54C0..0x0B54C4 */
    do {
        uint8_t high = (uint8_t)(rd8(m, r->a[0]++) - 0x30u); /* 0x0B54C6..0x0B54CC */
        uint8_t low = (uint8_t)(rd8(m, r->a[0]++) - 0x30u);  /* 0x0B54CE..0x0B54D0 */
        uint8_t packed = (uint8_t)((high << 4) | low);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | packed; /* 0x0B54D4 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | low;
        push_long(m, r, r->a[0]);              /* 0x0B54D6 */
        push_byte(m, r, packed);               /* 0x0B54DA */
        push_long(m, r, 0x000B54E0u);          /* 0x0B54DC */
        sGl_0B54F2(m, r);
        r->a[7] += 2u;                         /* 0x0B54E0 */
        r->a[0] = rd32(m, r->a[7]);            /* 0x0B54E2 */
        r->a[7] += 4u;
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u)); /* 0x0B54E6 */
    } while ((uint16_t)r->d[2] != 0xFFFFu);
    r->d[2] = rd32(m, r->a[7]);                /* 0x0B54EA */
    r->a[7] += 4u;
    unlk_a6(m, r);                             /* 0x0B54EE */
    r->a[7] += 4u;                             /* 0x0B54F0 */
}

int Gl_0B5194(const f3mem_t *m, f3regs_t *r)
{
    uint8_t command;

    link_a6(m, r);                             /* 0x0B5194 */
    command = (uint8_t)(rd8(m, r->a[6] + 8u) | 0xA0u); /* 0x0B5198..0x0B519C */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | command;
    push_byte(m, r, command);                 /* 0x0B51A0 */
    push_long(m, r, 0x000B51A6u);             /* 0x0B51A2 */
    sGl_0B54F2(m, r);
    r->a[7] += 2u;                             /* 0x0B51A6 */
    r->d[0] = (uint32_t)(int16_t)rd16(m, r->a[6] + 10u); /* 0x0B51A8..0x0B51AC */
    push_word(m, r, 2u);                       /* 0x0B51AE */
    push_long(m, r, r->d[0]);                  /* 0x0B51B2 */
    push_long(m, r, 0x000B51B8u);              /* 0x0B51B4 */
    sGl_0B5498(m, r);
    r->a[7] += 6u;                             /* 0x0B51B8 */
    push_byte(m, r, 0xFFu);                    /* 0x0B51BA */
    push_long(m, r, 0x000B51C2u);              /* 0x0B51BE */
    sGl_0B54F2(m, r);
    r->a[7] += 2u;                             /* 0x0B51C2 */
    unlk_a6(m, r);                             /* 0x0B51C4 */
    r->a[7] += 4u;                             /* 0x0B51C6 */
    return 0;
}
