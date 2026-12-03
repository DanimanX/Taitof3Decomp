/* ROM 0x0AF2F0: place up to 48 objects at clear locations on a grid. */
#include "bb_auto.h"

static uint32_t word_index(uint16_t index, unsigned scale)
{
    return (uint32_t)(int32_t)(int16_t)index * scale;
}

/* ROM 0x002160: return one byte from a 36-column map in the stack result. */
static void map_cell(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    wr32(m, sp - 8u, r->d[0]);                 /* 0x002160 movem.l */
    wr32(m, sp - 4u, r->a[0]);
    uint32_t map = rd32(m, sp + 4u);           /* 0x002164 */
    uint16_t index = (uint16_t)(36u * rd16(m, sp + 10u) + rd16(m, sp + 12u)); /* 0x002168-0x002170 */
    uint8_t cell = rd8(m, map + word_index(index, 1u)); /* 0x002174-0x002178 */
    wr16(m, sp + 8u, cell);                    /* 0x00217C */
    r->a[7] += 4u;                             /* 0x002180-0x002184 */
}

int Bb_0AF2F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4], saved[8];

    r->a[7] -= 36u;                            /* 0x0AF2F0 movem.l */
    for (unsigned i = 0; i < 8; ++i) {
        saved[i] = r->d[i];
        wr32(m, r->a[7] + 4u * i, saved[i]);
    }
    wr32(m, r->a[7] + 32u, a4);
    wr16(m, a5 + 0x6A5Au, 0u);                /* 0x0AF2F4 */
    r->d[6] = set_word(r->d[6], 5u);                    /* 0x0AF2F8 */
    r->d[4] = set_word(r->d[4], 5u);                    /* 0x0AF2FC */
    do {
        r->d[7] = set_word(r->d[7], 11u);               /* 0x0AF300 */
        r->d[3] = set_word(r->d[3], 1u);                /* 0x0AF304 */
        do {
            r->d[0] = set_word(r->d[0], 8u);            /* 0x0AF308 */
            do {
                uint32_t offset = word_index((uint16_t)r->d[0], 2u);
                r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, 0x0AF3A2u + offset) + r->d[3])); /* 0x0AF30C, 0x0AF318 */
                r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, 0x0AF3C2u + offset) + r->d[4])); /* 0x0AF312, 0x0AF31A */
                r->a[7] -= 10u;
                wr16(m, r->a[7] + 8u, (uint16_t)r->d[1]); /* 0x0AF31C */
                wr16(m, r->a[7] + 6u, (uint16_t)r->d[2]); /* 0x0AF31E */
                wr16(m, r->a[7] + 4u, 0u);     /* 0x0AF320 */
                wr32(m, r->a[7], a5 - 0xAD8u); /* 0x0AF324 */
                push_long(m, r, 0x0AF32Eu);   /* 0x0AF328 */
                map_cell(m, r);
                r->d[5] = set_word(r->d[5], rd16(m, r->a[7] + 4u)); /* 0x0AF32E */
                r->a[7] += 10u;                /* 0x0AF332 */
                if ((uint16_t)r->d[5] == 0u)   /* 0x0AF336-0x0AF338 */
                    break;
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u)); /* 0x0AF33A */
            } while ((uint16_t)r->d[0] != 0xFFFFu);

            if ((uint16_t)r->d[0] == 0xFFFFu) {
                r->d[1] = set_word(r->d[1], (uint16_t)((r->d[3] << 3) + 0x14u)); /* 0x0AF33E, 0x0AF342, 0x0AF346 */
                r->d[2] = set_word(r->d[2], (uint16_t)((r->d[4] << 3) + 0x1Fu)); /* 0x0AF340, 0x0AF344, 0x0AF34A */
                uint16_t index = (uint16_t)(rd16(m, a4 + 0x22u) - 0xD1u); /* 0x0AF34E-0x0AF352 */
                r->d[5] = set_word(r->d[5], rd16(m, 0x0AF392u + word_index(index, 2u))); /* 0x0AF356 */
                r->a[7] -= 6u;
                wr16(m, r->a[7] + 4u, (uint16_t)r->d[5]); /* 0x0AF35C */
                wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]); /* 0x0AF35E */
                wr16(m, r->a[7], (uint16_t)r->d[2]); /* 0x0AF360 */
                push_long(m, r, 0x0AF368u);   /* 0x0AF362 */
                if (Bb_0AFC24(m, r) < 0)
                    return -1;
                r->a[7] += 6u;                 /* 0x0AF368 */
                if (!(r->sr & 1u)) {           /* 0x0AF36C */
                    uint16_t count = (uint16_t)(rd16(m, a5 + 0x6A5Au) + 1u);
                    wr16(m, a5 + 0x6A5Au, count); /* 0x0AF36E */
                    if ((int16_t)count >= 48)   /* 0x0AF372-0x0AF378 */
                        goto done;
                }
            }
            r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 3u)); /* 0x0AF37A */
            r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x0AF37C */
        } while ((uint16_t)r->d[7] != 0xFFFFu);
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 3u)); /* 0x0AF380 */
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u)); /* 0x0AF382 */
    } while ((uint16_t)r->d[6] != 0xFFFFu);

done:
    wr8(m, a5 + 0x1FBu, 1u);                   /* 0x0AF386 */
    for (unsigned i = 0; i < 8; ++i)            /* 0x0AF38C movem.l */
        r->d[i] = saved[i];
    r->a[4] = a4;
    r->a[7] += 40u;                            /* 0x0AF38C, 0x0AF390 rts */
    return 0;
}
