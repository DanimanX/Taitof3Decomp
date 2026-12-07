/* ROM 0x0C5704: the main per-frame update pass of the object/scene system.
 *
 *   0C5704  bsr $c57f0   ; scene/sprite-slot reset (Ea_0C57F0)
 *   0C5708  bsr $c5db0   ; clear the 0x61EC00 playfield block + 0x1C8A band
 *   0C570C  bsr $c76dc   ; word[A5+0x1CAE] = word[A5+0x1CB2] = -1
 *   0C5710  bsr $c7a40   ; clamp A5-0x6104, jmp (0xC7A4E)[mode]  (scene)
 *   0C5714  bsr $bdeb8   ; reset the object pool / dirty words (Ea_0BDEB8)
 *   0C5718  bsr $be0e8   ; spawn the stage template list (Ea_0BE0E8)
 *   0C571C  bsr $c7868   ; word[A5+0x1CAA] = -1
 *   0C5720  jsr $d0e96.l ; clear A5+0x1CB8/0x1CBC/0x1CC0
 *  .loop:
 *   0C5726  bsr $c6084   ; (Ea_0C6084)
 *   0C572A  jsr $d0ec2.l ; (Ea_0D0EC2)
 *   0C5730  bsr $c5d82   ; (Ea_0C5D82)
 *   0C5734  bsr $c69fe   ; (Ea_0C69FE)
 *   0C5738  bsr $c80de   ; clamp A5-0x6104, jmp (0xC80EC)[mode] (game state)
 *   0C573C  bsr $c8006   ; bare rts
 *   0C5740  if (long[A5+0x1C42] > 0) jsr ([A5+0x1C42])   ; state callback
 *   0C574C  bsr $bdf3c   ; dispatch + compact the two object lists
 *   0C5750  bsr $c78b0   ; interpolate the A5+0xA9C line list (Ea_0C78B0)
 *   0C5754  bsr $c7774   ; age the A5+0x1B5C / A5+0x1ADC lists
 *   0C5758  word[A5+0x1C2E]++ ; if negative: &= 0xFF ; += 0x1000
 *   0C576A  trap #5      ; yield to the next frame
 *   0C576C  bsr $c5dde   ; blit the two 0x80-long rows (Ea_0C5DDE)
 *   0C5770  bra .loop
 *
 * The capture injects at 0x0C5704 and stops at 0C576A, i.e. one full pass up
 * to the trap #5 yield (0C576C/0C5DDE belong to the post-yield successor).
 * The routine never returns, so A7 is left as the caller had it. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

static int s_obj_0CDA18(const f3mem_t *m, f3regs_t *r); /* corrected 0x0CDA18, inlined below */

static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* cmp2.w C flag: set when v is outside the signed bounds pair (reversed when
 * lo > hi; a value equal to a bound counts as inside). */
static int cmp2_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

/* ROM 0x0C5778: clamp the selector word at A5-0x6104 into the bounds pair at
 * 0x0C5774 (={0,9}); outside, pin to 0x0C5774 (low) or 0x0C5776 (high).
 * Only D0's low word changes; rts pops the caller's return address. */
static void s_0C5778(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = rd16(m, r->a[5] - 0x6104u);          /* 0x0C5778 move.w */
    int16_t v = (int16_t)d0;
    int16_t lo = (int16_t)rd16(m, 0x000C5774u);
    int16_t hi = (int16_t)rd16(m, 0x000C5776u);

    /* 0x0C577C cmp2.w $c5774(pc),d0 ; 0x0C5782 bcc.b $c5794 */
    if (cmp2_out(v, lo, hi)) {
        /* 0x0C5784 cmp.w $c5774(pc),d0 ; 0x0C5788 bgt.b $c5790 */
        d0 = (v > (int16_t)rd16(m, 0x000C5774u))
                 ? rd16(m, 0x000C5776u)                /* 0x0C5790 */
                 : rd16(m, 0x000C5774u);               /* 0x0C578A */
    }
    r->d[0] = wset(r->d[0], d0);
    r->a[7] += 4u;                                     /* 0x0C5794 rts */
}

/* ROM 0x0C812C: one-shot game-state installer. When A5+0x1C02 is 2 it bumps
 * it to 3 and arms the per-frame callback A5+0x1C42 (0x0C8142). */
static void s_0C812C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x1C02u) == 2u) {                 /* 0x0C812C cmpi.w #$2 */
        wr16(m, a5 + 0x1C02u, 3u);                     /* 0x0C8134 addq.w #1 */
        wr32(m, a5 + 0x1C42u, 0x000C8142u);            /* 0x0C8138 move.l #$c8142 */
    }
    r->a[7] += 4u;                                     /* 0x0C8140 rts (jmp tail) */
}

/* ROM 0x0C80DE: game-state dispatcher. 0x0C5778 clamps A5-0x6104, then the
 * long table at 0x0C80EC is jumped through; the handler's rts returns to the
 * caller that pushed 0x0C573C, so the tail jump pushes nothing. Entries 6..15
 * are 0x0C80EA, a bare rts. */
static int s_0C80DE(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx;

    push_long(m, r, 0x000C80E2u);                      /* 0x0C80DE bsr.w $c5778 */
    s_0C5778(m, r);
    idx = (int16_t)(uint16_t)r->d[0];                  /* 0x0C80E2 jmp ([...,d0.w*4]) */

    switch (idx) {
    case 0:
        s_0C812C(m, r);                                /* 0x0C80EC[0] = 0x0C812C */
        return 0;
    case 1:
        return Ea_0C9318(m, r);                        /* 0x0C80EC[1] = 0x0C9318 */
    case 2:
        return Ea_0C97FC(m, r);                        /* 0x0C80EC[2] = 0x0C97FC */
    case 3:
        return Ea_0CAE28(m, r);                        /* 0x0C80EC[3] = 0x0CAE28 */
    case 4:
        return Ea_0CB22C(m, r);                        /* 0x0C80EC[4] = 0x0CB22C */
    case 5:
        return Ea_0CB874(m, r);                        /* 0x0C80EC[5] = 0x0CB874 */
    default:
        r->a[7] += 4u;                                 /* 0x0C80EA bare rts */
        return 0;
    }
}

/* bit-field helper: clear/set the single bit at memory offset `off`, counted
 * from the MSB of the first byte (bfclr/bfset mem{reg:1}). */
static void bf_bit_clr(const f3mem_t *m, uint32_t base, uint32_t off)
{
    uint32_t a = base + (off >> 3);
    wr8(m, a, (uint8_t)(rd8(m, a) & (uint8_t)~(0x80u >> (off & 7u))));
}

static void bf_bit_set(const f3mem_t *m, uint32_t base, uint32_t off)
{
    uint32_t a = base + (off >> 3);
    wr8(m, a, (uint8_t)(rd8(m, a) | (uint8_t)(0x80u >> (off & 7u))));
}

/* ROM 0x0CDED2: object expiry stub; with the frame budget (record+0x7E) below
 * A5+0x1C04 and the engine idle (A5+0x1BE4 == 0) it falls through into the
 * 0x0CDEBE updater (a branch, so the jsr return address is still on top). */
