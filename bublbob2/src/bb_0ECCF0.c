/* ROM 0x0ECCF0: clock the 12-bit EEPROM command $7000 | ((D0 & 0x3F) << 6)
 * into the 93C46 (bit-banged through the pin latch at A5-0x7E64) and run the
 * stop/ready sequence of 0x0ECE4C.  Reached from 0x0ECDE6; the loop tail at
 * 0x0ECCD4 and 0x0ECE4C / 0x0ECEB8 / 0x0ECF14 are shared with the sibling
 * entries at 0x0ECCCE and 0x0ECD10.  The movem at 0x0ECCEA gives D0/D1/D7
 * back, so only the latch byte at 0x40019C (and 0x40019D) stay changed. */
#include "bb_auto.h"

#define EEP_LATCH 0x40019Cu   /* A5-0x7E64: bit 4 = CS, bit 3 = CLK, bit 2 = DI */
#define EEP_FLAG  0x40019Du   /* A5-0x7E63: "chip still busy" flag */
#define EEP_PORT  F3_EEP_OUT  /* 0x4A0013: latch handed to the 93C46 */
#define EEP_DIN   F3_EEP_IN   /* 0x4A0001: bit 0 = chip DO */

/* ROM 0x0ECF14: btst delay -- 13 empty DBRA iterations, D0 preserved. */
static void eep_delay(const f3mem_t *m, uint32_t *d0)
{
    uint32_t saved = *d0;
    for (uint32_t i = 0; i <= 0x0Du; ++i) { }  /* 0x0ECF1C moveq #$d / 0x0ECF1E dbra */
    f3_eeprom_advance(m->eeprom, 8750u);       /* 14 x 10 cycles at 16 MHz */
    *d0 = saved;                               /* 0x0ECF22 move.l (a7)+,d0 */
}

/* ROM 0x0ECEB8: one EEPROM clock -- drive DI from D0.w, raise CLK, sample the
 * DO line, lower CLK.  Returns the sampled bit in D0 (long); D1 is saved. */
static uint32_t eep_bit(const f3mem_t *m, uint32_t d0)
{
    if ((uint16_t)d0 != 0u) {                  /* 0x0ECEBC tst.w d0 ; 0ECEBE bne */
        wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x04u));   /* 0x0ECED0 */
    } else {
        wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xFBu));   /* 0x0ECEC0 */
    }
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECEC6 / 0x0ECED6 */
    /* 0x0ECEDE nop */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x08u));       /* 0x0ECEE0 bset #3 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECEE6 */
    eep_delay(m, &d0);                         /* 0x0ECEEE */
    d0 = (rd8(m, EEP_DIN) & 1u) ? 1u : 0u;     /* 0x0ECEF0/0ECEF2/0ECEFA/0ECEFC */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xF7u));       /* 0x0ECEFE bclr #3 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));       /* 0x0ECF04 */
    eep_delay(m, &d0);                         /* 0x0ECF0C */
    return d0;                                 /* 0x0ECF0E movem.l (a7)+,d1 */
}

/* ROM 0x0ECE4C: CS low, two clocks, CS high, clock $EA7 times waiting for the
 * chip, then flag "busy" in 0x40019D when DO is still low. */
static void eep_stop(const f3mem_t *m)
{
    uint32_t d0;
    uint32_t d1;

    wr8(m, EEP_FLAG, 0u);                                      /* 0x0ECE50 sf.b */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xEFu));    /* 0x0ECE54 bclr #4 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));                       /* 0x0ECE5A */
    d0 = 0u; eep_bit(m, d0);                                   /* 0x0ECE62/0ECE64 */
    d0 = 0u; eep_bit(m, d0);                                   /* 0x0ECE68/0ECE6A */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x10u));    /* 0x0ECE6E bset #4 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));                       /* 0x0ECE74 */
    d1 = 0x0EA6u;                                              /* 0x0ECE7C */
    do {
        d0 = 0u;                                               /* 0x0ECE80 moveq #0 */
        d0 = eep_bit(m, d0);                                   /* 0x0ECE82 */
    } while ((uint16_t)--d1 != 0xFFFFu);                       /* 0x0ECE86 dbra */
    d0 = 0u;                                                   /* 0x0ECE8A */
    d0 = eep_bit(m, d0);                                       /* 0x0ECE8C */
    if ((uint16_t)d0 == 0u)                                    /* 0x0ECE90 tst.w ; 0ECE92 bne */
        wr8(m, EEP_FLAG, 0xFFu);                               /* 0x0ECE94 st.b */
    d0 = 0u;                                                   /* 0x0ECE98 */
    eep_bit(m, d0);                                            /* 0x0ECE9A */
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & 0xEFu));    /* 0x0ECE9E bclr #4 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));                       /* 0x0ECEA4 */
    d0 = 0u;                                                   /* 0x0ECEAC */
    eep_bit(m, d0);                                            /* 0x0ECEAE */
    /* 0x0ECEB2 movem.l (a7)+,d0-d1 -- both are locals here */
}

int Bb_0ECCF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0_entry = r->d[0];               /* 0x0ECCF0 movem.l d0-d1/d7 */
    uint32_t d1_entry = r->d[1];
    uint32_t d7_entry = r->d[7];
    uint32_t d7, d0;

    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | 0x10u));    /* 0x0ECCF4 bset #4 */
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));                       /* 0x0ECCFA */

    d7 = (d0_entry & 0xFFFFu) & 0x3Fu;         /* 0x0ECD02/0x0ECD04 */
    d7 = (uint16_t)((d7 << 6) | (d7 >> 10));   /* 0x0ECD08 rol.w #6,d7 */
    d7 |= 0x7000u;                             /* 0x0ECD0A ori.w #$7000 */

    /* 0x0ECD0E bra 0x0ECCD4 -- the shared bit loop */
    for (uint32_t d1 = 0x0Au; ; --d1) {        /* 0x0ECCD4 moveq #$a,d1 */
        d7 = (uint16_t)((d7 << 1) | ((d7 >> 15) & 1u));     /* 0x0ECCD6 rol.w #1 */
        d0 = d7 & 1u;                          /* 0x0ECCD8/0x0ECDDA */
        eep_bit(m, d0);                        /* 0x0ECDDE jsr 0x0ECEB8 */
        if ((uint16_t)--d1 == 0xFFFFu) break;  /* 0x0ECCE2 dbra d1,0x0ECCD6 */
    }

    eep_stop(m);                               /* 0x0ECCE6 jsr 0x0ECE4C */

    r->d[0] = d0_entry;                        /* 0x0ECCEA movem.l (a7)+,d0-d1/d7 */
    r->d[1] = d1_entry;
    r->d[7] = d7_entry;

    r->a[7] += 4u;                             /* 0x0ECCEE rts */
    return 0;
}
