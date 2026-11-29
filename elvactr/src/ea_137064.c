/* ROM 0x137064: four-frame step of the two scrolling banner records at A4
 * (0x40B50A).  Every fourth frame it shifts a record's coordinate word by
 * -0xFF (0xFBFB -> 0xFAFC -> ... -> 0xF7FF, where it latches) and copies the
 * new value into the text/scroll plane, mirrored by the screen-flip flag at
 * A5-0x7EC2 = 0x40013E.  It then falls through into the shared exit block at
 * 0x137010 (its `bra.w 0x1370B6` lands on a `bra.w 0x137010`), which re-arms
 * and blits the second record the same way, re-queues the two banner lines
 * ("MISSION 1" / "RED AFTER IMAGE") through 0x137F66, and rts.
 *
 *   137064  cmpi.w #$F7FF,$6(A4) / beq 0x1370B6
 *   13706E  subq.w #1,$2(A4) ; bgt 0x1370B6
 *   137076  move.w #4,$2(A4) ; subi.w #$FF,$6(A4) ; D0.w = $6(A4)
 *   137086  tst.w A5-0x7EC2 ; beq blit (A0)+ at 0x6262F0 else (A0)- at 0x6263D0
 *   1370B6  bra.w 0x137010
 *   137010  cmpi.w #$F7FF,$4(A4) / beq 0x13705E
 *   13701A  subq.w #1,(A4) ; bgt 0x13705E
 *   137020  move.w #4,(A4) ; subi.w #$FF,$4(A4) ; D0.w = $4(A4)
 *   13702E  tst.w A5-0x7EC2 ; beq blit (A0)+ at 0x626230 else (A0)- at 0x6262C0
 *   13705E  bsr.w 0x137F66 ; 137062 rts
 */
#include "ea_auto.h"

/* ---- helpers: the untranslated callees below our routine --------------- */

/* ROM 0x12C40A: queue the glyphs of `str` into text slot `slot`.
 *
 * `tbl` (0x12C4EE for dispatch index 1) holds 16-byte glyph records:
 *   +0 long : plane word pair copied into the queue record
 *   +4 word : x bearing, +8 word : x advance
 * For every character an 18-byte record is pushed below the slot write
 * pointer A5+0x1D00+slot*4 and the pointer is stored back; the per-slot
 * countdown A5+0x1CF0+slot*2 is decremented and a zero count skips the push.
 *
 *   12C40A  D0.w = x ; D1.w = y ; D2 = ((~scale) & 0xFF) + 1   (8.8 fixed)
 *   12C422  per char: D4 = tbl[char].bearing*D2 >> 8 + x
 *   12C44E  if (word(A5+0x1CF0+slot*2)) { dec ; push record ; store pointer }
 *   12C47A  x += tbl[char].advance*D2 << 8 (through the swap D0 dance)
 *   12C48A  rts */