static int s_0CDED2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];

    r->d[0] = wset(r->d[0], rd16(m, a4 + 0x07Eu));     /* 0x0CDED2 move.w $7e(a4),d0 */
    if ((uint16_t)r->d[0] < rd16(m, a5 + 0x1C04u)) {   /* 0x0CDED6 cmp.w ; 0x0CDEDA bcs */
        if (rd16(m, a5 + 0x1BE4u) == 0u)               /* 0x0CDEE0 tst.w ; beq 0CDEBE */
            return Ea_0CDEBE(m, r);                    /* 0x0CDEBE tail, pops 0BDF60 */
    }
    wr32(m, a4, 0u);                                   /* 0x0CDEDC / 0x0CDEE6 clr.l (a4) */
    r->a[7] += 4u;                                     /* 0x0CDEDE / 0x0CDEE8 rts */
    return 0;
}

/* ROM 0x0BDF3C: run and compact the two object lists.
 *
 *   list 1: word 0x41B818 = highest index, pointer array at 0x41B81C.
 *           Each record's +0 long is its update function; a non-positive one
 *           expires the record. jsr ([a4]) is called with d7/a4 saved.
 *   list 2: word 0x41D920 = highest index, pointer array at 0x41D924.
 *           Each record's +0 byte is its alive flag and +4 long its update
 *           function; the 1-bit entry at bit offset word[+0x16] of the array
 *           at A5-0x84E is cleared for a live record and set when it expires.
 * Both lists are then compacted in place. */
static int s_0BDF3C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t bits = a5 - 0x084Eu;
    uint32_t a4, a3, d0, d7;
    uint16_t d1w;
    int16_t n;

    /* ---- list 1: dispatch -------------------------------------------- */
    r->d[1] = 0xFFFFFFFFu;                             /* 0x0BDF3C moveq #$ff,d1 */
    d7 = wset(r->d[7], rd16(m, 0x0041B818u));          /* 0x0BDF3E move.w $41b818.l,d7 */
    r->d[7] = d7;
    if ((int16_t)(uint16_t)d7 >= 0) {                  /* 0x0BDF44 bmi.w $bdf9a */
        a4 = 0x0041B81Cu;                              /* 0x0BDF46 lea.l $41b81c.l,a4 */
        n = (int16_t)(uint16_t)d7;
        for (;;) {
            uint32_t rec;

            rec = rd32(m, a4);                         /* 0x0BDF4C move.l (a4)+,d0 */
            a4 += 4u;
            r->d[0] = rec;
            if ((int32_t)rec > 0) {                    /* 0x0BDF4E ble.b $bdf6a */
                if ((int32_t)rd32(m, rec) > 0) {       /* 0x0BDF50 tst.l (d0) ; ble */
                    uint32_t fn = rd32(m, rec);
                    uint32_t sa4 = a4, sd7 = r->d[7];
                    uint32_t d1hi = r->d[1] & 0xFFFF0000u;
                    int rc;

                    push_long(m, r, sa4);              /* 0x0BDF56 movem.l d7/a4,-(a7) */
                    push_long(m, r, sd7);
                    r->a[4] = rec;                     /* 0x0BDF5A movea.l d0,a4 */
                    push_long(m, r, 0x000BDF60u);      /* 0x0BDF5C jsr ([a4]) */
                    if (fn == 0x000CDA12u)             /* template 0x0CF846 */
                        rc = Ea_0CDA12(m, r);
                    else if (fn == 0x000CDA18u)        /* template 0x0CF82A */
                        rc = s_obj_0CDA18(m, r);
                    else if (fn == 0x000CDEBEu)        /* template 0x0CF862 */
                        rc = Ea_0CDEBE(m, r);
                    else if (fn == 0x000CDA24u)
                        rc = Ea_0CDA24(m, r);
                    else if (fn == 0x000CDED2u)
                        rc = s_0CDED2(m, r);
                    else
                        return -1;
                    if (rc < 0)
                        return -1;
                    r->d[1] = (r->d[1] & 0x0000FFFFu) | d1hi; /* the callees only touch D1.w */
                    r->d[7] = rd32(m, r->a[7] + 0u);   /* 0x0BDF60 movem.l (a7)+ */
                    a4 = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                } else {
                    wr32(m, a4 - 4u, 0u);              /* 0x0BDF66 clr.l -$4(a4) */
                }
            }
            if (n == 0)                                /* 0x0BDF6A dbra d7 */
                break;
            n--;
        }
    }

    /* ---- list 1: compaction ------------------------------------------ */
    d7 = wset(r->d[7], rd16(m, 0x0041B818u));          /* 0x0BDF6E move.w $41b818.l,d7 */
    r->d[7] = d7;
    a4 = 0x0041B81Cu;                                  /* 0x0BDF74 lea.l $41b81c.l,a4 */
    a3 = a4;                                           /* 0x0BDF7A lea.l (a4),a3 */
    d1w = 0xFFFFu;                                     /* 0x0BDF7C moveq #$ff,d1 (sign-extended) */
    r->d[1] = wset(r->d[1], d1w);
    if ((int16_t)(uint16_t)d7 >= 0) {
        n = (int16_t)(uint16_t)d7;
        for (;;) {
            d0 = rd32(m, a4);                          /* 0x0BDF7E move.l (a4)+,d0 */
            a4 += 4u;
            if ((int32_t)d0 > 0) {                     /* 0x0BDF80 ble.b $bdf8c */
                if ((int32_t)rd32(m, d0) > 0) {        /* 0x0BDF82 tst.l (d0) ; bgt */
                    wr32(m, a3, d0);                   /* 0x0BDF92 move.l d0,(a3)+ */
                    a3 += 4u;
                    d1w = (uint16_t)(d1w + 1u);        /* 0x0BDF94 addq.w #$1,d1 */
                } else {
                    wr32(m, d0, 0u);                   /* 0x0BDF88 clr.l (d0) */
                    wr32(m, a4 - 4u, 0u);              /* 0x0BDF8C clr.l -$4(a4) */
                }
            } else {
                wr32(m, a4 - 4u, 0u);                  /* 0x0BDF8C clr.l -$4(a4) */
            }
            if (n == 0)                                /* 0x0BDF96 dbra d7 */
                break;
            n--;
        }
    }
    r->d[1] = wset(r->d[1], d1w);
    wr16(m, 0x0041B818u, d1w);                         /* 0x0BDF9A move.w d1,$41b818.l */

    /* ---- list 2: dispatch -------------------------------------------- */
    d1w = 0xFFFFu;                                     /* 0x0BDFA0 moveq #$ff,d1 (sign-extended) */
    r->d[1] = wset(r->d[1], d1w);
    d7 = wset(r->d[7], rd16(m, 0x0041D920u));          /* 0x0BDFA2 move.w $41d920.l,d7 */
    r->d[7] = d7;
    if ((int16_t)(uint16_t)d7 < 0)                     /* 0x0BDFA8 bmi.w $be02c */
        goto store2;
    a4 = 0x0041D924u + 4u + (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 4);
    n = (int16_t)(uint16_t)d7;
    for (;;) {
        uint32_t d0w;

        a4 -= 4u;
        d0w = rd32(m, a4);                             /* 0x0BDFB6 move.l -(a4),d0 */
        r->d[0] = d0w;
        if ((int32_t)d0w > 0) {                        /* 0x0BDFB8 ble.b $be000 */
            if (rd8(m, d0w) != 0u) {                   /* 0x0BDFBA tst.b (d0) ; beq */
                uint32_t fn, sa4 = a4, sd7 = r->d[7];
                uint32_t d1hi = r->d[1] & 0xFFFF0000u;
                int rc;

                push_long(m, r, sa4);                  /* 0x0BDFC0 movem.l d7/a4,-(a7) */
                push_long(m, r, sd7);
                r->a[4] = d0w;                         /* 0x0BDFC4 movea.l d0,a4 */
                fn = rd32(m, d0w + 4u);                /* 0x0BDFC6 move.l $4(a4),d0 */
                r->d[0] = fn;
                if ((int32_t)fn <= 0) {                /* 0x0BDFCA ble.w $bdfea */
                    r->d[7] = rd32(m, r->a[7] + 0u);
                    a4 = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    goto dead2;
                }
                {
                    uint16_t b = rd16(m, d0w + 0x16u); /* 0x0BDFCE tst.b $16(a4) */
                    if ((int8_t)(uint8_t)b >= 0) {     /* 0x0BDFD2 bmi.b $bdfe0 */
                        r->d[1] = wset(r->d[1], b);    /* 0x0BDFD4 moveq #0,d1 ; 0x0BDFD6 */
                        bf_bit_clr(m, bits, (uint32_t)b); /* 0x0BDFDA bfclr */
                    }
                }
                push_long(m, r, 0x000BDFE4u);          /* 0x0BDFE0 jsr (d0.l) */
                if (fn == 0x000CFE4Eu)
                    rc = Ea_0CFE4E(m, r);
                else if (fn == 0x000CFB96u)
                    rc = Ea_0CFB96(m, r);
                else
                    return -1;
                if (rc < 0)
                    return -1;
                r->d[1] = (r->d[1] & 0x0000FFFFu) | d1hi; /* the callees only touch D1.w */
                r->d[7] = rd32(m, r->a[7] + 0u);       /* 0x0BDFE4 movem.l (a7)+ */
                a4 = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
            } else {
dead2:
                wr32(m, a4, 0u);                       /* 0x0BDFEE clr.l (a4) */
                {
                    uint16_t w = rd16(m, d0w + 0x16u); /* 0x0BDFF0 move.w $16(d0),d0 */
                    r->d[0] = wset(r->d[0], w);
                    if ((int16_t)w >= 0) {             /* 0x0BDFF6 bmi.b $be000 */
                        r->d[0] = (uint32_t)(int32_t)(int16_t)w; /* 0x0BDFF8 ext.l d0 */
                        bf_bit_set(m, bits, (uint32_t)(int16_t)w); /* 0x0BDFFA bfset */
                    }
                }
            }
        }
        if (n == 0)                                    /* 0x0BE000 dbra d7 */
            break;
        n--;
    }

    /* ---- list 2: compaction ------------------------------------------ */
    d7 = wset(r->d[7], rd16(m, 0x0041D920u));          /* 0x0BE004 move.w $41d920.l,d7 */
    r->d[7] = d7;
    a4 = 0x0041D924u;                                  /* 0x0BE00A lea.l $41d924.l,a4 */
    a3 = a4;                                           /* 0x0BE010 lea.l (a4),a3 */
    d1w = 0xFFFFu;                                     /* 0x0BE012 moveq #$ff,d1 (sign-extended) */
    r->d[1] = wset(r->d[1], d1w);
    if ((int16_t)(uint16_t)d7 >= 0) {
        n = (int16_t)(uint16_t)d7;
        for (;;) {
            d0 = rd32(m, a4);                          /* 0x0BE014 move.l (a4)+,d0 */
            a4 += 4u;
            if ((int32_t)d0 > 0) {                     /* 0x0BE016 ble.b $be01e */
                if (rd8(m, d0) != 0u) {                /* 0x0BE018 tst.b (d0) ; bne */
                    wr32(m, a3, d0);                   /* 0x0BE024 move.l d0,(a3)+ */
                    a3 += 4u;
                    d1w = (uint16_t)(d1w + 1u);        /* 0x0BE026 addq.w #$1,d1 */
                } else {
                    wr32(m, a4 - 4u, 0u);              /* 0x0BE01E clr.l -$4(a4) */
                }
            } else {
                wr32(m, a4 - 4u, 0u);                  /* 0x0BE01E clr.l -$4(a4) */
            }
            if (n == 0)                                /* 0x0BE028 dbra d7 */
                break;
            n--;
        }
    }
    r->d[1] = wset(r->d[1], d1w);

