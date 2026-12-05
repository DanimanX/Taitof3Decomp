/* ROM 0x0B5FC8: per-frame item/HUD pump of the stage-1 task. It yields one
 * frame (Line-A $A010), services the 72 items, the HUD and 0x0B2E60
 * (0x0AB9D8), runs the per-slot pulse of 0x0B6244 and then dispatches up to
 * two animation slots (D7 = 1, 0) through 0x0B6034 / 0x0B6050 / 0x0B62B0,
 * keyed by the byte record table A5+0x6DC8. The word A5+0x6DC8 being zero
 * short-circuits the whole dispatch (beq 0x0B5FF4). A nonzero word first runs
 * the two countdown bytes A5+0x6DB9 (reload 0x3B) and A5+0x6DB8; when either
 * one borrows the task posts the 0x00606A command (0x08, counter value) and
 * restarts at 0x0B5FC8. The dispatch ends with A5+0x6DC7 = 1 and returns.
 *
 * 0B5FC8 move.w #$1,-(a7) ; 0B5FCC dc.w $a010 (yield) ; 0B5FCE nop ;
 * 0B5FD0 addq.l #$2,a7 ; 0B5FD2 jsr 0x0AB9D8 ; 0B5FD8 bsr 0x0B6244 ;
 * 0B5FDC tst.w $6DC8(a5) ; beq 0B5FF4 ; 0B5FE2 subq.b #1,$6DB9(a5) ;
 * bcc 0B601C ; 0B5FE8 move.b #$3B,$6DB9(a5) ; subq.b #1,$6DB8(a5) ;
 * bcc 0B601C ; 0B5FF4 move.w #$1,D7 ; 0B5FF8 bsr 0x0B6034 ;
 * 0B5FFC bsr 0x0B6050 ; 0B6000 bfextu $6DC8(a5,D7.w){0:8},D6 ;
 * beq 0B6010 ; 0B600A subq.w #1,D6 ; bsr 0x0B62B0 ; 0B6010 dbra D7,0B5FF8 ;
 * 0B6014 move.b #$1,$6DC7(a5) ; 0B601A rts.
 * 0B601C clr.w D0 ; move.b $6DB8(a5),D0 ; move.w D0,-(a7) ; move.w #$8,-(a7) ;
 * jsr 0x00606A ; adda.w #$4,a7 ; bra 0x0B5FC8.
 *
 * Capture: the state's A5+0x6DC8 word is 0, so the captures reach only the
 * short-circuit path (0x0B5FDC -> 0x0B5FF4), the two early returns of
 * 0x0B6034/0x0B6050 and the zero bfextu; the counter path at 0x0B5FE2 and
 * every dispatch branch behind a nonzero record are not exercised (they carry
 * "no capture reaches it yet" below).
 *
 * Entry note: a capture taken at 0x0B5FC8 itself would cross the $A010 frame,
 * so the recorded capture injects the call at 0x0B5FD2 (the instruction after
 * the `addq.l #$2,a7` that ends the yield: SP there equals the routine's entry
 * SP because the one-word push and this addq cancel) and exits at the return
 * address (F3_INJECT=0B5FD2 F3_INJECT_AT=01B6E0 F3_NOIRQ=1, state P_play2500,
 * 6/6 pairs, all +0 frames). The translation still models the head. */
#include "bb_auto.h"

/* 0x0B6668/0x0B6662 style EA: d16(A5,Dn.w) with a sign-extended word index. */
static uint32_t ea_a5(const uint32_t a5, int32_t d16, uint16_t dn)
{
    return (uint32_t)((int32_t)a5 + d16 + (int32_t)(int16_t)dn);
}

/* ROM 0x0B6034: clear the 8-byte record byte of slot D7: the record index
 * byte A5+0x6DC8[D7] selects the record (index-1) << 3 plus the sub-index
 * A5+0x6DCA[D7], and A5+0x6DCC[index] is cleared. A zero index byte returns
 * immediately. */
