/* ROM 0x0AEFBA: one step of the elevator-car handler at A4 in its "moving"
 * phase. It nudges the car toward its target cell (0x0BD546 reports "inside
 * the cell" as D0.w = 1 and leaves A0 on the record, whose +0x18/+0x1A are the
 * snap deltas), integrates the vertical velocity A4+0x54 with its delta
 * A4+0x68, probes one cell below and finally tail-jumps into the object's
 * handler chain 0x003FD8 -> [+0x10] -> [+0x14] -> [+0x18], which runs the
 * walker body and its 0x003FEA/0x003FB6 epilogue (that rts pops our caller's
 * return address, so a[7] ends at entry SP + 4).
 *
 *   0AEFBA  D0 = $46(a4) ; D1 = $4a(a4) ; jsr $bd546
 *   0AEFC8  if (D0.w == 1) { $46(a4) += $18(a0) ; $4a(a4) += $1a(a0) }
 *   0AEFDE  if ($54(a4) < 0) { probe ($46(a4), $4a(a4)+$54(a4)) ;
 *                             if (D0.w == 1) -> 0xAF062 }
 *   0AEFFC  $54(a4) += $68(a4).w ; >0 ? (clr.l $68(a4), $54(a4) = 2)
 *                                   : ($68(a4) += 0x3000)
 *   0AF01A  D2 = $64(a4) ; $ac(a4) ? probe(+0x10, -0x10) and $46(a4) += D2
 *                                  : probe(-0x10, -0x10) and $46(a4) -= D2
 *   0AF05E  jmp $3fd8.w     (the handler chain)
 *   0AF062  $54(a4) = 2 ; $1c(a4) = $af55a ; $20(a4) = A4+0x34 ;
 *           $44(a4) = 0 (0xAF074/0xAF078) ; jmp $3fd8.w
 *
 * The chain continues through the object's own dispatch words, and for the
 * states a 0x3FDE entry lands in the 0x0AF456 walker; both that body and its
 * 0x3FEA epilogue are reproduced here as static helpers (same model as the
 * verified 0x0AF266 translation, which cannot be reused because its 0x0AF456
 * body is private to it). */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

static inline int16_t sig16(uint32_t v) { return (int16_t)(uint16_t)v; }

/* CMP2.w: BCS means "outside" the SIGNED, inclusive bounds {lo.w, hi.w} read
 * at the operand (same rule as src/enemy/obj_119BBE.c). */