store2:
    wr16(m, 0x0041D920u, d1w);                         /* 0x0BE02C move.w d1,$41d920.l */
    r->a[7] += 4u;                                     /* 0x0BDFD8 rts (caller's PC) */
    return 0;
}

/* ROM 0x0C7774: age the A5+0x1B5C effect list (entry +2 countdown, +4
 * accumulator, sound 0x00342E) and the A5+0x1ADC timer list (0x002F3A /
 * 0x003136), compacting both. */
static void s_0C7774(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0, d2 = r->d[2], d7 = r->d[7];
    uint16_t d1;

    /* ---- first list: A5+0x1B5C, count A5+0x1CB2 ---------------------- */
    d7 = wset(d7, rd16(m, a5 + 0x1CB2u));              /* 0x0C7774 move.w $1cb2(a5),d7 */
    if ((int16_t)(uint16_t)d7 >= 0) {                  /* 0x0C7778 bmi.b $c77cc */
        r->a[4] = a5 + 0x1B5Cu;                             /* 0x0C777A lea.l $1b5c(a5),a4 */
        for (;;) {
            r->a[3] = rd32(m, r->a[4]);                          /* 0x0C777E movea.l (a4)+,a3 */
            r->a[4] += 4u;
            wr16(m, r->a[3] + 2u, (uint16_t)(rd16(m, r->a[3] + 2u) - 1u)); /* 0x0C7780 subq.w */
            if ((int16_t)rd16(m, r->a[3] + 2u) >= 0) {      /* 0x0C7784 bmi.b $c779e */
                d0 = rd32(m, r->a[3] + 8u);                 /* 0x0C7786 move.l $8(a3),d0 */
                wr32(m, r->a[3] + 4u, rd32(m, r->a[3] + 4u) + d0); /* 0x0C778A add.l d0,$4(a3) */
                push_word(m, r, rd16(m, r->a[3] + 4u));     /* 0x0C778E */
                push_word(m, r, rd16(m, r->a[3]));          /* 0x0C7792 */
                push_long(m, r, 0x000C779Au);          /* 0x0C7794 jsr $342e.l */
                (void)Ea_00342E(m, r);
                r->a[7] += 4u;                         /* 0x0C779A addq.l #$4,a7 */
            } else {
                wr16(m, r->a[3] + 2u, 0u);                  /* 0x0C779E clr.w $2(a3) */
                wr32(m, r->a[4] - 4u, 0u);                  /* 0x0C77A2 clr.l -$4(a4) */
            }
            d7 = wset(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x0C77A6 dbra */
            if ((uint16_t)d7 == 0xFFFFu)
                break;
        }
        /* 0x0C77AA..0x0C77C8 compaction */
        d0 = 0xFFFFFFFFu;                              /* 0x0C77AA moveq #$ff,d0 (sign-extended) */
        d1 = rd16(m, a5 + 0x1CB2u);                    /* 0x0C77AC */
        a0 = a5 + 0x1B5Cu;                             /* 0x0C77B0 */
        a1 = a0;                                       /* 0x0C77B4 */
        for (;;) {
            d2 = rd32(m, a0);                          /* 0x0C77B6 move.l (a0)+,d2 */
            a0 += 4u;
            if (d2 != 0u) {                            /* 0x0C77B8 beq.b */
                if (rd16(m, d2) != 0u) {               /* 0x0C77BA tst.w (d2) ; beq */
                    wr32(m, a1, d2);                   /* 0x0C77C0 move.l d2,(a1)+ */
                    a1 += 4u;
                    d0 = wset(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x0C77C2 */
                }
            }
            d1 = (uint16_t)(d1 - 1u);                  /* 0x0C77C4 dbra d1 */
            if (d1 == 0xFFFFu)
                break;
        }
        wr16(m, a5 + 0x1CB2u, (uint16_t)d0);           /* 0x0C77C8 move.w d0,$1cb2(a5) */
        r->d[0] = d0;
        r->d[1] = wset(r->d[1], d1);
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
    }

    /* ---- second list: A5+0x1ADC, count A5+0x1CAE --------------------- */
    d7 = wset(d7, rd16(m, a5 + 0x1CAEu));              /* 0x0C77CC move.w $1cae(a5),d7 */
    if ((int16_t)(uint16_t)d7 >= 0) {                  /* 0x0C77D0 bmi.b $c7830 */
        r->a[4] = a5 + 0x1ADCu;                             /* 0x0C77D2 lea.l $1adc(a5),a4 */
        for (;;) {
            d0 = rd32(m, r->a[4]);                          /* 0x0C77D6 move.l (a4)+,d0 */
            r->a[4] += 4u;
            if ((int32_t)d0 > 0) {                     /* 0x0C77D8 ble.w $c780a */
                r->a[3] = d0;                               /* 0x0C77DC movea.l d0,a3 */
                if ((int16_t)rd16(m, r->a[3]) < 0) {        /* 0x0C77DE tst.w (a3) ; bmi */
                    wr16(m, r->a[3], (uint16_t)(rd16(m, r->a[3]) + 1u)); /* 0x0C77FA addq.w */
                    if (rd16(m, r->a[3]) == 0u) {           /* 0x0C77FC bne.b */
                        push_word(m, r, rd16(m, r->a[3] + 2u)); /* 0x0C77FE */
                        push_long(m, r, 0x000C7808u);  /* 0x0C7802 jsr $3136.l */
                        (void)Ea_003136(m, r);
                        r->a[7] += 2u;                 /* 0x0C7808 addq.l #$2,a7 */
                    }
                } else {
                    if (rd16(m, r->a[3]) != 0u) {           /* 0x0C77E4 beq.w $c780a */
                        wr16(m, r->a[3], (uint16_t)(rd16(m, r->a[3]) - 1u)); /* 0x0C77E8 */
                        if (rd16(m, r->a[3]) == 0u) {       /* 0x0C77EA bne.b */
                            push_word(m, r, rd16(m, r->a[3] + 2u)); /* 0x0C77EC */
                            push_long(m, r, 0x000C77F6u); /* 0x0C77F0 jsr $2f3a.l */
                            (void)Ea_002F3A(m, r);
                            r->a[7] += 2u;             /* 0x0C77F6 addq.l #$2,a7 */
                        }
                    }
                }
            }
            d7 = wset(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x0C780A dbra */
            if ((uint16_t)d7 == 0xFFFFu)
                break;
        }
        /* 0x0C780E..0x0C782C compaction */
        d0 = 0xFFFFFFFFu;                              /* 0x0C780E moveq #$ff,d0 (sign-extended) */
        d1 = rd16(m, a5 + 0x1CAEu);                    /* 0x0C7810 */
        a0 = a5 + 0x1ADCu;                             /* 0x0C7814 */
        a1 = a0;                                       /* 0x0C7818 */
        for (;;) {
            d2 = rd32(m, a0);                          /* 0x0C781A move.l (a0)+,d2 */
            a0 += 4u;
            if (d2 != 0u) {                            /* 0x0C781C beq.b */
                if (rd16(m, d2) != 0u) {               /* 0x0C781E tst.w (d2) ; beq */
                    wr32(m, a1, d2);                   /* 0x0C7824 */
                    a1 += 4u;
                    d0 = wset(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x0C7826 */
                }
            }
            d1 = (uint16_t)(d1 - 1u);                  /* 0x0C7828 dbra d1 */
            if (d1 == 0xFFFFu)
                break;
        }
        wr16(m, a5 + 0x1CAEu, (uint16_t)d0);           /* 0x0C782C move.w d0,$1cae(a5) */
        r->d[0] = d0;
        r->d[1] = wset(r->d[1], d1);
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
    }

    r->d[7] = d7;
    r->a[7] += 4u;                                     /* 0x0C7830 rts */
}

int Ea_0C5704(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    const uint32_t a5 = r->a[5];

    push_long(m, r, 0x000C5708u);                      /* 0x0C5704 bsr.w $c57f0 */
    if (Ea_0C57F0(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C570Cu);                      /* 0x0C5708 bsr.w $c5db0 */
    if (Ea_0C5DB0(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C5710u);                      /* 0x0C570C bsr.w $c76dc */
    if (Ea_0C76DC(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C5714u);                      /* 0x0C5710 bsr.w $c7a40 */
    if (Ea_0C7A40(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C5718u);                      /* 0x0C5714 bsr.w $bdeb8 */
    if (Ea_0BDEB8(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C571Cu);                      /* 0x0C5718 bsr.w $be0e8 */
    if (Ea_0BE0E8(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C5720u);                      /* 0x0C571C bsr.w $c7868 */
    if (Ea_0C7868(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C5726u);                      /* 0x0C5720 jsr $d0e96.l */
    if (Ea_0D0E96(m, r) < 0)
        return -1;

    /* .loop: */
    push_long(m, r, 0x000C572Au);                      /* 0x0C5726 bsr.w $c6084 */
    if (Ea_0C6084(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C5730u);                      /* 0x0C572A jsr $d0ec2.l */
    if (Ea_0D0EC2(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C5734u);                      /* 0x0C5730 bsr.w $c5d82 */
    if (Ea_0C5D82(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C5738u);                      /* 0x0C5734 bsr.w $c69fe */
    if (Ea_0C69FE(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C573Cu);                      /* 0x0C5738 bsr.w $c80de */
    if (s_0C80DE(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C5740u);                      /* 0x0C573C bsr.w $c8006 */
    r->a[7] += 4u;                                     /* 0x0C8006 bare rts */

    /* 0x0C5740 tst.l $1c42(a5) ; 0x0C5744 ble.b $c574c */
    if ((int32_t)rd32(m, a5 + 0x1C42u) > 0) {
        uint32_t cb = rd32(m, a5 + 0x1C42u);

        push_long(m, r, 0x000C574Cu);                  /* 0x0C5746 jsr ([$1c42,a5]) */
        if (cb != 0x000C8142u)
            return -1;
        if (Ea_0C8142(m, r) < 0)
            return -1;
    }

    push_long(m, r, 0x000C5750u);                      /* 0x0C574C bsr.w $bdf3c */
    if (s_0BDF3C(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C5754u);                      /* 0x0C5750 bsr.w $c78b0 */
    if (Ea_0C78B0(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C5758u);                      /* 0x0C5754 bsr.w $c7774 */
    s_0C7774(m, r);

    /* 0x0C5758 addq.w #$1,$1c2e(a5) ; 0x0C575C bpl.b $c576a */
    {
        uint16_t v = (uint16_t)(rd16(m, a5 + 0x1C2Eu) + 1u);
        wr16(m, a5 + 0x1C2Eu, v);
        if ((int16_t)v < 0) {                          /* 0x0C575E andi.w #$ff */
            v = (uint16_t)(v & 0x00FFu);
            wr16(m, a5 + 0x1C2Eu, v);
            wr16(m, a5 + 0x1C2Eu, (uint16_t)(v + 0x1000u)); /* 0x0C5764 addi.w */
        }
    }

    /* 0x0C576A trap #5: the capture stops here; the pass never returns. */
    return ea_callee_bailed ? -1 : 0;
}

/* ------------------------------------------------------------------------
 * Corrected inlined copy of ROM 0x0CDA18 (object tick). The project's
 * elvactr/src/ea_0CDA18.c is accepted but its 0x0BD642 helper is missing the
 * 68020 scale factor of `adda.w -2(a0,d0.w*2),a0`: it adds the row offset
 * once instead of twice and therefore selects the wrong collision entry on
 * the floor probes (records 1/3/4 of this capture). 0x0CDA12 / 0x0CDEBE /
 * 0x0CD960 already use the *2 form. The entry point is renamed so it does not
 * clash with the library copy; only the single address computation differs.
 * ---------------------------------------------------------------------- */
/* ROM 0x0CDA18: run one step of the elevator-car object at A4: 0x0CDE96
 * snapshots the car state at A4+4, dispatches it through the three-way walker
 * 0x0CE028, then runs the car/tile collision and spawner 0x0CD892 and stores
 * the saved state in A4+0x4A, after which the object re-arms at 0x0CDA24.
 *
 *   0CDA18  bsr.w $cde96 ; move.l #$cda24,(a4) ; rts
 *
 * The callee graph below is inlined as static helpers, in ROM call order.
 * Helpers do not pop a return address (they are C calls); every real 68k
 * call pushes the next-instruction address and the translated callee pops it.
 */
#include "ea_auto.h"

/* CMP2.W: C is set when the value is outside [lo,hi]; when lo > hi the
 * range is reversed (same rule as the verified 0x0CE834 draft). */
static int h_cmp2_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

/* ---- 0x0BD642: walk the A5+0x988 tile table downwards from the cell
 * (D0.w,D1.w) and return the record in A0, its word tag in D0; out of grid
 * gives D0 = 0x7FFF and A0 = 0x0BD5AE.  D2 is save/restored by the ROM. */
static void h_BD642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t x, y;
    uint32_t a0;
    uint16_t tag;

    /* 0x0BD644 sub.w $998(a5),d0 ; 0x0BD648 asr.w #2,d0 ; 0x0BD64A cmp.w */
    x = (int16_t)((int16_t)(uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)) >> 2);
    if ((uint16_t)x >= rd16(m, a5 + 0x099Cu))
        goto miss;                                  /* 0x0BD64E bcc.b $bd67c */
    /* 0x0BD650 sub.w $99a(a5),d2 ; 0x0BD656 asr.w #1,d2 ; 0x0BD658 cmp.w */
    y = (int16_t)((int16_t)(uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)) >> 1);
    if ((uint16_t)y >= rd16(m, a5 + 0x099Eu))
        goto miss;

    /* 0x0BD65E movea.l $988(a5),a0 ;
     * 0x0BD662 move.w (a0,d0.w*2),d0 ; 0x0BD666 neg.w d0 ;
     * 0x0BD668 adda.w -$2(a0,d0.w),a0 */
    a0 = rd32(m, a5 + 0x0988u);
    {
        int16_t off = (int16_t)rd16(m, a0 + (uint32_t)(int32_t)x * 2u);
        off = (int16_t)(-off);
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 2u + (uint32_t)(int32_t)off * 2u);
    }

    /* 0x0BD66C subq.w #$4,a0 ; 0x0BD66E addq.w #$4,a0 ; 0x0BD670 cmp.w
     * (a0),d1 ; 0x0BD672 bgt.b $bd66e: the subq/addq pair cancels and the
     * first compare is at a0. */
    while ((int16_t)r->d[1] > (int16_t)rd16(m, a0))
        a0 += 4u;

    /* 0x0BD674 move.w (a0)+,d0 ; 0x0BD676 adda.w (a0),a0 */
    tag = rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->d[0] = set_word(r->d[0], tag);
    r->a[0] = a0;
    return;

miss:
    /* 0x0BD67C move.w #$7fff,d0 ; 0x0BD680 movea.l #$bd5ae,a0 */
    r->d[0] = set_word(r->d[0], 0x7FFFu);
    r->a[0] = 0x000BD5AEu;
}

/* ---- 0x0CD73A: four directional tile probes for the elevator car at A4.
 * 0x0CD6EA first expands the A4+0x44 record pointer into the four probe
 * coordinates at A4+0x24/0x2C, 0x34/0x3C.  Each probe is tried at the two
 * neighbouring cells through 0x0BD516 and, when free, resolved through
 * 0x0BD642 into A4+0x24/0x28 (up), 0x34/0x38 (down), 0x26/0x2A (right) and
 * 0x36/0x3A (left). */
static void h_0CD73A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x0CD73A tst.w $4a(a4) ; bne $cd74a */
    if ((int16_t)rd16(m, a4 + 0x4Au) == 0) {
        /* 0x0CD742 tst.w $4(a4) ; beq $cd890 (rts) */
        if ((int16_t)rd16(m, a4 + 0x04u) == 0)
            return;
    }

    /* 0x0CD74A bsr.w $cd6ea */
    push_long(m, r, 0x0CD74Cu);
    Ea_0CD6EA(m, r);

    /* ---- up: A4+0x24 / A4+0x28 (0x0CD74C) ---- */
    if (rd32(m, a4 + 0x24u) != 0u) {
        /* 0x0CD754..0x0CD760 */
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x2Cu) - 1u));
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x24u) - 1u));
        push_long(m, r, 0x0CD766u);
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            /* 0x0CD768 move.w #$ffff,$28(a4) */
            wr16(m, a4 + 0x28u, 0xFFFFu);
        } else {
            /* 0x0CD770 clr.w $28(a4) ; 0x0CD774..0x0CD77E */
            wr16(m, a4 + 0x28u, 0u);
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x24u) - 1u));
            push_long(m, r, 0x0CD784u);
            Ea_0BD516(m, r);
            if ((uint16_t)r->d[0] != 0u) {
                /* 0x0CD786..0x0CD790 bsr.w $bd642 */
                r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));
                r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x24u) - 1u));
                h_BD642(m, r);
                a0 = r->a[0];
                wr16(m, a4 + 0x24u, rd16(m, a0));       /* 0x0CD796 */
                wr16(m, a4 + 0x28u, rd16(m, a0 + 4u));  /* 0x0CD79A */
            }
        }
    }

    /* ---- down: A4+0x34 / A4+0x38 (0x0CD7A0) ---- */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x3Cu) - 1u));
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x34u) - 1u));
    push_long(m, r, 0x0CD7B2u);
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        wr16(m, a4 + 0x38u, 0xFFFFu);                   /* 0x0CD7B4 */
    } else {
        wr16(m, a4 + 0x38u, 0u);                        /* 0x0CD7BC */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x34u) - 1u));
        push_long(m, r, 0x0CD7D0u);
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x34u) - 1u));
            h_BD642(m, r);
            a0 = r->a[0];
            wr16(m, a4 + 0x34u, rd16(m, a0));           /* 0x0CD7E2 */
            wr16(m, a4 + 0x38u, rd16(m, a0 + 4u));      /* 0x0CD7E6 */
        }
    }

    /* ---- right: A4+0x26 / A4+0x2A (0x0CD7EC) ---- */
    if (rd32(m, a4 + 0x24u) != 0u) {
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x2Cu) - 1u));
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x26u) + 1u));
        push_long(m, r, 0x0CD806u);
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            wr16(m, a4 + 0x2Au, 0xFFFFu);               /* 0x0CD808 */
        } else {
            wr16(m, a4 + 0x2Au, 0u);                    /* 0x0CD810 */
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x26u) + 1u));
            push_long(m, r, 0x0CD824u);
            Ea_0BD516(m, r);
            if ((uint16_t)r->d[0] != 0u) {
                r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));
                r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x26u) + 1u));
                h_BD642(m, r);
                a0 = r->a[0];
                wr16(m, a4 + 0x26u, rd16(m, a0 + 2u));  /* 0x0CD836 */
                wr16(m, a4 + 0x2Au, rd16(m, a0 + 6u));  /* 0x0CD83C */
            }
        }
    }

    /* ---- left: A4+0x36 / A4+0x3A (0x0CD842) ---- */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x3Cu) - 1u));
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x36u) + 1u));
    push_long(m, r, 0x0CD854u);
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        wr16(m, a4 + 0x3Au, 0xFFFFu);                   /* 0x0CD856 */
        return;                                         /* 0x0CD85C bra $cd890 */
    }
    wr16(m, a4 + 0x3Au, 0u);                            /* 0x0CD85E */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x36u) + 1u));
    push_long(m, r, 0x0CD872u);
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x36u) + 1u));
        h_BD642(m, r);
        a0 = r->a[0];
        wr16(m, a4 + 0x36u, rd16(m, a0 + 2u));          /* 0x0CD884 */
        wr16(m, a4 + 0x3Au, rd16(m, a0 + 6u));          /* 0x0CD88A */
    }
}

