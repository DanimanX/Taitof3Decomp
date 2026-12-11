/* ROM 0x0073D4: adjust the master volume and draw its meter. */
#include "gl_auto.h"

/* ROM 0x007530: apply the volume and balance to the sound processor. */
static void apply_volume(const f3mem_t *m, f3regs_t *r)
{
    const uint8_t volume = rd8(m, r->a[5] - 0x5D46u);          /* 0x007530 */
    const uint8_t balance = rd8(m, r->a[5] - 0x5D45u);         /* 0x007534 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | volume;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | balance;
    if (balance == 0u) {                                       /* 0x007538 */
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | volume;             /* 0x00753A..0x00753C */
    } else {
        const int16_t signed_volume = (int8_t)volume;           /* 0x00753E */
        const int16_t signed_balance = (int8_t)balance;         /* 0x007540 */
        const int32_t product = (int32_t)signed_volume * signed_balance; /* 0x007542 */
        const int16_t quotient = (int16_t)(product / 32);        /* 0x007544 */
        const uint16_t remainder = (uint16_t)(product % 32);
        r->d[0] = set_word(r->d[0], (uint16_t)signed_volume);
        r->d[7] = ((uint32_t)remainder << 16) | (uint16_t)quotient;
        if (quotient < 0) {                                    /* 0x007548 */
            r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(volume + quotient); /* 0x007552 */
        } else {
            const uint32_t left = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(volume - quotient); /* 0x00754A..0x00754C */
            r->d[7] = r->d[0];                                 /* 0x00754E..0x007550 */
            r->d[0] = left;
        }
    }
    wr8(m, 0xC007FAu, (uint8_t)r->d[0]);                       /* 0x007554 */
    wr8(m, 0xC007FBu, (uint8_t)r->d[7]);                       /* 0x00755A */
    r->a[7] += 4u;                                             /* 0x007560 */
}

/* ROM 0x007562: draw the eight tiles of the sound test meter. */
static void draw_meter(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[2]);                                  /* 0x007562 */
    r->d[2] = 7u;                                              /* 0x007564 */
    for (;;) {
        uint8_t glyph = 0xF1u;                                 /* 0x00756A */
        if (r->d[2] != 7u || (uint16_t)r->d[0] != 0u) {         /* 0x007566..0x007568 */
            const uint8_t previous = (uint8_t)r->d[0];
            const uint8_t reduced = (uint8_t)(previous - 8u);    /* 0x007570 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | reduced;
            glyph = 0xF0u;                                     /* 0x007574 */
            if (reduced & 0x80u) {                             /* 0x007572 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | previous;   /* 0x00757A */
                glyph = rd8(m, 0x007598u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x00757C..0x007580 */
                r->d[0] = set_word(r->d[0], 0u);               /* 0x007582 */
            }
        }
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        wr16(m, r->a[0], (uint16_t)r->d[1]);                   /* 0x007584 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xF8u;            /* 0x007586 */
        r->a[0] -= 2u;                                         /* 0x00758A */
        wr16(m, r->a[0], (uint16_t)r->d[1]);
        r->a[0] += 0x82u;                                      /* 0x00758C */
        if (r->d[2]-- == 0u)                                   /* 0x007590 */
            break;
    }
    r->d[2] = rd32(m, r->a[7]);                                 /* 0x007594 */
    r->a[7] += 8u;                                             /* 0x007594..0x007596 */
}

int Gl_0073D4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t address = r->a[5] - 0x5D46u;
    if ((uint16_t)r->d[3] == (uint16_t)r->d[2] &&                /* 0x0073D4..0x0073D6 */
        (r->d[7] & 0x0Cu) != 0x0Cu) {                         /* 0x0073D8..0x0073E2 */
        uint8_t value = rd8(m, address);                        /* 0x0073F0 / 0x0073FC */
        if ((r->d[7] & 4u) == 0u) {
            --value;                                          /* 0x0073F4 */
            if (value & 0x80u)                                 /* 0x0073F6..0x0073FA */
                value = 0u;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | value;
        } else {
            ++value;                                          /* 0x007400 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | value;
            if ((int8_t)value > 0x3F) {                        /* 0x007402..0x007408 */
                value = 0x3Fu;
                r->d[0] = value;
            }
        }
        wr8(m, address, value);                               /* 0x00740A */
        push_long(m, r, 0x007412u);                             /* 0x00740E */
        apply_volume(m, r);
    }
    r->d[0] = (uint8_t)(rd8(m, address) + 1u);                  /* 0x0073E4..0x0073EA */
    draw_meter(m, r);                                          /* 0x0073EC */
    return 0;
}