static int cmp2_out(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ---- 0x0BD546 (0x0BD516 + the object scan) ----------------------------
 * Grid probe on the A5+0x994 tile map, then a walk of the object list at
 * 0x41B81C. D0.w comes back as 0 (nothing), 1 (inside a record's +0x34/+0x3C
 * box) or 2 (inside its +0x24/+0x2C sub-box); A0 is the record the walk
 * stopped on. The walk's last flag-setting instruction decides the caller's
 * BCC question, so *blt reports whether the ROM leaves N set and V clear
 * (the `blt` at 0x0AF03C / 0x0AF058 tests exactly that). */
static void probe_0BD546(const f3mem_t *m, f3regs_t *r, int *blt)
{
    const uint32_t a5 = r->a[5];
    const uint32_t d0in = r->d[0], d1in = r->d[1];
    uint16_t gx, gy, d2;
    uint32_t a0, a1p;
    int z;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; bsr 0x0BD516 ; movem.w (a7)+,d0-d1 */
    /* 0x0BD516 sub.w $998(a5),d0 ; asr.w #2,d0 ; cmp.w $99c(a5),d0 ;
     * 0x0BD520 bcc $bd542 */
    gx = (uint16_t)((uint16_t)d0in - rd16(m, a5 + 0x998u));
    gx = (uint16_t)(sig16(gx) >> 2);
    if (gx >= rd16(m, a5 + 0x99Cu)) {
        r->d[0] = 0u;                                    /* 0x0BD542 moveq #0,d0 */
        z = 1;
    } else {
        /* 0x0BD522 sub.w $99a(a5),d1 ; asr.w #1,d1 ; cmp.w $99e(a5),d1 ;
         * 0x0BD52C bcc $bd542 */
        gy = (uint16_t)((uint16_t)d1in - rd16(m, a5 + 0x99Au));
        gy = (uint16_t)(sig16(gy) >> 1);
        if (gy >= rd16(m, a5 + 0x99Eu)) {
            r->d[0] = 0u;
            z = 1;
        } else {
            /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l $994(a5),a0 ;
             * 0x0BD534 adda.w (a0,d1.w*2),a0 */
            r->d[0] = (uint32_t)(int32_t)sig16(gx);
            a0 = rd32(m, a5 + 0x994u);
            a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)((int32_t)sig16(gy) * 2));
            r->a[0] = a0;
            /* 0x0BD538 bftst (a0){0:1} -> bit 7 of the tile byte ;
             * 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
            z = (EA_MAP_BIT(m, a0, gx)) == 0u;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (z ? 0x0000u : 0xFFFFu);
        }
    }
    /* 0x0BD54C movem.w (a7)+,d0-d1: the low words come back as they went in */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)(d0in);
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)(d1in);
    if (!z) {                                            /* 0x0BD550 bne $bd59c (rts) */
        *blt = 1;
        return;
    }
    if (sig16(rd16(m, 0x41B818u)) < 0) {                 /* 0x0BD552 tst.w ; bmi $bd59a */
        r->d[0] = 0u;                                    /* 0x0BD59A moveq #0,d0 */
        *blt = 0;
        return;
    }
    /* 0x0BD55E move.w $41b818.l,d2 ; 0x0BD564 lea $41b81c.l,a1 */
    d2 = rd16(m, 0x41B818u);
    a1p = 0x41B81Cu;
    {
        const uint16_t x = (uint16_t)r->d[0], y = (uint16_t)r->d[1];

        for (;;) {
            a0 = rd32(m, a1p);                           /* 0x0BD56A movea.l (a1)+,a0 */
            a1p += 4u;
            r->a[0] = a0;
            if (!cmp2_out(m, a0 + 0x034u, x)) {          /* 0x0BD56C cmp2 ; 0x0BD572 bcs $bd57c */
                if (!cmp2_out(m, a0 + 0x03Cu, y)) {      /* 0x0BD574 ; 0x0BD57A bcc $bd5a6 */
                    r->d[0] = 1u;                        /* 0x0BD5AA moveq #1,d0 */
                    *blt = 0;
                    return;
                }
            }
            if (rd32(m, a0 + 0x024u) != 0u) {            /* 0x0BD57C tst.l ; beq $bd592 */
                if (!cmp2_out(m, a0 + 0x024u, x)         /* 0x0BD582 ; bcs $bd592 */
                    && !cmp2_out(m, a0 + 0x02Cu, y)) {   /* 0x0BD58A ; bcc $bd59e */
                    r->d[0] = 2u;                        /* 0x0BD5A2 moveq #2,d0 */
                    *blt = 0;
                    return;
                }
            }
            if ((uint16_t)--d2 == 0xFFFFu) {             /* 0x0BD592 dbra d2 */
                r->d[0] = 0u;                            /* 0x0BD59A moveq #0,d0 */
                *blt = 0;
                return;
            }
        }
    }
}

/* ---- shared helpers of the 0x0AF456 / 0x003FEA chain ------------------- */

/* cmp2 on a fixed word pair (0x0049F2's on-screen test). */
static int cmp2_w_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

/* bftst/bfset on the bitfield window at a4+0x5E, bit n counted from the MSB. */
static int bftst_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    return (rd8(m, a4 + 0x5Eu + (n >> 3)) >> (7u - (n & 7u))) & 1u;
}

static void bfset_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    uint32_t a = a4 + 0x5Eu + (n >> 3);

    wr8(m, a, (uint8_t)(rd8(m, a) | (0x80u >> (n & 7u))));
}

/* 0x0049F2 (sector gate): D0.w = 0 inside the sector (sets bit 1 of
 * a4+0x5E), 1 when the actor may move (D1.w = signed distance), -1 when the
 * vertical test fails. */
