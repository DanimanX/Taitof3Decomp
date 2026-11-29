/* ROM 0x164300: per-frame body update of the A4 actor. It refreshes the
 * actor's hit-box fields at A5-0xAE4..A5-0xAD8 from the A4 movement block
 * (0x1503F8), raises the "active" bit 0 of the A5-0xAD8 status byte
 * (0x407528), runs the 0x0A66FE probe that flags the first overlapping
 * sub-box of the actor and clears the A5-0xAD8 bit-2 flag in every live
 * 0x407596 slot that lies inside the actor's new area, then tail-jumps to
 * 0x3AAC (box/shot registration, ending in 0x3A72's re-arm + rts).
 *
 *   164300  lea.l $3794(a5),a2 ; jsr $1503F8
 *   16430A  bset.b #0,-$ad8(a5)
 *   164310  jsr $0A66FE
 *   164316  jmp $3AAC  (-> 0x3B92 bra.w $3A72 on the captured path) */
#include "ea_auto.h"

/* 0x003AAC bound check helper: 68020 CMP2.W against the two-word bound pair
 * at `bounds` (lo word first). Returns 1 when the value is out of bounds,
 * i.e. when CMP2 sets carry. */
static int out2(const f3mem_t *m, uint32_t bounds, uint16_t v)
{
    uint16_t lo = rd16(m, bounds);
    uint16_t hi = rd16(m, bounds + 2u);

    return v < lo || v > hi;
}

/* ROM 0x01503F8: derive the actor's box/collision fields from the A4
 * movement block and publish them in the A5-0xAE4..-0xAD8 scratch block. */
static void s_1503F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0, d1;

    /* 0x1503F8 tst.w $ac(a4) ; bne -> x = $72(a4) else $70(a4) */
    d0 = (rd16(m, a4 + 0x00ACu) != 0) ? rd16(m, a4 + 0x0072u)
                                      : rd16(m, a4 + 0x0070u);
    wr16(m, a5 - 0x0AE4u, d0);                    /* 0x150408 move.w d0,-$ae4(a5) */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x0076u));   /* 0x15040C add.w $76(a4),d0 */
    wr16(m, a5 - 0x0AE2u, d0);                    /* 0x150410 */
    d0 = rd16(m, a4 + 0x0074u);                    /* 0x150414 move.w $74(a4),d0 */
    wr16(m, a5 - 0x0AE0u, d0);                    /* 0x150418 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x0078u));   /* 0x15041C add.w $78(a4),d0 */
    wr16(m, a5 - 0x0ADEu, d0);                    /* 0x150420 */

    d0 = rd16(m, a4 + 0x0046u);                    /* 0x150424 move.w $46(a4),d0 */
    d1 = rd16(m, a4 + 0x004Au);                    /* 0x150428 move.w $4a(a4),d1 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x0052u));   /* 0x15042C */
    d1 = (uint16_t)(d1 + rd16(m, a4 + 0x0054u));   /* 0x150430 */
    wr16(m, a5 - 0x0ADCu, d0);                    /* 0x150434 */
    wr16(m, a5 - 0x0AE4u, (uint16_t)(rd16(m, a5 - 0x0AE4u) + d0)); /* 0x150438 */
    wr16(m, a5 - 0x0AE2u, (uint16_t)(rd16(m, a5 - 0x0AE2u) + d0)); /* 0x15043C */
    wr16(m, a5 - 0x0AE0u, (uint16_t)(rd16(m, a5 - 0x0AE0u) + d1)); /* 0x150440 */
    wr16(m, a5 - 0x0ADEu, (uint16_t)(rd16(m, a5 - 0x0ADEu) + d1)); /* 0x150444 */

    wr16(m, a5 - 0x0AD8u, 0u);                    /* 0x150448 move.w #0,-$ad8(a5) */
    if (rd16(m, a4 + 0x00CCu) != 0)               /* 0x15044E tst.w $cc(a4) ; beq */
        wr8(m, a5 - 0x0AD8u,                        /* 0x150456 bset.b #2,-$ad8(a5) */
            (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x04u));

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;        /* 0x15045C rts: D0/D1 live */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
}

/* ROM 0x0A6870: one sub-box test; flags box entry A0 when the actor's area
 * (D0..D3) overlaps it. D5 is the status byte written at A0+0x10. */
