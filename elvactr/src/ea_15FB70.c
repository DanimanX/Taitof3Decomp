/* ROM 0x15FB70: per-frame task step of a "screen-enter" object - ask 0x150302
 * whether the object is still active (if it is, seed the script pointer at
 * +0x1C with 0x15F9B4 and the sprite block pointer at +0x20 with A4+0x34),
 * then build the render box at A5-0xAE4, flag it, run the sprite-pool
 * collision pass, and finish in the shared object step at 0x003AAC.
 *
 *   15FB70  jsr $150302 ; beq.w $15FB8E
 *   15FB7A  move.l #$15F9B4,$1C(A4)
 *   15FB82  lea $34(A4),A0 ; move.l A0,$20(A4) ; clr.w $44(A4)
 *   15FB8E  lea $3794(A5),A2 ; jsr $1503F8
 *   15FB98  bset.b #1,-$AD8(A5)
 *   15FB9E  jsr $A66FE ; jmp $3AAC
 *
 * The 0x15FB70 window ends at 0x15FB8E (the beq target) in the Ghidra seed,
 * but the ROM falls straight through into it: the captured post state shows
 * the effects of 0x1503F8, 0xA66FE (A0 = end of the A5-0x1568 slot loop) and
 * of the 0x3AAC step (A1 = +8(A4), A2 = render slot - 0x12, D0 = +4(A4)). */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* cmp2.w <bounds>,Dn: C set (= bcs taken) when v is outside {lo,hi}. */
static int out_of_bounds(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x1503F8 (leaf): build the render box of the object in A4 at A5-0xAE4:
 * origin words +0x70/+0x72 and +0x74 (swapped by the +0xAC flip flag), then
 * sizes, then the +0x46/+0x4A origin, and clear the draw flags at A5-0xAD8.
 * Entered by jsr, so it pops its own return address. */
static int Sub_1503F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    if ((int16_t)rd16(m, a4 + 0x00ACu) != 0)       /* 0x1503F8 tst.w $ac(a4) */
        d0 = wset(d0, rd16(m, a4 + 0x0072u));      /* 0x150404 move.w $72(a4),d0 */
    else
        d0 = wset(d0, rd16(m, a4 + 0x0070u));      /* 0x1503FE move.w $70(a4),d0 */
    wr16(m, a5 - 0x0AE4u, (uint16_t)d0);           /* 0x150408 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0076u))); /* 0x15040C add.w $76(a4),d0 */
    wr16(m, a5 - 0x0AE2u, (uint16_t)d0);           /* 0x150410 */
    d0 = wset(d0, rd16(m, a4 + 0x0074u));          /* 0x150414 move.w $74(a4),d0 */
    wr16(m, a5 - 0x0AE0u, (uint16_t)d0);           /* 0x150418 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0078u))); /* 0x15041C add.w $78(a4),d0 */
    wr16(m, a5 - 0x0ADEu, (uint16_t)d0);           /* 0x150420 */

    d0 = wset(d0, rd16(m, a4 + 0x0046u));          /* 0x150424 move.w $46(a4),d0 */
    d1 = wset(d1, rd16(m, a4 + 0x004Au));           /* 0x150428 move.w $4a(a4),d1 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0052u))); /* 0x15042C add.w $52(a4),d0 */
    d1 = wset(d1, (uint16_t)(d1 + rd16(m, a4 + 0x0054u))); /* 0x150430 add.w $54(a4),d1 */
    wr16(m, a5 - 0x0ADCu, (uint16_t)d0);           /* 0x150434 move.w d0,-$adc(a5) */
    wr16(m, a5 - 0x0AE4u, (uint16_t)(rd16(m, a5 - 0x0AE4u) + d0)); /* 0x150438 */
    wr16(m, a5 - 0x0AE2u, (uint16_t)(rd16(m, a5 - 0x0AE2u) + d0)); /* 0x15043C */
    wr16(m, a5 - 0x0AE0u, (uint16_t)(rd16(m, a5 - 0x0AE0u) + d1)); /* 0x150440 */
    wr16(m, a5 - 0x0ADEu, (uint16_t)(rd16(m, a5 - 0x0ADEu) + d1)); /* 0x150444 */

    wr16(m, a5 - 0x0AD8u, 0u);                     /* 0x150448 move.w #$0,-$ad8(a5) */
    if ((int16_t)rd16(m, a4 + 0x00CCu) != 0)       /* 0x15044E tst.w $cc(a4) */
        wr8(m, a5 - 0x0AD8u,                      /* 0x150456 bset.b #2,-$ad8(a5) */
            (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x04u));

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                 /* 0x15045C rts */
    return 0;
}