/* ---- 0x0CD892: screen-range test, two spawn-ring pushes and the car
 * collision step.  The A4+0x44 pointer names a record whose +4 words are
 * used as ring dimensions and whose -4/-8/-6 fields gate and offset the
 * second (particle) spawn. */
static void h_0CD892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, ptr;
    uint32_t d0, d1;
    uint32_t d2;
    uint16_t d3w;

    /* 0x0CD892 bsr.w $cd73a */
    h_0CD73A(m, r);

    /* 0x0CD896..0x0CD8A2 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0Cu) - rd16(m, a5 + 0x1BC4u)));
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BC6u)));
    r->d[0] = d0;
    r->d[1] = d1;

    /* 0x0CD8A6 cmpi.w #$140,d0 ; 0x0CD8AA bge.w $cd952 */
    if ((int16_t)(uint16_t)d0 >= 0x140)
        return;
    /* 0x0CD8AE cmpi.w #$e8,d1 ; 0x0CD8B2 bge.w $cd952 */
    if ((int16_t)(uint16_t)d1 >= 0xE8)
        return;

    /* 0x0CD8B6 movea.l ([$44,a4],$4),a1 : memory-indirect through the
     * A4+0x44 pointer, outer displacement +4; A1 = the long stored there. */
    ptr = rd32(m, a4 + 0x44u);
    a1 = rd32(m, ptr + 4u);
    r->a[1] = a1;

    /* 0x0CD8BE..0x0CD8C8 */
    d2 = (uint16_t)(((uint16_t)rd16(m, a1 + 2u) + 1u) << 4);
    d2 = (uint16_t)(d2 + (uint16_t)d0);
    if ((int16_t)(uint16_t)d2 <= 0)
        return;                                     /* 0x0CD8C8 ble.w $cd952 */

    /* 0x0CD8CC..0x0CD8D4 */
    d2 = (uint16_t)(((uint16_t)rd16(m, a1) + 1u) << 4);
    d2 = (uint16_t)(d2 + (uint16_t)d1);
    if ((int16_t)(uint16_t)d2 <= 0)
        return;                                     /* 0x0CD8D4 ble.b $cd952 */

    /* ---- first ring push (0x0CD8D6) ---- */
    if (rd16(m, a5 + 0x1CFAu) != 0u) {
        a0 = rd32(m, a5 + 0x1D14u);
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD8E0 */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD8E4 */
        a0 -= 2u; wr16(m, a0, rd16(m, a4 + 0x4Cu));   /* 0x0CD8E8 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);          /* 0x0CD8EC */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);          /* 0x0CD8EE */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD8F0 */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD8F4 */
        a0 -= 4u; wr32(m, a0, a1);                    /* 0x0CD8F8 move.l a1,-(a0) */
        wr16(m, a5 + 0x1CFAu, (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
        wr32(m, a5 + 0x1D14u, a0);                    /* 0x0CD8FE */
        r->a[0] = a0;                                 /* A0 stays at the ring slot */
    }

    /* 0x0CD902 move.l ([$44,a4],$fffc),d2 */
    ptr = rd32(m, a4 + 0x44u);
    d2 = rd32(m, ptr - 4u);
    r->d[2] = d2;
    if ((int16_t)d2 <= 0)
        return;                                     /* 0x0CD90A ble.b $cd952 */

    /* 0x0CD90C add.w ([$44,a4],$fff8),d0 ;
     * 0x0CD914 add.w ([$44,a4],$fffa),d1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, ptr - 8u));
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + rd16(m, ptr - 6u));
    r->d[0] = d0;
    r->d[1] = d1;

    /* 0x0CD91C move.w -$6104(a5),d3 ;
     * 0x0CD920 move.w $cd954(pc,d3.w),d3 (PC = extension word 0x0CD922,
     * disp 0x32, index scale 2) */
    d3w = rd16(m, 0x0CD954u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x6104u) * 2u);
    r->d[3] = set_word(r->d[3], d3w);

    /* ---- second ring push (0x0CD928) ---- */
    if (rd16(m, a5 + 0x1CF2u) != 0u) {
        a0 = rd32(m, a5 + 0x1D04u);
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD932 */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD936 */
        a0 -= 2u; wr16(m, a0, d3w);                   /* 0x0CD93A */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);          /* 0x0CD93C */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);          /* 0x0CD93E */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD940 */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD944 */
        a0 -= 4u; wr32(m, a0, d2);                    /* 0x0CD948 move.l d2,-(a0) */
        wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a0);                    /* 0x0CD94E */
        r->a[0] = a0;                                 /* A0 stays at the ring slot */
    }
}

