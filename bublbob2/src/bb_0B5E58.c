/* ROM 0x0B5E58: insert qualifying players into the six high-score entries. */
#include "bb_auto.h"

static uint32_t with_word(uint32_t original, uint16_t value)
{
    return (original & 0xFFFF0000u) | value;
}

/* ROM 0x0B5F5A: shift the rows below an insertion point down by one. */
static void shift_entries(const f3mem_t *m, f3regs_t *r, unsigned first)
{
    uint32_t a5 = r->a[5];
    uint16_t counter = (uint16_t)(4u - first);             /* 0x0B5F5A-0x0B5F5E */
    r->d[1] = with_word(r->d[1], counter);
    if (counter & 0x8000u)                               /* 0x0B5F60 */
        return;                                          /* 0x0B5FC6 */

    unsigned row = 5u;                                   /* 0x0B5F62 */
    do {
        wr32(m, a5 + 0x6D6Cu + row * 4u, rd32(m, a5 + 0x6D68u + row * 4u)); /* 0x0B5F66 */
        wr16(m, a5 + 0x6D8Cu + row * 2u, rd16(m, a5 + 0x6D8Au + row * 2u)); /* 0x0B5F70 */
        wr16(m, a5 + 0x6D98u + row * 2u, rd16(m, a5 + 0x6D96u + row * 2u)); /* 0x0B5F7A */
        wr32(m, a5 + 0x6DCCu + row * 8u, rd32(m, a5 + 0x6DC4u + row * 8u)); /* 0x0B5F84 */
        wr32(m, a5 + 0x6DD0u + row * 8u, rd32(m, a5 + 0x6DC8u + row * 8u)); /* 0x0B5F8E */
        wr8(m, a5 + 0x6DFCu + row, rd8(m, a5 + 0x6DFBu + row));   /* 0x0B5F98 */
        wr8(m, a5 + 0x6E02u + row, rd8(m, a5 + 0x6E01u + row));   /* 0x0B5FA2 */
        wr16(m, a5 + 0x6DA4u + row * 2u, rd16(m, a5 + 0x6DA2u + row * 2u)); /* 0x0B5FAC */
        wr8(m, a5 + 0x6E08u + row, rd8(m, a5 + 0x6E07u + row));   /* 0x0B5FB6 */
        --row;                                           /* 0x0B5FC0 */
    } while (counter-- != 0u);                           /* 0x0B5FC2 */
    r->d[1] |= 0xFFFFu;
    r->d[2] = with_word(r->d[2], row);
}                                                        /* 0x0B5FC6 */

int Bb_0B5E58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    for (int i = 5; i >= 0; --i)                          /* 0x0B5E58, 0x0B5E62 */
        wr8(m, a5 + 0x6E02u + i, 0u);                    /* 0x0B5E5C */
    r->d[0] |= 0xFFFFu;

    for (int player = 1; player >= 0; --player) {         /* 0x0B5E66, 0x0B5F2C */
        r->d[6] = with_word(r->d[6], player);
        if (!(rd8(m, a5 + 0x2A2u) & (1u << player)))      /* 0x0B5E6A-0x0B5E6E */
            continue;

        uint32_t score = rd32(m, a5 + 0x230u + player * 4u);
        int previous;
        for (previous = 5; previous >= 0; --previous) {  /* 0x0B5E72, 0x0B5E94 */
            r->d[3] = score;                              /* 0x0B5E76 */
            uint32_t ranked = rd32(m, a5 + 0x6D6Cu + previous * 4u);
            if (score < ranked)                          /* 0x0B5E7C-0x0B5E82 */
                break;
            if (score == ranked) {                       /* 0x0B5E84 */
                uint16_t tie = rd16(m, a5 + 0x242u + player * 4u);
                r->d[3] = with_word(r->d[3], tie);       /* 0x0B5E86 */
                if (tie <= rd16(m, a5 + 0x6DA4u + previous * 2u)) /* 0x0B5E8C-0x0B5E92 */
                    break;
            }
        }

        r->d[0] = with_word(r->d[0], previous);
        push_long(m, r, r->d[0]);                         /* 0x0B5E98 */
        unsigned row = (unsigned)(previous + 1);         /* 0x0B5E9A */
        if (row < 6u) {                                  /* 0x0B5E9C-0x0B5EA0 */
            r->d[0] = with_word(r->d[0], row);
            push_long(m, r, 0x0B5EA8u);                   /* 0x0B5EA4 */
            shift_entries(m, r, row);
            r->a[7] += 4u;                                /* 0x0B5FC6 */
            wr32(m, a5 + 0x6D6Cu + row * 4u, score);     /* 0x0B5EA8 */

            uint16_t round = rd16(m, a5 + 0x6DB0u + player * 2u); /* 0x0B5EB2 */
            uint16_t stage = rd16(m, a5 + 0x6DB4u + player * 2u); /* 0x0B5EB8 */
            if ((int16_t)round >= 0x15) {                 /* 0x0B5EBE-0x0B5EC2 */
                round = rd16(m, a5 + 0xFAu);              /* 0x0B5EC4 */
                stage = rd16(m, a5 + 0xFCu);              /* 0x0B5EC8 */
                --stage;                                 /* 0x0B5ECC */
            }
            wr16(m, a5 + 0x6D8Cu + row * 2u, round);      /* 0x0B5ECE */
            wr16(m, a5 + 0x6D98u + row * 2u, stage);      /* 0x0B5ED4 */
            r->d[4] = with_word(r->d[4], stage);
            wr32(m, a5 + 0x6DCCu + row * 8u, 0u);        /* 0x0B5EDA */
            wr8(m, a5 + 0x6DCCu + row * 8u, 0x22u);      /* 0x0B5EE0 */
            wr32(m, a5 + 0x6DD0u + row * 8u, 0u);        /* 0x0B5EE8 */
            r->d[5] = with_word(r->d[5], player);         /* 0x0B5EEE */
            r->d[5] <<= 7;                               /* 0x0B5EF0 */
            uint32_t offset = (uint32_t)(int32_t)(int16_t)r->d[5];
            uint16_t flags = rd16(m, a5 - 0x364Au + offset); /* 0x0B5EF2 */
            flags += rd16(m, a5 - 0x3652u + offset);     /* 0x0B5EF8 */
            flags &= 0xFu;                               /* 0x0B5EFE */
            r->d[3] = with_word(r->d[3], flags);
            wr8(m, a5 + 0x6DFCu + row, (uint8_t)flags);   /* 0x0B5F02 */
            wr8(m, a5 + 0x6E02u + row, player + 1u);     /* 0x0B5F08-0x0B5F0C */
            wr16(m, a5 + 0x6DA4u + row * 2u, rd16(m, a5 + 0x242u + player * 2u)); /* 0x0B5F12 */
            uint16_t mode = rd16(m, a5 - 0x3272u) & 1u;  /* 0x0B5F1C-0x0B5F20 */
            r->d[5] = with_word(r->d[5], mode);
            wr8(m, a5 + 0x6E08u + row, (uint8_t)mode);    /* 0x0B5F24 */
        }
        r->d[0] = rd32(m, r->a[7]);                      /* 0x0B5F2A */
        r->a[7] += 4u;
    }

    r->d[6] |= 0xFFFFu;                                   /* 0x0B5F2C */
    r->a[7] += 4u;                                        /* 0x0B5F30 */
    return 0;
}
