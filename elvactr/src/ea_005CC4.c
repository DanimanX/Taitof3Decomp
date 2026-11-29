/* ROM 0x005CC4: compare the 0x80-byte block at 4(SP) with the board's serial
 * EEPROM (words 0x3F down to 0), rewriting and re-reading every word that
 * differs; -1 if a rewrite does not read back. Ends with EWDS.
 *
 *   005CC4  movem.l D2/A6,-(SP)
 *   005CC8  D0 = 0x130, D1 = 9, A6 = 0x5CDA, jmp 0x5DC4    (EWEN)
 *   005CDA  A0 = 0x80 + arg at 4(SP) ; D2 = 0x3F
 *   loop:   D0 = 0x80000180 | D2 (9 bits)                    (READ)
 *           if D0.w == -(A0) -> next
 *           D0 = 0x400001C0 | D2 (9 bits)                    (ERASE)
 *           D0 = 0x41400000 | D2<<16 | (A0).w (25 bits)       (WRITE)
 *           D0 = 0x80000180 | D2 (9 bits) ; if D0.w != (A0) -> -1
 *   next:   dbra D2
 *   005D48  D0 = 0 (or the -1 above) ; A0 = D0 ; D0 = 0x100, 9 bits (EWDS)
 *   005D5E  D0 = A0 ; movem.l (SP)+,D2/A6 ; rts
 *
 * 0x5DC4 is the EEPROM bit engine (jmp, so it keeps this routine's A6): D0
 * carries D1+1 bits out MSB first on the latch byte 0x4001EC (bit 4 = CS,
 * bit 3 = CLK, bit 2 = DI), mirrored to the EEPROM port 0x4A0013, then bit 31
 * of D0 asks for 16 bits in from the DO line (0x4A0001 bit 0) and bit 30 for
 * a ready poll. The 93C46 is not part of the RAM capture (no 4A0001/4A0013
 * image), so the device is a static instance of the shared f3mem EEPROM model,
 * the same one the accepted 0x006354 uses. D2/A6 are restored; A0 is left at
 * the returned D0. */
#include "ea_auto.h"

/* The board's 93C46, in the state the game's own writes leave it. */
static f3_eeprom_t ea_eep;

/* One write of the pin image to the EEPROM port 0x4A0013: the harness has no
 * device at that address, so the same write goes to the shared model. */
static void ea_eep_out(const f3mem_t *m, uint8_t latch)
{
    f3mem_t dev = *m;

    dev.eeprom = &ea_eep;
    f3_eeprom_advance(&ea_eep, 1000);               /* one 68k bus cycle */
    wr8(&dev, F3_EEP_OUT, latch);
}

/* One read of the data-out line, bit 0 of 0x4A0001. */
static uint8_t ea_eep_in(const f3mem_t *m)
{
    f3mem_t dev = *m;

    dev.eeprom = &ea_eep;
    f3_eeprom_advance(&ea_eep, 1000);
    return (uint8_t)(rd8(&dev, F3_EEP_IN) & 1u);
}

/* 0x005DC4: one transfer. *d1p gets the counter the ROM leaves (0xFFFF). */
static uint32_t ea_eep_xfer(const f3mem_t *m, uint32_t d0, uint16_t *d1p)
{
    uint16_t d1 = *d1p;
    uint32_t carry;
    uint8_t latch = (uint8_t)(rd8(m, 0x4001ECu) | 0x10u); /* 0x005DC4 bset.b #4 */

    wr8(m, 0x4001ECu, latch);
    ea_eep_out(m, latch);                          /* 0x005DCC */

    do {
        if ((d0 >> (d1 & 31u)) & 1u) {             /* 0x005DD6 btst.l D1,D0 */
            latch = (uint8_t)(latch & ~0x08u);     /* 0x005DF6 bclr.b #3 */
            latch = (uint8_t)(latch | 0x04u);      /* 0x005DFE bset.b #2 (DI) */
        } else {
            latch = (uint8_t)(latch & ~0x08u);     /* 0x005DDA bclr.b #3 */
            latch = (uint8_t)(latch & ~0x04u);     /* 0x005DE2 bclr.b #2 */
        }
        wr8(m, 0x4001ECu, latch);
        ea_eep_out(m, latch);                      /* 0x005DEA / 0x005E06 */
        latch = (uint8_t)(latch | 0x08u);          /* 0x005E10 bset.b #3 (CLK) */
        wr8(m, 0x4001ECu, latch);
        ea_eep_out(m, latch);                      /* 0x005E18 */
        d1 = (uint16_t)(d1 - 1u);                  /* 0x005E22 dbra D1 */
    } while (d1 != 0xFFFFu);

    /* 0x005E26 add.l D0,D0 ; 0x005E28 bcc.b $5e78 */
    carry = d0 >> 31;
    d0 += d0;
    if (carry != 0u) {
        /* bit 31 was set: clock 16 bits of the DO line in, MSB first */
        latch = (uint8_t)(latch & ~0x08u);         /* 0x005E2A bclr.b #3 */
        wr8(m, 0x4001ECu, latch);
        ea_eep_out(m, latch);                      /* 0x005E32 */
        d0 = 0x00010000u;                          /* 0x005E3C moveq #1 ; swap */
        for (;;) {
            latch = (uint8_t)(latch | 0x08u);      /* 0x005E40 bset.b #3 */
            wr8(m, 0x4001ECu, latch);
            ea_eep_out(m, latch);                  /* 0x005E48 */
            latch = (uint8_t)(latch & ~0x08u);     /* 0x005E52 bclr.b #3 */
            wr8(m, 0x4001ECu, latch);
            ea_eep_out(m, latch);                  /* 0x005E5A */
            if (ea_eep_in(m) != 0u)                /* 0x005E64 btst.b #0 */
                d0 += 1u;                          /* 0x005E6E addq.l #1 */
            carry = d0 >> 31;                      /* 0x005E70 add.l D0,D0 */
            d0 += d0;
            if (carry != 0u)                       /* 0x005E72 bcc */
                break;
        }
        d0 = (uint32_t)((int32_t)d0 >> 1);         /* 0x005E74 asr.l #1 */
    } else {
        /* 0x005E78 add.l D0,D0 ; 0x005E7A bcc.b $5eba */
        carry = d0 >> 31;
        d0 += d0;
        if (carry != 0u) {
            /* bit 30 was set: pulse CS and wait for DO to come back high */
            latch = (uint8_t)(latch & ~0x1Cu);     /* 0x005E7C..0x005E8C */
            wr8(m, 0x4001ECu, latch);
            ea_eep_out(m, latch);                  /* 0x005E94 */
            latch = (uint8_t)(latch | 0x10u);      /* 0x005E9E bset.b #4 */
            wr8(m, 0x4001ECu, latch);
            ea_eep_out(m, latch);                  /* 0x005EA6 */
            while (ea_eep_in(m) == 0u)             /* 0x005EB0 btst/beq */
                ;
        }
    }
    latch = (uint8_t)(latch & ~0x10u);             /* 0x005EBA bclr.b #4 */
    wr8(m, 0x4001ECu, latch);
    ea_eep_out(m, latch);                          /* 0x005EC2 */

    *d1p = d1;
    return d0;
}

