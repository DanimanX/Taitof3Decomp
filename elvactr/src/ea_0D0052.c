/* ROM 0x0D0052: one state of the "number bar" task. w[A4+0x18] is the gate:
 * when it is zero the entry sets D7 = 0xFFC0 (both segments on), builds the
 * bar through 0x0D01AC, advances the phase word w[A4+0x10] by 8 and re-arms
 * itself at $4(A4); otherwise it falls straight into 0x0D0070, the next state
 * of the same task (a separate Ghidra function, but a plain branch target
 * here), which walks the phase word by +-1 inside 0..0x3F, picks its mask
 * (0x7540 / 0x3000, 0x5D40 / 0x0C00) from bit 0 of the counter w[A4+0x0E],
 * runs 0x0D01AC or 0x0D0276 and then re-arms $4(A4) with 0x0D0076 or
 * 0x0D00F0 and returns to the caller.
 *
 *   0D0052  tst.w  $18(A4)      ; nonzero -> bne.b $0D0070
 *   0D0058  move.l #$FFC0,D7    ; 2-bit-per-segment record mask
 *   0D005E  bsr.w  $0D01AC      ; build the five records into A5+0x1D00
 *   0D0062  addq.w #8,$10(A4)   ; next phase
 *   0D0066  move.l #$0D0052,$4(A4)
 *   0D006E  rts
 *   0D0070  move.w #$5C,$E(A4)  ; counter reload (the bne target)
 *   0D0076  d0 = w[A4+0x10] ; d1 = d0 ; d0 &= 0x3F ; beq 0D00B6
 *   0D0082  btst #5,d1 ; beq 0D00B2
 *   0D0088  addq.w #1,$10(A4) ; D7 = 0x7540 ; d0 = w[A4+0x10]&0x3F ; beq 0D00B6
 *   0D009C  btst #0,w[A4+0x0E] -> D7 = 0x3000 ; bsr 0D01AC ; bra 0D00D0
 *   0D00B2  subq.w #1,$10(A4)
 *   0D00B6  D7 = 0x5D40 ; btst #0,w[A4+0x0E] -> D7 = 0x0C00 ; bsr 0D0276
 *   0D00D0  subq.w #1,$E(A4) ; cmp.w #$3C,$E(A4)
 *   0D00DC  blt 0D00E6 -> $4(A4) = 0x0D00F0 ; else $4(A4) = 0x0D0076 ; rts
 *
 * The capture enters with A4 = 0x14, so w[A4+0x18] is ROM 0x00002C = 0xFFFF
 * and the bne arm is the one the capture exercises: bit 0 of w[0xE(A4)]
 * (ROM 0x000022 = 0xFFFF) is set, so D7 = 0x3000 into 0x0D01AC, and the
 * counter read back afterwards (ROM 0x000022, which stays 0xFFFF because
 * ROM ignores the writes) is -1 < 0x3C, so $4(A4) gets 0x0D00F0.
 *
 * 0x0D01AC's record builder is reproduced below instead of being called as
 * Ea_0D01AC, because of its digit fetch at 0xD01E6:
 *
 *   0D01E2  andi.w #$7,d5
 *   0D01E6  30 34 53 25     move.w ([$12,a4],d5.w*2),d0
 *   0D01EA  00 12           (base displacement of that operand, NOT an opcode)
 *   0D01EC  22 7B 05 20 03 86  movea.l $386(a16,d0.w*4),a1
 *
 * 0x3034 mode 6 with the full-format extension word 0x5325 is a 68020
 * memory-indirect post-indexed source: read the long at A4+0x12, then add
 * sext(D5.w)*2 to it and fetch the word there. On this entry A4 = 0x14, so
 * the indirect long is ROM 0x000026 = 0xFFFFFFFF and the fetch addresses wrap
 * to 0xFFFFFF, 0x01, 0x0D, 0x0B, 0x09 for the five passes (d5 = 1,0,7,6,5).
 * The zero pass therefore reads the unmapped-bus word 0, glyph index 0 ->
 * 0x0003F41E, which is the 0x30 record's pointer; the later passes read ROM
 * 0xFFFF -> index -1 -> 0x000B0005 and that is the A1 the caller gets back.
 * Reading the same bytes as `move.w (0x25,a4,d5.w*2),d0 ; ori.b #$12,d0`
 * (what Ea_0D01AC does) can only ever produce index -1 and leaves that one
 * long of the record wrong. */
#include "ea_auto.h"

/* 0x0D0212..0x0D0230 / 0x0D0244..0x0D0266: push one 0x12-byte record
 * (tail long, d3, d2, d0, d1, tag, 0, 0) onto the list at A5+0x1D00. */
static uint32_t bar_push(const f3mem_t *m, uint32_t a5, uint16_t tag, uint16_t d0,
                         uint16_t d1, uint16_t d2, uint16_t d3, uint32_t tail)
{
    uint32_t a0 = rd32(m, a5 + 0x1D00u);

    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, 0u);
    a0 -= 2u;
    wr16(m, a0, tag);
    a0 -= 2u;
    wr16(m, a0, d1);
    a0 -= 2u;
    wr16(m, a0, d0);
    a0 -= 2u;
    wr16(m, a0, d2);
    a0 -= 2u;
    wr16(m, a0, d3);
    a0 -= 4u;
    wr32(m, a0, tail);
    wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);
    return a0;
}