static void h_49F2(const f3mem_t *m, uint32_t a4, uint32_t *d0io, uint32_t *d1io)
{
    uint32_t a5 = F3_A5;
    uint16_t v;

    /* 0x0049F2 D0 = $4a(a4) - $1bc6(a5) ; cmp2.w (8,0x11f) */
    v = (uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u));
    if (cmp2_w_out((int16_t)v, 8, 0x11F)) {
        *d0io = set_word(*d0io, 0xFFFFu);                   /* 0x004A02 */
        return;
    }
    /* 0x004A08 D0 = $46(a4) + $52(a4) - $1bc4(a5) */
    v = (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u));
    v = (uint16_t)(v - rd16(m, a5 + 0x1BC4u));
    {
        int16_t d1 = (int16_t)((int16_t)v - 0x0147);

        if (d1 > 0) {                                        /* 0x004A14 bgt $4a26 */
            *d0io = set_word(*d0io, 1u);
            *d1io = set_word(*d1io, (uint16_t)d1);
            return;
        }
        d1 = (int16_t)((int16_t)v - (int16_t)0xFFF8);
        if (d1 >= 0) {                                       /* 0x004A1C bge $4a2c */
            bfset_5e(m, a4, 1);                              /* 0x004A2C */
            *d0io = set_word(*d0io, 0u);                     /* 0x004A32 */
            *d1io = set_word(*d1io, (uint16_t)d1);
            return;
        }
        *d0io = set_word(*d0io, 1u);                         /* 0x004A24 neg.w d1 */
        *d1io = set_word(*d1io, (uint16_t)(-(int16_t)d1));
    }
}

/* 0x004856: place the actor's 8-point box from its offset table. */
static void h_4856(const f3mem_t *m, uint32_t a4, uint32_t *d0io, uint32_t *d1io)
{
    uint32_t a0 = rd32(m, a4 + 4u);                          /* 0x004856 move.l $4(a4),d0 */
    uint16_t d0w, d1w;

    *d0io = a0;
    if (a0 == 0u)
        return;                                              /* 0x00485A beq $48f4 */
    if (rd16(m, a4 + 0xACu) == 0u) {                         /* 0x004860 tst.w ; bne */
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x86u));            /* 0x004866 */
        d0w = rd16(m, a4 + 0x70u);                           /* 0x00486C */
        d1w = rd16(m, a4 + 0x7Au);                           /* 0x004870 */
    } else {
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x88u));            /* 0x004876 */
        d0w = rd16(m, a4 + 0x72u);                           /* 0x00487C */
        d1w = rd16(m, a4 + 0x7Cu);                           /* 0x004880 */
    }
    wr16(m, a0 + 0x0u, d0w);                                 /* 0x004884 */
    wr16(m, a0 + 0x2u, (uint16_t)(d0w + rd16(m, a4 + 0x76u)));
    d0w = rd16(m, a4 + 0x74u);                               /* 0x00488E */
    wr16(m, a0 + 0x4u, d0w);
    wr16(m, a0 + 0x6u, (uint16_t)(d0w + rd16(m, a4 + 0x78u)));
    wr16(m, a0 + 0x8u, d1w);
    wr16(m, a0 + 0xAu, (uint16_t)(d1w + rd16(m, a4 + 0x80u)));
    d0w = rd16(m, a4 + 0x7Eu);                               /* 0x0048AA */
    wr16(m, a0 + 0xCu, d0w);
    wr16(m, a0 + 0xEu, (uint16_t)(d0w + rd16(m, a4 + 0x82u)));
    wr16(m, a4 + 0xAAu, rd16(m, a4 + 0x8Au));                /* 0x0048BA */
    /* 0x0048C0 D0 = $46(a4)+$52(a4) ; D1 = $4a(a4)+$54(a4) */
    d0w = (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u));
    d1w = (uint16_t)(rd16(m, a4 + 0x4Au) + rd16(m, a4 + 0x54u));
    /* 0x0048D0..0x0048EA: the 8 box words become their relative corners */
    wr16(m, a0 + 0x0u, (uint16_t)(rd16(m, a0 + 0x0u) + d0w));
    wr16(m, a0 + 0x2u, (uint16_t)(rd16(m, a0 + 0x2u) + d0w));
    wr16(m, a0 + 0x4u, (uint16_t)(rd16(m, a0 + 0x4u) + d1w));
    wr16(m, a0 + 0x6u, (uint16_t)(rd16(m, a0 + 0x6u) + d1w));
    wr16(m, a0 + 0x8u, (uint16_t)(rd16(m, a0 + 0x8u) + d0w));
    wr16(m, a0 + 0xAu, (uint16_t)(rd16(m, a0 + 0xAu) + d0w));
    wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + d1w));
    wr16(m, a0 + 0xEu, (uint16_t)(rd16(m, a0 + 0xEu) + d1w));
    wr8(m, a0 + 0x13u, 1u);                                  /* 0x0048EE */
    *d0io = set_word(*d0io, d0w);
    *d1io = set_word(*d1io, d1w);
}

