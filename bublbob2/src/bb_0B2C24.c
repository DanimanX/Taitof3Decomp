/* ROM 0x0B2C24: update difficulty from scores or rounds elapsed and publish its settings. */
#include "bb_auto.h"

/* ROM 0x0B2AF6: increment difficulty in active play, up to 30. */
static void raise_difficulty(const f3mem_t *m, uint32_t a5)
{
    if (rd8(m, a5 - 0x326Bu) == 2u) {         /* 0x0B2AF6-0x0B2AFC */
        uint32_t difficulty = a5 + 0x6D3Cu;
        uint16_t value = (uint16_t)(rd16(m, difficulty) + 1u); /* 0x0B2AFE */
        wr16(m, difficulty, value);
        if ((int16_t)value > 0x1E)            /* 0x0B2B02-0x0B2B08 */
            wr16(m, difficulty, 0x1Eu);       /* 0x0B2B0A */
    }
}

int Bb_0B2C24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t difficulty = a5 + 0x6D3Cu, rank = a5 + 0x6D40u;
    uint32_t player_status = a5 - 0x3280u;
    uint16_t value;

    if ((int16_t)rd16(m, difficulty) > 15) { /* 0x0B2C24-0x0B2C2A */
        for (int player = 1; player >= 0; --player) { /* 0x0B2C2E, 0x0B2C7A */
            uint32_t i = (uint32_t)player;
            r->d[0] = set_word(r->d[0], i);
            r->d[1] = rd32(m, a5 + 0x164u + 4u * i); /* 0x0B2C32 */
            for (int level = 3; level >= 0; --level) { /* 0x0B2C38, 0x0B2C76 */
                uint32_t j = (uint32_t)level;
                r->d[2] = set_word(r->d[2], j);
                if (rd8(m, player_status + i) != 2u ||
                    (int32_t)r->d[1] <= (int32_t)rd32(m, 0x0B2C82u + 4u * j)) /* 0x0B2C3C-0x0B2C4C */
                    continue;
                int16_t candidate = (int16_t)rd16(m, 0x0B2C92u + 2u * j); /* 0x0B2C4E */
                if (candidate >= 31)        /* 0x0B2C54-0x0B2C5A */
                    candidate = 31;
                r->d[3] = set_word(r->d[3], (uint16_t)candidate);
                if (candidate > (int16_t)rd16(m, rank)) { /* 0x0B2C5E-0x0B2C62 */
                    wr16(m, rank, (uint16_t)candidate);  /* 0x0B2C64 */
                    if ((int16_t)rd16(m, difficulty) <= 15) /* 0x0B2C68-0x0B2C6E */
                        wr16(m, difficulty, 8u);         /* 0x0B2C70 */
                }
            }
            r->d[2] = set_word(r->d[2], 0xFFFFu); /* 0x0B2C76 */
        }
        goto publish;                         /* 0x0B2C7E */
    }

    for (int player = 1; player >= 0; --player) { /* 0x0B2C9C, 0x0B2CCC */
        uint32_t i = (uint32_t)player;
        r->d[0] = set_word(r->d[0], i);
        if (rd8(m, player_status + i) != 2u)  /* 0x0B2CA0-0x0B2CA8 */
            continue;
        uint16_t round = rd16(m, a5 + 0xF4u); /* 0x0B2CAA */
        uint16_t start = rd16(m, a5 + 0x6D47u + 2u * i); /* 0x0B2CAE */
        r->d[1] = set_word(r->d[1], start);
        r->d[2] = set_word(r->d[2], round - start); /* 0x0B2CB4 */
        uint8_t elapsed = (uint8_t)r->d[2];
        wr8(m, a5 + 0x6D50u + i, elapsed);   /* 0x0B2CB6 */
        if (elapsed != 0u) {                 /* 0x0B2CBC */
            uint32_t dividend = r->d[2];
            if (dividend <= 0x1FFFFu)        /* 0x0B2CBE: DIVU leaves D2 intact on overflow */
                r->d[2] = ((dividend & 1u) << 16) | (dividend >> 1);
            r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16); /* 0x0B2CC2 */
            if ((uint16_t)r->d[2] == 0u)     /* 0x0B2CC4-0x0B2CC6 */
                raise_difficulty(m, a5);      /* 0x0B2CC8 */
        }
    }

    uint32_t minimum = a5 + 0x6D55u;
    wr8(m, minimum, 0xFFu);                  /* 0x0B2CD0 */
    for (int player = 1; player >= 0; --player) { /* 0x0B2CD6, 0x0B2CF4 */
        uint32_t i = (uint32_t)player;
        r->d[0] = set_word(r->d[0], i);
        if (rd8(m, player_status + i) == 2u) { /* 0x0B2CDA-0x0B2CE2 */
            uint8_t elapsed = rd8(m, a5 + 0x6D50u + i); /* 0x0B2CE4 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | elapsed;
            if (elapsed <= rd8(m, minimum))  /* 0x0B2CEA-0x0B2CEE */
                wr8(m, minimum, elapsed);    /* 0x0B2CF0 */
        }
    }

    for (int level = 4; level >= 0; --level) { /* 0x0B2CF8, 0x0B2D3C */
        uint32_t j = (uint32_t)level;
        r->d[3] = set_word(r->d[3], j);
        uint8_t threshold = rd8(m, 0x0B2D42u + j); /* 0x0B2CFC */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | threshold;
        if (threshold > rd8(m, minimum))    /* 0x0B2D00-0x0B2D04 */
            continue;
        uint8_t candidate = rd8(m, 0x0B2D4Cu + j); /* 0x0B2D06 */
        if (candidate >= 31u)               /* 0x0B2D0C-0x0B2D12 */
            candidate = 31u;
        r->d[1] = candidate;
        if ((int16_t)candidate <= (int16_t)rd16(m, rank)) /* 0x0B2D16-0x0B2D1A */
            continue;
        wr16(m, rank, candidate);            /* 0x0B2D1C */
        candidate = rd8(m, 0x0B2D51u + j);   /* 0x0B2D20 */
        if (candidate >= 31u)               /* 0x0B2D26-0x0B2D2C */
            candidate = 31u;
        r->d[1] = candidate;
        if ((int16_t)candidate >= (int16_t)rd16(m, difficulty)) /* 0x0B2D30-0x0B2D34 */
            wr16(m, difficulty, candidate);  /* 0x0B2D36 */
        goto publish;                         /* 0x0B2D34 / 0x0B2D3A */
    }
    r->d[3] = set_word(r->d[3], 0xFFFFu);    /* 0x0B2D3C */

publish:
    value = rd16(m, difficulty);             /* 0x0B2D58 */
    uint32_t index = (uint32_t)(int32_t)(int16_t)value;
    r->d[0] = set_word(r->d[0], value);
    wr8(m, a5 + 0x6D42u, rd8(m, 0x0B2D80u + index)); /* 0x0B2D5C */
    wr8(m, a5 + 0x6D43u, rd8(m, 0x0B2DA0u + index)); /* 0x0B2D62 */
    wr8(m, a5 + 0x6D44u, rd8(m, 0x0B2DC0u + index)); /* 0x0B2D68 */
    wr8(m, a5 + 0x6D45u, rd8(m, 0x0B2DE0u + index)); /* 0x0B2D6E */
    wr8(m, a5 + 0x6D46u, rd8(m, 0x0B2E00u + index)); /* 0x0B2D74 */
    r->a[7] += 4u;                            /* 0x0B2D7E */
    return 0;
}