static void s_A6870(const f3mem_t *m, uint32_t a5, uint32_t a0,
                    uint16_t d0, uint16_t d1, uint16_t d2, uint16_t d3, uint16_t d5)
{
    uint8_t b;

    if ((int16_t)d0 > (int16_t)rd16(m, a0 + 0x02u)) return;  /* 0x0A6870 bgt */
    if ((int16_t)d1 > (int16_t)rd16(m, a0 + 0x06u)) return;  /* 0x0A6876 bgt */
    if ((int16_t)d2 < (int16_t)rd16(m, a0 + 0x00u)) return;  /* 0x0A687C blt */
    if ((int16_t)d3 < (int16_t)rd16(m, a0 + 0x04u)) return;  /* 0x0A6880 blt */

    /* 0x0A6886 bset.b #2 / 0x0A688C bclr.b #0 / 0x0A6892 bclr.b #1 are all
     * overwritten by the move.b d5 below; only the bit-3 OR survives. */
    b = (uint8_t)(d5 & 0x00FFu);                             /* 0x0A6898 move.b d5,$10(a0) */
    if (rd8(m, a5 - 0x0AD8u) & 0x04u)                        /* 0x0A689C btst.b #2,-$ad8(a5) */
        b |= 0x08u;                                          /* 0x0A68A4 bset.b #3,$10(a0) */
    wr8(m, a0 + 0x10u, b);
    /* 0x0A68AA rts (0x0A68AC is the bare rts of the no-overlap path) */
}

/* ROM 0x0A6854: run the sub-box test over the 0x60 entries of the
 * 0x406A98 table (stride 0x18), skipping slots whose byte +0x13 is clear. */
static void s_A6854(const f3mem_t *m, uint32_t a5,
                    uint16_t d0, uint16_t d1, uint16_t d2, uint16_t d3, uint16_t d5)
{
    uint32_t a0 = a5 - 0x1568u;                    /* 0x0A6854 lea.l -$1568(a5),a0 */
    uint16_t d7 = 0x005Fu;                         /* 0x0A6858 moveq #$5f,d7 */

    do {
        if (rd8(m, a0 + 0x13u) != 0)               /* 0x0A685A tst.b $13(a0) ; beq */
            s_A6870(m, a5, a0, d0, d1, d2, d3, d5); /* 0x0A6862 bsr.w $a6870 */
        a0 += 0x18u;                               /* 0x0A6866 lea.l $18(a0),a0 */
    } while (d7-- != 0);                           /* 0x0A686A dbra d7,$a685a */
    /* 0x0A686E rts */
}

/* ROM 0x0A6ACE: for the 16 slots at 0x407596 (stride 0x20) whose first long
 * is set, mark +0x0E = 0xFFFF when the slot's (x,y) lies inside the actor's
 * area. Leaves A0 = 0x407796 (one past the table) and D0/D1 as loaded. */
static void s_A6ACE(const f3mem_t *m, uint32_t a5, uint16_t *d0, uint16_t *d1, uint32_t *a0p)
{
    uint32_t a0 = a5 - 0x0A6Au;                    /* 0x0A6ACE lea.l -$a6a(a5),a0 */
    uint16_t d7 = 0x000Fu;                         /* 0x0A6AD2 move.w #$f,d7 */
    uint16_t x, y;

    do {
        if (rd32(m, a0) != 0) {                    /* 0x0A6AD6 tst.l (a0) ; beq */
            x = rd16(m, a0 + 0x04u);               /* 0x0A6ADA move.w $4(a0),d0 */
            y = rd16(m, a0 + 0x08u);               /* 0x0A6ADE move.w $8(a0),d1 */
            *d0 = x;
            *d1 = y;
            if (!out2(m, a5 - 0x0AE4u, x) &&       /* 0x0A6AE2 cmp2.w -$ae4(a5),d0 ; bcs */
                !out2(m, a5 - 0x0AE0u, y))         /* 0x0A6AEA cmp2.w -$ae0(a5),d1 ; bcs */
                wr16(m, a0 + 0x0Eu, 0xFFFFu);      /* 0x0A6AF2 move.w #$ffff,$e(a0) */
        }
        a0 += 0x20u;                               /* 0x0A6AF8 lea.l $20(a0),a0 */
    } while (d7-- != 0);                           /* 0x0A6AFC dbra d7,$a6ad6 */
    *a0p = a0;                                     /* A0 = 0x407596 + 16*0x20 = 0x407796 */
    /* 0x0A6B00 rts */
}

