/* ROM 0x12E3F2: task body that sets up the "how to play" screen: clear the
 * eight word slots at A5-0x7F12..A5-0x7EF6, queue the 35 sound/scroll commands
 * of the table at 0x1324FE through 0x1324CC/0x000C58, and then run fourteen
 * fill blocks that paint the playfield rows and the four line layers for the
 * current stage-mode (the word at A5-0x7EC2 at 0x40013E picks the ascending or
 * the descending half of each block). After the last block the task suspends
 * (TRAP #5) and re-enters its draw loop; it never returns to a caller.
 *
 * Verified bit-exact against a within-frame segment capture
 * 0x12E3F2..0x12E6EE, i.e. the whole setup before the first suspension.
 *
 *   12E3F2  clr.l A5-0x7F12, -0x7F0E, ... (x8)
 *   12E412  bsr.w 0x1324CC               (queue the 0x1324FE command table)
 *   12E416  fourteen fill blocks, 0x12E6EE trap #5
 */
#include "ea_auto.h"

/* 0x000C58: append one 8-byte command (word length, long address, word value)
 * to the 0x30-slot DPRAM command list at 0x416000, count word at 0x417240.
 * Returns D0 = 0, or D0 = -1 when the queue is full. Every register is
 * preserved (movem.l D1-D2/A0/A2). */
static int s_000c58(const f3mem_t *m, uint32_t addr, uint32_t value, uint16_t len)
{
    uint16_t n = rd16(m, 0x00417240u);            /* 0x000C70 */
    uint32_t a2;

    if ((int16_t)n >= 0x30)                       /* 0x000C76 cmpi.w #$30 */
        return -1;                                /* 0x000CAC moveq #$FF */
    a2 = 0x00416000u + (uint32_t)(uint16_t)(n << 3);   /* 0x000C7C/0x000C84 */
    wr16(m, a2 + 0u, len);                        /* 0x000C86 move.w D1,(A2) */
    wr32(m, a2 + 2u, addr);                       /* 0x000C88 move.l A0,$2(A2) */
    wr16(m, a2 + 6u, (uint16_t)value);            /* 0x000C8C move.w D0,$6(A2) */
    wr16(m, 0x00417242u, 0x0002u);                /* 0x000C90 */
    wr16(m, 0x00417240u, (uint16_t)(n + 1u));     /* 0x000C98 addq.w #1 */
    return 0;
}

/* 0x1324CC: queue the (long address, long value) pairs of the table at
 * 0x1324FE with a length of 0x20 until the zero terminator. If the queue is
 * full the ROM suspends (trap #5 at 0x1324F4) and retries; a suspension is not
 * modellable here, so that path returns -1. Registers are preserved
 * (movem.l D0-D7/A0-A4). */
static int s_1324cc(const f3mem_t *m)
{
    uint32_t a0 = 0x001324FEu;

    for (;;) {
        uint32_t addr = rd32(m, a0);              /* 0x1324D4 move.l (A0)+,D1 */

        a0 += 4u;
        if (addr == 0u)                           /* 0x1324D6 beq */
            return 0;
        {
            uint32_t value = rd32(m, a0);         /* 0x1324DA move.l (A0)+,D2 */

            a0 += 4u;
            if (s_000c58(m, addr, value, 0x0020u) < 0)   /* 0x1324E6 jsr 0x000C58 */
                return -1;                        /* 0x1324F4 trap #5: suspends */
        }
    }
}

/* 0x12E42C move.w D1,(A0)+ / dbra D0 (ascending) or 0x12E444 move.w D1,-(A0)
 * / dbra D0 (descending). Returns the A0 the dbf loop leaves. */
static uint32_t s_fill(const f3mem_t *m, uint32_t up, uint32_t down, uint16_t n, uint16_t v, int desc)
{
    uint32_t i;

    if (!desc)
        for (i = 0; i <= (uint32_t)n; i++)
            wr16(m, up + 2u * i, v);
    else
        for (i = 0; i <= (uint32_t)n; i++)
            wr16(m, down - 2u * i, v);
    return desc ? down - 2u * ((uint32_t)n + 1u) : up + 2u * ((uint32_t)n + 1u);
}

typedef struct {
    uint32_t up, down;
    uint16_t n, v;
} fill_t;

static const fill_t s_fills[14] = {
    /*  0: 0x12E416 */ { 0x620432u, 0x6205CEu, 0x00E6u, 0x1800u },
    /*  1: 0x12E44A */ { 0x620632u, 0x6207CEu, 0x00E6u, 0x1C00u },
    /*  2: 0x12E47E */ { 0x620832u, 0x6209CEu, 0x00E6u, 0x2000u },
    /*  3: 0x12E4B2 */ { 0x620C32u, 0x620DCEu, 0x00E6u, 0x2800u },
    /*  4: 0x12E4E6 */ { 0x620E32u, 0x620FCEu, 0x00E6u, 0x2C00u },
    /*  5: 0x12E51A */ { 0x627430u, 0x6275D0u, 0x0000u, 0xF300u },
    /*  6: 0x12E54E */ { 0x62B030u, 0x62B1D0u, 0x0000u, 0x1002u },
    /*  7: 0x12E582 */ { 0x62B230u, 0x62B3D0u, 0x0000u, 0x1008u },
    /*  8: 0x12E5B6 */ { 0x62B430u, 0x62B5D0u, 0x0000u, 0x1444u },
    /*  9: 0x12E5EA */ { 0x62B630u, 0x62B7D0u, 0x0000u, 0x100Cu },
    /* 10: 0x12E61E */ { 0x62B032u, 0x62B1CEu, 0x00E6u, 0x3002u },
    /* 11: 0x12E652 */ { 0x62B232u, 0x62B3CEu, 0x00E6u, 0x3408u },
    /* 12: 0x12E686 */ { 0x62B432u, 0x62B5CEu, 0x00E6u, 0x7004u },
    /* 13: 0x12E6BA */ { 0x62B632u, 0x62B7CEu, 0x00E6u, 0x100Cu },
};

int Ea_12E3F2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    int desc, k, rc;

    /* 0x12E3F2..0x12E40E: clr.l on the eight long slots */
    wr32(m, a5 - 0x7F12u, 0u);
    wr32(m, a5 - 0x7F0Eu, 0u);
    wr32(m, a5 - 0x7F0Au, 0u);
    wr32(m, a5 - 0x7F06u, 0u);
    wr32(m, a5 - 0x7F02u, 0u);
    wr32(m, a5 - 0x7EFEu, 0u);
    wr32(m, a5 - 0x7EFAu, 0u);
    wr32(m, a5 - 0x7EF6u, 0u);

    /* 0x12E412 bsr.w 0x1324CC */
    push_long(m, r, 0x0012E416u);
    rc = s_1324cc(m);
    if (rc < 0)
        return -1;                            /* the ROM suspends and retries */
    r->a[7] += 4;                             /* 0x1324CC rts pops the return address */

    /* 0x12E416 (tst.w A5-0x7EC2) .. 0x12E6EA: fourteen linear fill blocks */
    desc = rd16(m, 0x40013Eu) != 0u;
    for (k = 0; k < 14; k++) {
        a0 = s_fill(m, s_fills[k].up, s_fills[k].down, s_fills[k].n, s_fills[k].v, desc);
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;     /* dbra leaves -1 */
        d1 = (d1 & 0xFFFF0000u) | s_fills[k].v;
    }

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    return 0;                                  /* 0x12E6EE trap #5: suspends here */
}