/* 0x003FF4: queue the draw record into the A5+0x1D08 ring. */
static void h_3FF4(const f3mem_t *m, uint32_t a4, uint32_t *d0io, uint32_t *d1io,
                   uint32_t *d2io, uint32_t *d3io, uint32_t *a2io)
{
    uint32_t a5 = F3_A5;
    uint32_t d0, d1, d2, d3, a1, a2;

    /* 0x003FF4 tst.w $b4(a4) ; bne $406e (rts) */
    if (rd16(m, a4 + 0xB4u) != 0u)
        return;
    /* 0x003FFA D0 = $46(a4)+$52(a4)-$1bc4(a5) ; D1 = $4a(a4)+$54(a4)-$1bc6(a5) */
    d0 = set_word(*d0io, rd16(m, a4 + 0x46u));
    d1 = set_word(*d1io, rd16(m, a4 + 0x4Au));
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x52u)));
    d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) + rd16(m, a4 + 0x54u)));
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BC4u)));
    d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) - rd16(m, a5 + 0x1BC6u)));
    /* 0x004012 movea.l $8(a4),a1 ; D3 = ((a1)+1)<<4 ; D2 = ((a1+2)+1)<<3 */
    a1 = rd32(m, a4 + 8u);
    d3 = set_word(*d3io, rd16(m, a1));
    d2 = set_word(*d2io, rd16(m, a1 + 2u));
    d2 = set_word(d2, (uint16_t)((d2 & 0xFFFFu) + 1u));
    d3 = set_word(d3, (uint16_t)((d3 & 0xFFFFu) + 1u));
    d2 = set_word(d2, (uint16_t)((d2 & 0xFFFFu) << 3));
    d3 = set_word(d3, (uint16_t)((d3 & 0xFFFFu) << 4));
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) - (d2 & 0xFFFFu)));
    d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) - (d3 & 0xFFFFu)));
    /* 0x004028 D2 = $4e(a4) & 7 ; 0x004030 a2 = A5+0x1cf0+D2*2 ; tst.w (a2) */
    d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x4Eu) & 7u));
    a2 = a5 + 0x1CF0u + 2u * (uint16_t)(d2 & 0xFFFFu);
    if (rd16(m, a2) != 0u) {
        wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));           /* 0x00403C subq.w #1 */
        a2 = a5 + 0x1D00u + 4u * (uint16_t)(d2 & 0xFFFFu);   /* 0x00403E..0x004048 */
        d2 = a2;
        a2 = rd32(m, a2);
        a2 -= 2u; wr16(m, a2, 0x0000u);                      /* 0x00404A..0x004062 */
        a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0xACu));
        a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x96u));
        a2 -= 2u; wr16(m, a2, (uint16_t)d1);
        a2 -= 2u; wr16(m, a2, (uint16_t)d0);
        a2 -= 2u; wr16(m, a2, 0x0000u);
        a2 -= 2u; wr16(m, a2, 0x0000u);
        a2 -= 4u; wr32(m, a2, a1);
        wr32(m, d2, a2);                                     /* 0x004064 */
        *a2io = a2;
    }
    h_4856(m, a4, d0io, d1io);                               /* 0x004068 jsr $4856 */
    *d2io = d2;
    *d3io = d3;
}

