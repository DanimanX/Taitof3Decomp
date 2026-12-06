/* ROM 0x0ECBBA: store the 16-word configuration block at A5-0x7E60 into the
 * 93C46 -- refresh the block's checksum word, send EWEN (0x4C00), write every
 * word through 0x0ECDE6 (command 0x7xxx + 16 data bits), then send EWDS
 * (0x4000).  The chip is bit-banged through the pin latch at A5-0x7E64
 * (bit 4 = CS, bit 3 = CLK, bit 2 = DI); DO comes back on 0x4A0001 bit 0.
 *
 *   0ECBBA jsr 0ECBF4            checksum = -(sum of the first 15 words) -> A5-0x7E42
 *   0ECBBE jsr 0ECD10            EWEN, 11 clocks of $4C00
 *   0ECBC2 lea -$7e60(a5),a0 ; d7 = 0 ; d6 = $F ; jsr 0ECBD4
 *   0ECBD4 loop: d0 = d7++, d1 = (a0)+, jsr 0ECDE6, dbra d6
 *   0ECBCE jsr 0ECD52            EWDS, 11 clocks of $4000
 *   0ECBD2 rts
 * D0 = the last index, D1 = the last word (high half kept), A0 = A5-0x7E40,
 * D6 = $FFFF, D7 = $10; the latch byte ends at bits 2/3/4 clear. */
/* Fixed: dbra d6 must decrement only D6.w (the draft underflowed the whole long).
 * Fixed stack: every bsr now pushes its return address at the ROM's depth and
 * each routine writes its own movem.l saves -- 0ECD10/0ECD52 and 0ECCF0 save
 * d0-d1/d7 (12 bytes), 0ECDE6 saves d0-d1/d6-d7 (16), 0ECE4C saves d0-d1 (8),
 * 0ECEB8 saves d1 (4), 0ECF14 saves d0 (4). */
#include "bb_auto.h"

#define EEP_LATCH 0x40019Cu   /* A5-0x7E64: bit 4 = CS, bit 3 = CLK, bit 2 = DI */
#define EEP_FLAG  0x40019Du   /* A5-0x7E63: "chip still busy" flag */
#define EEP_PORT  F3_EEP_OUT  /* 0x4A0013: latch handed to the 93C46 */
#define EEP_DIN   F3_EEP_IN   /* 0x4A0001: bit 0 = chip DO */

/* ROM 0x0ECF14: clock delay -- 14 empty DBRA iterations.  Its own frame is
 * move.l d0,-(a7) ... move.l (a7)+,d0 ; rts (the caller pushed the return). */
static void eep_delay(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                  /* 0x0ECF14 move.l d0,-(a7) */
    for (uint32_t i = 0; i <= 0x0Du; ++i) { }  /* 0x0ECF1C moveq #$d / 0x0ECF1E dbra */
    f3_eeprom_advance(m->eeprom, 8750u);       /* 14 x 10 cycles at 16 MHz */
    r->d[0] = rd32(m, r->a[7]);                /* 0x0ECF22 move.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                             /* 0x0ECF24 rts */
}

/* ROM 0x0ECEB8: one clock -- drive DI from D0.w, raise CLK, sample DO, lower
 * CLK.  Frame: movem.l d1,-(a7) ; two bsr 0x0ECF14 (returns 0x0ECEF0 and
 * 0x0ECF0E) ; movem.l (a7)+,d1 ; rts. */
static uint32_t eep_bit(const f3mem_t *m, f3regs_t *r, uint32_t d0)
{
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 0xFFFFu); /* caller's move.w d7,d0 ; andi */
    push_long(m, r, r->d[1]);                  /* 0x0ECEB8 movem.l d1,-(a7) */
    if ((uint16_t)d0 != 0u) {                  /* 0x0ECEBC tst.w d0 ; 0x0ECEBE bne */
        wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x04u));   /* 0x0ECED0 */
    } else {
        wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xFBu));   /* 0x0ECEC0 */
    }
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECEC6 / 0x0ECED6 */
    /* 0x0ECEDE nop */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x08u));       /* 0x0ECEE0 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECEE6 */
    push_long(m, r, 0x0ECEF0u);                /* 0x0ECEEE bsr.b $ecf14 */
    eep_delay(m, r);
    d0 = (rd8(m, EEP_DIN) & 1u) ? 1u : 0u;     /* 0x0ECEF0-0x0ECEFC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xF7u));       /* 0x0ECEFE */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECF04 */
    push_long(m, r, 0x0ECF0Eu);                /* 0x0ECF0C bsr.b $ecf14 */
    eep_delay(m, r);
    r->d[1] = rd32(m, r->a[7]);                /* 0x0ECF0E movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                             /* 0x0ECF12 rts */
    return d0;
}