/* ROM 0x0D01AC: build the five records of the "number bar" into the sprite
 * list at A5+0x1D00. w[A4+0x10] picks the entry of the 16-byte position table
 * at 0x0D0434; the per-digit tile offsets come from 0x0D03F0 and the glyph
 * pointers from the long table at 0x0D0574. D7 is a 2-bit-per-segment mask
 * shifted left every pass:
 *
 *   0D01AC  d0 = w[a4+0x10] >> 2 ; a3 = 0x0D0434 + (d0 & 0xf)*16
 *           d5 = (w[a4+0x10] >> 6) + 2 ; a2 = 0x0D03F0 ; d6 = 4 (5 passes)
 *   0D01CA  d1 = w(a3) ; d2 = w(a3+2) - d1 ; d2 <= 0 -> next
 *   0D01D6  d2/d3 = the 0x0D03F0 pair indexed by the width ; d4 = d2 >> 5
 *   0D01E6  d0 = word at the memory-indirect (0x12,A4,D5.w*2)
 *   0D01EC  a1 = long[0x0D0574 + sext(d0.w)*4]
 *   0D01F4  d0 = w[a4+0xa]-8+d4-w[$1bc4] ; d1 = w[a3]+w[a4+0xc]-w[$1bc6]
 *   0D0208  D7 bit 15 -> push the 0x30 record (glyph pointer a1)
 *   0D0238  D7 bit 14 -> push the 0x0a record (pointer 0x3FE4A)
 *   0D026A  a3 += 2 ; --d5 ; d7 <<= 2 ; dbra d6 */
static int bar_build(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2, a3;
    int16_t s;

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x10u);       /* 0x0D01AC move.w */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 >> 2);       /* 0x0D01B0 lsr.w #2 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)d0;              /* 0x0D01B2 move.w d0,d5 */
    d0 = (d0 & 0xFFFF0000u) | ((uint16_t)d0 & 0x000Fu);  /* 0x0D01B4 andi.w #$F */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 4); /* 0x0D01B8 lsl.w #4 */
    a3 = 0x000D0434u + (uint32_t)(int16_t)(uint16_t)d0;   /* 0x0D01BA/0x0D01BE */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 >> 4); /* 0x0D01C0 lsr.w #4 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 + 2u); /* 0x0D01C2 addq.w #2 */
    a2 = 0x000D03F0u;                                    /* 0x0D01C4 */
    d6 = 4u;                                             /* 0x0D01C8 moveq #$4 */

    for (;;) {
        uint16_t idx;

        d2 = (d2 & 0xFFFF0000u) | rd16(m, a3 + 2u);      /* 0x0D01CA */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a3);           /* 0x0D01CE */
        s = (int16_t)(uint16_t)((uint16_t)d2 - (uint16_t)d1); /* 0x0D01D0 sub.w */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)s;
        if (s <= 0)                                      /* 0x0D01D2 ble.w */
            goto next;

        idx = (uint16_t)((uint32_t)(int16_t)s * 4u);     /* d2.w index, scale 4 */
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a2 + idx + 2u);/* 0x0D01D6 */
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a2 + idx);     /* 0x0D01DA */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)(d2 >> 5);   /* 0x0D01DE/0x0D01E0 */
        d5 = (d5 & 0xFFFF0000u) | ((uint16_t)d5 & 0x0007u); /* 0x0D01E2 andi.w #$7 */

        /* 0x0D01E6 move.w ([$12,a4],d5.w*2),d0 -- 68020 memory-indirect
         * post-indexed: the long at A4+0x12 is the base address, the index
         * D5.w*2 is added to it afterwards. */
        d0 = (d0 & 0xFFFF0000u) |
             rd16(m, rd32(m, a4 + 0x12u) + (uint32_t)(int16_t)(uint16_t)d5 * 2u);
        /* 0x0D01EC movea.l $386(a16,d0.w*4),a1 */
        a1 = rd32(m, 0x000D0574u + (uint32_t)(int16_t)(uint16_t)d0 * 4u);

        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0Au);   /* 0x0D01F4 */
        d1 = (d1 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0Cu)); /* 0x0D01F8 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 8u); /* 0x0D01FC */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d4);
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u));  /* 0x0D0200 */
        d1 = (d1 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u));  /* 0x0D0204 */

        /* 0x0D0208 tst.w d7 ; bpl ; 0x0D020C tst.w $1cf0(a5) ; beq */
        if ((int16_t)(uint16_t)d7 < 0 && rd16(m, a5 + 0x1CF0u) != 0u)
            a0 = bar_push(m, a5, 0x0030u, (uint16_t)d0, (uint16_t)d1,
                          (uint16_t)d2, (uint16_t)d3, a1);

        /* 0x0D0234 subq.w #8,d0 ; add.w d4,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 8u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d4);

        /* 0x0D0238 btst.b #$e,d7 ; beq ; 0x0D023E tst.w $1cf0(a5) ; beq */
        if (((uint16_t)d7 & 0x4000u) != 0u && rd16(m, a5 + 0x1CF0u) != 0u)
            a0 = bar_push(m, a5, 0x000Au, (uint16_t)d0, (uint16_t)d1,
                          (uint16_t)d2, (uint16_t)d3, 0x0003FE4Au);

