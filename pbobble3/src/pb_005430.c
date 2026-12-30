/* ROM 0x005430: mid-loop entry of 0x0053A0; finish RLE tilemap palette remap, inner/outer loops, restore frame and return. */
#include "pb_auto.h"

static void rle_next_run_5430(const f3mem_t *m, uint32_t *a0, uint32_t a3,
                              uint32_t d1_flip, uint32_t *d0,
                              uint32_t *d2, uint32_t *d3, uint32_t *d4)
{
    *d2 = 0u;
    *d3 = 0u;
    *d4 = rd8(m, (*a0)++);
    *d3 = rd8(m, (*a0)++);
    if ((uint16_t)*d4 != 0u) {
        uint32_t tile = rd32(m, *a0);
        uint32_t idx;
        uint16_t pal;
        *a0 += 4u;
        idx = (tile >> 16) & 3u;                    /* 0x005430 bfextu d2{14:2}, d0 */
        pal = rd16(m, a3 + idx * 2u);               /* 0x005434 move.w (a3, d0.w * 2), d0 */
        *d0 = set_word(idx, pal);
        tile = (tile & 0xFC00FFFFu) | ((uint32_t)(pal & 0x03FFu) << 16); /* 0x005438..0x00543E */
        *d2 = tile ^ d1_flip;                       /* 0x005442 eor.l d1, d2 */
        *d4 = set_word(*d4, (uint16_t)((uint16_t)*d4 - 2u)); /* 0x005444 subq.w #$2, d4 */
    }
}

int Pb_005430(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];
    uint16_t row;

    {
        uint32_t idx = (d2 >> 16) & 3u;             /* 0x005430 bfextu d2{14:2}, d0 */
        uint16_t pal = rd16(m, a3 + idx * 2u);      /* 0x005434 move.w (a3, d0.w * 2), d0 */
        d0 = set_word(idx, pal);
        d2 = (d2 & 0xFC00FFFFu) | ((uint32_t)(pal & 0x03FFu) << 16); /* 0x005438..0x00543E */
        d2 ^= d1;                                   /* 0x005442 eor.l d1, d2 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 - 2u)); /* 0x005444 subq.w #$2, d4 */
    }

    goto entry_005446;

    for (;;) {
        a2 = a1;                                    /* 0x00540E movea.l a1, a2 */
        d7 = set_word(d7, rd16(m, a6 - 2u));        /* 0x005410 move.w -$2(a6), d7 */

        for (;;) {
            wr32(m, a2, d2);                        /* 0x005414 move.l d2, (a2) */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d4); /* 0x005416 add.w d4, d2 */
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x005418 subq.w #$1, d3 */
            if ((int16_t)(uint16_t)d3 < 0) {        /* 0x00541A bpl.w $5446 */
                rle_next_run_5430(m, &a0, a3, d1, &d0, &d2, &d3, &d4); /* 0x00541E..0x005444 */
            }
entry_005446:
            a2 += (uint32_t)(int32_t)(int16_t)(uint16_t)d5; /* 0x005446 adda.w d5, a2 */
            d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x005448 dbra d7, $5414 */
            if ((uint16_t)d7 == 0xFFFFu) {
                break;
            }
        }

        a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d6; /* 0x00544C adda.w d6, a1 */
        row = (uint16_t)(rd16(m, a6 - 4u) - 1u);    /* 0x00544E subq.w #$1, -$4(a6) */
        wr16(m, a6 - 4u, row);
        if ((int16_t)row < 0) {                     /* 0x005452 bpl.b $540e */
            break;
        }
    }

    /* 0x005454 movem.l (a7)+, d0-d7/a0-a3 */
    for (int i = 0; i < 8; i++) {
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    }
    for (int i = 0; i < 4; i++) {
        r->a[i] = rd32(m, r->a[7] + 32u + (uint32_t)(i * 4));
    }

    r->a[7] = a6;                                   /* 0x005458 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x00545A rts */
    return 0;
}