static void Text_Layout(const f3mem_t *m, uint32_t a5, uint32_t tbl,
                        uint32_t str, uint16_t x, uint16_t y, uint16_t col,
                        uint16_t scale, uint16_t prio, uint16_t slot)
{
    uint32_t a1 = str;
    uint32_t d0 = x;                           /* 0x12C40A clr.l d0/move.w */
    uint32_t d1 = y;                           /* 0x12C412 */
    uint32_t d2 = set_word(0u, scale);         /* 0x12C416 move.w $12(a6),d2 */
    uint32_t d4;

    d2 = set_word(d2, (uint16_t)~d2);          /* 0x12C41A not.w */
    d2 = set_word(d2, (uint16_t)(d2 & 0xFFu)); /* 0x12C41C andi.w #$ff */
    d2 = set_word(d2, (uint16_t)((d2 & 0xFFFFu) + 1u)); /* 0x12C420 addq.w */

    for (;;) {
        uint8_t c = rd8(m, a1++);              /* 0x12C422 move.b (a1)+,d4 */
        uint32_t a2, cnt, pp, base, g;

        if (c == 0u)                           /* 0x12C424 beq 0x12C48A */
            return;

        g = (uint32_t)(int32_t)(int16_t)((int16_t)(int8_t)c - 0x20); /* ext.w/subi.w */
        g = (uint32_t)(int32_t)(int16_t)((uint16_t)g << 4);          /* lsl.w #4 */
        a2 = tbl + g;                          /* 0x12C430 lea (a0,d4.w),a2 */

        /* 0x12C434: glyph x = x + bearing*scale/256 */
        d4 = (uint32_t)((int32_t)(int16_t)rd16(m, a2 + 4u) *
                        (int32_t)(int16_t)(uint16_t)d2);              /* muls.w */
        d4 = (uint32_t)((int32_t)d4 >> 8);                            /* asr.l #8 */
        d4 = set_word(d4, (uint16_t)((d4 & 0xFFFFu) + (d0 & 0xFFFFu))); /* add.w d0,d4 */

        cnt = a5 + 0x1CF0u + (uint32_t)(slot & 7u) * 2u;   /* 0x12C446/44A */
        if (rd16(m, cnt) != 0u) {              /* 0x12C44E tst.w (a3) */
            wr16(m, cnt, (uint16_t)(rd16(m, cnt) - 1u));   /* 0x12C452 subq.w */
            pp = a5 + 0x1D00u + (uint32_t)(slot & 7u) * 4u; /* 0x12C454/458 */
            base = rd32(m, pp) - 18u;          /* 0x12C45E movea.l (a3),a3 */
            wr16(m, base + 16u, 0u);           /* 0x12C460 clr.w -(a3) */
            wr16(m, base + 14u, 0u);           /* 0x12C462 clr.w -(a3) */
            wr16(m, base + 12u, col);          /* 0x12C464 move.w $10(a6) */
            wr16(m, base + 10u, (uint16_t)d1); /* 0x12C468 move.w d1 */
            wr16(m, base + 8u, (uint16_t)d4);  /* 0x12C46A move.w d4 */
            wr16(m, base + 6u, scale);         /* 0x12C46C move.w $12(a6) */
            wr16(m, base + 4u, prio);          /* 0x12C470 move.w $14(a6) */
            wr32(m, base + 0u, rd32(m, a2));   /* 0x12C474 move.l (a2),-(a3) */
            wr32(m, pp, base);                 /* 0x12C476 move.l a3,(d6.l) */
        }

        /* 0x12C47A: x += advance*scale/256, in the swapped word */
        d4 = (uint32_t)((int32_t)(int16_t)rd16(m, a2 + 8u) *
                        (int32_t)(int16_t)(uint16_t)d2);              /* muls.w */
        d4 = (uint32_t)((int32_t)d4 << 8);                            /* asl.l #8 */
        d0 = (d0 << 16) | (d0 >> 16);                                 /* 0x12C482 swap */
        d0 += d4;                                                     /* 0x12C484 add.l */
        d0 = (d0 << 16) | (d0 >> 16);                                 /* 0x12C486 swap */
    }
}

/* ROM 0x12C48C (and the right-aligned twin at 0x12C4BE): sum the advance
 * words of the string and scale them, returning width*scale >> 8.
 *
 *   12C490  per char: D0.w += tbl[char].advance ($8(a0,d1.w))
 *   12C4A4  D0 = D0 * (((~scale) & 0xFF) + 1) >> 8
 *   12C4B6  sub.w D0,$C(a6) ; bra 0x12C40A (centre: one more asr) */
static int32_t Text_Width(const f3mem_t *m, uint32_t tbl, uint32_t str, uint16_t scale)
{
    uint32_t p = str;
    uint32_t d0 = 0;                           /* 0x12C48E clr.w d0 */
    uint32_t d1;
    uint8_t c;

    while ((c = rd8(m, p++)) != 0u) {          /* 0x12C490 */
        uint32_t g = (uint32_t)(int32_t)(int16_t)((int16_t)(int8_t)c - 0x20);
        g = (uint32_t)(int32_t)(int16_t)((uint16_t)g << 4);
        d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) + rd16(m, tbl + 8u + g)));
    }
    d1 = set_word(0u, scale);                  /* 0x12C4A4 move.w $12(a6),d1 */
    d1 = set_word(d1, (uint16_t)~d1);          /* 0x12C4A8 not.w */
    d1 = set_word(d1, (uint16_t)(d1 & 0xFFu)); /* 0x12C4AA andi.w #$ff */
    d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) + 1u)); /* 0x12C4AE addq.w */
    d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 *
                    (int32_t)(int16_t)(uint16_t)d1);            /* 0x12C4B0 muls.w */
    return (int32_t)d0 >> 8;                   /* 0x12C4B2 asr.l #8 */
}

