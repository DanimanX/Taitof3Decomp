/* ROM 0x0C0BB4: update the chase timer and move while it is active */
/* Fixed: the 0x0C0C4E path now pushes the 0x2160 arguments and movem.l d0/a0 frame. */
#include "bb_auto.h"

static uint32_t low_word(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* ROM 0x002160: read one cell from the 36-column block map. Entry A7 points
 * at the jsr return address; the routine saves d0/a0 with movem.l, takes the
 * row/col/map-base arguments pushed above that, and stores the cell over the
 * pushed zero word. */
static uint8_t map_cell(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t row, col, index;
    uint8_t cell;
    uint32_t a0;

    wr32(m, sp - 8u, r->d[0]);                       /* 0x002160 movem.l d0/a0,-(a7) */
    wr32(m, sp - 4u, r->a[0]);
    r->a[7] = sp - 8u;
    a0 = rd32(m, r->a[7] + 0x0Cu);                   /* 0x002164 movea.l $c(a7),a0 */
    row = rd16(m, r->a[7] + 0x12u);                  /* 0x002168 move.w $12(a7),d0 */
    col = rd16(m, r->a[7] + 0x14u);                  /* 0x002170 add.w $14(a7),d0 */
    index = (uint16_t)(row * 36u + col);             /* 0x00216C-0x002174 */
    cell = rd8(m, a0 + (uint32_t)(int32_t)(int16_t)index);
    wr16(m, r->a[7] + 0x10u, (uint16_t)cell);        /* 0x00217C move.w d0,$10(a7) */
    r->d[0] = rd32(m, r->a[7]);                      /* 0x002180 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                               /* 0x002184 rts */
    return cell;
}

/* ROM 0x0C0C00: walk and count blocked turns */
static int h_0C0C00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int left = rd8(m, enemy + 0x60u) != 0;             /* 0x0C0C00-0x0C0C04 */
    uint32_t x = rd32(m, enemy + 6u);
    wr32(m, enemy + 6u, left ? x - r->d[0] : x + r->d[0]); /* 0x0C0C06 / 0x0C0C1E */
    if (rd8(m, enemy + 1u) & (left ? 8u : 4u)) {       /* 0x0C0C0A / 0x0C0C22 */
        wr8(m, enemy + 0x65u, rd8(m, enemy + 0x65u) + 1u); /* 0x0C0C12 / 0x0C0C2A */
        wr8(m, enemy + 0x60u, left ? 0u : 1u);         /* 0x0C0C16 / 0x0C0C2E */
        if (!left) {                                 /* 0x0C0C1C */
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((int8_t)rd8(m, enemy + 0x65u) > 5) {     /* 0x0C0C32-0x0C0C38 */
        uint8_t timer = rd8(m, enemy + 0x6Du) - 1u;     /* 0x0C0C3A */
        wr8(m, enemy + 0x6Du, timer);
        if (timer & 0x80u) {                          /* 0x0C0C3E */
            wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) | 1u); /* 0x0C0C40 */
            wr8(m, enemy + 0x6Du, 0x7F);              /* 0x0C0C46 */
        }
    }
    r->a[7] += 4u;                                   /* 0x0C0C1C / 0x0C0C4C */
    return 0;
}

/* ROM 0x0C0C4E: walk and search for a route upward */
static int h_0C0C4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int left = rd8(m, enemy + 0x60u) != 0;             /* 0x0C0C4E-0x0C0C52 */
    uint32_t x = rd32(m, enemy + 6u);
    wr32(m, enemy + 6u, left ? x - r->d[0] : x + r->d[0]); /* 0x0C0C54 / 0x0C0C6C */
    if (rd8(m, enemy + 1u) & (left ? 8u : 4u)) {       /* 0x0C0C58 / 0x0C0C70 */
        wr8(m, enemy + 0x60u, left ? 0u : 1u);         /* 0x0C0C60 / 0x0C0C78 */
        wr8(m, enemy + 0x65u, rd8(m, enemy + 0x65u) + 1u); /* 0x0C0C66 / 0x0C0C7C */
    }
    uint16_t y = rd16(m, enemy + 0xAu);
    if ((int16_t)y > 0x38) {                          /* 0x0C0C80-0x0C0C86 */
        uint16_t col = (rd16(m, enemy + 6u) >> 3) - 2u; /* 0x0C0C8A-0x0C0C90 */
        r->d[1] = low_word(r->d[1], col);
        r->d[2] = low_word(r->d[2], 4);               /* 0x0C0C92 */
        do {
            uint16_t row = (y >> 3) - (uint16_t)r->d[2] - 2u;
            uint8_t cell;
            r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[1]); /* 0x0C0C96 move.w d1,-(a7) */
            r->d[0] = low_word(r->d[0], row);        /* 0x0C0C98-0x0C0CA0 */
            r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[0]); /* 0x0C0CA2 move.w d0,-(a7) */
            r->a[7] -= 2u; wr16(m, r->a[7], 0u);     /* 0x0C0CA4 move.w #$0,-(a7) */
            r->a[7] -= 4u; wr32(m, r->a[7], r->a[5] - 0xAD8u); /* 0x0C0CA8 pea.l -$ad8(a5) */
            push_long(m, r, 0x000C0CB2u);            /* 0x0C0CAC jsr $2160 */
            cell = map_cell(m, r);
            r->d[0] = low_word(r->d[0], cell);       /* 0x0C0CB2 move.w $4(a7),d0 */
            r->a[7] += 0x0Au;                        /* 0x0C0CB6 lea $a(a7),a7 */
            if (!cell) {                             /* 0x0C0CBA-0x0C0CBC */
                uint8_t timer = rd8(m, enemy + 0x6Du) - 1u; /* 0x0C0CC6 */
                wr8(m, enemy + 0x6Du, timer);
                if ((timer & 0x80u) || (int8_t)rd8(m, enemy + 0x65u) > 10) {
                    /* 0x0C0CCA-0x0C0CD2 / 0x0C0CD8-0x0C0CE6 */
                    wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) | 1u);
                    wr8(m, enemy + 0x6Du, 0x7F);
                }
                break;
            }
            r->d[2] = low_word(r->d[2], (uint16_t)(r->d[2] - 1u)); /* 0x0C0CBE */
        } while ((uint16_t)r->d[2] != 0xFFFFu);
    }
    r->a[7] += 4u;                                   /* 0x0C0CEC */
    return 0;
}

