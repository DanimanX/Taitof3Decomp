/* ROM 0x015516: right-wall collision check (type 5, direction D5 = -8) for object A6
 * with hitbox A4 against map A5-0xB22. If X + x1 >= 0x130, snaps to column 0x26;
 * else scans column (X + x1) >> 3 over clamped rows [2, 0x1B] for solid tiles (0).
 * Snaps only when at least one tile is solid and the bottom-most row is solid,
 * writing X.hi = (col << 3) - x1 - 1, X.lo = 0xFFFF, and bits 1..2 of +1.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

#define MI(a, b) (((uint16_t)((uint16_t)(a) - (uint16_t)(b))) & 0x8000u)
#define ASR3(x) ((uint16_t)((int16_t)(uint16_t)(x) >> 3))
#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

static uint16_t clamp_row(uint16_t v)
{
    if (!MI(v, 0x1Bu))
        return 0x1Bu;
    if (MI(v, 2u))
        return 2u;
    return v;
}

static int s_015516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint16_t x1 = rd16(m, a4 + 2u);
    uint16_t d7 = (uint16_t)(rd16(m, a6 + 6u) + x1); /* 0x01551A-0x01551E */
    uint16_t y = rd16(m, a6 + 0x0Au);
    uint16_t d4, d5;
    uint32_t a0;
    uint8_t d6;

    if (!MI(d7, 0x0130u)) {                    /* 0x015522-0x015526 */
        d7 = 0x26u;                             /* 0x015528 */
    } else {
        d7 >>= 3;                               /* 0x01552E */
        d4 = clamp_row(ASR3((uint16_t)(rd16(m, a4 + 4u) + y))); /* 0x015530-0x01554C */
        d5 = clamp_row(ASR3((uint16_t)(rd16(m, a4 + 6u) + y))); /* 0x015550-0x01556C */
        d5 = (uint16_t)(d5 - d4);               /* 0x015570 */
        a0 = a5 - 0x0B22u + SX((uint16_t)((uint32_t)d4 * 0x24u + d7)); /* 0x015572-0x015578 */
        d6 = 0u;                                /* 0x01557E */
        for (;;) {
            if (rd8(m, a0) == 0u)               /* 0x015580-0x015584 */
                d6 = (uint8_t)(d6 - 1u);
            a0 += 0x24u;                        /* 0x015586 */
            if (d5-- == 0u)                     /* 0x01558A */
                break;
        }
        if (d6 == 0u || rd8(m, a0 - 0x24u) != 0u) /* 0x01558E-0x015596 */
            goto out;
    }
    d7 = (uint16_t)((uint16_t)(d7 << 3) - x1 - 1u); /* 0x015598-0x01559E */
    wr16(m, a6 + 6u, d7);                       /* 0x0155A0 */
    wr16(m, a6 + 8u, 0xFFFFu);                  /* 0x0155A4 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x06u)); /* 0x0155AA-0x0155B0 */
out:
    r->a[7] += 4u;                              /* 0x0155B6-0x0155BA */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d3-d7/a0-a1/a6 at entry (movem.l d3-d7/a0-a1/a6,-(a7))
 * and pops it before the rts; the body is s_015516 (unchanged translation). */
int Bb_015516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x20u;                    /* movem.l d3-d7/a0-a1/a6,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[3]);
    wr32(m, r->a[7] + 0x04u, r->d[4]);
    wr32(m, r->a[7] + 0x08u, r->d[5]);
    wr32(m, r->a[7] + 0x0Cu, r->d[6]);
    wr32(m, r->a[7] + 0x10u, r->d[7]);
    wr32(m, r->a[7] + 0x14u, r->a[0]);
    wr32(m, r->a[7] + 0x18u, r->a[1]);
    wr32(m, r->a[7] + 0x1Cu, r->a[6]);
    rc = s_015516(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