/* ROM 0x0ECE4C: CS low, two clocks, CS high, clock $EA7 times, flag "busy".
 * Frame: movem.l d0-d1,-(a7) ; six bsr 0x0ECEB8 ; movem.l (a7)+,d0-d1 ; rts. */
static void eep_stop(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    r->a[7] -= 8u;                             /* 0x0ECE4C movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr8(m, EEP_FLAG, 0u);                                      /* 0x0ECE50 sf.b */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xEFu));    /* 0x0ECE54 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));                       /* 0x0ECE5A */
    push_long(m, r, 0x0ECE68u);                /* 0x0ECE64 bsr.w $eceb8 */
    (void)eep_bit(m, r, 0u);                   /* 0x0ECE62 moveq #$0,d0 */
    push_long(m, r, 0x0ECE6Eu);                /* 0x0ECE6A bsr.w $eceb8 */
    (void)eep_bit(m, r, 0u);                   /* 0x0ECE68 moveq #$0,d0 */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x10u));    /* 0x0ECE6E */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));                       /* 0x0ECE74 */
    r->d[1] = 0x00000EA6u;                     /* 0x0ECE7C move.w #$ea6,d1 */
    do {
        push_long(m, r, 0x0ECE86u);            /* 0x0ECE82 bsr.w $eceb8 */
        d0 = eep_bit(m, r, 0u);                /* 0x0ECE80 moveq #$0,d0 */
    } while ((r->d[1] = (r->d[1] & 0xFFFF0000u)
              | (uint16_t)((uint16_t)r->d[1] - 1u),
              (uint16_t)r->d[1]) != 0xFFFFu);   /* 0x0ECE86 dbra */
    push_long(m, r, 0x0ECE90u);                /* 0x0ECE8C bsr.w $eceb8 */
    d0 = eep_bit(m, r, 0u);                    /* 0x0ECE8A moveq #$0,d0 */
    if ((uint16_t)d0 == 0u)                                    /* 0x0ECE90/0x0ECE92 */
        wr8(m, EEP_FLAG, 0xFFu);                               /* 0x0ECE94 st.b */
    push_long(m, r, 0x0ECE9Eu);                /* 0x0ECE9A bsr.w $eceb8 */
    (void)eep_bit(m, r, 0u);                   /* 0x0ECE98 moveq #$0,d0 */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xEFu));    /* 0x0ECE9E */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));                       /* 0x0ECEA4 */
    push_long(m, r, 0x0ECEB2u);                /* 0x0ECEAE bsr.w $eceb8 */
    (void)eep_bit(m, r, 0u);                   /* 0x0ECEAC moveq #$0,d0 */
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0ECEB2 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                             /* 0x0ECEB6 rts */
}

/* ROM 0x0ECD10 (d7 = $4C00, EWEN) and 0x0ECD52 (d7 = $4000, EWDS): movem.l
 * d0-d1/d7,-(a7), CS high, eleven clocks of D7 bit 0 first, CS low, one more
 * clock with DI = 0, movem.l (a7)+, rts. */
static void eep_cmd11(const f3mem_t *m, f3regs_t *r, uint32_t d7)
{
    r->a[7] -= 12u;                            /* 0x0ECD10/0x0ECD52 movem.l d0-d1/d7 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x10u));    /* 0x0ECD14/0x0ECD56 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECD1A/0x0ECD5C */
    r->d[1] = 0x0000000Au;                     /* 0x0ECD26 moveq #$a,d1 */
    for (;;) {                                 /* 0x0ECD28 rol.w #1,d7 */
        d7 = (uint16_t)((d7 << 1) | ((d7 >> 15) & 1u));
        push_long(m, r, 0x0ECD34u);            /* 0x0ECD30 bsr.w $eceb8 */
        eep_bit(m, r, d7 & 1u);                /* 0x0ECD2A/0x0ECD2C */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[1] - 1u);
        if ((uint16_t)r->d[1] == 0xFFFFu)      /* 0x0ECD34 dbra */
            break;
    }
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xEFu));    /* 0x0ECD38 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECD3E */
    push_long(m, r, 0x0ECD4Cu);                /* 0x0ECD48 bsr.w $eceb8 */
    eep_bit(m, r, 0u);                         /* 0x0ECD46 moveq #$0,d0 */
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0ECD4C movem.l (a7)+,d0-d1/d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                             /* 0x0ECD50 rts */
}

