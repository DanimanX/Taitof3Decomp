/* ROM 0x0B52B8: Queue a 0xC8 sound/serial command with 3 words from A0, two zero bytes, and a 2-byte packed decimal arg. */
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

/* ROM 0x0B54F2: Write a byte into the A5 ring buffer and advance its producer index. */
static void queue_byte(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    r->a[0] = a5 - 0x7F02u;                    /* 0x0B54F2 */
    uint16_t index = rd16(m, a5 - 0x7E80u);    /* 0x0B54F6 */
    wr8(m, r->a[0] + (int16_t)index, rd8(m, r->a[7] + 4u)); /* 0x0B54FA */
    ++index;                                   /* 0x0B5500 */
    if (index == 0x80u)                        /* 0x0B5502..0x0B5508 */
        index = 0u;
    r->d[0] = index != rd16(m, a5 - 0x7E7Eu); /* 0x0B550A..0x0B5510 */
    if (r->d[0] != 0u)
        wr16(m, a5 - 0x7E80u, index);          /* 0x0B5514..0x0B5518 */
    r->a[7] += 4u;                             /* 0x0B551A */
}

/* ROM 0x0B551C: Format the two decimal groups into a padded byte string. */
static void format_number(const f3mem_t *m, f3regs_t *r)
{
    link_a6(m, r);                             /* 0x0B551C */
    push_movem(m, r, 0x01BEu);                 /* 0x0B5520: D1-D5/D7/A0 */
    uint32_t value = rd32(m, r->a[6] + 8u);    /* 0x0B5524 */
    uint32_t out = rd32(m, r->a[6] + 12u);     /* 0x0B5528 */
    uint8_t pad = rd8(m, r->a[6] + 17u);       /* 0x0B552C */
    uint16_t width = rd16(m, r->a[6] + 18u);   /* 0x0B5530 */

    uint32_t group = value / 10000u;           /* 0x0B5534 */
    uint32_t low_group = value % 10000u;
    if (group > UINT16_MAX) {
        group = (uint16_t)value;
        low_group = value >> 16;
    }

    uint8_t digits[8];
    uint32_t divisor = 1000u;                  /* 0x0B5538..0x0B5548 */
    for (unsigned i = 0; i < 8u; ++i) {
        if (i == 4u) {
            group = low_group;
            divisor = 1000u;
        }
        digits[i] = (uint8_t)(group / divisor);
        group %= divisor;
        divisor /= 10u;
    }

    unsigned first = 0u;
    while (first < 7u && digits[first] == 0u)  /* 0x0B554A..0x0B5576 */
        ++first;
    int16_t padding = (int16_t)(width - (8u - first)); /* 0x0B5578 */
    while (padding-- > 0)                      /* 0x0B557A..0x0B5584 */
        wr8(m, out++, pad);
    for (unsigned i = first; i < 8u; ++i)      /* 0x0B5586..0x0B55B4 */
        wr8(m, out++, (uint8_t)(digits[i] | 0x30u));
    wr8(m, out, 0u);                           /* 0x0B55B6 */

    r->a[7] += 28u;                            /* 0x0B55BA */
    unlk_a6(m, r);                             /* 0x0B55BE */
    r->a[7] += 4u;                             /* 0x0B55C0 */
}

/* ROM 0x0B5498: Format the argument and queue pairs of digits as packed bytes. */
static void queue_number(const f3mem_t *m, f3regs_t *r)
{
    link_a6(m, r);                             /* 0x0B5498 */
    push_long(m, r, r->d[2]);                  /* 0x0B549C */
    uint16_t count = rd16(m, r->a[6] + 12u);   /* 0x0B54A0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(count << 1)); /* 0x0B54A4 */
    push_word(m, r, (uint16_t)r->d[0]);        /* 0x0B54A6 */
    push_word(m, r, 0x30u);                    /* 0x0B54A8 */
    uint32_t digits = r->a[5] - 0x7E7Cu;
    push_long(m, r, digits);                   /* 0x0B54AC */
    push_long(m, r, rd32(m, r->a[6] + 8u));    /* 0x0B54B0 */
    push_long(m, r, 0x0B54B8u);                /* 0x0B54B4 */
    format_number(m, r);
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
        push_long(m, r, 0x0B54E0u);            /* 0x0B54DC */
        queue_byte(m, r);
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

int Gl_0B52B8(const f3mem_t *m, f3regs_t *r)
{
    link_a6(m, r);                             /* 0x0B52B8 */
    uint8_t cmd = rd8(m, r->a[6] + 8u) | 0xC8u; /* 0x0B52BC..0x0B52C0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
    push_byte(m, r, cmd);                      /* 0x0B52C4 */
    push_long(m, r, 0x000B52CAu);              /* 0x0B52C6 */
    queue_byte(m, r);
    r->a[7] += 2u;                             /* 0x0B52CA */

    static const uint32_t word_rets[3] = {
        0x000B52D8u, 0x000B52E8u, 0x000B52F8u
    };
    for (unsigned i = 0; i < 3u; ++i) {        /* 0x0B52CC..0x0B52F8 */
        r->a[0] = rd32(m, r->a[6] + 10u);
        r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + i * 2u));
        push_byte(m, r, (uint8_t)r->d[0]);
        push_long(m, r, word_rets[i]);
        queue_byte(m, r);
        r->a[7] += 2u;
    }

    static const uint32_t zero_rets[2] = { 0x000B5302u, 0x000B530Cu };
    for (unsigned i = 0; i < 2u; ++i) {        /* 0x0B52FA..0x0B530C */
        r->d[0] &= 0xFFFFFF00u;
        push_byte(m, r, 0u);
        push_long(m, r, zero_rets[i]);
        queue_byte(m, r);
        r->a[7] += 2u;
    }

    r->d[0] = (uint32_t)(int16_t)rd16(m, r->a[6] + 14u); /* 0x0B530E..0x0B5312 */
    push_word(m, r, 2u);                       /* 0x0B5314 */
    push_long(m, r, r->d[0]);                  /* 0x0B5318 */
    push_long(m, r, 0x000B531Eu);              /* 0x0B531A */
    queue_number(m, r);
    r->a[7] += 6u;                             /* 0x0B531E */

    push_byte(m, r, 0xFFu);                    /* 0x0B5320 */
    push_long(m, r, 0x000B5328u);              /* 0x0B5324 */
    queue_byte(m, r);
    r->a[7] += 2u;                             /* 0x0B5328 */

    unlk_a6(m, r);                             /* 0x0B532A */
    r->a[7] += 4u;                             /* 0x0B532C */
    return 0;
}