/* 0x004CB0: on pad contact, cycle the animation id through the ROM word
 * table selected by the record's +0x11 / table +0x10 flags and queue it as a
 * sound (0x2F3A). D0/A0 come back unchanged (movem.l d0/a0 around it). */
static void h_4CB0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = rd32(m, a4 + 4u);
    uint32_t tab;
    uint16_t d0;

    if ((rd8(m, a0 + 0x11u) & 0x01u) == 0u)                  /* 0x004CB8 btst #0 ; beq $4cf6 */
        return;                                              /* 0x004CF6 movem.l (a7)+ ; rts */
    if ((rd8(m, a0 + 0x11u) & 0x02u) != 0u) {                /* 0x004CC2 btst #1 ; bne $4ce0 */
        tab = 0x0004D58u;                                    /* 0x004CE0 */
        if ((rd8(m, 0x0004D58u + 0x10u) & 0x08u) != 0u)      /* 0x004CE6 btst #3,$10(a0) */
            tab = 0x0004D68u;                                /* 0x004CEE */
    } else {
        tab = 0x0004D50u;                                    /* 0x004CCA */
        if ((rd8(m, 0x0004D50u + 0x10u) & 0x08u) != 0u)      /* 0x004CD0 btst #3,$10(a0) */
            tab = 0x0004D60u;                                /* 0x004CD8 */
    }
    /* 0x004D14 addq.w #1,$9f4e(a5) (= A5-0x60b2) ; wrap at 4 */
    wr16(m, a5 - 0x60B2u, (uint16_t)(rd16(m, a5 - 0x60B2u) + 1u));
    d0 = rd16(m, a5 - 0x60B2u);                              /* 0x004D18 */
    if (sig16(d0) >= 4) {                                    /* 0x004D1C cmpi.w #4 ; blt */
        d0 = 0u;                                             /* 0x004D24 */
        wr16(m, a5 - 0x60B2u, d0);                           /* 0x004D26 */
    }
    d0 = rd16(m, tab + (uint32_t)d0 * 2u);                   /* 0x004D2A move.w (a0,d0.w*2),d0 */
    push_word(m, r, d0);                                     /* 0x004D2E */
    push_long(m, r, 0x00004D36u);                            /* 0x004D30 jsr $2f3a */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                           /* 0x004D36 lea 2(a7),a7 */
    r->d[0] = (r->d[0] & 0xFFFF0000u);                       /* 0x004D3A movem.l (a7)+,d0/a0: */
    r->a[0] = a0;                                            /* D0 low word and A0 as on entry */
}

/* 0x003FEA bsr $3ff4 ; 0x003FB6 lea $3fbe(pc),a6 ; move.l a6,(a4) ; rts --
 * the shared epilogue: refresh the draw record, re-arm the object's 0x003FBE
 * resume thunk and return to whoever called the handler chain. */
static int epilogue_3FEA(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t d0,
                         uint32_t d1, uint32_t d2, uint32_t d3, uint32_t a2)
{
    h_3FF4(m, a4, &d0, &d1, &d2, &d3, &a2);                  /* 0x003FEA/0x003FF4 */
    r->a[6] = 0x00003FBEu;                                   /* 0x003FB6 lea $3fbe(pc),a6 */
    wr32(m, a4 + 0x000u, r->a[6]);                           /* 0x003FBA move.l a6,(a4) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = rd32(m, a4 + 0x004u);                          /* 0x004856's A0 */
    r->a[1] = rd32(m, a4 + 0x008u);                          /* 0x004012's A1 */
    r->a[2] = a2;
    return 0;                                                /* 0x003FBC rts */
}

/* 0x0AF456: the walker body the object's dispatch words land in. 0x49F2 gates
 * it: 0 skips to the epilogue, a negative D0 or a small D1 goes through the
 * 0x5E flag test, and otherwise the pressed-pad hand-off (0x4A50/0x4CB0)
 * arms the next handler from the table at 0x0AF520. Every exit ends in the
 * shared 0x003FEA epilogue. */