/* ROM 0x0A66FE: sweep the actor's sub-box table twice; D5 carries the
 * collision status bits (0x10 = status bit 0, 0x40 = status bit 1). */
static void s_A66FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0, d1, d2, d3, d5;
    uint32_t a0 = r->a[0];

    /* 0x0A66FE movem.l d2-d5/d7,-(a7): D2..D5 and D7 are saved and restored;
     * D0, D1, A0 leak to the caller. */
    d0 = rd16(m, a5 - 0x0AE4u);                    /* 0x0A6702 */
    d1 = rd16(m, a5 - 0x0AE0u);                    /* 0x0A6706 */
    d2 = rd16(m, a5 - 0x0AE2u);                    /* 0x0A670A */
    d3 = rd16(m, a5 - 0x0ADEu);                    /* 0x0A670E */
    /* 0x0A6712 move.w -$adc(a5),d4 (loaded only; restored by the movem) */
    d5 = 0u;                                       /* 0x0A6716 clr.w d5 */

    if (rd8(m, a5 - 0x0AD8u) & 0x01u)              /* 0x0A6718 btst.b #0,-$ad8(a5) */
        d5 = (uint16_t)(d5 | 0x0010u);             /* 0x0A6720 ori.w #$10,d5 */
    if (rd8(m, a5 - 0x0AD8u) & 0x02u)              /* 0x0A6724 btst.b #1,-$ad8(a5) */
        d5 = (uint16_t)(d5 | 0x0040u);             /* 0x0A672C ori.w #$40,d5 */

    s_A6854(m, a5, d0, d1, d2, d3, d5);            /* 0x0A6730 bsr.w $a6854 */

    if (rd8(m, a5 - 0x0AD8u) & 0x01u)              /* 0x0A6734 btst.b #0,-$ad8(a5) */
        s_A6ACE(m, a5, &d0, &d1, &a0);             /* 0x0A673C bsr.w $a6ace */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    r->a[0] = a0;
    /* 0x0A6740 movem.l (a7)+,d2-d5/d7 ; 0x0A6744 rts */
}

/* ROM 0x004856: copy the A4 movement block into the render record pointed to
 * by A4+4 and stamp it valid (byte +0x13 = 1). */
static void s_4856(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x04u);             /* 0x004856 move.l $4(a4),d0 */
    uint16_t d0, d1;

    r->d[0] = a0;
    if (a0 == 0) return;                           /* 0x00485A beq.w $48f4 (rts) */

    if (rd16(m, a4 + 0x00ACu) != 0) {              /* 0x004860 tst.w $ac(a4) ; bne */
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0088u)); /* 0x004876 */
        d0 = rd16(m, a4 + 0x0072u);                /* 0x00487C */
        d1 = rd16(m, a4 + 0x007Cu);                /* 0x004880 */
    } else {
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0086u)); /* 0x004866 */
        d0 = rd16(m, a4 + 0x0070u);                /* 0x00486C */
        d1 = rd16(m, a4 + 0x007Au);                /* 0x004870 */
    }
    wr16(m, a0 + 0x00u, d0);                       /* 0x004884 move.w d0,(a0) */
    wr16(m, a0 + 0x02u, (uint16_t)(d0 + rd16(m, a4 + 0x0076u))); /* 0x004886 */
    d0 = rd16(m, a4 + 0x0074u);                    /* 0x00488E */
    wr16(m, a0 + 0x04u, d0);                       /* 0x004892 */
    wr16(m, a0 + 0x06u, (uint16_t)(d0 + rd16(m, a4 + 0x0078u))); /* 0x004896 */
    wr16(m, a0 + 0x08u, d1);                       /* 0x00489E */
    wr16(m, a0 + 0x0Au, (uint16_t)(d1 + rd16(m, a4 + 0x0080u))); /* 0x0048A2 */
    d0 = rd16(m, a4 + 0x007Eu);                    /* 0x0048AA */
    wr16(m, a0 + 0x0Cu, d0);                       /* 0x0048AE */
    wr16(m, a0 + 0x0Eu, (uint16_t)(d0 + rd16(m, a4 + 0x0082u))); /* 0x0048B2 */
    wr16(m, a4 + 0x00AAu, rd16(m, a4 + 0x008Au));  /* 0x0048BA */

    /* 0x0048C0..0x0048CC: screen offset of the actor in D0/D1 */
    d0 = (uint16_t)(rd16(m, a4 + 0x0046u) + rd16(m, a4 + 0x0052u));
    d1 = (uint16_t)(rd16(m, a4 + 0x004Au) + rd16(m, a4 + 0x0054u));
    wr16(m, a0 + 0x00u, (uint16_t)(rd16(m, a0 + 0x00u) + d0)); /* 0x0048D0 */
    wr16(m, a0 + 0x02u, (uint16_t)(rd16(m, a0 + 0x02u) + d0)); /* 0x0048D2 */
    wr16(m, a0 + 0x04u, (uint16_t)(rd16(m, a0 + 0x04u) + d1)); /* 0x0048D6 */
    wr16(m, a0 + 0x06u, (uint16_t)(rd16(m, a0 + 0x06u) + d1)); /* 0x0048DA */
    wr16(m, a0 + 0x08u, (uint16_t)(rd16(m, a0 + 0x08u) + d0)); /* 0x0048DE */
    wr16(m, a0 + 0x0Au, (uint16_t)(rd16(m, a0 + 0x0Au) + d0)); /* 0x0048E2 */
    wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + d1)); /* 0x0048E6 */
    wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + d1)); /* 0x0048EA */
    wr8(m, a0 + 0x13u, 0x01u);                     /* 0x0048EE move.b #1,$13(a0) */
    /* 0x0048F4 rts */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
}

