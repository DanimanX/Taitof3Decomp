/* ROM 0x00B010: one block of the stage/main update chain. Drops a word of
 * arguments, bumps A5+0xF0, runs 0x00F008 + 0x00F01C, the split-screen state
 * A5+0x49C branch (==1: 0x00151E; ==0: A5+0x1A4++ then 0x00D4BE + 0x00E9EE),
 * then 0x019772, 0x01B7D2, 0x00E86C, 0x00D29C, 0x01B926, the three script
 * blocks at A5+0x106 (0x00D0BC), the raster callback *(A5+0x150) (0x00D11E)
 * and finally tests *(A5-0x3280): non-zero jumps to 0x00B0E2, zero runs
 * 0x0014EC..0x0B5C3C and jumps to 0x00BA44 as well. Four writes to the
 * palette location 0x4403BC are guarded by the ROM word 0x308 (0 in this ROM,
 * so no capture reaches them).
 *
 * SEGMENT: captured to an explicit exit at 0x00B0E2 (the live `bne.b` out of
 * the routine); 0x00B0AE..0x00B0DE (the *(A5-0x3280) == 0 path, no capture
 * reaches it yet, not counted). */
#include "bb_auto.h"

/* ROM 0x00D0BC: advance each of the three 0x0A-byte script blocks at
 * A5+0x106 (pointer at +0, timer +4, reload +6, index +8): while the pointer
 * is live and the timer does not go negative, the index steps to the next
 * 8-byte record whose first word is non-zero (else back to 0) and the record's
 * long at +4 is drawn through 0x01B4A0. */
static int h_00D0BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a1, a0;
    uint32_t sv_d0 = r->d[0], sv_d7 = r->d[7], sv_a0 = r->a[0], sv_a1 = r->a[1];
    uint16_t d0w = (uint16_t)r->d[0], d7;

    r->a[7] = sp - 16u;                        /* 0x00D0BC movem.l d0/d7/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d7);
    wr32(m, r->a[7] + 8u, sv_a0);
    wr32(m, r->a[7] + 12u, sv_a1);
    a1 = r->a[5] + 0x106u;                     /* 0x00D0C0 lea.l $106(a5),a1 */
    d7 = 3u;                                   /* 0x00D0C4 move.w #$3,d7 */
    for (;;) {
        a0 = rd32(m, a1);                      /* 0x00D0C8 movea.l (a1),a0 */
        if (a0 != 0u) {                        /* 0x00D0CA cmpa.l #0,a0 */
            d0w = (uint16_t)(rd16(m, a1 + 4u) + 1u); /* 0x00D0D2 addq.w #1 */
            wr16(m, a1 + 4u, d0w);             /* 0x00D0D8 move.w d0,$4(a1) */
            if ((uint16_t)(d0w - rd16(m, a1 + 6u)) & 0x8000u) { /* 0x00D0DC cmp.w $6(a1),d0 ; bmi */
                /* negative: skip this block */
            } else {
                d0w = (uint16_t)(rd16(m, a1 + 8u) + 1u); /* 0x00D0E2 addq.w #1 */
                if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 8u + 2u) == 0u)
                    d0w = 0u;              /* 0x00D0E8 tst.w ; 0x00D0EE */
                wr16(m, a1 + 8u, d0w);         /* 0x00D0F2 move.w d0,$8(a1) */
                wr16(m, a1 + 6u, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 8u + 2u)); /* 0x00D0F6 */
                wr16(m, a1 + 4u, 0u);          /* 0x00D0FC move.w #$0,$4(a1) */
                push_long(m, r, rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 8u + 4u)); /* 0x00D102 */
                push_long(m, r, 0x000D10Cu);   /* 0x00D106 jsr 0x01B4A0 */
                if (Bb_01B4A0(m, r) < 0)
                    return -1;
                r->a[7] += 4u;                 /* 0x00D10C adda.w #$4,a7 */
            }
        }
        a1 += 0x0Au;                           /* 0x00D110 adda.w #$a,a1 */
        d7 = (uint16_t)(d7 - 1u);              /* 0x00D114 dbra d7,0x00D0C8 */
        if (d7 == 0xFFFFu)
            break;
    }
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x00D118 movem.l (a7)+,d0/d7/a0-a1 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                         /* 0x00D11C rts */
    return 0;
}

/* ROM 0x04AB12: dispatch on the word A5+0x1A8 through the pointer table at
 * 0x04AB1C (entry 0 = 0x04AB24, entry 1 = 0x04AB54) and tail-jump there. */
