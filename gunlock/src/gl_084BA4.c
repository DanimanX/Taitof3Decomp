/* ROM 0x084BA4: Write sprite records for active projectile segments. */
#include "gl_auto.h"

static uint32_t packed_divide(uint32_t dividend_bits, uint16_t divisor_bits)
{
    int64_t dividend = (int32_t)dividend_bits;
    int32_t divisor = (int16_t)divisor_bits;
    if (divisor == 0)
        return dividend_bits;
    int64_t quotient = dividend / divisor;
    if (quotient < INT16_MIN || quotient > INT16_MAX)
        return dividend_bits;
    return ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
}

int Gl_084BA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t segment = a4 + 0x70u;

    r->a[1] = rd32(m, a5 + 0x6204u) + 0x100u; /* 0x084BA4, 0x084BA8 */
    r->d[4] = set_word(r->d[4], rd16(m, 0x0CD35Eu)); /* 0x084BAC */
    r->d[5] = set_word(r->d[5], 0xE0u);          /* 0x084BB2 */
    if ((int8_t)rd8(m, a4 + 0x41u) >= 0)        /* 0x084BB6, 0x084BBA */
        r->d[5] = set_word(r->d[5], 0xA0u);      /* 0x084BBC (no capture reaches it yet, not counted) */
    r->d[6] = rd32(m, a5 - 0x2968u);             /* 0x084BC0 */
    r->a[3] = segment;                          /* 0x084BC4 */
    r->d[7] = 15u;                              /* 0x084BC8 */

    do {
        if (rd16(m, segment) != 0u &&           /* 0x084BCA, 0x084BCC */
            r->a[0] > r->a[1]) {                /* 0x084BD0, 0x084BD2 */
            uint8_t angle = rd8(m, segment + 2u); /* 0x084BD6, 0x084BD8 */
            uint32_t tile = ((uint8_t)(angle + 4u)) >> 3; /* 0x084BDC, 0x084BE0 */
            uint32_t tile_entry = 0x084C90u + 4u * tile; /* 0x084BE2 */

            r->d[3] = set_word(r->d[3], rd16(m, tile_entry));      /* 0x084BE8 */
            r->a[2] = tile_entry + 2u;
            r->d[2] = set_word(r->d[2], rd16(m, r->a[2]));        /* 0x084BEA */
            r->a[0] -= 8u;                                       /* 0x084BEC */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) |
                      (uint8_t)(r->d[2] + r->d[5]);              /* 0x084BEE */
            wr16(m, r->a[0], (uint16_t)r->d[2]);                   /* 0x084BF0 */

            uint32_t x = rd32(m, segment + 4u);                  /* 0x084BF2 */
            if (x + 0x10000u > 0x20000u)                         /* 0x084BF6, 0x084BF8, 0x084BFE, 0x084C04 */
                wr16(m, segment, 0);                             /* 0x084C06 (no capture reaches it yet, not counted) */
            uint32_t depth = rd32(m, segment + 0xCu);             /* 0x084C0A, 0x084C22 */
            uint16_t divisor = (uint16_t)(((int32_t)depth >> 8) + 0x100); /* 0x084C0E, 0x084C10, 0x084C26, 0x084C28 */
            uint32_t projected_x = packed_divide(x - r->d[6], divisor); /* 0x084C08, 0x084C14 */
            uint16_t screen_x = (uint16_t)(projected_x - 8u) & 0xFFFu; /* 0x084C16, 0x084C18 */
            r->a[0] -= 2u;
            wr16(m, r->a[0], screen_x);                          /* 0x084C1C */

            uint32_t y = rd32(m, segment + 8u);                  /* 0x084C1E */
            uint32_t projected_y = packed_divide(y, divisor);    /* 0x084C2C */
            uint16_t screen_y = (uint16_t)(projected_y - 8u);     /* 0x084C2E */
            if ((uint16_t)(screen_y + 0xB0u) > 0x160u)            /* 0x084C30, 0x084C32, 0x084C36, 0x084C3A */
                wr16(m, segment, 0);                             /* 0x084C3C (no capture reaches it yet, not counted) */
            r->a[0] -= 2u;
            wr16(m, r->a[0], screen_y & 0xFFFu);                 /* 0x084C3E, 0x084C42 */

            uint32_t shifted_depth = (uint32_t)((int32_t)depth >> 8); /* 0x084C44, 0x084C48 */
            r->d[1] = set_word(shifted_depth, shifted_depth & 0x1Fu); /* 0x084C4A */
            uint8_t scale = rd8(m, 0x084C70u + (uint16_t)r->d[1]);
            /* 0x084C4E, 0x084C52, 0x084C54: shift the masked Y/scale word, then replace its low byte. */
            r->d[0] = set_word(projected_y, scale);
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)r->d[0]);                  /* 0x084C58 */
            r->d[3] = set_word(r->d[3], r->d[3] + r->d[4]);       /* 0x084C5A */
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)r->d[3]);                 /* 0x084C5C */
        }

        r->d[5] = set_word(r->d[5], r->d[5] + 2u); /* 0x084C5E, 0x084C62, 0x084C64 */
        segment += 0x10u;
        r->a[3] = segment;                      /* 0x084C66 */
        r->d[7] = set_word(r->d[7], r->d[7] - 1u); /* 0x084C6A */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    r->a[7] += 4u;                              /* 0x084C6E */
    return 0;
}
