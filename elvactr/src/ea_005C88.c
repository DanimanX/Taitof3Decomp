/* ROM 0x005C88: read all 64 words of the 93C46 serial EEPROM into the buffer
 * that ends at the pointer in stack argument (0xC,A7), then send EWDS.
 *
 * The chip is bit-banged through the pin latch at 0x4001EC (bit 4 = CS,
 * bit 3 = CLK, bit 2 = DI); every latch change is copied to the chip port at
 * 0x4A0013 and the DO line is sampled at 0x4A0001 bit 0.  The words land
 * top-down, so A0 ends on the argument itself.
 *
 *   005C88  movea.l $c(a7),a0 ; lea $80(a0),a0     buffer end
 *   005C90  d2 = $3f
 *   005C92  d0 = d2 | $80000180 ; d1 = 9 ; a6 = 0x5CA6 ; jmp 0x5DC4
 *   005CA6  move.w d0,-(a0) ; dbra d2,0x5C92       64 x READ word, addr $3F..0
 *   005CAC  d0 = $100 ; d1 = 9 ; a6 = 0x5CBE ; jmp 0x5DC4   (EWDS)
 *   005CBE  movem.l (a7)+,d2/a6 ; rts
 *
 * 0x5DC4 is the shared sequencer: raise CS, shift the ten bits d1..0 of D0 out
 * MSB first on CLK, then, if the start bit carried out (bit 31 of D0), clock a
 * 16-bit word in, else run a write/erase cycle and wait for DO to drop.  It
 * returns through jmp (a6) to 0x5CA6 / 0x5CBE.  D0 = $80000180|addr sends a
 * 0 start bit then $80|addr = READ addr; the trailing D0 = $100 shift leaves
 * EWDS selected and D0 = $400.  For those two transactions the second shift
 * never carries, so the write/erase wait is not reached from here.
 *
 * No TRAP #4/#5 and no yielding callee: this is one segment, entry 0x005C88 to
 * the rts at 0x005CC2 (captured with IRQs masked; the exit is that rts PC).
 * The caller's frame at SP holds the saved D2/A6 that 0x5CBE restores.  Nothing
 * changes but 0x4001EC, the chip port at 0x4A0013 and the 0x80-byte buffer. */
#include "ea_auto.h"

#define EEP_LATCH 0x4001ECu   /* pin latch in Work RAM */
#define EEP_PORT  F3_EEP_OUT  /* 0x4A0013: latch handed to the 93C46 */
#define EEP_DIN   F3_EEP_IN   /* 0x4A0001: bit 0 = chip DO */

/* bset.b #bit,$4001EC.l / bclr.b #bit,$4001EC.l */
static void eep_set(const f3mem_t *m, uint8_t bit)
{
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) | bit));
}

static void eep_clr(const f3mem_t *m, uint8_t bit)
{
    wr8(m, EEP_LATCH, (uint8_t)(rd8(m, EEP_LATCH) & (uint8_t)~bit));
}

/* move.b $4001ec.l,$4a0013.l: hand the latch to the EEPROM. */
static void eep_flush(const f3mem_t *m)
{
    wr8(m, EEP_PORT, rd8(m, EEP_LATCH));
}

/* ROM 0x005DC4: one EEPROM transaction.  D0 holds the bits to send at indices
 * d1..0 (D1 = last index, the DBRA leaves it $FFFF); returns the new D0 and the
 * finished counter in *d1p.  Reached only by jmp, returns through jmp (a6). */
