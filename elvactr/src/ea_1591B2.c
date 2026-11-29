/* ROM 0x1591B2: initialise one 0x5B2-byte effect/multi-part slot at A2 (the
 * caller passes A2 = A5+0x37B4 + n*0x5B2, A4 = the parent object):
 *
 *   1591B2  D1 = 10 ; A1 = A2+2
 *   1591BA  loop: word (A1) = 0, 2(A1) = 0, 6(A1) = 0 ; A1 += 0x24 ; dbra
 *           (11 entries of 0x24 bytes, three words each)
 *   1591D4  A3 = 0x1594FA (default part table)
 *   1591D8  D1 = word A4+0x4A ; D0 = word A4+0x46 ; jsr 0x0BD9F2 (map probe)
 *   1591E6  D0.w -= 4 ; bgt over word A4+0x4A -> keep that table
 *           else D0.w += 4, word A4+0x4A = D0.w, A3 = 0x159424
 *   1591FA  word A2+0x5B0 = word[0x1595E8] (=3)
 *           word A2+0x5A6 = 0 ; A2+0x5A8 = 0 ; A2+0x5AE = 0
 *           A1 = A2+2 ; long A2+0x5AA = A1
 *           word (A1) = 0xFFFF ; 2(A1) = 0 ; 6(A1) = 0 ; 0x12(A1) = 0
 *           word 0x16(A1) = word (A3) ; long 0xE(A1) = long 2(A3)
 *           word 0xA(A1) = word 6(A3) ; word 0xC(A1) = word 8(A3)
 *   159248  A3 += 0x10 ; long A2+0x5A2 = A3
 *   159250  long A2+0x5AA += 0x24 ; word A2+0x5AE += 1 ; rts
 *
 * Every register but D0/D1/A0/A1/A3 is left as it was (A3 ends at the used
 * table entry + 0x10). D0.w is the probe key (or key-4 when the bgt skipped
 * the update). */
#include "ea_auto.h"

/* ------------------------------------------------------------------------
 * Local copy of 0x0BD9F2 (the map probe), because the accepted
 * elvactr/src/ea_0BD9F2.c returns 0x8000 off-map while the ROM's
 * 0x0BD9BC does `move.w #$7fff,d0`; that sentinel is what 0x1591E6 compares.
 * D3 is 0xFF on entry, so only the 0x0BDA8E scan arm is reachable.
 * ---------------------------------------------------------------------- */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

static uint32_t h_probe(const f3mem_t *m, uint32_t a5, uint32_t d0in,
                        uint16_t d1w, uint32_t *a0out)
{
    uint16_t d0 = (uint16_t)d0in, d2 = (uint16_t)d0in, d4, d3, w;
    uint32_t a0, a1, a2;
    int in_map = 1;

    /* 0x0BD9FA..0x0BDA14: row / column range checks */
    d4 = (uint16_t)(d1w - rd16(m, a5 + 0x099Au));
    d4 = asr_w(d4, 1);
    if (d4 >= rd16(m, a5 + 0x099Eu))
        in_map = 0;
    if (in_map) {
        d4 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));
        d4 = asr_w(d4, 2);
        if (d4 >= rd16(m, a5 + 0x099Cu))
            in_map = 0;
    }

    if (in_map) {
        /* 0x0BDA16..0x0BDA2E */
        a0 = rd32(m, a5 + 0x0988u);
        d4 = rd16(m, a0 + sx16(d4) * 2u);
        d4 = (uint16_t)(0u - d4);
        a0 += sx16(rd16(m, a0 + sx16(d4) * 2u - 2u));
        a0 -= 4u;
        do {
            a0 += 4u;
        } while ((int16_t)d1w > (int16_t)rd16(m, a0));
        d0 = rd16(m, a0);
        a0 += 2u;
        a0 += sx16(rd16(m, a0));
    } else {
        d0 = 0x7FFFu;                          /* 0x0BD9BC */
        a0 = 0x000BD5AEu;
    }

    /* 0x0BDA8E..0x0BDAD6: scan the live object list for a containing box */
    d3 = rd16(m, 0x41B818u);
    if ((int16_t)d3 >= 0) {
        a2 = 0x41B81Cu;
        for (;;) {
            a1 = rd32(m, a2);
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0u && !outside(m, a1 + 0x24u, d2)) {
                w = rd16(m, a1 + 0x2Cu);
                if ((int16_t)d0 > (int16_t)w && (int16_t)d1w <= (int16_t)w) {
                    d0 = w;
                    a0 = a1 + 0x24u;
                }
            }
            if (!outside(m, a1 + 0x34u, d2)) {
                w = rd16(m, a1 + 0x3Cu);
                if ((int16_t)d0 > (int16_t)w && (int16_t)d1w <= (int16_t)w) {
                    d0 = w;
                    a0 = a1 + 0x34u;
                }
            }
            if (d3 == 0u)
                break;
            d3 = (uint16_t)(d3 - 1u);
        }
    }
    *a0out = a0;
    return (d0in & 0xFFFF0000u) | d0;
}