/* ROM 0xA6870: test one 0x18-byte sprite-pool slot in A0 against the box in
 * D0/D1/D2/D3 and stamp the draw byte at +0x10 with D5 (+bit 3 when the
 * A5-0xAD8 bit 2 flag is set). Entered by bsr. */
static int Sub_A6870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint8_t d5 = (uint8_t)r->d[5];
    int hit = 0;

    if ((int16_t)d0 <= (int16_t)rd16(m, a0 + 0x02u) &&   /* 0xA6870 .. 0xA6884 */
        (int16_t)d1 <= (int16_t)rd16(m, a0 + 0x06u) &&
        (int16_t)d2 >= (int16_t)rd16(m, a0 + 0x00u) &&
        (int16_t)d3 >= (int16_t)rd16(m, a0 + 0x04u))
        hit = 1;
    else if ((int16_t)d0 <= (int16_t)rd16(m, a0 + 0x0Au) && /* 0xA68AC .. 0xA68C2 */
             (int16_t)d1 <= (int16_t)rd16(m, a0 + 0x0Eu) &&
             (int16_t)d2 >= (int16_t)rd16(m, a0 + 0x08u) &&
             (int16_t)d3 >= (int16_t)rd16(m, a0 + 0x0Cu))
        hit = 2;

    if (hit != 0) {
        /* bset/bclr of bits 2/0/1 then move.b d5 over them: the byte is D5. */
        wr8(m, a0 + 0x10u, d5);                    /* 0xA6886..0xA6898 / 0xA68C4.. */
        if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0)   /* 0xA689C / 0xA68DA btst.b #2 */
            wr8(m, a0 + 0x10u, (uint8_t)(d5 | 0x08u)); /* 0xA68A4 / 0xA68E2 bset.b #3 */
    }

    r->a[7] += 4u;                                 /* 0xA68AA / 0xA68E8 rts */
    return 0;
}

/* ROM 0xA6854: walk the 0x60 sprite-pool slots at A5-0x1568 (stride 0x18) and
 * stamp every non-empty one. Entered by jsr. */
static int Sub_A6854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;
    int i;

    r->d[7] = 0x0000005Fu;                         /* 0xA6858 moveq #$5f,d7 */
    for (i = 0; i < 0x60; i++) {
        if (rd8(m, a0 + 0x13u) != 0) {             /* 0xA685A tst.b $13(a0) */
            r->a[0] = a0;
            push_long(m, r, 0x000A6866u);          /* 0xA6862 bsr.w $a6870 */
            Sub_A6870(m, r);
        }
        a0 += 0x18u;                               /* 0xA6866 lea $18(a0),a0 */
        r->d[7] = wset(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0xA686A dbra d7 */
    }
    r->a[0] = a0;                                  /* loop leaves A0 past the pool */
    r->a[7] += 4u;                                 /* 0xA686E rts */
    return 0;
}

/* ROM 0xA6ACE: for the 0x10 records at A5-0xA6A (stride 0x20) whose longword
 * is non-zero, clear the +0xE word when the two +0x4/+0x8 words lie inside the
 * box bounds at A5-0xAE4/A5-0xAE0. Entered by bsr. */
static int Sub_A6ACE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x0A6Au;
    int i;

    r->d[7] = wset(r->d[7], 0x000Fu);              /* 0xA6AD2 move.w #$f,d7 */
    for (i = 0; i < 0x10; i++) {
        if (rd32(m, a0) != 0u) {                   /* 0xA6AD6 tst.l (a0) */
            uint16_t v0 = rd16(m, a0 + 0x04u);     /* 0xA6ADA move.w $4(a0),d0 */
            uint16_t v1 = rd16(m, a0 + 0x08u);     /* 0xA6ADE move.w $8(a0),d1 */
            r->d[0] = wset(r->d[0], v0);
            r->d[1] = wset(r->d[1], v1);
            if (!out_of_bounds(m, a5 - 0x0AE4u, v0) &&   /* 0xA6AE2 cmp2.w */
                !out_of_bounds(m, a5 - 0x0AE0u, v1))     /* 0xA6AEA cmp2.w */
                wr16(m, a0 + 0x0Eu, 0xFFFFu);      /* 0xA6AF2 move.w #$ffff,$e(a0) */
        }
        a0 += 0x20u;                               /* 0xA6AF8 lea $20(a0),a0 */
        r->d[7] = wset(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0xA6AFC dbra d7 */
    }
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0xA6B00 rts */
    return 0;
}