static int h_AF456(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0, a2 = r->a[2];

    if (rd16(m, a4 + 0x0CCu) != 0u)                          /* 0x0AF456 */
        wr16(m, a4 + 0x0CCu, (uint16_t)(rd16(m, a4 + 0x0CCu) - 1u));
    h_49F2(m, a4, &d0, &d1);                                 /* 0x0AF460 jsr $49f2 */
    if ((uint16_t)d0 == 0u)                                  /* 0x0AF466 beq $af498 */
        goto L_AF498;
    if (sig16(d0) < 0)                                       /* 0x0AF468 blt $af470 */
        goto L_AF470;
    if (sig16(d1) < 0x20)                                    /* 0x0AF46E blt $af498 */
        goto L_AF498;

L_AF470:
    /* 0x0AF470 bftst $5e(a4){11:1} ; beq $af480 ; bftst {1:1} ; beq $af498 */
    if (bftst_5e(m, a4, 11) && !bftst_5e(m, a4, 1))
        goto L_AF498;
    wr32(m, a4 + 0x01Cu, 0x000AF880u);                       /* 0x0AF480 */
    a0 = a4 + 0x034u;                                        /* 0x0AF488 */
    wr32(m, a4 + 0x020u, a0);                                /* 0x0AF48C */
    wr16(m, a4 + 0x044u, 0u);                                /* 0x0AF490 */
    goto L_AF51C;

L_AF498:
    if (sig16(rd16(m, a4 + 0x056u)) < 0)                     /* 0x0AF498 blt $af51c */
        goto L_AF51C;
    a0 = rd32(m, a4 + 0x004u);                               /* 0x0AF4A0 movea.l $4(a4),a0 */
    if (rd16(m, a0 + 0x010u) == 0u)                          /* 0x0AF4A4 beq $af51c */
        goto L_AF51C;

    /* 0x0AF4AC: the pad under the actor is pressed -- take-off hand-off. */
    wr16(m, a4 + 0x056u, (uint16_t)(rd16(m, a4 + 0x056u) - 1u));
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->a[0] = a0; r->a[2] = a2;
    push_long(m, r, 0x000AF4B4u);                            /* 0x0AF4B0 jsr $4a50 */
    Ea_004A50(m, r);
    push_long(m, r, 0x000AF4B8u);                            /* 0x0AF4B4 jsr $4cb0 */
    h_4CB0(m, r);
    d0 = 0x00000002u;                                        /* 0x0AF4B8 moveq #2,d0 */
    wr32(m, a4 + 0x064u, 0x00028000u);                       /* 0x0AF4BA */
    d1 = set_word(d1, rd16(m, a4 + 0x054u));                 /* 0x0AF4C2 */
    wr16(m, a4 + 0x054u, 0x000Au);                           /* 0x0AF4C6 */
    d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) - 0x000Au)); /* 0x0AF4CC subi.w #$a */
    wr16(m, a4 + 0x04Au, (uint16_t)(rd16(m, a4 + 0x04Au) + (uint16_t)d1)); /* 0x0AF4D0 */
    /* 0x0AF4D4 move.b $10(a0),d1 ; lsr.w #1 ; andi.w #1 ; beq ; addq.w #1,d0
     * (the ROM reads the running A0, which 0x4CB0 leaves as the record) */
    d1 = set_word(d1, rd8(m, a0 + 0x010u));
    d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) >> 1));
    d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) & 1u));
    if ((d1 & 0xFFFFu) != 0u)
        d0 = set_word(d0, 0x0003u);                          /* 0x0AF4E0 addq.w #1,d0 */
    wr16(m, a0 + 0x010u, 0u);                                /* 0x0AF4E2 clr.w $10(a0) */
    wr16(m, a4 + 0x056u, 0xFFFFu);                           /* 0x0AF4E6 */
    bfset_5e(m, a4, 0u);                                     /* 0x0AF4EC bfset {0:1} */
    push_word(m, r, 0x006Du);                                /* 0x0AF4F2 */
    push_long(m, r, 0x000AF4FCu);                            /* 0x0AF4F6 jsr $2f3a */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                           /* 0x0AF4FC lea 2(a7),a7 */
    wr16(m, a4 + 0x062u, (uint16_t)d0);                      /* 0x0AF500 */
    /* 0x0AF504 move.l $af520(pc,d0.w*4),d0 (brief extension word 0x041a) */
    d0 = rd32(m, 0x000AF520u + (uint32_t)((int32_t)sig16(d0) * 4));
    wr32(m, a4 + 0x01Cu, d0);                                /* 0x0AF50C */
    a0 = a4 + 0x034u;                                        /* 0x0AF510 */
    wr32(m, a4 + 0x020u, a0);                                /* 0x0AF514 */
    wr16(m, a4 + 0x044u, 0u);                                /* 0x0AF518 */