int Ea_005CC4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];
    uint32_t d0, d2 = r->d[2], a0, a6 = r->a[6];
    uint32_t arg = rd32(m, sp0 + 4u);
    uint16_t d1w, d2w, want;

    /* 0x005CC4 movem.l D2/A6,-(SP): A6 at SP-4, D2 at SP-8 */
    r->a[7] = sp0 - 8u;
    wr32(m, r->a[7], d2);
    wr32(m, r->a[7] + 4u, a6);

    d1w = 9u;                                      /* 0x005CC8..0x005CD4 */
    (void)ea_eep_xfer(m, 0x130u, &d1w);            /* EWEN */

    a0 = arg + 0x80u;                              /* 0x005CDA movea.l 0xC(A7),A0 */
    d2w = 0x3Fu;                                   /* 0x005CDE lea 0x80(A0),A0 */
    for (;;) {                                     /* 0x005CE2 moveq #$3F,D2 */
        d1w = 9u;                                  /* 0x005CEC */
        d0 = ea_eep_xfer(m, 0x80000180u | d2w, &d1w); /* 0x005CE4 READ */
        a0 -= 2u;                                  /* 0x005CF8 cmp.w -(A0),D0 */
        want = rd16(m, a0);
        if ((uint16_t)d0 != want) {
            /* 0x005CFC: the word differs, erase it */
            d1w = 9u;                              /* 0x005D04 */
            (void)ea_eep_xfer(m, 0x400001C0u | d2w, &d1w); /* 0x005CFE ERASE */
            /* 0x005D10 move.w D2,D0 ; swap ; move.w (A0),D0 ; ori #$41400000 */
            d0 = ((uint32_t)d2w << 16) | (uint32_t)want;
            d0 |= 0x41400000u;
            d1w = 0x19u;                           /* 0x005D1C 25 bits */
            (void)ea_eep_xfer(m, d0, &d1w);        /* 0x005D1E WRITE */
            d1w = 9u;                              /* 0x005D30 */
            d0 = ea_eep_xfer(m, 0x80000180u | d2w, &d1w); /* 0x005D28 re-read */
            if ((uint16_t)d0 != want) {            /* 0x005D3C cmp.w (A0),D0 */
                d0 = 0xFFFFFFFFu;                  /* 0x005D40 moveq #-1,D0 */
                goto done;                         /* 0x005D42 bra 0x5D4A */
            }
        }
        if (d2w == 0u)                             /* 0x005D44 dbra D2,0x5CE4 */
            break;
        d2w--;
    }
    d0 = 0u;                                       /* 0x005D48 moveq #0,D0 */
done:
    a0 = d0;                                       /* 0x005D4A movea.l D0,A0 */
    d1w = 9u;                                      /* 0x005D52 */
    (void)ea_eep_xfer(m, 0x100u, &d1w);            /* 0x005D4C EWDS */
    d0 = a0;                                       /* 0x005D5E move.l A0,D0 */

    /* 0x005D60 movem.l (SP)+,D2/A6 ; 0x005D64 rts */
    d2 = rd32(m, r->a[7]);
    a6 = rd32(m, r->a[7] + 4u);
    r->a[7] = sp0 + 4u;
    r->d[0] = d0;
    r->d[1] = (uint32_t)d1w;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[6] = a6;
    return 0;
}