/* ROM 0x003AAC: register the actor's area against the shot/box grids and
 * re-arm through 0x3A72 (which pops the caller's return address). */
static void s_3AAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0, d1, d2, d3;
    uint32_t a1, a2, slot;

    wr16(m, a4 + 0x00AEu, 0u);                     /* 0x003AAC clr.w $ae(a4) */
    if (rd16(m, a4 + 0x00B2u) != 0) {              /* 0x003AB0 tst.w $b2(a4) */
        Ea_003A72(m, r);                           /* 0x003AB4 bne.w $3b92 -> bra.w $3a72 */
        return;
    }

    /* 0x003AB8..0x003AE0: facing-dependent box, stored at +0x98..+0x9E */
    if (rd16(m, a4 + 0x00ACu) != 0)                /* 0x003AB8 tst.w $ac(a4) */
        d0 = rd16(m, a4 + 0x0072u);                /* 0x003AC4 */
    else
        d0 = rd16(m, a4 + 0x0070u);                /* 0x003ABE */
    wr16(m, a4 + 0x0098u, d0);                     /* 0x003AC8 */
    wr16(m, a4 + 0x009Au, (uint16_t)(d0 + rd16(m, a4 + 0x0076u))); /* 0x003ACC */
    d0 = rd16(m, a4 + 0x0074u);                    /* 0x003AD4 */
    wr16(m, a4 + 0x009Eu, d0);                     /* 0x003AD8 */
    wr16(m, a4 + 0x009Cu, (uint16_t)(d0 - rd16(m, a4 + 0x0078u))); /* 0x003ADC */

    /* 0x003AE4..0x003AF8: actor centre relative to A5+0x1BC4 */
    d0 = (uint16_t)(rd16(m, a4 + 0x0046u) + rd16(m, a4 + 0x0052u));
    d1 = (uint16_t)(rd16(m, a4 + 0x004Au) + rd16(m, a4 + 0x0054u));
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u));

    /* 0x003AFC..0x003B2A: half-extent of the grid cell around the actor */
    a1 = rd32(m, a4 + 0x0008u);                    /* 0x003AFC movea.l $8(a4),a1 */
    d3 = rd16(m, a1 + 0x00u);                      /* 0x003B00 move.w (a1),d3 */
    d2 = rd16(m, a1 + 0x02u);                      /* 0x003B02 move.w $2(a1),d2 */
    d2 = (uint16_t)(d2 + 1u);                      /* 0x003B06 addq.w #1,d2 */
    d3 = (uint16_t)(d3 + 1u);                      /* 0x003B08 addq.w #1,d3 */
    d2 = (uint16_t)(d2 << 4);                      /* 0x003B0A lsl.w #4,d2 */
    d3 = (uint16_t)(d3 << 4);                      /* 0x003B0C lsl.w #4,d3 */
    wr32(m, a5 - 0x60DEu, 0x00000140u);            /* 0x003B0E move.l #$140,-$60de(a5) */
    wr32(m, a5 - 0x60DAu, 0x000000E8u);            /* 0x003B16 move.l #$e8,-$60da(a5) */
    /* The four sub.w/add.w below touch the HIGH word of each long, i.e. the
     * word pair CMP2 reads: (0-d2, 0x140+d2) and (0-d3, 0xE8+d3). */
    wr16(m, a5 - 0x60DEu, (uint16_t)(rd16(m, a5 - 0x60DEu) - d2)); /* 0x003B1E */
    wr16(m, a5 - 0x60DAu, (uint16_t)(rd16(m, a5 - 0x60DAu) - d3)); /* 0x003B22 */
    wr16(m, a5 - 0x60DCu, (uint16_t)(rd16(m, a5 - 0x60DCu) + d2)); /* 0x003B26 */
    wr16(m, a5 - 0x60D8u, (uint16_t)(rd16(m, a5 - 0x60D8u) + d3)); /* 0x003B2A */

    if (out2(m, a5 - 0x60DEu, d0)) goto call4856;  /* 0x003B2E cmp2.w ; bcs.w $3b8c */
    if (out2(m, a5 - 0x60DAu, d1)) goto call4856;  /* 0x003B38 cmp2.w ; bcs.w $3b8c */

    /* 0x003B42..0x003B4A: centre inside the cell -> cell-relative offset */
    d2 = (uint16_t)(d2 + 1u);
    d3 = (uint16_t)(d3 + 1u);
    d2 = (uint16_t)(d2 >> 1);
    d0 = (uint16_t)(d0 - d2);
    d1 = (uint16_t)(d1 - d3);

    /* 0x003B4C..0x003B60: budget counter of the actor's shot group */
    d2 = (uint16_t)(rd16(m, a4 + 0x004Eu) & 0x0007u);
    a2 = a5 + 0x1CF0u;                             /* 0x003B54 lea.l $1cf0(a5),a2 */
    a2 = a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)(d2 * 2u); /* 0x003B58 (a2,d2.w*2) */
    if (rd16(m, a2) == 0) goto call4856;           /* 0x003B5C tst.w (a2) ; beq.b $3b8c */
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));     /* 0x003B60 subq.w #1,(a2) */

    /* 0x003B62..0x003B6C: push the queued shot record onto the group's stack */
    a2 = a5 + 0x1D00u + (uint32_t)(int32_t)(int16_t)(uint16_t)(d2 * 4u); /* 0x003B62..0x003B66 */
    slot = a2;                                     /* 0x003B6A move.l a2,d2 */
    a2 = rd32(m, a2);                              /* 0x003B6C movea.l (a2),a2 */
    a2 -= 2u;
    wr16(m, a2, rd16(m, a4 + 0x00CEu));            /* 0x003B6E */
    a2 -= 2u;
    wr16(m, a2, rd16(m, a4 + 0x00ACu));            /* 0x003B72 */
    a2 -= 2u;
    wr16(m, a2, rd16(m, a4 + 0x0096u));            /* 0x003B76 */
    a2 -= 2u;
    wr16(m, a2, d1);                               /* 0x003B7A */
    a2 -= 2u;
    wr16(m, a2, d0);                               /* 0x003B7C */
    a2 -= 2u;
    wr16(m, a2, rd16(m, a4 + 0x00D0u));            /* 0x003B7E */
    a2 -= 2u;
    wr16(m, a2, rd16(m, a4 + 0x0084u));            /* 0x003B82 */
    a2 -= 4u;
    wr32(m, a2, a1);                               /* 0x003B86 move.l a1,-(a2) */
    /* 0x003B88 stores the new stack top back through the slot word at D2
     * (capstone renders the indexed destination as `move.l a2,(d2.l)`). */
    wr32(m, slot, a2);

call4856:
    s_4856(m, r);                                  /* 0x003B8C jsr $4856.l */
    /* 0x003B92 bra.w $3a72 */
    Ea_003A72(m, r);
}

int Ea_164300(const f3mem_t *m, f3regs_t *r)
{
    /* 0x164300 lea.l $3794(a5),a2 */
    r->a[2] = r->a[5] + 0x3794u;

    s_1503F8(m, r);                                /* 0x164304 jsr $1503f8.l */

    /* 0x16430A bset.b #0,-$ad8(a5) (0x407528) */
    wr8(m, r->a[5] - 0x0AD8u, (uint8_t)(rd8(m, r->a[5] - 0x0AD8u) | 0x01u));

    s_A66FE(m, r);                                 /* 0x164310 jsr $a66fe.l */

    s_3AAC(m, r);                                  /* 0x164316 jmp $3aac.l */
    return 0;
}