next:
        a3 += 2u;                                        /* 0x0D026A addq.w #2 */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 - 1u); /* 0x0D026C */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 << 2); /* 0x0D026E */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 - 1u);
        if ((uint16_t)d6 == 0xFFFFu)                     /* 0x0D0270 dbra d6 */
            break;
    }

    r->d[0] = d0;                                        /* 0x0D0274 rts */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;
}

int Ea_0D0052(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    /* 0x0D0052 tst.w $18(A4) ; 0x0D0056 bne.b $0D0070 */
    if (rd16(m, a4 + 0x18u) == 0u) {
        /* the entry's own state */
        r->d[7] = 0x0000FFC0u;                     /* 0x0D0058 move.l #$FFC0,D7 */
        push_long(m, r, 0x000D0062u);              /* 0x0D005E bsr.w $0D01AC */
        bar_build(m, r);

        wr16(m, a4 + 0x10u,                        /* 0x0D0062 addq.w #8,$10(A4) */
             (uint16_t)(rd16(m, a4 + 0x10u) + 8u));
        wr32(m, a4 + 0x04u, 0x000D0052u);          /* 0x0D0066 move.l #$0D0052,$4(A4) */

        r->a[7] = sp + 4u;                         /* 0x0D006E rts */
        return 0;
    }

    /* 0x0D0070: the next state of the same task (plain branch target).
     * 0x0D0070 move.w #$5C,$E(A4) */
    wr16(m, a4 + 0x0Eu, 0x005Cu);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x10u));    /* 0x0D0076 move.w $10(A4),d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);      /* 0x0D007A move.w d0,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x003Fu)); /* 0x0D007C andi.w #$3F */
    if ((uint16_t)r->d[0] == 0u)                         /* 0x0D0080 beq.w $0D00B6 */
        goto L_0D00B6;

    /* 0x0D0082 btst.b #5,d1 ; 0x0D0086 beq.w $0D00B2 */
    if (((uint16_t)r->d[1] & 0x0020u) == 0u)
        goto L_0D00B2;

    /* 0x0D0088 addq.w #1,$10(A4) */
    wr16(m, a4 + 0x10u, (uint16_t)(rd16(m, a4 + 0x10u) + 1u));
    r->d[7] = 0x00007540u;                               /* 0x0D008C move.l #$7540,D7 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x10u));    /* 0x0D0092 move.w $10(A4),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x003Fu)); /* 0x0D0096 andi.w #$3F */
    if ((uint16_t)r->d[0] == 0u)                         /* 0x0D009A beq.w $0D00B6 */
        goto L_0D00B6;

    /* 0x0D009C move.w $E(A4),d0 ; 0x0D00A0 btst.b #0,d0 ; 0x0D00A4 beq */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Eu));
    if (((uint16_t)r->d[0] & 0x0001u) != 0u)
        r->d[7] = 0x00003000u;                           /* 0x0D00A6 move.l #$3000,D7 */
    push_long(m, r, 0x000D00B0u);                        /* 0x0D00AC bsr.w $0D01AC */
    bar_build(m, r);
    goto L_0D00D0;                                       /* 0x0D00B0 bra.w $0D00D0 */

L_0D00B2:
    /* 0x0D00B2 subq.w #1,$10(A4) */
    wr16(m, a4 + 0x10u, (uint16_t)(rd16(m, a4 + 0x10u) - 1u));

L_0D00B6:
    r->d[7] = 0x00005D40u;                               /* 0x0D00B6 move.l #$5D40,D7 */
    /* 0x0D00BC move.w $E(A4),d0 ; 0x0D00C0 btst.b #0,d0 ; 0x0D00C4 beq */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Eu));
    if (((uint16_t)r->d[0] & 0x0001u) != 0u)
        r->d[7] = 0x00000C00u;                           /* 0x0D00C6 move.l #$0C00,D7 */
    push_long(m, r, 0x000D00D0u);                        /* 0x0D00CC bsr.w $0D0276 */
    Ea_0D0276(m, r);

L_0D00D0:
    /* 0x0D00D0 subq.w #1,$E(A4) */
    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - 1u));
    /* 0x0D00D4 cmpi.w #$3C,$E(A4) ; 0x0D00DA blt.w $0D00E6 */
    if ((int16_t)rd16(m, a4 + 0x0Eu) < 0x3C) {
        wr32(m, a4 + 0x04u, 0x000D00F0u);                /* 0x0D00E6 move.l #$0D00F0 */
    } else {
        wr32(m, a4 + 0x04u, 0x000D0076u);                /* 0x0D00DC move.l #$0D0076 */
    }
    r->a[7] = sp + 4u;                                   /* 0x0D00E4 / 0x0D00EE rts */
    return 0;
}
