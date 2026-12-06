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
/* Fixed: dbra d6 must decrement only D6.w (the draft underflowed the whole long). */
#include "bb_auto.h"

#define EEP_LATCH 0x40019Cu   /* A5-0x7E64: bit 4 = CS, bit 3 = CLK, bit 2 = DI */
#define EEP_FLAG  0x40019Du   /* A5-0x7E63: "chip still busy" flag */
#define EEP_PORT  F3_EEP_OUT  /* 0x4A0013: latch handed to the 93C46 */
#define EEP_DIN   F3_EEP_IN   /* 0x4A0001: bit 0 = chip DO */

/* ROM 0x0ECF14: clock delay -- 14 empty DBRA iterations. */
static void eep_delay(const f3mem_t *m)
{
    for (uint32_t i = 0; i <= 0x0Du; ++i) { }  /* 0x0ECF1C moveq #$d / 0x0ECF1E dbra */
    f3_eeprom_advance(m->eeprom, 8750u);       /* 14 x 10 cycles at 16 MHz */
}

/* ROM 0x0ECEB8: one clock -- drive DI from D0.w, raise CLK, sample DO, lower CLK. */
static uint32_t eep_bit(const f3mem_t *m, uint32_t d0)
{
    if ((uint16_t)d0 != 0u) {                  /* 0x0ECEBC tst.w d0 ; 0x0ECEBE bne */
        wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x04u));   /* 0x0ECED0 */
    } else {
        wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xFBu));   /* 0x0ECEC0 */
    }
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECEC6 / 0x0ECED6 */
    /* 0x0ECEDE nop */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x08u));       /* 0x0ECEE0 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECEE6 */
    eep_delay(m);                              /* 0x0ECEEE */
    d0 = (rd8(m, EEP_DIN) & 1u) ? 1u : 0u;     /* 0x0ECEF0-0x0ECEFC */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xF7u));       /* 0x0ECEFE */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECF04 */
    eep_delay(m);                              /* 0x0ECF0C */
    return d0;
}

/* ROM 0x0ECE4C: CS low, two clocks, CS high, clock $EA7 times, flag "busy". */
static void eep_stop(const f3mem_t *m)
{
    uint32_t d0;
    uint32_t d1;

    wr8(m, EEP_FLAG, 0u);                                      /* 0x0ECE50 sf.b */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xEFu));    /* 0x0ECE54 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));                       /* 0x0ECE5A */
    d0 = 0u; eep_bit(m, d0);                                   /* 0x0ECE62/0x0ECE64 */
    d0 = 0u; eep_bit(m, d0);                                   /* 0x0ECE68/0x0ECE6A */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x10u));    /* 0x0ECE6E */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));                       /* 0x0ECE74 */
    d1 = 0x0EA6u;                                              /* 0x0ECE7C */
    do {
        d0 = 0u;                                               /* 0x0ECE80 */
        d0 = eep_bit(m, d0);                                   /* 0x0ECE82 */
    } while ((uint16_t)--d1 != 0xFFFFu);                       /* 0x0ECE86 dbra */
    d0 = 0u;                                                   /* 0x0ECE8A */
    d0 = eep_bit(m, d0);                                       /* 0x0ECE8C */
    if ((uint16_t)d0 == 0u)                                    /* 0x0ECE90/0x0ECE92 */
        wr8(m, EEP_FLAG, 0xFFu);                               /* 0x0ECE94 st.b */
    d0 = 0u;                                                   /* 0x0ECE98 */
    eep_bit(m, d0);                                            /* 0x0ECE9A */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xEFu));    /* 0x0ECE9E */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));                       /* 0x0ECEA4 */
    d0 = 0u;                                                   /* 0x0ECEAC */
    eep_bit(m, d0);                                            /* 0x0ECEAE */
    /* 0x0ECEB2 movem.l (a7)+,d0-d1 -- locals only */
}

/* ROM 0x0ECCF0 entered as a subroutine: send $7000 | ((D0 & 0x3F) << 6) and
 * run the stop sequence.  Its own movem gives D0/D1/D7 back. */
static void eep_write_cmd(const f3mem_t *m, uint32_t d0_entry)
{
    uint32_t d7, d0;

    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x10u));    /* 0x0ECCF4 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));                       /* 0x0ECCFA */
    d7 = (d0_entry & 0xFFFFu) & 0x3Fu;         /* 0x0ECD02/0x0ECD04 */
    d7 = (uint16_t)((d7 << 6) | (d7 >> 10));   /* 0x0ECD08 rol.w #6,d7 */
    d7 |= 0x7000u;                             /* 0x0ECD0A */
    /* 0x0ECD0E bra 0x0ECCD4 -- eleven clocks, bit 0 first */
    for (uint32_t d1 = 0x0Au; ; ) {            /* 0x0ECCD4 */
        d7 = (uint16_t)((d7 << 1) | ((d7 >> 15) & 1u));         /* 0x0ECCD6 */
        d0 = d7 & 1u;                          /* 0x0ECCD8/0x0ECDDA */
        eep_bit(m, d0);                        /* 0x0ECDDE */
        if ((uint16_t)--d1 == 0xFFFFu) break;  /* 0x0ECCE2 dbra */
    }
    eep_stop(m);                               /* 0x0ECCE6 */
}

