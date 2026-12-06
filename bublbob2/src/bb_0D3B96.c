/* ROM 0x0D3B96: scan the block row in both directions when requested.
 * Request state 2 if fewer than five empty columns were traversed.
 * Fix: reproduce the movem.l d0-d5/a0-a1 frame (and its restore), the pushed
 * map/row/column probe arguments and the 0x2160 frame, and leave D0 = row at
 * each probe; the epilogue restores the saved registers.
 * Fixed (stack compare): whole entry frame was missing: movem.l d0-d5/a0-a1, the probe args (col,row,0,map,ret), the 0x2160 d0/a0 frame and the epilogue restore
 */
#include "bb_auto.h"

/* ROM 0x002160: look up a cell in the 36-column map. The callee saves
 * D0/A0 and returns the byte as a word in its stack arguments. */
static void read_map_tile(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u);                           /* 0x002160 movem.l d0/a0,-(a7) */
    uint32_t map = rd32(m, sp + 4u);                     /* 0x002164 */
    uint16_t row = rd16(m, sp + 10u);                    /* 0x002168 */
    int16_t offset = (int16_t)(uint16_t)(row * 0x24u + rd16(m, sp + 12u)); /* 0x00216C-0x002170 */
    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)offset)); /* 0x002174-0x00217C */
    r->a[7] = sp + 4u;                                   /* 0x002180-0x002184 */
}

/* Push the 0x2160 arguments and return the probed tile. */
static uint16_t probe_tile(const f3mem_t *m, f3regs_t *r,
                           uint16_t row, uint16_t column, uint32_t ret)
{
    push_word(m, r, column);                             /* 0x0D3BB4 / 0x0D3BEE move.w d1,-(a7) */
    push_word(m, r, row);                                /* 0x0D3BBE / 0x0D3BF8 move.w d0,-(a7) */
    push_word(m, r, 0u);                                 /* 0x0D3BC0 / 0x0D3BFA move.w #0,-(a7) */
    push_long(m, r, r->a[5] - 0x0AD8u);                  /* 0x0D3BC4 / 0x0D3BFE pea -$ad8(a5) */
    push_long(m, r, ret);                                /* 0x0D3BC8 / 0x0D3C02 jsr $2160.l */
    read_map_tile(m, r);
    uint16_t tile = rd16(m, r->a[7] + 4u);
    r->a[7] += 10u;                                      /* 0x0D3BD2 / 0x0D3C0C lea $a(a7),a7 */
    return tile;
}

int Bb_0D3B96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    push_movem(m, r, 0x033Fu);                           /* 0x0D3B96 movem.l d0-d5/a0-a1,-(a7) */
    uint8_t flags = rd8(m, enemy + 0x6Eu);               /* 0x0D3B9A-0x0D3BA0 */

    if (flags & 8u) {
        uint16_t first = (uint16_t)((rd16(m, enemy + 6u) >> 3) - 2u); /* 0x0D3BAC-0x0D3BB2 */
        uint16_t row = (uint16_t)((rd16(m, enemy + 0xAu) >> 3) - 1u); /* 0x0D3BB6-0x0D3BBC */
        uint16_t count = 0u;                                  /* 0x0D3BAA moveq #0,d2 */
        uint16_t column = first;

        wr8(m, enemy + 0x6Eu, flags & (uint8_t)~8u);          /* 0x0D3BA4 */
        r->d[0] = set_word(r->d[0], row);                     /* 0x0D3BBE the callee saves D0 */
        while (probe_tile(m, r, row, column, 0x0D3BCEu) == 0u) { /* 0x0D3BB4-0x0D3BD8 */
            column++;                                         /* 0x0D3BDA */
            count++;                                          /* 0x0D3BDC */
            if ((int16_t)column > 0x24)                       /* 0x0D3BDE-0x0D3BE4 */
                break;
        }
        column = first;                                       /* 0x0D3BE6-0x0D3BEC */
        row = (uint16_t)((rd16(m, enemy + 0xAu) >> 3) - 1u);   /* 0x0D3BF0-0x0D3BF6 */
        r->d[0] = set_word(r->d[0], row);                     /* 0x0D3BF8 the callee saves D0 */
        while (probe_tile(m, r, row, column, 0x0D3C08u) == 0u) { /* 0x0D3BEE-0x0D3C12 */
            column--;                                         /* 0x0D3C14 */
            count++;                                          /* 0x0D3C16 */
            if (column & 0x8000u)                             /* 0x0D3C18-0x0D3C1C */
                break;
        }
        if ((int16_t)count < 5)                               /* 0x0D3C1E-0x0D3C22 */
            wr8(m, enemy + 0x63u, 2u);                        /* 0x0D3C24 */
    }
    /* 0x0D3C2A movem.l (a7)+,d0-d5/a0-a1: restore the saved registers. */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[7] += 36u;                                           /* 0x0D3C2A-0x0D3C2E + rts */
    return 0;
}