/* ROM 0x12C348: text-engine front end.  Index `idx & 0xF` selects a handler
 * and a glyph bank from the long table at 0x12C38A (base-suppressed, scale 8);
 * 0x12C40A is left-aligned, 0x12C48C centred and 0x12C4BE right-aligned, and
 * banks 0x12C4EE/0x12CAEE/0x12D0EE serve indices 0-2/3-5/6-8.  The handler is
 * entered with A0 = the glyph bank, A1 = the string.  Every register is saved
 * by the entry movem and restored on the way out, so nothing leaks into the
 * caller's D0-D7/A0-A3. */
static void Text_Call(const f3mem_t *m, f3regs_t *r, uint32_t str, uint16_t x,
                      uint16_t y, uint16_t col, uint16_t scale, uint16_t prio,
                      uint16_t slot, uint16_t idx)
{
    uint32_t a5 = r->a[5];
    uint32_t k = (uint32_t)(idx & 0x0Fu);
    uint32_t h, tbl;
    int32_t w;

    if (str == 0u)                             /* 0x12C350 tst.l 8(a6) */
        return;
    h = rd32(m, 0x12C38Au + k * 8u);           /* 0x12C364 tst.l / 0x12C370 */
    tbl = rd32(m, 0x12C38Eu + k * 8u);         /* 0x12C378 movea.l */
    if (h == 0u)                               /* 0x12C36C beq 0x12C382 */
        return;

    if (h == 0x12C48Cu) {                      /* centred */
        w = Text_Width(m, tbl, str, scale);
        x = (uint16_t)(x - (uint16_t)(w >> 1)); /* 0x12C4B4 asr.l #1 */
    } else if (h == 0x12C4BEu) {               /* right aligned */
        w = Text_Width(m, tbl, str, scale);
        x = (uint16_t)(x - (uint16_t)w);
    }
    Text_Layout(m, a5, tbl, str, x, y, col, scale, prio, slot);
}

/* ROM 0x137F66: housekeeping before the banner re-queue.  A5+0x34FE is the
 * "text engine busy" latch: when it is set the whole call is the early rts.
 *
 *   137F66  tst.w A5+0x34FE ; beq 0x137F70 ; rts
 *   137F70  queued = args(0x138890, x=0xA0, y=0x40, col=0x1C, scale=0,
 *                         prio=0x80, slot=0, idx=1) ; jsr 0x12C348 ; A7 += 18
 *   137F9C  queued = args(0x13889A, x=0xA0, y=0x60, col=0x1C, scale=0,
 *                         prio=0x00, slot=0, idx=1) ; jsr 0x12C348 ; A7 += 18
 *   137FC8  rts
 * The 7-word + 1-long argument blocks the ROM builds at 0x137F70/0x137F9C
 * live in the skipped stack window and are passed here as parameters. */
static void Sub_137F66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];                     /* the bsr's return address */

    if (rd16(m, a5 + 0x34FEu) != 0u) {         /* 0x137F66 tst.w */
        r->a[7] = sp + 4u;                     /* 0x137F6E rts */
        return;
    }

    Text_Call(m, r, 0x138890u, 0x00A0u, 0x0040u, 0x001Cu,
              0x0000u, 0x0080u, 0x0000u, 0x0001u);
    Text_Call(m, r, 0x13889Au, 0x00A0u, 0x0060u, 0x001Cu,
              0x0000u, 0x0000u, 0x0000u, 0x0001u);

    r->a[7] = sp + 4u;                         /* 0x137FC8 rts */
}

/* ROM 0x137064 ---------------------------------------------------------- */

/* One blit of the captured word: the ROM builds the address in A0, runs the
 * `dbra d1` loop with D1 = 0 (so exactly one word is stored) and leaves
 * D1 = -1.  `predec` picks `move.w d2,-(a0)` over `move.w d2,(a0)+`.
 * Returns the address A0 ends on; `*d1p` is the loop counter, decremented
 * like `dbra d1` does. */