int Ea_1591B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a1, a3;
    unsigned i;

    /* 0x1591B2..0x1591D0: clear the 11 sub-entries at A2+2 */
    a1 = a2 + 2u;
    for (i = 0; i < 11u; i++) {
        wr16(m, a1 + 0u, 0u);                  /* 0x1591BA */
        wr16(m, a1 + 2u, 0u);                  /* 0x1591BE */
        wr16(m, a1 + 6u, 0u);                  /* 0x1591C4 */
        a1 += 0x24u;                           /* 0x1591CA */
    }

    /* 0x1591D8..0x1591E0: map probe at the parent's (x,y) */
    a3 = 0x001594FAu;                          /* 0x1591D4 lea */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    d0 = h_probe(m, a5, d0, (uint16_t)d1, &r->a[0]);   /* jsr 0x0BD9F2 */

    /* 0x1591E6..0x1591F6 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 4u);
    if ((int16_t)d0 > (int16_t)rd16(m, a4 + 0x4Au)) {
        /* taken: keep A3 = 0x1594FA, D0.w = probe-4 */
    } else {
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 4u);
        wr16(m, a4 + 0x4Au, (uint16_t)d0);
        a3 = 0x00159424u;                      /* 0x1591F6 lea */
    }

    /* 0x1591FA..0x159214 */
    wr16(m, a2 + 0x5B0u, rd16(m, 0x001595E8u));
    wr16(m, a2 + 0x5A6u, 0u);
    wr16(m, a2 + 0x5A8u, 0u);
    wr16(m, a2 + 0x5AEu, 0u);
    a1 = a2 + 2u;
    wr32(m, a2 + 0x5AAu, a1);

    /* 0x15921C..0x15923C: seed the first sub-entry from the table */
    wr16(m, a1 + 2u, 0u);
    wr16(m, a1 + 6u, 0u);
    wr16(m, a1 + 0u, 0xFFFFu);
    wr16(m, a1 + 0x12u, 0u);
    wr16(m, a1 + 0x16u, rd16(m, a3 + 0u));
    wr32(m, a1 + 0x0Eu, rd32(m, a3 + 2u));
    wr16(m, a1 + 0x0Au, rd16(m, a3 + 6u));
    wr16(m, a1 + 0x0Cu, rd16(m, a3 + 8u));

    /* 0x159248..0x15925C */
    a3 += 0x10u;
    wr32(m, a2 + 0x5A2u, a3);
    wr32(m, a2 + 0x5AAu, rd32(m, a2 + 0x5AAu) + 0x24u);
    wr16(m, a2 + 0x5AEu, (uint16_t)(rd16(m, a2 + 0x5AEu) + 1u));

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[3] = a3;
    r->a[7] = r->a[7] + 4u;                    /* rts */
    return 0;
}