L_AF51C:
    return epilogue_3FEA(m, r, a4, d0, d1, d2, d3, a2);      /* 0x0AF51C jmp $3fea.w */
}

/* 0x003FD8 / 0x003FDE / 0x003FE4: the object's handler dispatch, each slot a
 * plain `jmp ([d16,a4])`. The chain ends in a real rts that pops the caller's
 * return address (a tail jump pushes nothing). */
static int tail_chain(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t t = 0x00003FD8u;

    for (int hop = 0; hop < 8; ++hop) {
        switch (t) {
        case 0x00003FD8u:                                        /* 0x003FD8 jmp ([$10,a4]) */
            t = rd32(m, a4 + 0x010u);
            break;
        case 0x00003FDEu:                                        /* 0x003FDE jmp ([$14,a4]) */
            t = rd32(m, a4 + 0x014u);
            break;
        case 0x00003FE4u:                                        /* 0x003FE4 jmp ([$18,a4]) */
            t = rd32(m, a4 + 0x018u);
            break;
        case 0x00003FEAu:                                        /* 0x003FEA bsr $3ff4 ; bra $3fb6 */
            return epilogue_3FEA(m, r, a4, r->d[0], r->d[1], r->d[2], r->d[3], r->a[2]);
        case 0x000AF456u:                                        /* the walker body */
            return h_AF456(m, r);
        case 0x000AF266u:                                        /* the falling-phase tick */
            return Ea_0AF266(m, r);
        default:
            return -1;                                           /* handler not decompiled */
        }
    }
    return -1;
}

