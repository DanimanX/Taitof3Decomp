/* ROM 0x0CDA4C: horizontal obstacle/edge patrol and vertical headroom scan for enemy A6 (using map at A5-0xAD8 via 0x002160).
 * Fixed (stack compare): D0 = row before the 0x002160 map-cell jsr (the callee saves D0). */
#include "bb_auto.h"

/* ROM 0x002160: return map[row * 36 + col] in the caller's stack word. */
static void h_002160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 8u;                 /* 0x002160 movem.l d0/a0,-(a7) */
    uint32_t a0 = rd32(m, sp + 0x0Cu);          /* 0x002164 */
    uint16_t d0 = (uint16_t)((uint32_t)rd16(m, sp + 0x12u) * 0x24u); /* 0x002168-0x00216C */

    wr32(m, sp, r->d[0]);
    wr32(m, sp + 4u, r->a[0]);
    d0 = (uint16_t)(d0 + rd16(m, sp + 0x14u));  /* 0x002170 */
    d0 = rd8(m, a0 + (uint32_t)(int32_t)(int16_t)d0); /* 0x002174-0x002178 */
    wr16(m, sp + 0x10u, d0);                    /* 0x00217C */
    r->a[7] += 4u;                              /* 0x002180-0x002184 */
}

static uint16_t map_cell(const f3mem_t *m, f3regs_t *r, uint16_t col, uint16_t row, uint32_t ret)
{
    uint16_t v;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | row;   /* d0 = row at the 0x002160 jsr */
    push_word(m, r, col);
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, r->a[5] - 0x0AD8u);
    push_long(m, r, ret);
    h_002160(m, r);
    v = rd16(m, r->a[7] + 4u);
    r->a[7] += 10u;
    return v;
}

static void patrol_probe(const f3mem_t *m, f3regs_t *r, uint32_t a6, uint32_t ret)
{
    if (rd8(m, a6 + 0x6Eu) != 0u) {             /* 0x0CDA70 / 0x0CDAD2 */
        wr8(m, a6 + 0x6Eu, rd8(m, a6 + 0x6Eu) - 1u); /* 0x0CDB1E */
        return;
    }
    uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u); /* 0x0CDA78 / 0x0CDAD8 */
    uint16_t row = (uint16_t)((rd16(m, a6 + 0x0Au) >> 3) - 1u); /* 0x0CDA82 / 0x0CDAE2 */
    uint16_t d0 = map_cell(m, r, col, row, ret); /* 0x0CDA94 / 0x0CDAF4 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;     /* 0x0CDA9A / 0x0CDAFA */
    if (d0 == 0u && (rd8(m, a6 + 2u) & 2u))     /* 0x0CDAA2-0x0CDAAE / 0x0CDB02-0x0CDB0E */
        return;
    wr8(m, a6 + 0x71u, 1u);                     /* 0x0CDAB0 / 0x0CDB10 */
    wr8(m, a6 + 0x6Eu, 0x0Au);                  /* 0x0CDAB6 / 0x0CDB16 */
}

static void scan_above(const f3mem_t *m, f3regs_t *r, uint32_t a6, uint32_t ret)
{
    int16_t t = (int16_t)rd16(m, a6 + 0x74u);   /* 0x0CDB6A / 0x0CDBD2 */

    if (t >= 0) {
        wr16(m, a6 + 0x74u, (uint16_t)(t - 1)); /* 0x0CDB70 / 0x0CDBD8 */
        return;
    }
    if ((int16_t)rd16(m, a6 + 0x0Au) <= 0x38)   /* 0x0CDB76 / 0x0CDBDE */
        return;
    uint16_t d1 = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u); /* 0x0CDB7E / 0x0CDBE6 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    for (int d2 = 4; d2 >= 0; d2--) {           /* 0x0CDB86 / 0x0CDBEE */
        uint16_t row = (uint16_t)((rd16(m, a6 + 0x0Au) >> 3) - d2 - 2); /* 0x0CDB8C-0x0CDB94 */
        uint16_t d0 = map_cell(m, r, d1, row, ret); /* 0x0CDBA0 / 0x0CDC08 */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0; /* 0x0CDBA6 / 0x0CDC0E */
        if (d0 == 0u) {                         /* 0x0CDBAE / 0x0CDC16 */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)d2;
            wr8(m, a6 + 0x66u, 1u);             /* 0x0CDC20 */
            return;
        }
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu; /* 0x0CDBB4 / 0x0CDC1A dbra end */
}