static uint32_t eep_xfer(const f3mem_t *m, uint32_t d0, uint32_t *d1p)
{
    uint32_t d1 = *d1p;
    uint32_t carry;

    eep_set(m, 0x10u);                          /* 0x005DC4 bset.b #4: CS = 1 */
    eep_flush(m);                               /* 0x005DCC */

    for (;;) {
        if ((d0 >> (d1 & 31u)) & 1u) {          /* 0x005DD6 btst.l d1,d0 */
            eep_clr(m, 0x08u);                  /* 0x005DF6 bclr.b #3: CLK = 0 */
            eep_set(m, 0x04u);                  /* 0x005DFE bset.b #2: DI = 1 */
            eep_flush(m);                       /* 0x005E06 */
        } else {
            eep_clr(m, 0x08u);                  /* 0x005DDA bclr.b #3: CLK = 0 */
            eep_clr(m, 0x04u);                  /* 0x005DE2 bclr.b #2: DI = 0 */
            eep_flush(m);                       /* 0x005DEA */
        }
        eep_set(m, 0x08u);                      /* 0x005E10 bset.b #3: CLK = 1 */
        eep_flush(m);                           /* 0x005E18 */
        d1 = (d1 & 0xFFFF0000u)
           | (uint16_t)((d1 & 0xFFFFu) - 1u);   /* 0x005E22 dbra d1 */
        if ((d1 & 0xFFFFu) == 0xFFFFu)
            break;
    }

    carry = d0 >> 31;                           /* 0x005E26 add.l d0,d0 */
    d0 <<= 1;
    if (carry) {                                /* 0x005E28 bcc: start bit set */
        /* READ: clock the 16 data bits in, MSB first. */
        eep_clr(m, 0x08u);                      /* 0x005E2A bclr.b #3: CLK = 0 */
        eep_flush(m);                           /* 0x005E32 */
        d0 = 0x00010000u;                       /* 0x005E3C moveq #1 ; swap */
        for (;;) {
            eep_set(m, 0x08u);                  /* 0x005E40 bset.b #3: CLK = 1 */
            eep_flush(m);                       /* 0x005E48 */
            eep_clr(m, 0x08u);                  /* 0x005E52 bclr.b #3: CLK = 0 */
            eep_flush(m);                       /* 0x005E5A */
            if (rd8(m, EEP_DIN) & 1u)           /* 0x005E64 btst.b #0,DO */
                d0 += 1u;                       /* 0x005E6E addq.l #1,d0 */
            carry = d0 >> 31;                   /* 0x005E70 add.l d0,d0 */
            d0 <<= 1;
            if (carry)                          /* 0x005E72 bcc 0x005E40 */
                break;
        }
        d0 = (uint32_t)((int32_t)d0 >> 1);      /* 0x005E74 asr.l #1,d0 */
    } else {
        /* Write/erase cycle: wait for DO to drop (not reached by 0x005C88). */
        carry = d0 >> 31;                       /* 0x005E78 add.l d0,d0 */
        d0 <<= 1;
        if (carry) {
            eep_clr(m, 0x08u);                  /* 0x005E7C bclr.b #3: CLK = 0 */
            eep_clr(m, 0x04u);                  /* 0x005E84 bclr.b #2: DI = 0 */
            eep_clr(m, 0x10u);                  /* 0x005E8C bclr.b #4: CS = 0 */
            eep_flush(m);                       /* 0x005E94 */
            eep_set(m, 0x10u);                  /* 0x005E9E bset.b #4: CS = 1 */
            eep_flush(m);                       /* 0x005EA6 */
            while (!(rd8(m, EEP_DIN) & 1u)) {   /* 0x005EB0 btst.b #0 ; beq */
                if (!m->eeprom)                 /* no chip in this replay: */
                    break;                      /* leave the spin */
                f3_eeprom_advance(m->eeprom, 1000u);
            }
        }
    }

    eep_clr(m, 0x10u);                          /* 0x005EBA bclr.b #4: CS = 0 */
    eep_flush(m);                               /* 0x005EC2 */
    *d1p = d1;
    return d0;                                  /* 0x005ECC jmp (a6) */
}

int Ea_005C88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);          /* 0x005C88 movea.l $c(a7),a0 */
    uint32_t d2 = 0x3Fu;                        /* 0x005C90 moveq #$3f,d2 */
    uint32_t d0, d1;

    a0 += 0x80u;                                /* 0x005C8C lea.l $80(a0),a0 */

    for (;;) {                                  /* 0x005C92 */
        d0 = (d2 & 0xFFFFu) | 0x80000180u;      /* move.l d2,d0 ; ori.l #$80000180 */
        d1 = 9u;                                /* 0x005C9A moveq #$9,d1 */
        d0 = eep_xfer(m, d0, &d1);              /* 0x005C9C/0x005CA0 jmp 0x5DC4 */
        a0 -= 2u;                               /* 0x005CA6 move.w d0,-(a0) */
        wr16(m, a0, (uint16_t)d0);
        d2 = (d2 & 0xFFFF0000u)
           | (uint16_t)((d2 & 0xFFFFu) - 1u);   /* 0x005CA8 dbra d2 */
        if ((d2 & 0xFFFFu) == 0xFFFFu)
            break;
    }

    d0 = 0x00000100u;                           /* 0x005CAC move.l #$100,d0 */
    d1 = 9u;                                    /* 0x005CB2 moveq #$9,d1 */
    d0 = eep_xfer(m, d0, &d1);                  /* 0x005CB4/0x005CB8 jmp 0x5DC4 (EWDS) */

    /* 0x005CBE movem.l (a7)+,d2/a6 ; 0x005CC2 rts (the exit PC of this segment) */
    r->d[2] = rd32(m, sp + 0u);
    r->a[6] = rd32(m, sp + 4u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 8u;
    r->pc = 0x005CC2u;
    return 0;
}
