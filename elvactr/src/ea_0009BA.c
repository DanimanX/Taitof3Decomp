/* ROM 0x0009BA: per-frame tick for one of the two escape-timer entries at
 * A5-0x7F6A / A5-0x7F66, gated by bit D2 of the input bytes D1 and D3.
 *
 * First 0x0009F4 runs the idle counter at (A0): cleared when bit D2 of D1 is
 * set (input held) or when the busy flag A5-0x7F33 is up, incremented and
 * range-checked otherwise (past 0x1E it faults out at 0x000A2E). Then, only
 * when bit D2 of D3 is set, the entry advances: (A0+1) counts up, the 0xE4/
 * 0xFF cue pair is queued, the A5-0x7F51 flag is raised, the dwell counter
 * A5-0x7F52 and the period counter (A4) tick, and every time (A4) reaches the
 * period word (A2) the counter resets and the stage counter A5-0x7F70 is
 * advanced by word (A2+2), clamped to 9.
 *
 *   0009BA  bsr.w $9F4
 *   0009BE  btst.l d2,d3 ; beq.b $9F2 (rts)
 *   0009C2  addq.b #1,$1(a0) ; jsr $668.w
 *   0009CA  move.b #1,-$7F51(a5) ; addq.b #1,-$7F52(a5) ; addq.w #1,(a4)
 *   0009D6  move.w (a2),d0 ; cmp.w (a4),d0 ; bne.b $9F2
 *   0009DC  clr.w (a4) ; d0 = word A5-0x7F70 + word (a2+2)
 *   0009E6  cmpi.w #$9,d0 ; ble ; moveq #$9,d0 ; move.w d0,-$7F70(a5)
 *   0009F2  rts */
#include "ea_auto.h"

/* 0x00077C: append the byte pushed at 4(SP) to the 128-byte cue ring at
 * A5-0x8000 (0x400000), indexed by A5-0x7F80 (0x400080). The ring is full when
 * the next index equals the read index A5-0x7F7E (0x400082); D0 = 1 when the
 * byte was queued, 0 when it was dropped. A0 = A5-0x8000 on return.
 * (Carried over unchanged from the verified src/ea_00077C.c.) */
static void sub_77c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint16_t idx;

    r->a[0] = a5 - 0x8000u;                              /* 0x00077C lea -$8000(a5),a0 */
    d0 = set_word(d0, rd16(m, a5 - 0x7F80u));            /* 0x000780 move.w -$7f80(a5),d0 */
    idx = (uint16_t)d0;
    wr8(m, (a5 - 0x8000u) + (uint32_t)(int32_t)(int16_t)idx,
        rd8(m, r->a[7] + 4u));                           /* 0x000784 move.b $4(a7),(a0,d0.w) */
    d0 = set_word(d0, (uint16_t)(idx + 1u));             /* 0x00078A addq.w #1,d0 */
    if ((uint16_t)d0 == 0x0080u)                         /* 0x00078C cmpi.w #$80,d0 */
        d0 = 0u;                                         /* 0x000792 moveq #0,d0 */
    if ((uint16_t)d0 == rd16(m, a5 - 0x7F7Eu)) {         /* 0x000794 cmp.w -$7f7e(a5),d0 */
        d0 = 0u;                                         /* 0x00079A moveq #0,d0 (full) */
    } else {
        wr16(m, a5 - 0x7F80u, (uint16_t)d0);             /* 0x00079E move.w d0,-$7f80(a5) */
        d0 = 1u;                                         /* 0x0007A2 moveq #1,d0 (full) */
    }
    r->d[0] = d0;
    r->a[7] += 4u;                                       /* 0x0007A4 rts */
}

/* 0x000668: queue the cue bytes 0xE4 and 0xFF. Entered by jsr, so it pops its
 * own return address; leaves A0 = A5-0x8000 and D0 from the second 0x00077C.
 *
 *   000668  move.b #$E4,-(a7) ; bsr.w $77C ; addq.l #2,a7
 *   000672  move.b #$FF,-(a7) ; bsr.w $77C ; addq.l #2,a7 ; rts */
