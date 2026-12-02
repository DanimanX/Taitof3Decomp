/* ROM 0x09B1C0: set the stage display digits and build its palette preview. */
#include "bb_auto.h"

static void draw_preview_digits(const f3mem_t *m, f3regs_t *r, uint32_t packed)
{
    /* 0x09B23C-0x09B242 / 0x09B25A-0x09B260 rotate and load row destination. */
    r->d[0] = (packed << 12) | (packed >> 20);
    r->a[3] = rd32(m, r->a[1]);
    r->a[1] += 4u;
    r->d[6] = 5u;
    do {
        r->d[1] = r->d[0] & 0xFu;             /* 0x09B244 / 0x09B262 */
        wr32(m, r->a[3], rd32(m, 0x09B74Eu + r->d[1] * 8u)); /* 0x09B248 / 0x09B266 */
        r->a[3] += 10u;                        /* 0x09B248-0x09B24E / 0x09B266-0x09B26C */
        r->d[0] = (r->d[0] << 4) | (r->d[0] >> 28); /* 0x09B252 / 0x09B270 */
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u)); /* 0x09B254 / 0x09B272 */
    } while ((uint16_t)r->d[6] != 0xFFFFu);
}

/* ROM 0x09B1F4: copy four palette entries and display their packed nibbles
 * alongside the corresponding ROM palette entries. */
static int h_09B1F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t stage = rd16(m, a5 + 0x22B4u);    /* 0x09B1F4 */
    uint32_t stage_index = (uint32_t)(int32_t)(int16_t)stage;

    r->a[4] = rd32(m, 0x09B2ACu + stage_index * 4u); /* 0x09B1F8 */
    r->a[2] = 0x440000u + (uint32_t)(int32_t)(int16_t)(stage << 7); /* 0x09B1FE-0x09B200 */
    uint16_t first = rd16(m, a5 + 0x22B6u);    /* 0x09B208 */
    first = (uint16_t)(first - rd16(m, a5 + 0x22B8u)); /* 0x09B20C */
    uint32_t index = (uint32_t)(int32_t)(int16_t)first;
    r->a[0] = 0x09B74Au + index * 8u;         /* 0x09B210 */
    r->a[1] = 0x09B27Cu;                      /* 0x09B216 */
    r->a[2] += index * 4u;                    /* 0x09B21A */
    r->a[4] += index * 4u;                    /* 0x09B21E */
    r->a[6] = 0x444204u;                      /* 0x09B222 */
    r->d[7] = 3u;                            /* 0x09B228 */
    do {
        r->a[3] = rd32(m, r->a[1]);           /* 0x09B22A */
        r->a[1] += 4u;
        wr32(m, r->a[3], rd32(m, r->a[0]));  /* 0x09B22C */
        r->a[3] += 10u;                       /* 0x09B22C-0x09B22E */
        r->a[0] += 4u;
        wr32(m, r->a[3], rd32(m, r->a[0]));  /* 0x09B232 */
        r->a[0] += 4u;
        r->a[3] += 4u;

        uint32_t color = rd32(m, r->a[2]);    /* 0x09B234 */
        r->a[2] += 4u;
        wr32(m, r->a[6], color);              /* 0x09B236 */
        r->a[6] += 0x80u;                     /* 0x09B238 */
        draw_preview_digits(m, r, color);     /* 0x09B23C-0x09B254 */

        color = rd32(m, r->a[4]);             /* 0x09B258 */
        r->a[4] += 4u;
        draw_preview_digits(m, r, color);     /* 0x09B25A-0x09B272 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x09B276 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->a[7] += 4u;                            /* 0x09B27A rts */
    return 0;
}

int Bb_09B1C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t stage = rd16(m, a5 + 0x22B4u);    /* 0x09B1C0 */
    r->d[0] = set_word(r->d[0], stage);
    r->d[1] = (stage >> 4) & 0xFu;            /* 0x09B1C4 */
    wr32(m, 0x405A80u, rd32(m, 0x09B74Eu + r->d[1] * 8u)); /* 0x09B1C8 */
    r->d[1] = stage & 0xFu;                   /* 0x09B1D2 */
    wr32(m, 0x405A8Au, rd32(m, 0x09B74Eu + r->d[1] * 8u)); /* 0x09B1D6 */
    uint16_t page = rd16(m, a5 + 0x22B8u);     /* 0x09B1E0 */
    r->d[1] = set_word(r->d[1], page);
    uint32_t index = (uint32_t)(int32_t)(int16_t)page;
    wr16(m, 0x405A9Au, rd16(m, 0x09B742u + index * 2u)); /* 0x09B1E4 */
    push_long(m, r, 0x09B1F2u);               /* 0x09B1EE */
    h_09B1F4(m, r);
    r->a[7] += 4u;                            /* 0x09B1F2 rts */
    return 0;
}