static int h_04AB12(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = rd16(m, r->a[5] + 0x1A8u);   /* 0x04AB12 move.w $1a8(a5),d0 */
    uint32_t tgt = rd32(m, 0x0004AB1Cu + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x04AB16 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (tgt == 0x0004AB54u)                    /* 0x04AB54: translated */
        return Bb_04AB54(m, r);
    return -1;                                 /* 0x04AB24: no capture reaches it yet */
}

/* ROM 0x00D11E: run the raster callback long at A5+0x150 when it is non-null
 * (d0-d7/a0-a4/a6 saved and restored). */
static int h_00D11E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a4;
    uint32_t sv[14];
    int i;

    for (i = 0; i < 14; i++)
        sv[i] = i < 8 ? r->d[i] : (i < 13 ? r->a[i - 8] : r->a[6]);
    r->a[7] = sp - 56u;                        /* 0x00D11E movem.l d0-d7/a0-a4/a6,-(a7) */
    for (i = 0; i < 14; i++)                   /* Whalefix: d0 at the lowest address */
        wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);
    a4 = rd32(m, r->a[5] + 0x150u);            /* 0x00D122 movea.l $150(a5),a4 */
    r->a[4] = a4;
    if (a4 != 0u) {                            /* 0x00D126 cmpa.l #0,a4 */
        push_long(m, r, 0x000D130u);           /* 0x00D12E jsr (a4) */
        if (h_04AB12(m, r) < 0)
            return -1;
    }
    for (i = 0; i < 14; i++)                   /* 0x00D130 movem.l (a7)+ */
        sv[i] = rd32(m, r->a[7] + 4u * (uint32_t)i);
    for (i = 0; i < 8; i++)
        r->d[i] = sv[i];
    for (i = 0; i < 5; i++)
        r->a[i] = sv[8 + i];
    r->a[6] = sv[13];
    r->a[7] = sp + 4u;                         /* 0x00D134 rts */
    return 0;
}

int Bb_00B010(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                             /* 0x00B010 addq.l #$2,a7 */
    if (rd16(m, 0x00000308u) != 0u) {          /* 0x00B012 tst.w $308.l ; beq */
        wr32(m, 0x004403BCu, 0x00FF0000u);     /* 0x00B01A (ROM 0x308 = 0: no capture) */
    }
    wr32(m, a5 + 0xF0u, rd32(m, a5 + 0xF0u) + 1u); /* 0x00B024 addq.l #$1,$f0(a5) */
    push_long(m, r, 0x0000B02Cu);              /* 0x00B028 bsr.w 0x00F008 */
    if (Bb_00F008(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B030u);              /* 0x00B02C bsr.w 0x00F01C */
    if (Bb_00F01C(m, r) < 0)
        return -1;
    if (rd16(m, a5 + 0x49Cu) == 1u) {          /* 0x00B030 cmpi.w #$1,$49c(a5) */
        push_long(m, r, 0x0000B03Eu);          /* 0x00B038 jsr 0x00151E */
        if (Bb_00151E(m, r) < 0)
            return -1;
    }
    if (rd16(m, a5 + 0x49Cu) == 0u) {          /* 0x00B03E tst.w $49c(a5) ; bne */
        wr32(m, a5 + 0x1A4u, rd32(m, a5 + 0x1A4u) + 1u); /* 0x00B044 addq.l #$1,$1a4(a5) */
        push_long(m, r, 0x0000B04Cu);          /* 0x00B048 bsr.w 0x00D4BE */
        if (Bb_00D4BE(m, r) < 0)
            return -1;
        push_long(m, r, 0x0000B050u);          /* 0x00B04C bsr.w 0x00E9EE */
        if (Bb_00E9EE(m, r) < 0)
            return -1;
    }
    push_long(m, r, 0x0000B056u);              /* 0x00B050 jsr 0x019772 */
    if (Bb_019772(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B05Cu);              /* 0x00B056 jsr 0x01B7D2 */
    if (Bb_01B7D2(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B060u);              /* 0x00B05C bsr.w 0x00E86C */
    if (Bb_00E86C(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B064u);              /* 0x00B060 bsr.w 0x00D29C */
    if (Bb_00D29C(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B06Au);              /* 0x00B064 jsr 0x01B926 */
    if (Bb_01B926(m, r) < 0)
        return -1;
    if (rd16(m, 0x00000308u) != 0u) {          /* 0x00B06A tst.w ; beq */
        wr32(m, 0x004403BCu, 0x0000FF00u);     /* 0x00B072 (ROM 0x308 = 0: no capture) */
    }
    push_long(m, r, 0x0000B080u);              /* 0x00B07C bsr.w 0x00D0BC */
    if (h_00D0BC(m, r) < 0)
        return -1;
    if (rd16(m, 0x00000308u) != 0u) {          /* 0x00B080 tst.w ; beq */
        wr32(m, 0x004403BCu, 0x000000FFu);     /* 0x00B088 (ROM 0x308 = 0: no capture) */
    }
    push_long(m, r, 0x0000B096u);              /* 0x00B092 bsr.w 0x00D11E */
    if (h_00D11E(m, r) < 0)
        return -1;
    if (rd16(m, 0x00000308u) != 0u) {          /* 0x00B096 tst.w ; beq */
        wr32(m, 0x004403BCu, 0u);              /* 0x00B09E (ROM 0x308 = 0: no capture) */
    }
    r->d[0] = rd32(m, a5 - 0x3280u);           /* 0x00B0A8 move.l -$3280(a5),d0 */
    if (r->d[0] != 0u) {                       /* 0x00B0AC bne.b 0x00B0E2: the exit */
        /* captured exit: the routine tail-jumps to 0x00B0E2 */
        return 0;
    }
    /* 0x00B0AE..0x00B0DE (*(A5-0x3280) == 0: 0x0014EC, 0x00EF84, 0x01C6F2,
     * A5+0x27E = 0, A5+0x1FA = 0, 0x00D486, 0x00D294, 0x00EF9A, 0x0B5C3C and
     * the jump to 0x00BA44) has no capture yet. */
    return -1;
}