static void h_0B6034(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint16_t d7 = (uint16_t)r->d[7];
    uint16_t d5;
    uint8_t b;

    r->d[5] &= 0xFFFF0000u;                      /* 0x0B6034 clr.w d5 */
    b = rd8(m, ea_a5(a5, 0x6DC8, d7));           /* 0x0B6036 move.b $6dc8(a5,d7.w),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | b;
    if (b == 0u) {                               /* 0x0B603C beq 0x0B604E */
        r->a[7] += 4u;                           /* 0x0B604E rts */
        return;
    }
    d5 = (uint16_t)((uint16_t)(b - 1u) << 3);    /* 0x0B603E subq.w #1,d5 ; 0x0B6040 lsl.w #$3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    /* 0x0B6042 add.b $6dca(a5,d7.w),d5: only the low byte changes */
    d5 = (uint16_t)((d5 & 0xFF00u) |
                    (uint8_t)((d5 & 0xFFu) + rd8(m, ea_a5(a5, 0x6DCA, d7))));
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    wr8(m, ea_a5(a5, 0x6DCC, d5), 0u);           /* 0x0B6048 clr.b $6dcc(a5,d5.w) */
    r->a[7] += 4u;                               /* 0x0B604E rts */
}

/* ROM 0x0B6050: compare the 8-byte record A5+0x6DCC[slot*8] of slot D7 with
 * the 0x25 eight-byte strings at 0x0B58BC+0x24*8 down to +0 and, on a match,
 * dispatch through the 0x0B60B4 jump table. A zero index byte A5+0x6DC8[D7]
 * returns at once. Only that immediate return is captured. */
static int h_0B6050(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    const uint16_t d7 = (uint16_t)r->d[7];
    uint32_t sv[8];
    int i;

    r->a[7] = sp - 32u;                          /* 0x0B6050 movem.l d0-d7,-(a7) */
    for (i = 0; i < 8; i++) {
        sv[i] = r->d[i];
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);
    }
    if (rd8(m, ea_a5(a5, 0x6DC8, d7)) != 0u) {   /* 0x0B6054 move.b ; 0x0B605A beq */
        /* 0x0B605C-0x0B60AC: the string match and its 0x0B60B4 jump table
         * (no capture reaches it yet, not counted) */
        return -1;
    }
    for (i = 0; i < 8; i++)                      /* 0x0B60AE movem.l (a7)+,d0-d7 */
        r->d[i] = rd32(m, r->a[7] + (uint32_t)i * 4u);
    r->a[7] = sp + 4u;                           /* 0x0B60B2 rts */
    return 0;
}

/* ROM 0x0B62B0: draw slot D6 through 0x0B67D0: A0 = the record pointer from
 * the 0x0B670C table, A2 = A5+0x6DCC+D6*8, D0 = the long A5+0x6D6C+D6*4,
 * D1 = A5+0x6DFC[D6] & 7.  (0x0B62B0 itself: no capture reaches it yet, not
 * counted - every captured A5+0x6DC8 byte is zero.) */
static int h_0B62B0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint16_t d6 = (uint16_t)r->d[6];

    r->a[0] = rd32(m, 0x000B670Cu + (uint32_t)(int32_t)(int16_t)d6 * 4u); /* 0x0B62B0 movea.l $45a(pc,d6.w*4),a0 */
    r->a[2] = ea_a5(a5, 0x6DCC, (uint16_t)(d6 << 3));                     /* 0x0B62B6 lea $6dcc(a5,d6.w*8),a2 */
    r->d[0] = rd32(m, 0x6D6Cu + (uint32_t)a5 + (uint32_t)(int32_t)(int16_t)d6 * 4u); /* 0x0B62BC */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) |
              (uint8_t)(rd8(m, ea_a5(a5, 0x6DFC, d6)) & 0x07u);           /* 0x0B62C2-0x0B62C8 */
    push_long(m, r, 0x000B62D0u);                                         /* 0x0B62CC bsr.w $b67d0 */
    Bb_0B67D0_draw(m, r);
    r->a[7] += 4u;                                                        /* 0x0B62D0 rts */
    return 0;
}

/* ROM 0x0B6244: for D7 = 1, 0 run the per-slot pulse: a nonzero index byte
 * A5+0x6DC8[D7] selects a record and jumps through the 0x0B6274 table picked
 * by A5+0x6DBE[D7] & 3. Both index bytes are zero in every capture, so only
 * the skip path is translated. */