/* ROM 0x0ECD10 (d7 = $4C00, EWEN) and 0x0ECD52 (d7 = $4000, EWDS): CS high,
 * eleven clocks of D7 bit 0 first, CS low, one more clock with DI = 0. */
static void eep_cmd11(const f3mem_t *m, uint32_t d7)
{
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x10u));    /* 0x0ECD14/0x0ECD56 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECD1A/0x0ECD5C */
    for (uint32_t d1 = 0x0Au; ; ) {            /* 0x0ECD26 */
        d7 = (uint16_t)((d7 << 1) | ((d7 >> 15) & 1u));         /* 0x0ECD28 */
        eep_bit(m, d7 & 1u);                   /* 0x0ECD2A-0x0ECD30 */
        if ((uint16_t)--d1 == 0xFFFFu) break;  /* 0x0ECD34 dbra */
    }
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xEFu));    /* 0x0ECD38 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECD3E */
    eep_bit(m, 0u);                            /* 0x0ECD46/0x0ECD48 */
}

/* ROM 0x0ECDE6: write D1.w as the 16 data bits of the chip address in D0.w.
 * Calls 0x0ECCF0 first (which sends the command), then clocks 0,1,0,1, the low
 * five address bits of D0 and all sixteen bits of D1, then the stop sequence.
 * D0/D1/D6/D7 come back unchanged. */
static void eep_xfer(const f3mem_t *m, uint32_t d0_entry, uint32_t d1_entry)
{
    uint32_t d7, d6;

    eep_write_cmd(m, d0_entry);                /* 0x0ECDE6 jsr 0x0ECCF0 */
    /* 0x0ECDEA movem.l d0-d1/d6-d7,-(a7) -- the tails below restore them */
    d7 = (uint16_t)d0_entry & 0x3Fu;           /* 0x0ECDEE/0x0ECDF0 */
    d7 = (uint16_t)((d7 >> 6) | (d7 << 10));   /* 0x0ECDF4 ror.w #6,d7 */
    d6 = (uint16_t)d1_entry;                   /* 0x0ECDF6 */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x10u));    /* 0x0ECDF8 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECDFE */
    eep_bit(m, 0u);                            /* 0x0ECE06/0x0ECE08 */
    eep_bit(m, 1u);                            /* 0x0ECE0C/0x0ECE0E */
    eep_bit(m, 0u);                            /* 0x0ECE12/0x0ECE14 */
    eep_bit(m, 1u);                            /* 0x0ECE18/0x0ECE1A */
    for (uint32_t d1 = 0x05u; ; ) {            /* 0x0ECE1E */
        d7 = (uint16_t)((d7 << 1) | ((d7 >> 15) & 1u));         /* 0x0ECE20 */
        eep_bit(m, d7 & 1u);                   /* 0x0ECE22-0x0ECE28 */
        if ((uint16_t)--d1 == 0xFFFFu) break;  /* 0x0ECE2C dbra */
    }
    for (uint32_t d1 = 0x0Fu; ; ) {            /* 0x0ECE30 */
        d6 = (uint16_t)((d6 << 1) | ((d6 >> 15) & 1u));         /* 0x0ECE32 */
        eep_bit(m, d6 & 1u);                   /* 0x0ECE34-0x0ECE3A */
        if ((uint16_t)--d1 == 0xFFFFu) break;  /* 0x0ECE3E dbra */
    }
    eep_stop(m);                               /* 0x0ECE42 */
    /* 0x0ECE46 movem.l (a7)+,d0-d1/d6-d7 */
}

/* ROM 0x0ECBD4: for index 0..15 read the word at (A0)+ and store it. */
static void eep_save_block(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    do {
        uint32_t d0 = r->d[7] & 0xFFFFu;       /* 0x0ECBD4 move.w d7,d0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | ((r->d[7] + 1u) & 0xFFFFu); /* 0x0ECBD6 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a0);             /* 0x0ECBD8 */
        a0 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;                      /* 0x0ECBD4 move.w d7,d0 */
        eep_xfer(m, d0, r->d[1]);              /* 0x0ECBDA jsr 0x0ECDE6 */
        /* 0x0ECBDE dbra d6,0x0ECBD4: only the low word counts down */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] - 1u) & 0xFFFFu);
    } while ((r->d[6] & 0xFFFFu) != 0xFFFFu);
    r->a[0] = a0;
}

int Bb_0ECBBA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000ECBBEu);              /* 0x0ECBBA jsr 0x0ECBF4 */
    if (Bb_0ECBF4(m, r) < 0)
        return -1;

    eep_cmd11(m, 0x4C00u);                     /* 0x0ECBBE jsr 0x0ECD10 (EWEN) */

    r->a[0] = r->a[5] - 0x7E60u;               /* 0x0ECBC2 lea -$7e60(a5),a0 */
    r->d[7] = 0u;                              /* 0x0ECBC6 moveq #0,d7 */
    r->d[6] = 0x0Fu;                           /* 0x0ECBC8 moveq #$f,d6 */
    eep_save_block(m, r);                      /* 0x0ECBCA jsr 0x0ECBD4 */

    eep_cmd11(m, 0x4000u);                     /* 0x0ECBCE jsr 0x0ECD52 (EWDS) */

    r->a[7] += 4u;                             /* 0x0ECBD2 rts */
    return 0;
}