/* ROM 0xA66FE: collision pass over the sprite pool - load the box built by
 * 0x1503F8 into D0/D1/D2/D3, form the draw byte in D5 from the A5-0xAD8
 * bits 0/1, run 0xA6854, then 0xA6ACE when bit 0 is set. D0/D1 are left
 * clobbered, D2-D5/D7 are saved. Entered by jsr. */
static int Sub_A66FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] -= 20u;                                /* 0xA66FE movem.l d2-d5/d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[7]);

    r->d[0] = wset(r->d[0], rd16(m, a5 - 0x0AE4u)); /* 0xA6702 */
    r->d[1] = wset(r->d[1], rd16(m, a5 - 0x0AE0u)); /* 0xA6706 */
    r->d[2] = wset(r->d[2], rd16(m, a5 - 0x0AE2u)); /* 0xA670A */
    r->d[3] = wset(r->d[3], rd16(m, a5 - 0x0ADEu)); /* 0xA670E */
    r->d[4] = wset(r->d[4], rd16(m, a5 - 0x0ADCu)); /* 0xA6712 */
    r->d[5] = wset(r->d[5], 0u);                   /* 0xA6716 clr.w d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0)       /* 0xA6718 btst.b #0 */
        r->d[5] = wset(r->d[5], (uint16_t)(r->d[5] | 0x0010u)); /* 0xA6720 ori.w #$10 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x02u) != 0)       /* 0xA6724 btst.b #1 */
        r->d[5] = wset(r->d[5], (uint16_t)(r->d[5] | 0x0040u)); /* 0xA672C ori.w #$40 */

    push_long(m, r, 0x000A6734u);                  /* 0xA6730 bsr.w $a6854 */
    Sub_A6854(m, r);

    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0) {     /* 0xA6734 btst.b #0 */
        push_long(m, r, 0x000A6740u);              /* 0xA673C bsr.w $a6ace */
        Sub_A6ACE(m, r);
    }

    r->d[2] = rd32(m, r->a[7] + 0u);               /* 0xA6740 movem.l (a7)+,d2-d5/d7 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[7] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;

    r->a[7] += 4u;                                 /* 0xA6744 rts */
    return 0;
}

int Ea_15FB70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    push_long(m, r, 0x0015FB76u);                  /* 0x15FB70 jsr $150302 */
    if (Ea_150302(m, r) < 0)
        return -1;

    if (r->d[0] != 0u) {                           /* 0x15FB76 beq.w $15FB8E */
        wr32(m, a4 + 0x001Cu, 0x0015F9B4u);        /* 0x15FB7A move.l #$15F9B4,$1C(a4) */
        r->a[0] = a4 + 0x0034u;                    /* 0x15FB82 lea $34(a4),a0 */
        wr32(m, a4 + 0x0020u, a4 + 0x0034u);       /* 0x15FB86 move.l a0,$20(a4) */
        wr16(m, a4 + 0x0044u, 0u);                 /* 0x15FB8A clr.w $44(a4) */
    }

    /* 0x15FB8E: fall-through of both paths */
    r->a[2] = a5 + 0x3794u;                        /* 0x15FB8E lea $3794(a5),a2 */
    push_long(m, r, 0x0015FB98u);                  /* 0x15FB92 jsr $1503F8 */
    Sub_1503F8(m, r);

    wr8(m, a5 - 0x0AD8u,                          /* 0x15FB98 bset.b #1,-$ad8(a5) */
        (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x02u));

    push_long(m, r, 0x0015FBA4u);                  /* 0x15FB9E jsr $A66FE */
    Sub_A66FE(m, r);

    return Ea_003AAC(m, r);                        /* 0x15FBA4 jmp $3AAC */
}
