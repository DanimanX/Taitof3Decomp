/* ROM 0x13869C: per-frame tick of the "moving" slot whose pointer sits at
 * A5+0x3722 (A5 = 0x408000). A1 = slot pointer, A0 = A1+0x44 (position pair
 * source). Once the counter at A5+0x1BAC has reached 0x38 (unsigned) the slot
 * is disarmed: A5+0x3722 = 0 and (A1) = 0. Otherwise, while A5+0x1CF2 > 0, an
 * 0xD6 command pair (X = word(A1+0xC) - word(A5+0x1BC4) - 0x10,
 * Y = word(A1+0x10) - word(A5+0x1BC6)) is queued onto the buffer at
 * A5+0x1D04; then the four 16.16 fixup longs at A0+8/+0xC/+0x10/+0x14 get the
 * deltas added to BOTH halves and land in A1+0x24/+0x2C/+0x34/+0x3C, and the
 * slot is re-armed with its own entry 0x13869C. */
#include "ea_auto.h"

int Ea_13869C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a7 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0, a1;
    uint16_t dx, dy, w;

    a1 = rd32(m, a5 + 0x3722u);                    /* 0x13869C movea.l $3722(a5),a1 */

    /* 0x1386A0 cmpi.w #$38,$1bac(a5) ; bcs.w $1386b2 -- counter >= 0x38 -> disarm */
    if ((uint16_t)rd16(m, a5 + 0x1BACu) >= 0x0038u) {
        wr32(m, a5 + 0x3722u, 0u);                 /* 0x1386AA clr.l $3722(a5) */
        wr32(m, a1, 0u);                           /* 0x1386AE clr.l (a1) */
        r->a[1] = a1;
        r->a[7] = a7 + 4u;                         /* 0x1386B0 rts */
        return 0;
    }

    a0 = rd32(m, a1 + 0x44u);                      /* 0x1386B2 movea.l $44(a1),a0 */
    a7 -= 12u;                                     /* 0x1386B6 movem.l d0-d1/a0,-(a7) */
    wr32(m, a7 + 8u, a0);
    wr32(m, a7 + 4u, d1);
    wr32(m, a7 + 0u, d0);

    dx = (uint16_t)rd16(m, a1 + 0x0Cu);            /* 0x1386BA move.w $c(a1),d0 */
    dy = (uint16_t)rd16(m, a1 + 0x10u);            /* 0x1386BE move.w $10(a1),d1 */
    dx = (uint16_t)(dx - (uint16_t)rd16(m, a5 + 0x1BC4u)); /* 0x1386C2 sub.w */
    dy = (uint16_t)(dy - (uint16_t)rd16(m, a5 + 0x1BC6u)); /* 0x1386C6 sub.w */
    dx = (uint16_t)(dx - 0x0010u);                 /* 0x1386CA subi.w #$10,d0 */

    /* 0x1386CE tst.w $1cf2(a5) ; beq.b $1386f6 */
    if ((uint16_t)rd16(m, a5 + 0x1CF2u) != 0u) {
        a0 = rd32(m, a5 + 0x1D04u);                /* 0x1386D4 movea.l $1d04(a5),a0 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x1386D8 clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x1386DA clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0x00D6u);            /* 0x1386DC move.w #$d6,-(a0) */
        a0 -= 2u; wr16(m, a0, dy);                 /* 0x1386E0 move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, dx);                 /* 0x1386E2 move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x1386E4 clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x1386E6 clr.w -(a0) */
        a0 -= 4u; wr32(m, a0, 0x00034156u);        /* 0x1386E8 move.l #$34156,-(a0) */
        w = (uint16_t)((uint16_t)rd16(m, a5 + 0x1CF2u) - 1u); /* 0x1386EE subq.w #1 */
        wr16(m, a5 + 0x1CF2u, w);
        wr32(m, a5 + 0x1D04u, a0);                 /* 0x1386F2 move.l a0,$1d04(a5) */
    }

    d0 = rd32(m, a7 + 0u);                         /* 0x1386F6 movem.l (a7)+,d0-d1/a0 */
    d1 = rd32(m, a7 + 4u);
    a0 = rd32(m, a7 + 8u);
    a7 += 12u;

    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)rd16(m, a1 + 0x0Cu); /* 0x1386FA */
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)rd16(m, a1 + 0x10u);/* 0x1386FE */

    /* 0x138702..0x13870E: add the X delta to both 16-bit halves of A0+8 */
    d1 = rd32(m, a0 + 0x08u);
    d1 = (d1 & 0xFFFF0000u) | ((d1 + (d0 & 0xFFFFu)) & 0xFFFFu);
    d1 = (d1 << 16) | (d1 >> 16);
    d1 = (d1 & 0xFFFF0000u) | ((d1 + (d0 & 0xFFFFu)) & 0xFFFFu);
    d1 = (d1 << 16) | (d1 >> 16);
    wr32(m, a1 + 0x24u, d1);                       /* 0x13870E */

    /* 0x138712..0x13871E: same with the Y delta on A0+0xC */
    d3 = rd32(m, a0 + 0x0Cu);
    d3 = (d3 & 0xFFFF0000u) | ((d3 + (d2 & 0xFFFFu)) & 0xFFFFu);
    d3 = (d3 << 16) | (d3 >> 16);
    d3 = (d3 & 0xFFFF0000u) | ((d3 + (d2 & 0xFFFFu)) & 0xFFFFu);
    d3 = (d3 << 16) | (d3 >> 16);
    wr32(m, a1 + 0x2Cu, d3);                       /* 0x13871E */

    /* 0x138722..0x13872E: X delta on A0+0x10 */
    d1 = rd32(m, a0 + 0x10u);
    d1 = (d1 & 0xFFFF0000u) | ((d1 + (d0 & 0xFFFFu)) & 0xFFFFu);
    d1 = (d1 << 16) | (d1 >> 16);
    d1 = (d1 & 0xFFFF0000u) | ((d1 + (d0 & 0xFFFFu)) & 0xFFFFu);
    d1 = (d1 << 16) | (d1 >> 16);
    wr32(m, a1 + 0x34u, d1);                       /* 0x13872E */

    /* 0x138732..0x13873E: Y delta on A0+0x14 */
    d3 = rd32(m, a0 + 0x14u);
    d3 = (d3 & 0xFFFF0000u) | ((d3 + (d2 & 0xFFFFu)) & 0xFFFFu);
    d3 = (d3 << 16) | (d3 >> 16);
    d3 = (d3 & 0xFFFF0000u) | ((d3 + (d2 & 0xFFFFu)) & 0xFFFFu);
    d3 = (d3 << 16) | (d3 >> 16);
    wr32(m, a1 + 0x3Cu, d3);                       /* 0x13873E */

    wr32(m, a1, 0x013869Cu);                       /* 0x138742 move.l #$13869c,(a1) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = a7 + 4u;                             /* 0x138748 rts pops the caller's PC */
    return 0;
}
