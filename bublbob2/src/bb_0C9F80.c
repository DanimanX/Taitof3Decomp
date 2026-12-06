/* ROM 0x0C9F80: vertical/horizontal movement and map probe for enemy A6:
 * when +0x67 == 0, turn at walls (+1 bit 2/3) or probe block under feet via
 * 0x002160 to trigger jump (+0x72 = 1, +0x6C = 0xA); when +0x67 != 0, handle
 * landing check (+0x64 == 1 vs +0x62) or scan 5 rows above via 0x002160 to
 * initiate jump (+0x64 = 1).
 * Stack fix: 0x002160 saves d0/a0, so d0 is set to row before the jsr. */
#include "bb_auto.h"

/* ROM 0x002160: return map[row * 36 + col] in the caller's stack word. */
static uint16_t h_002160(const f3mem_t *m, f3regs_t *r, uint16_t col,
                         uint16_t row, uint32_t ret)
{
    uint32_t sp = r->a[7];
    uint16_t off, cell;

    r->d[0] = set_word(r->d[0], row);               /* 0x0C9FB6 / 0x0CA0B0: d0 = row at the jsr, saved by movem */
    push_word(m, r, col);
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, r->a[5] - 0x0AD8u);
    push_long(m, r, ret);
    push_long(m, r, r->a[0]);                      /* 0x002160 movem.l d0/a0,-(a7) */
    push_long(m, r, r->d[0]);
    off = (uint16_t)(row * 36u + col);              /* 0x002168-0x002170 */
    cell = rd8(m, (r->a[5] - 0x0AD8u) + (uint32_t)(int32_t)(int16_t)off); /* 0x002164, 0x002174-0x002178 */
    wr16(m, r->a[7] + 0x10u, cell);                 /* 0x00217C */
    r->a[7] = sp;                                   /* 0x002180-0x002184 + lea $a(a7),a7 */
    return cell;
}

static void probe_feet(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Cu) != 0u) {                 /* 0x0C9FA4 / 0x0C9FFE */
        wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) - 1u)); /* 0x0CA042 */
        return;
    }
    uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);    /* 0x0C9FAC-0x0C9FB2 */
    uint16_t row = (uint16_t)((rd16(m, a6 + 0x0Au) >> 3) - 1u); /* 0x0C9FB6-0x0C9FBC */
    uint16_t tile = h_002160(m, r, col, row, ret);              /* 0x0C9FC8 / 0x0CA020 */
    r->d[0] = set_word(r->d[0], tile);                          /* 0x0C9FCE / 0x0CA026 */
    if (tile != 0u) {                                           /* 0x0C9FD6 / 0x0CA02E */
        wr8(m, a6 + 0x72u, 1u);                                 /* 0x0C9FDC / 0x0CA034 */
        wr8(m, a6 + 0x6Cu, 0x0Au);                              /* 0x0C9FE2 / 0x0CA03A */
    }
}

static void probe_above(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a6 = r->a[6];
    uint16_t t = rd16(m, a6 + 0x74u);

    if (!(t & 0x8000u)) {                           /* 0x0CA08E / 0x0CA0F6 tst.w ; bmi */
        wr16(m, a6 + 0x74u, (uint16_t)(t - 1u));    /* 0x0CA094 / 0x0CA0FC */
        return;
    }
    if ((int16_t)rd16(m, a6 + 0x0Au) <= 0x38)       /* 0x0CA09A / 0x0CA102 */
        return;
    uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u); /* 0x0CA0A2-0x0CA0A8 */
    r->d[1] = set_word(r->d[1], col);
    int i;
    for (i = 4; i >= 0; i--) {                      /* 0x0CA0AA / 0x0CA112 */
        uint16_t row = (uint16_t)((rd16(m, a6 + 0x0Au) >> 3) - (uint16_t)i - 2u); /* 0x0CA0B0-0x0CA0B8 */
        uint16_t tile = h_002160(m, r, col, row, ret); /* 0x0CA0C4 / 0x0CA12C */
        r->d[2] = set_word(r->d[2], (uint16_t)i);
        r->d[0] = set_word(r->d[0], tile);          /* 0x0CA0CA / 0x0CA132 */
        if (tile == 0u) {                           /* 0x0CA0D2 / 0x0CA13A */
            wr8(m, a6 + 0x64u, 1u);                 /* 0x0CA144 */
            return;
        }
    }
    r->d[2] = set_word(r->d[2], 0xFFFFu);           /* dbra finish */
}

int Bb_0C9F80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x67u) == 0u) {                 /* 0x0C9F80-0x0C9F84 */
        if (rd8(m, a6 + 0x66u) == 0u) {             /* 0x0C9F88-0x0C9F8C */
            if (rd8(m, a6 + 1u) & 0x04u) {          /* 0x0C9F90-0x0C9F96 */
                wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) ^ 1u)); /* 0x0C9F98 */
                wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0C9F9E */
            } else {
                probe_feet(m, r, 0x000C9FCEu);
            }
        } else {
            if (rd8(m, a6 + 1u) & 0x08u) {          /* 0x0C9FEA-0x0C9FF0 */
                wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) ^ 1u)); /* 0x0C9FF2 */
                wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0C9FF8 */
            } else {
                probe_feet(m, r, 0x000CA026u);
            }
        }
        goto out;
    }

    if (rd8(m, a6 + 0x64u) == 1u) {                 /* 0x0CA048-0x0CA04E */
        uint16_t d0 = rd16(m, a6 + 0x62u);          /* 0x0CA050 */
        r->d[0] = set_word(r->d[0], d0);
        if ((int16_t)d0 <= (int16_t)rd16(m, a6 + 0x0Au)) { /* 0x0CA054-0x0CA058 bgt */
            wr8(m, a6 + 0x64u, 2u);                 /* 0x0CA05A */
            d0 = (uint16_t)(rd16(m, a6 + 0x7Au) >> 1); /* 0x0CA060-0x0CA064 */
            r->d[0] = set_word(r->d[0], d0);
            wr16(m, a6 + 0x74u, d0);                /* 0x0CA066 */
            goto out;
        }
        wr8(m, a6 + 0x64u, 0u);                     /* 0x0CA06C */
    }

    if (rd8(m, a6 + 0x66u) == 0u) {                 /* 0x0CA070-0x0CA074 */
        if (rd8(m, a6 + 1u) & 0x04u) {              /* 0x0CA076-0x0CA07C */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]); /* 0x0CA07E */
            wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) ^ 1u)); /* 0x0CA082 */
            wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0CA088 */
        } else {
            probe_above(m, r, 0x000CA0CAu);
        }
    } else {
        if (rd8(m, a6 + 1u) & 0x08u) {              /* 0x0CA0DE-0x0CA0E4 */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]); /* 0x0CA0E6 */
            wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) ^ 1u)); /* 0x0CA0EA */
            wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* 0x0CA0F0 */
        } else {
            probe_above(m, r, 0x000CA132u);
        }
    }

out:
    r->a[7] += 4u;                                  /* rts */
    return 0;
}