static int h_0B6244(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d7;

    r->d[7] = (r->d[7] & 0xFFFF0000u) | 1u;      /* 0x0B6244 move.w #$1,d7 */
    d7 = 1u;
    do {
        /* 0x0B6248 bfextu $6dc8(a5,d7.w){0:8},d6 zero-fills the whole D6 */
        r->d[6] = rd8(m, ea_a5(a5, 0x6DC8, d7));
        if (r->d[6] != 0u) {
            /* 0x0B6252-0x0B626C: record select and the 0x0B6274 jump table
             * (no capture reaches it yet, not counted) */
            return -1;
        }
        d7 = (uint16_t)(d7 - 1u);                /* 0x0B626E dbra d7,0x0B6248 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    } while (d7 != 0xFFFFu);
    r->a[7] += 4u;                               /* 0x0B6272 rts */
    return 0;
}

int Bb_0B5FC8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d7;
    uint8_t b;

head:
    push_word(m, r, 1u);                         /* 0x0B5FC8 move.w #$1,-(a7) */
    /* 0x0B5FCC dc.w $a010 -> 0x0E9716: task yield for one frame; nothing
     * observable happens before the trap. */
    r->a[7] += 2u;                               /* 0x0B5FD0 addq.l #$2,a7 (0x0B5FCE nop) */

    push_long(m, r, 0x000B5FD8u);                /* 0x0B5FD2 jsr $ab9d8.l */
    if (Bb_0AB9D8(m, r) < 0)
        return -1;

    push_long(m, r, 0x000B5FDEu);                /* 0x0B5FD8 bsr.w $b6244 */
    if (h_0B6244(m, r) < 0)
        return -1;

    if (rd16(m, a5 + 0x6DC8u) == 0u)             /* 0x0B5FDC tst.w ; 0x0B5FE0 beq 0x0B5FF4 */
        goto dispatch;

    b = rd8(m, a5 + 0x6DB9u);                    /* 0x0B5FE2 subq.b #1,$6db9(a5) */
    wr8(m, a5 + 0x6DB9u, (uint8_t)(b - 1u));
    if (b != 0u)                                 /* 0x0B5FE6 bcc 0x0B601C */
        goto counters;
    wr8(m, a5 + 0x6DB9u, 0x3Bu);                 /* 0x0B5FE8 move.b #$3b,$6db9(a5) */
    b = rd8(m, a5 + 0x6DB8u);                    /* 0x0B5FEE subq.b #1,$6db8(a5) */
    wr8(m, a5 + 0x6DB8u, (uint8_t)(b - 1u));
    if (b != 0u)                                 /* 0x0B5FF2 bcc 0x0B601C */
        goto counters;

dispatch:
    /* 0x0B5FF4 move.w #$1,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 1u;
    d7 = 1u;
    do {
        push_long(m, r, 0x000B5FFCu);            /* 0x0B5FF8 bsr.w $b6034 */
        h_0B6034(m, r);

        push_long(m, r, 0x000B6000u);            /* 0x0B5FFC bsr.w $b6050 */
        if (h_0B6050(m, r) < 0)
            return -1;

        /* 0x0B6000 bfextu $6dc8(a5,d7.w){0:8},d6 zero-fills the whole D6 */
        r->d[6] = rd8(m, ea_a5(a5, 0x6DC8, d7));
        if (r->d[6] != 0u) {                     /* 0x0B6008 beq 0x0B6010 */
            r->d[6] = (r->d[6] - 1u) & 0xFFFFu;  /* 0x0B600A subq.w #1,d6 */
            /* 0x0B600C (no capture reaches it yet, not counted) */
            push_long(m, r, 0x000B6010u);        /* 0x0B600C bsr.w $b62b0 */
            if (h_0B62B0(m, r) < 0)
                return -1;
        }
        d7 = (uint16_t)(d7 - 1u);                /* 0x0B6010 dbra d7,0x0B5FF8 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    } while (d7 != 0xFFFFu);

    wr8(m, a5 + 0x6DC7u, 1u);                    /* 0x0B6014 move.b #$1,$6dc7(a5) */
    r->a[7] += 4u;                               /* 0x0B601A rts */
    return 0;

counters:
    r->d[0] &= 0xFFFF0000u;                      /* 0x0B601C clr.w d0 */
    r->d[0] |= rd8(m, a5 + 0x6DB8u);             /* 0x0B601E move.b $6db8(a5),d0 */
    push_word(m, r, (uint16_t)r->d[0]);          /* 0x0B6022 move.w d0,-(a7) */
    push_word(m, r, 8u);                         /* 0x0B6024 move.w #$8,-(a7) */
    push_long(m, r, 0x000B602Eu);                /* 0x0B6028 jsr $606a.l */
    if (Bb_00606A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0B602E adda.w #$4,a7 */
    goto head;                                   /* 0x0B6032 bra.b $b5fc8 */
}