/* ---- 0x0CEA7A: move the A4+0x10 height by the A4+0x1A velocity, with the
 * two vertical tile probes 0x0BD516 (down 0x3A / up 7) and, on contact, the
 * state reset + snap window 0x0CEAFC..0x0CEB10. */
static void h_0CEA7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    /* 0x0CEA7A tst.w $4(a4) ; beq.w $ceadc */
    if ((int16_t)rd16(m, a4 + 0x04u) == 0)
        goto reset;

    /* 0x0CEA82..0x0CEA8E */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x22u) + rd16(m, a4 + 0x1Eu)));
    wr16(m, a4 + 0x22u, 0u);
    wr16(m, a4 + 0x1Au, (uint16_t)d0);
    if ((int16_t)(uint16_t)d0 < 0) {
        /* 0x0CEAAE moveq #$7,d1 ; 0x0CEAB0..0x0CEAB8 */
        r->d[1] = 7u;
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu));
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, a4 + 0x10u)));
        push_long(m, r, 0x0CEABEu);
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] == 0u)
            goto check;                             /* 0x0CEABE beq $ceac8 */
        wr16(m, a4 + 0x0Au, 0x0001u);               /* 0x0CEAC0 */
        goto reset;
    }

    /* 0x0CEA94 moveq #$3a,d1 ; 0x0CEA96..0x0CEA9E */
    r->d[1] = 0x3Au;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu));
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, a4 + 0x10u)));
    push_long(m, r, 0x0CEAA4u);
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        wr16(m, a4 + 0x0Au, 0xFFFFu);               /* 0x0CEAA6 */
        goto reset;                                 /* 0x0CEAAC bra $ceadc */
    }