static void sub_668(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                       /* 0x000668 move.b #$e4,-(a7) */
    wr8(m, r->a[7], 0xE4u);
    push_long(m, r, 0x000670u);                          /* 0x00066C bsr.w $77C */
    sub_77c(m, r);
    r->a[7] += 2u;                                       /* 0x000670 addq.l #2,a7 */

    r->a[7] -= 2u;                                       /* 0x000672 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00067Au);                          /* 0x000676 bsr.w $77C */
    sub_77c(m, r);
    r->a[7] += 2u;                                       /* 0x00067A addq.l #2,a7 */
    r->a[7] += 4u;                                       /* 0x00067C rts */
}

/* 0x0009F4: idle counter. Clears the byte at (A0) when bit D2 of D1 is set or
 * the busy byte A5-0x7F33 is non-zero, else increments it; past 0x1E the ROM
 * leaves for 0x000A2E (the fatal path, which never returns).
 *
 *   0009F4  btst.l d2,d1 ; bne.b $A08
 *   0009F8  tst.b -$7F33(a5) ; bne.b $A08
 *   0009FE  addq.b #1,(a0) ; cmpi.b #$1E,(a0) ; bhi.b $A2E ; rts
 *   000A08  clr.b (a0) ; rts */
static int sub_9f4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t v;

    if (((r->d[1] >> (r->d[2] & 31u)) & 1u) != 0u ||  /* 0x0009F4 btst.l d2,d1 */
        rd8(m, r->a[5] - 0x7F33u) != 0u) {            /* 0x0009F8 tst.b -$7f33(a5) */
        wr8(m, a0, 0u);                               /* 0x000A08 clr.b (a0) */
    } else {
        v = (uint8_t)(rd8(m, a0) + 1u);               /* 0x0009FE addq.b #1,(a0) */
        wr8(m, a0, v);
        if (v > 0x1Eu)                                /* 0x000A00 cmpi.b #$1e / bhi $a2e */
            return -1;                                /* 0x000A2E, never returns */
    }
    r->a[7] += 4u;                                    /* 0x000A06 / 0x000A0A rts */
    return 0;
}

int Ea_0009BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    push_long(m, r, 0x0009BEu);                       /* 0x0009BA bsr.w $9F4 */
    if (sub_9f4(m, r) < 0)
        return -1;

    if (((r->d[3] >> (r->d[2] & 31u)) & 1u) == 0u) {  /* 0x0009BE btst.l d2,d3 ; beq */
        r->a[7] += 4u;                                /* 0x0009F2 rts */
        return 0;
    }

    wr8(m, r->a[0] + 1u, (uint8_t)(rd8(m, r->a[0] + 1u) + 1u)); /* 0x0009C2 addq.b #1,$1(a0) */
    push_long(m, r, 0x0009CAu);                       /* 0x0009C6 jsr $668.w */
    sub_668(m, r);

    wr8(m, a5 - 0x7F51u, 1u);                         /* 0x0009CA move.b #1,-$7f51(a5) */
    wr8(m, a5 - 0x7F52u, (uint8_t)(rd8(m, a5 - 0x7F52u) + 1u)); /* 0x0009D0 addq.b #1 */
    wr16(m, r->a[4], (uint16_t)(rd16(m, r->a[4]) + 1u));        /* 0x0009D4 addq.w #1,(a4) */

    d0 = set_word(r->d[0], rd16(m, r->a[2]));         /* 0x0009D6 move.w (a2),d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 != rd16(m, r->a[4])) {           /* 0x0009D8 cmp.w (a4),d0 ; bne */
        r->a[7] += 4u;                                /* 0x0009F2 rts */
        return 0;
    }

    wr16(m, r->a[4], 0u);                             /* 0x0009DC clr.w (a4) */
    d0 = set_word(d0, rd16(m, a5 - 0x7F70u));         /* 0x0009DE move.w -$7f70(a5),d0 */
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, r->a[2] + 2u))); /* 0x0009E2 add.w $2(a2),d0 */
    if ((int16_t)(uint16_t)d0 > 9)                    /* 0x0009E6 cmpi.w #$9,d0 ; ble */
        d0 = 9u;                                      /* 0x0009EC moveq #$9,d0 (full long) */
    wr16(m, a5 - 0x7F70u, (uint16_t)d0);              /* 0x0009EE move.w d0,-$7f70(a5) */

    r->d[0] = d0;
    r->a[7] += 4u;                                    /* 0x0009F2 rts */
    return 0;
}
