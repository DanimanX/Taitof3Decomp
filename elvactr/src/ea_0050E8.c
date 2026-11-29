/* ROM 0x0050E8: rotate the two-slot pointer ring at A5+0x1CE2..0x1CE6 (the
 * 0x508A helper re-points the slot chosen by bit 15 of A5+0x1CE4 at the buffer
 * held in A5+0x1CE2, zeroes the old descriptor's word 0 and re-arms both
 * descriptor words) and then run the three update stages 0x5068, 0x5018 and
 * 0x5048.  D0/D1/A0/A1 are saved around all of it with movem.
 *
 *   0050E8  movem.l d0-d1/a0-a1,-(A7)
 *   0050EC  bsr.b  0x508A          ; ring rotate (untranslated callee)
 *   0050EE  bsr.w  0x5068
 *   0050F2  bsr.w  0x5018
 *   0050F6  bsr.w  0x5048
 *   0050FA  movem.l (A7)+,d0-d1/a0-a1
 *   0050FE  rts
 */
#include "ea_auto.h"

/* ROM 0x00508A: rotate the two-slot ring.
 *
 *   00508A  D0.w = word A5+0x1CE4, AND #$7FF0
 *   005092  cmp.w #$3FF0,D0 ; bls 0x50A6   (unsigned <=)
 *   00509A  andi.w #$8000,$1CE4(A5) ; ori.w #$3FF0,$1CE4(A5)
 *   0050A6  bfextu $1CE2(A5){16:1},D0      = bit 15 of word A5+0x1CE4
 *   0050AC  A0 = A5+0x1CE6 + D0.w*4        slot of the *old* descriptor
 *   0050B2  A1 = (A0) ; clr.w 0xC(A1)      drop the old descriptor
 *   0050B8  A1 = (A5+0x1CE2) ; (A0) = A1   publish the new pointer
 *   0050BE  clr.w (A1)
 *   0050C0  D0.w = ror.w #5 ; D0.w |= #$83FF ; 0xC(A1) = D0.w
 *   0050CA  D0 = long A5+0x1CE2 & #$FFFF8000 ; D0.w |= #$3FF0
 *   0050D8  A1 = D0 ; clr.w (A1)
 *   0050DC  D0.w >>= 4 ; D0.w |= #$8000 ; 0xC(A1) = D0.w
 *   0050E6  rts
 *
 * Leaves D0/A0/A1 clobbered (the caller restores them); pops its own bsr
 * return address. */
static int ea_00508A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint32_t a0, a1;
    uint16_t lo;
    uint32_t sel;

    /* 0x00508A/0x00508E: D0.w = (word A5+0x1CE4) & 0x7FF0 */
    lo = (uint16_t)(rd16(m, a5 + 0x1CE4u) & 0x7FF0u);
    d0 = lo;

    /* 0x005092/0x005096: bls 0x50A6 when (unsigned)D0.w <= 0x3FF0 */
    if (lo > 0x3FF0u) {
        /* 0x00509A andi.w #$8000,$1CE4(A5) */
        wr16(m, a5 + 0x1CE4u,
             (uint16_t)(rd16(m, a5 + 0x1CE4u) & 0x8000u));
        /* 0x0050A0 ori.w #$3FF0,$1CE4(A5) */
        wr16(m, a5 + 0x1CE4u,
             (uint16_t)(rd16(m, a5 + 0x1CE4u) | 0x3FF0u));
    }

    /* 0x0050A6 bfextu $1CE2(A5){16:1},D0: base = MSB of the byte at A5+0x1CE2,
     * so bit 16 is the MSB of the word at A5+0x1CE4; zero-extended into D0. */
    sel = (uint32_t)((rd16(m, a5 + 0x1CE4u) >> 15) & 1u);
    d0 = sel;

    /* 0x0050AC lea.l $1CE6(A5,D0.w*4),A0 */
    a0 = a5 + 0x1CE6u + (uint32_t)((int32_t)(int16_t)sel * 4);
    r->a[0] = a0;

    /* 0x0050B2 movea.l (A0),A1 ; 0x0050B4 clr.w 0xC(A1) */
    a1 = rd32(m, a0);
    r->a[1] = a1;
    wr16(m, a1 + 0x0Cu, 0u);

    /* 0x0050B8 movea.l $1CE2(A5),A1 ; 0x0050BC move.l A1,(A0) */
    a1 = rd32(m, a5 + 0x1CE2u);
    r->a[1] = a1;
    wr32(m, a0, a1);

    /* 0x0050BE clr.w (A1) */
    wr16(m, a1, 0u);

    /* 0x0050C0 ror.w #5,D0 ; 0x0050C2 ori.w #$83FF,D0 */
    d0 = (uint32_t)(uint16_t)(((uint16_t)sel >> 5) | ((uint16_t)sel << 11));
    d0 = (uint32_t)(uint16_t)((uint16_t)d0 | 0x83FFu);

    /* 0x0050C6 move.w D0,0xC(A1) */
    wr16(m, a1 + 0x0Cu, (uint16_t)d0);

    /* 0x0050CA move.l $1CE2(A5),D0 ; 0x0050CE andi.l #$FFFF8000,D0 */
    d0 = rd32(m, a5 + 0x1CE2u) & 0xFFFF8000u;

    /* 0x0050D4 ori.w #$3FF0,D0 */
    d0 |= 0x3FF0u;

    /* 0x0050D8 movea.l D0,A1 ; 0x0050DA clr.w (A1) */
    a1 = d0;
    r->a[1] = a1;
    wr16(m, a1, 0u);

    /* 0x0050DC lsr.w #4,D0 ; 0x0050DE ori.w #$8000,D0 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)(((uint16_t)d0 >> 4) | 0x8000u);

    /* 0x0050E2 move.w D0,0xC(A1) */
    wr16(m, a1 + 0x0Cu, (uint16_t)d0);

    r->d[0] = d0;

    /* 0x0050E6 rts: pop the bsr return address */
    r->a[7] += 4u;
    return 0;
}

int Ea_0050E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t base;

    /* 0x0050E8 movem.l d0-d1/a0-a1,-(A7) */
    base = r->a[7] - 16u;
    r->a[7] = base;
    wr32(m, base + 0u, d0);
    wr32(m, base + 4u, d1);
    wr32(m, base + 8u, a0);
    wr32(m, base + 12u, a1);

    /* 0x0050EC bsr.b 0x508A */
    push_long(m, r, 0x0050EEu);
    ea_00508A(m, r);

    /* 0x0050EE bsr.w 0x5068 */
    push_long(m, r, 0x0050F2u);
    Ea_005068(m, r);

    /* 0x0050F2 bsr.w 0x5018 */
    push_long(m, r, 0x0050F6u);
    Ea_005018(m, r);

    /* 0x0050F6 bsr.w 0x5048 */
    push_long(m, r, 0x0050FAu);
    Ea_005048(m, r);

    /* 0x0050FA movem.l (A7)+,d0-d1/a0-a1 */
    r->d[0] = rd32(m, base + 0u);
    r->d[1] = rd32(m, base + 4u);
    r->a[0] = rd32(m, base + 8u);
    r->a[1] = rd32(m, base + 12u);
    r->a[7] = base + 16u;

    /* 0x0050FE rts */
    r->a[7] = base + 20u;                          /* entry SP + 4 */
    return 0;
}