check:
    /* 0x0CEAC8 move.w $10(a4),d0 ; 0x0CEACC cmp.w $16(a4),d0 ;
     * 0x0CEAD0 beq.b $ceadc */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x10u));
    if ((uint16_t)d0 == rd16(m, a4 + 0x16u))
        goto reset;
    /* 0x0CEAD2 move.w $1a(a4),d0 ; 0x0CEAD6 add.w d0,$10(a4) */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x1Au));
    wr16(m, a4 + 0x10u, (uint16_t)(rd16(m, a4 + 0x10u) + (uint16_t)d0));
    return;                                         /* 0x0CEADA rts */

reset:
    /* 0x0CEADC..0x0CEAE8 */
    wr16(m, a4 + 0x1Eu, 0u);
    wr16(m, a4 + 0x1Au, 0u);
    wr16(m, a4 + 0x04u, 0u);
    wr16(m, a4 + 0x06u, 0x0080u);

    /* 0x0CEAEE move.w $10(a4),d0 ; 0x0CEAF2 sub.w $1bca(a5),d0 ;
     * 0x0CEAF6 cmp2.w [$ceb12,$ceb14],d0 ; 0x0CEAFC bcc.b $ceb10 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BCAu)));
    if (!h_cmp2_out((int16_t)(uint16_t)d0, (int16_t)0xFFFF, 0))
        return;                                     /* 0x0CEB10 rts */

    /* 0x0CEAFE move.w #$1,$a(a4) ; 0x0CEB04 cmp.w $ceb14(pc),d0 (0) ;
     * 0x0CEB08 blt.b $ceb10 */
    wr16(m, a4 + 0x0Au, 0x0001u);
    if ((int16_t)(uint16_t)d0 < 0)
        return;
    wr16(m, a4 + 0x0Au, 0xFFFFu);                   /* 0x0CEB0A */
}