int Bb_0CDA4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x69u) == 0u) {             /* 0x0CDA4C-0x0CDA50 */
        if (rd8(m, a6 + 0x68u) == 0u) {         /* 0x0CDA54-0x0CDA58 */
            if (rd8(m, a6 + 1u) & 4u) {         /* 0x0CDA5C-0x0CDA62 */
                wr8(m, a6 + 0x68u, rd8(m, a6 + 0x68u) ^ 1u); /* 0x0CDA64 */
                wr8(m, a6 + 0x6Cu, rd8(m, a6 + 0x6Cu) + 1u); /* 0x0CDA6A */
            } else {
                patrol_probe(m, r, a6, 0x000CDA9Au); /* 0x0CDA70-0x0CDABC */
            }
        } else {
            if (rd8(m, a6 + 1u) & 8u) {         /* 0x0CDABE-0x0CDAC4 */
                wr8(m, a6 + 0x68u, rd8(m, a6 + 0x68u) ^ 1u); /* 0x0CDAC6 */
                wr8(m, a6 + 0x6Cu, rd8(m, a6 + 0x6Cu) + 1u); /* 0x0CDACC */
            } else {
                patrol_probe(m, r, a6, 0x000CDAFAu); /* 0x0CDAD2-0x0CDB1C */
            }
        }
        r->a[7] += 4u;                          /* 0x0CDA6E/0x0CDABC/0x0CDAD0/0x0CDB1C/0x0CDB22 */
        return 0;
    }

    if (rd8(m, a6 + 0x66u) == 1u) {             /* 0x0CDB24-0x0CDB2A */
        uint16_t d0 = rd16(m, a6 + 0x64u);      /* 0x0CDB2C */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if ((int16_t)d0 <= (int16_t)rd16(m, a6 + 0x0Au)) { /* 0x0CDB30-0x0CDB34 */
            uint16_t t = rd16(m, a6 + 0x7Au) >> 1; /* 0x0CDB3C-0x0CDB40 */

            r->d[0] = (r->d[0] & 0xFFFF0000u) | t;
            wr8(m, a6 + 0x66u, 2u);             /* 0x0CDB36 */
            wr16(m, a6 + 0x74u, t);             /* 0x0CDB42 */
            r->a[7] += 4u;                      /* 0x0CDB46 */
            return 0;
        }
        wr8(m, a6 + 0x66u, 0u);                 /* 0x0CDB48 */
    }

    if (rd8(m, a6 + 0x68u) == 0u) {             /* 0x0CDB4C-0x0CDB50 */
        if (rd8(m, a6 + 1u) & 4u) {             /* 0x0CDB52-0x0CDB58 */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]); /* 0x0CDB5A */
            wr8(m, a6 + 0x68u, rd8(m, a6 + 0x68u) ^ 1u); /* 0x0CDB5E */
            wr8(m, a6 + 0x6Cu, rd8(m, a6 + 0x6Cu) + 1u); /* 0x0CDB64 */
        } else {
            scan_above(m, r, a6, 0x000CDBA6u);  /* 0x0CDB6A-0x0CDBB8 */
        }
    } else {
        if (rd8(m, a6 + 1u) & 8u) {             /* 0x0CDBBA-0x0CDBC0 */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]); /* 0x0CDBC2 */
            wr8(m, a6 + 0x68u, rd8(m, a6 + 0x68u) ^ 1u); /* 0x0CDBC6 */
            wr8(m, a6 + 0x6Cu, rd8(m, a6 + 0x6Cu) + 1u); /* 0x0CDBCC */
        } else {
            scan_above(m, r, a6, 0x000CDC0Eu);  /* 0x0CDBD2-0x0CDC1E */
        }
    }
    r->a[7] += 4u;                              /* 0x0CDB68/0x0CDBB8/0x0CDBD0/0x0CDC1E/0x0CDC26 */
    return 0;
}