int Ea_0AEFBA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t d0, d1, d2;
    int blt, rc;

    /* 0x0AEFBA move.w $46(a4),d0 ; 0x0AEFBE move.w $4a(a4),d1 ;
     * 0x0AEFC2 jsr $bd546.l */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));
    push_long(m, r, 0x000AEFC8u);
    probe_0BD546(m, r, &blt);
    d0 = r->d[0];
    d1 = r->d[1];

    /* 0x0AEFC8 cmpi.w #$1,d0 ; bne $aefde */
    if ((uint16_t)d0 == 1u) {
        const uint32_t a0 = r->a[0];

        /* 0x0AEFCE D0 = $18(a0) ; 0x0AEFD2 add.w d0,$46(a4) ;
         * 0x0AEFD6 D0 = $1a(a0) ; 0x0AEFDA add.w d0,$4a(a4) */
        wr16(m, a4 + 0x046u,
             (uint16_t)(rd16(m, a4 + 0x046u) + rd16(m, a0 + 0x018u)));
        r->d[0] = set_word(d0, rd16(m, a0 + 0x01Au));
        wr16(m, a4 + 0x04Au,
             (uint16_t)(rd16(m, a4 + 0x04Au) + rd16(m, a0 + 0x01Au)));
        d0 = r->d[0];
    }

    /* 0x0AEFDE tst.w $54(a4) ; 0x0AEFE2 bge $aeffc */
    if (sig16(rd16(m, a4 + 0x54u)) < 0) {
        /* 0x0AEFE4 D0 = $46(a4) ; 0x0AEFE8 D1 = $4a(a4) ;
         * 0x0AEFEC add.w $54(a4),d1 ; 0x0AEFF0 jsr $bd546 ;
         * 0x0AEFF6 cmpi.w #$1,d0 ; 0x0AEFFA beq $af062 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x046u));
        r->d[1] = set_word(r->d[1],
                           (uint16_t)(rd16(m, a4 + 0x04Au) + rd16(m, a4 + 0x54u)));
        push_long(m, r, 0x000AEFF6u);
        probe_0BD546(m, r, &blt);
        d0 = r->d[0];
        d1 = r->d[1];
        if ((uint16_t)d0 == 1u)
            goto takeoff;                                    /* 0x0AF062 */
    }

    /* 0x0AF0FC D0 = $68(a4) ; 0x0AF000 add.w d0,$54(a4) ; 0x0AF004 bgt $af010 */
    d0 = set_word(d0, rd16(m, a4 + 0x068u));
    r->d[0] = d0;
    {
        uint16_t v = (uint16_t)(rd16(m, a4 + 0x54u) + (uint16_t)d0);

        wr16(m, a4 + 0x54u, v);
        if (sig16(v) > 0) {
            wr32(m, a4 + 0x068u, 0u);                        /* 0x0AF010 clr.l $68(a4) */
            wr16(m, a4 + 0x54u, 2u);                         /* 0x0AF014 move.w #$2 */
        } else {
            /* 0x0AF006 addi.l #$3000,$68(a4) */
            wr32(m, a4 + 0x068u, rd32(m, a4 + 0x068u) + 0x00003000u);
        }
    }
    d1 = set_word(r->d[1], 1u);                              /* 0x0AF01A moveq #$1,d1 */
    d2 = rd32(m, a4 + 0x064u);                               /* 0x0AF01C move.l $64(a4),d2 */
    r->d[1] = d1;
    r->d[2] = d2;
    if (rd16(m, a4 + 0x0ACu) != 0u) {                        /* 0x0AF020 tst.w ; beq $af040 */
        /* 0x0AF026 D0 = $46(a4)+$10 ; 0x0AF02A D1 = $4a(a4) ; ... */
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x046u) + 0x0010u));
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x04Au) - 0x0010u));
        push_long(m, r, 0x000AF03Cu);
        probe_0BD546(m, r, &blt);                            /* 0x0AF036 jsr $bd546 */
        if (!blt)                                            /* 0x0AF03C blt $af05e */
            wr32(m, a4 + 0x046u, rd32(m, a4 + 0x046u) + d2); /* 0x0AF05A add.l d2,$46(a4) */
    } else {
        /* 0x0AF040 neg.l d2 ; 0x0AF042.. D0 = $46(a4)-$10 ; D1 = $4a(a4)-$10 */
        d2 = (uint32_t)(-(int32_t)d2);
        r->d[2] = d2;
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x046u) - 0x0010u));
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x04Au) - 0x0010u));
        push_long(m, r, 0x000AF058u);
        probe_0BD546(m, r, &blt);                            /* 0x0AF052 jsr $bd546 */
        if (!blt)
            wr32(m, a4 + 0x046u, rd32(m, a4 + 0x046u) + d2);
    }

    /* 0x0AF05E jmp $3fd8.w */
    rc = tail_chain(m, r);
    if (rc >= 0)
        r->a[7] = sp + 4u;                                   /* the chain's final rts */
    return rc;

takeoff:
    /* 0x0AF062 move.w #$2,$54(a4) ; 0x0AF068 move.l #$af55a,$1c(a4) ;
     * 0x0AF070 lea.l $34(a4),a0 ; 0x0AF074 move.l a0,$20(a4) ;
     * 0x0AF078 clr.w $44(a4) ; 0x0AF07C jmp $3fd8.w */
    wr16(m, a4 + 0x054u, 2u);
    wr32(m, a4 + 0x01Cu, 0x000AF55Au);
    r->a[0] = a4 + 0x034u;
    wr32(m, a4 + 0x020u, r->a[0]);
    wr16(m, a4 + 0x044u, 0u);
    rc = tail_chain(m, r);
    if (rc >= 0)
        r->a[7] = sp + 4u;
    return rc;
}