/* ---- 0x0CED60: the state-machine variant used by the 0x68/0x70 dispatch
 * slots.  D0 = record pointer; A0 is the caller's floor object, A4 the car.
 * It fences A4+0x10 against the record limits (A1) and (A1+2) and rejoins the
 * shared 0x0CEC4E tail. */
static void h_0CED60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->d[0];                          /* 0x0CED60 movea.l d0,a1 */
    uint32_t d0;

    r->a[1] = a1;
    r->d[2] = set_word(r->d[2], rd16(m, a0 + 0x04u)); /* 0x0CED62 */

    /* 0x0CED66 tst.w $a(a4) ; 0x0CED6A bpl.b $ced8a */
    if ((int16_t)rd16(m, a4 + 0x0Au) < 0) {
        /* 0x0CED6C..0x0CED7C */
        wr16(m, a4 + 0x0Au, 0xFFFFu);
        d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BCAu)));
        if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1))
            goto tail;
        wr16(m, a4 + 0x0Au, 0x0001u);               /* 0x0CED80 */
    } else {
        /* 0x0CED8A..0x0CED9C */
        wr16(m, a4 + 0x0Au, 0x0001u);
        d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BCAu)));
        if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a1 + 2u))
            goto tail;
        wr16(m, a4 + 0x0Au, 0xFFFFu);               /* 0x0CEDA0 */
    }

tail:
    /* 0x0CEDA6 bra $cec4e */
    push_long(m, r, 0x0CEC5Cu);
    Ea_0CEC4E(m, r);
}

/* ---- 0x0CEBD8: the zero-state handler.  Count A4+6 down; when it expires
 * call the floor-contact handler 0x0CEDF6 unless A4 is one of the two floor
 * objects (A5-0x842 / A5+0x9A), in which case 0x0CEC04 picks one of the
 * translated "arrive at floor" steps from their flags. */