/* ROM 0x0C0BDC: select the walking behavior by relative height */
static int h_0C0BDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint16_t y = rd16(m, enemy + 0xAu);
    if (rd16(m, enemy + 0x66u) != y)                  /* 0x0C0BDC-0x0C0BE4 */
        wr8(m, enemy + 0x65u, 0);                     /* 0x0C0BE6 */
    r->d[1] = low_word(r->d[1], y);                   /* 0x0C0BEA */
    if (y <= rd16(m, r->a[0] + 0xAu)) {              /* 0x0C0BEE-0x0C0BF2 */
        push_long(m, r, 0x0C0BF8u);                   /* 0x0C0BF4 */
        h_0C0C00(m, r);
    } else {
        push_long(m, r, 0x0C0BFEu);                   /* 0x0C0BFA */
        h_0C0C4E(m, r);
    }
    r->a[7] += 4u;                                   /* 0x0C0BF8 / 0x0C0BFE */
    return 0;
}

/* ROM 0x0C0B52: choose an attack based on the player's position */
static int h_0C0B52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], player = r->a[0];
    uint16_t dy = rd16(m, enemy + 0xAu) - rd16(m, player + 0xAu); /* 0x0C0B52-0x0C0B56 */
    if (dy & 0x8000u)
        dy = (uint16_t)-dy;                            /* 0x0C0B5A-0x0C0B5C */
    r->d[1] = low_word(r->d[1], dy);
    if (dy <= 0x20u) {                                 /* 0x0C0B5E-0x0C0B62 */
        int16_t dx = (int16_t)(rd16(m, enemy + 6u) - rd16(m, player + 6u)); /* 0x0C0B64-0x0C0B68 */
        r->d[2] = low_word(r->d[2], (uint16_t)dx);
        if (rd8(m, enemy + 0x60u) ? (dx >= 0 && dx <= 0x78) : (dx < 0 && dx >= -0x78)) {
            /* 0x0C0B6C-0x0C0B9C */
            if (dy) {
                wr8(m, enemy + 0x61u, 1);              /* 0x0C0B80 / 0x0C0B96 */
            } else if (!(rd8(m, enemy + 0x68u) & 4u)) { /* 0x0C0B9E-0x0C0BA4 */
                wr8(m, enemy + 0x61u, 2);              /* 0x0C0BA6 */
                wr8(m, enemy + 0x6Bu, 1);              /* 0x0C0BAC */
            }
        }
    }
    r->a[7] += 4u;                                    /* 0x0C0B86 / 0x0C0B9C / 0x0C0BB2 */
    return 0;
}

int Bb_0C0BB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    wr8(m, enemy + 0x6Bu, 0);                         /* 0x0C0BB4 */
    uint16_t timer = rd16(m, enemy + 0x62u) - 1u;       /* 0x0C0BB8 */
    wr16(m, enemy + 0x62u, timer);
    if (timer & 0x8000u) {                            /* 0x0C0BBC */
        wr16(m, enemy + 0x62u, 0xB4);                 /* 0x0C0BBE */
        wr8(m, enemy + 0x61u, 0);                     /* 0x0C0BC4 */
        wr8(m, enemy + 0x68u, rd8(m, enemy + 0x68u) | 2u); /* 0x0C0BCA */
    } else {
        push_long(m, r, 0x0C0BD6u);                   /* 0x0C0BD2 */
        h_0C0BDC(m, r);
        push_long(m, r, 0x0C0BDAu);                   /* 0x0C0BD6 */
        h_0C0B52(m, r);
    }
    r->a[7] += 4u;                                   /* 0x0C0BD0 / 0x0C0BDA */
    return 0;
}