/* ROM 0x0ECCF0: send $7000 | ((D0 & 0x3F) << 6): movem.l d0-d1/d7,-(a7),
 * eleven clocks at 0x0ECCD4, then bsr 0x0ECE4C (return 0x0ECCEA), pop, rts. */
static void eep_write_cmd(const f3mem_t *m, f3regs_t *r, uint32_t d0_entry)
{
    uint32_t d7;

    r->a[7] -= 12u;                            /* 0x0ECCF0 movem.l d0-d1/d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x10u));    /* 0x0ECCF4 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECCFA */
    d7 = (d0_entry & 0xFFFFu) & 0x3Fu;         /* 0x0ECD02/0x0ECD04 */
    d7 = (uint16_t)((d7 << 6) | (d7 >> 10));   /* 0x0ECD08 rol.w #6,d7 */
    d7 |= 0x7000u;                             /* 0x0ECD0A */
    /* 0x0ECD0E bra 0x0ECCD4 -- eleven clocks, bit 0 first */
    r->d[1] = 0x0000000Au;                     /* 0x0ECCD4 moveq #$a,d1 */
    for (;;) {                                 /* 0x0ECCD6 rol.w #1,d7 */
        d7 = (uint16_t)((d7 << 1) | ((d7 >> 15) & 1u));
        push_long(m, r, 0x0ECCE2u);            /* 0x0ECCDE bsr.w $eceb8 */
        eep_bit(m, r, d7 & 1u);                /* 0x0ECCD8/0x0ECCDA */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[1] - 1u);
        if ((uint16_t)r->d[1] == 0xFFFFu)      /* 0x0ECCE2 dbra */
            break;
    }
    push_long(m, r, 0x0ECCEAu);                /* 0x0ECCE6 bsr.w $ece4c */
    eep_stop(m, r);
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0ECCEA movem.l (a7)+,d0-d1/d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                             /* 0x0ECCEE rts */
}

/* ROM 0x0ECDE6: write D1.w as the 16 data bits of the chip address in D0.w.
 * bsr 0x0ECCF0 (return 0x0ECDEA), movem.l d0-d1/d6-d7,-(a7), 0,1,0,1, the low
 * five address bits, all sixteen data bits, bsr 0x0ECE4C (0x0ECE46), pop, rts. */