static uint32_t Blit_Word(const f3mem_t *m, uint32_t a0, uint16_t v, int predec,
                          uint32_t *d1p)
{
    uint32_t d1 = *d1p;

    for (;;) {
        if (predec) {
            a0 -= 2u;
            wr16(m, a0, v);
        } else {
            wr16(m, a0, v);
            a0 += 2u;
        }
        d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) - 1u));   /* dbra d1 */
        if ((d1 & 0xFFFFu) == 0xFFFFu)
            break;
    }
    *d1p = d1;
    return a0;
}

int Ea_137064(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0;
    uint16_t w;

    /* 0x137064: 4-frame countdown on the first record's coordinate word. */
    if (rd16(m, a4 + 6u) != 0xF7FFu) {         /* 0x137064 cmpi.w #$F7FF,$6(a4) */
        w = (uint16_t)(rd16(m, a4 + 2u) - 1u); /* 0x13706E subq.w #1,$2(a4) */
        wr16(m, a4 + 2u, w);
        if ((int16_t)w <= 0) {                 /* 0x137072 bgt.w 0x1370B6 */
            wr16(m, a4 + 2u, 4u);              /* 0x137076 move.w #4 */
            w = (uint16_t)(rd16(m, a4 + 6u) - 0xFFu);
            wr16(m, a4 + 6u, w);               /* 0x13707C subi.w #$FF */
            d0 = set_word(d0, w);              /* 0x137082 move.w $6(a4),d0 */

            if (rd16(m, a5 - 0x7EC2u) != 0u) { /* 0x137086 tst.w A5-0x7EC2 */
                a0 = 0x6263D0u;                /* 0x1370A4 flipped screen */
                d1 = set_word(d1, 0u);         /* 0x1370AA move.w #0,d1 */
                d2 = set_word(d2, (uint16_t)d0); /* 0x1370AE move.w d0,d2 */
                a0 = Blit_Word(m, a0, (uint16_t)d2, 1, &d1);  /* 0x1370B0/0x1370B2 */
            } else {
                a0 = 0x6262F0u;                /* 0x13708E */
                d1 = set_word(d1, 0u);         /* 0x137094 */
                d2 = set_word(d2, (uint16_t)d0); /* 0x137098 */
                a0 = Blit_Word(m, a0, (uint16_t)d2, 0, &d1);  /* 0x13709A/0x13709C */
            }
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[0] = a0;
        }
    }

    /* 0x1370B6 bra.w 0x137010 -- the shared exit block. */

    /* 0x137010: the same countdown for the second record's pair. */
    if (rd16(m, a4 + 4u) != 0xF7FFu) {         /* 0x137010 cmpi.w #$F7FF,$4(a4) */
        w = (uint16_t)(rd16(m, a4) - 1u);      /* 0x13701A subq.w #1,(a4) */
        wr16(m, a4, w);
        if ((int16_t)w <= 0) {                 /* 0x13701C bgt.w 0x13705E */
            wr16(m, a4, 4u);                   /* 0x137020 move.w #4 */
            w = (uint16_t)(rd16(m, a4 + 4u) - 0xFFu);
            wr16(m, a4 + 4u, w);               /* 0x137024 subi.w #$FF */
            d0 = set_word(d0, w);              /* 0x13702A move.w $4(a4),d0 */

            if (rd16(m, a5 - 0x7EC2u) != 0u) { /* 0x13702E tst.w A5-0x7EC2 */
                a0 = 0x6262C0u;                /* 0x13704C flipped screen */
                d1 = set_word(d1, 0u);         /* 0x137052 */
                d2 = set_word(d2, (uint16_t)d0); /* 0x137056 */
                a0 = Blit_Word(m, a0, (uint16_t)d2, 1, &d1);  /* 0x137058/0x13705A */
            } else {
                a0 = 0x626230u;                /* 0x137036 */
                d1 = set_word(d1, 0u);         /* 0x13703C */
                d2 = set_word(d2, (uint16_t)d0); /* 0x137040 */
                a0 = Blit_Word(m, a0, (uint16_t)d2, 0, &d1);  /* 0x137042/0x137044 */
            }
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[0] = a0;
        }
    }

    /* 0x13705E bsr.w 0x137F66 ; 0x137062 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, 0x137062u);
    Sub_137F66(m, r);
    r->a[7] = sp + 4u;
    return 0;
}