static void h_0CEBD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint32_t g0, g1;
    uint32_t d1, target;

    /* 0x0CEBD8 subq.w #$1,$6(a4) ; 0x0CEBDC bgt.b $cec02 (rts) */
    wr16(m, a4 + 0x06u, (uint16_t)(rd16(m, a4 + 0x06u) - 1u));
    if ((int16_t)rd16(m, a4 + 0x06u) > 0)
        return;

    /* 0x0CEBDE lea -$842(a5),a0 ; 0x0CEBE2 lea $9a(a5),a1 */
    g0 = a5 - 0x842u;
    g1 = a5 + 0x9Au;
    r->a[0] = g0;
    r->a[1] = g1;

    /* 0x0CEBE6 cmpa.l $42(a0),a4 ; beq $cec04 ;
     * 0x0CEBEC cmpa.l $42(a1),a4 ; beq $cec04 */
    if (a4 != rd32(m, g0 + 0x42u) && a4 != rd32(m, g1 + 0x42u)) {
        /* 0x0CEBF2 move.w $a(a4),-(a7) ; 0x0CEBF6 move.w #$ffff,-(a7) ;
         * 0x0CEBFA movea.l a4,a0 ; 0x0CEBFC bsr.w $cedf6 ;
         * 0x0CEC00 addq.w #$4,a7 */
        push_word(m, r, rd16(m, a4 + 0x0Au));
        push_word(m, r, 0xFFFFu);
        r->a[0] = a4;
        push_long(m, r, 0x0CEC00u);
        Ea_0CEDF6(m, r);
        r->a[7] += 4u;
        return;
    }

    /* ---- 0x0CEC04: flag-select the floor step ---- */
    r->d[2] = 0xFFFFFFFFu;                          /* 0x0CEC04 moveq #$ff,d2 */
    d1 = 0u;                                        /* 0x0CEC06 moveq #0,d1 */
    r->d[1] = d1;

    /* 0x0CEC08 tst.w $2(a1) ; bpl.b $cec24 */
    if ((int16_t)rd16(m, g1 + 0x02u) < 0) {
        /* 0x0CEC0E cmpa.l $42(a1),a4 ; seq.b d0 ;
         * 0x0CEC14 andi.w #$40,d0 ; 0x0CEC18 or.w d0,d1 */
        if (a4 == rd32(m, g1 + 0x42u))
            d1 |= 0x40u;
        /* 0x0CEC1A move.w $46(a1),d0 ; andi.w #$10,d0 ; or.w d0,d1 */
        d1 |= rd16(m, g1 + 0x46u) & 0x10u;
    }
    /* 0x0CEC24 tst.w $2(a0) ; bpl.b $cec40 */
    if ((int16_t)rd16(m, g0 + 0x02u) < 0) {
        if (a4 == rd32(m, g0 + 0x42u))
            d1 |= 0x20u;
        d1 |= rd16(m, g0 + 0x46u) & 0x08u;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)d1);

    /* 0x0CEC40 move.l #$cec5e,d0 ; 0x0CEC46 add.l d1,d0 ;
     * 0x0CEC48 jmp ([$4,d0.l]) : target = long at (0x0CEC5E+d1+4). */
    target = rd32(m, 0x0CEC5Eu + d1 + 4u);
    r->d[0] = 0x0CEC5Eu + d1;

    a0 = g0;
    a1 = g1;
    switch (target) {
    case 0x000CEC4Eu:                               /* 0x0CEC4E */
        r->d[2] = 0xFFFFFFFFu;
        push_long(m, r, 0x0CEC5Cu);
        Ea_0CEC4E(m, r);
        break;
    case 0x000CECE0u:                               /* 0x0CECE0 */
        r->a[0] = a0;
        push_long(m, r, 0x0CEC5Cu);
        Ea_0CECE0(m, r);
        break;
    case 0x000CECDEu:                               /* 0x0CECDE movea.l a1,a0 */
        r->a[0] = a1;
        push_long(m, r, 0x0CEC5Cu);
        Ea_0CECE0(m, r);
        break;
    case 0x000CEDACu:                               /* 0x0CEDAC */
        r->a[0] = a0;
        push_long(m, r, 0x0CEC5Cu);
        if (Ea_0CEDAC(m, r) != 0) ea_callee_bailed = 1;
        break;
    case 0x000CEDAAu:                               /* 0x0CEDAA movea.l a1,a0 */
        r->a[0] = a1;
        push_long(m, r, 0x0CEC5Cu);
        if (Ea_0CEDAC(m, r) != 0) ea_callee_bailed = 1;
        break;
    case 0x000CED60u:                               /* 0x0CED60 */
        r->a[0] = a0;
        push_long(m, r, 0x0CEC5Cu);
        h_0CED60(m, r);
        break;
    case 0x000CED5Eu:                               /* 0x0CED5E movea.l a1,a0 */
        r->a[0] = a1;
        push_long(m, r, 0x0CEC5Cu);
        h_0CED60(m, r);
        break;
    default:
        break;
    }
}

/* ---- 0x0CEA66: positive-state walker: floor guard then the vertical
 * step. */
static void h_0CEA66(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0CEA66 bsr.w $ce834 */
    push_long(m, r, 0x0CEA6Au);
    Ea_0CE834(m, r);
    /* 0x0CEA6A bsr.w $cea7a */
    h_0CEA7A(m, r);
}

/* ---- 0x0CE028: three-way state dispatcher on A4+4 (zero / negative /
 * positive). */
static void h_0CE028(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t st = rd16(m, a4 + 0x04u);

    if (st == 0u) {                                 /* 0x0CE02C beq.w $cebd8 */
        h_0CEBD8(m, r);
    } else if ((int16_t)st < 0) {                   /* 0x0CE030 bmi.w $cea7a */
        h_0CEA7A(m, r);
    } else {                                        /* 0x0CE034 bra.w $cea66 */
        h_0CEA66(m, r);
    }
}

/* ---- 0x0CDE96: save A4+4, run the state walker and the collision step,
 * then restore the saved state into A4+0x4A and re-arm A4 at 0x0CDEAE. */
static void h_0CDE96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0CDE96 move.w $4(a4),-(a7) */
    push_word(m, r, rd16(m, a4 + 0x04u));
    /* 0x0CDE9A bsr.w $ce028 */
    h_0CE028(m, r);
    /* 0x0CDE9E bsr.w $cd892 */
    h_0CD892(m, r);
    /* 0x0CDEA2 move.w (a7)+,$4a(a4) */
    wr16(m, a4 + 0x4Au, rd16(m, r->a[7]));
    r->a[7] += 2u;
    /* 0x0CDEA6 move.l #$cdeae,(a4) */
    wr32(m, a4, 0x000CDEAEu);
}

static int s_obj_0CDA18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];

    /* 0x0CDA18 bsr.w $cde96 */
    h_0CDE96(m, r);

    /* 0x0CDA1C move.l #$cda24,(a4) ; 0x0CDA22 rts */
    wr32(m, a4, 0x000CDA24u);
    r->a[7] = sp + 4u;
    return 0;
}