static void eep_xfer(const f3mem_t *m, f3regs_t *r, uint32_t d0_entry, uint32_t d1_entry)
{
    uint32_t d7, d6;

    push_long(m, r, 0x0ECDEAu);                /* 0x0ECDE6 bsr.w $eccf0 */
    eep_write_cmd(m, r, d0_entry);
    r->a[7] -= 16u;                            /* 0x0ECDEA movem.l d0-d1/d6-d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    d7 = (uint16_t)d0_entry & 0x3Fu;           /* 0x0ECDEE/0x0ECDF0 */
    d7 = (uint16_t)((d7 >> 6) | (d7 << 10));   /* 0x0ECDF4 ror.w #6,d7 */
    d6 = (uint16_t)d1_entry;                   /* 0x0ECDF6 move.w d1,d6 */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x10u));    /* 0x0ECDF8 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECDFE */
    push_long(m, r, 0x0ECE0Cu);                /* 0x0ECE08 bsr.w $eceb8 */
    eep_bit(m, r, 0u);                         /* 0x0ECE06 moveq #$0,d0 */
    push_long(m, r, 0x0ECE12u);                /* 0x0ECE0E bsr.w $eceb8 */
    eep_bit(m, r, 1u);                         /* 0x0ECE0C moveq #$1,d0 */
    push_long(m, r, 0x0ECE18u);                /* 0x0ECE14 bsr.w $eceb8 */
    eep_bit(m, r, 0u);                         /* 0x0ECE12 moveq #$0,d0 */
    push_long(m, r, 0x0ECE1Eu);                /* 0x0ECE1A bsr.w $eceb8 */
    eep_bit(m, r, 1u);                         /* 0x0ECE18 moveq #$1,d0 */
    r->d[1] = 0x00000005u;                     /* 0x0ECE1E moveq #$5,d1 */
    for (;;) {                                 /* 0x0ECE20 rol.w #1,d7 */
        d7 = (uint16_t)((d7 << 1) | ((d7 >> 15) & 1u));
        push_long(m, r, 0x0ECE2Cu);            /* 0x0ECE28 bsr.w $eceb8 */
        eep_bit(m, r, d7 & 1u);                /* 0x0ECE22-0x0ECE24 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[1] - 1u);
        if ((uint16_t)r->d[1] == 0xFFFFu)      /* 0x0ECE2C dbra */
            break;
    }
    r->d[1] = 0x0000000Fu;                     /* 0x0ECE30 moveq #$f,d1 */
    for (;;) {                                 /* 0x0ECE32 rol.w #1,d6 */
        d6 = (uint16_t)((d6 << 1) | ((d6 >> 15) & 1u));
        push_long(m, r, 0x0ECE3Eu);            /* 0x0ECE3A bsr.w $eceb8 */
        eep_bit(m, r, d6 & 1u);                /* 0x0ECE34-0x0ECE36 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[1] - 1u);
        if ((uint16_t)r->d[1] == 0xFFFFu)      /* 0x0ECE3E dbra */
            break;
    }
    push_long(m, r, 0x0ECE46u);                /* 0x0ECE42 bsr.w $ece4c */
    eep_stop(m, r);
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0ECE46 movem.l (a7)+,d0-d1/d6-d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                             /* 0x0ECE4A rts */
}

/* ROM 0x0ECBD4: for index 0..15 read the word at (A0)+ and store it; each
 * word goes through bsr 0x0ECDE6 (return 0x0ECBDE).  rts at 0x0ECBE2. */
static void eep_save_block(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    for (;;) {
        uint32_t d0 = r->d[7] & 0xFFFFu;       /* 0x0ECBD4 move.w d7,d0 */
        uint16_t d6;

        r->d[7] = (r->d[7] & 0xFFFF0000u) | ((r->d[7] + 1u) & 0xFFFFu); /* 0x0ECBD6 addq.w */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a0);             /* 0x0ECBD8 move.w (a0)+,d1 */
        a0 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;                      /* 0x0ECBD4 move.w d7,d0 */
        push_long(m, r, 0x0ECBDEu);            /* 0x0ECBDA bsr.w $ecde6 */
        eep_xfer(m, r, d0, r->d[1]);           /* leaves D0/D1/D6/D7 as they were */
        d6 = (uint16_t)((uint16_t)r->d[6] - 1u);                     /* 0x0ECBDE dbra d6 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
        if (d6 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x0ECBE2 rts */
}

int Bb_0ECBBA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000ECBBEu);              /* 0x0ECBBA bsr.w 0x0ECBF4 */
    if (Bb_0ECBF4(m, r) < 0)
        return -1;

    push_long(m, r, 0x000ECBC2u);              /* 0x0ECBBE bsr.w 0x0ECD10 (EWEN) */
    eep_cmd11(m, r, 0x4C00u);

    r->a[0] = r->a[5] - 0x7E60u;               /* 0x0ECBC2 lea -$7e60(a5),a0 */
    r->d[7] = 0u;                              /* 0x0ECBC6 moveq #0,d7 */
    r->d[6] = 0x0Fu;                           /* 0x0ECBC8 moveq #$f,d6 */
    push_long(m, r, 0x000ECBCEu);              /* 0x0ECBCA bsr.w 0x0ECBD4 */
    eep_save_block(m, r);

    push_long(m, r, 0x000ECBD2u);              /* 0x0ECBCE bsr.w 0x0ECD52 (EWDS) */
    eep_cmd11(m, r, 0x4000u);

    r->a[7] += 4u;                             /* 0x0ECBD2 rts */
    return 0;
}
